#ifndef DEVICE_DUMP_H
#define DEVICE_DUMP_H

#include <ctime>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <mutex>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#include <cuda_runtime.h>

#include "CudaUtilities.h"

class DeviceManager;

namespace Dump
{
	struct Options
	{
		// Path where the dump files will be written.
		std::filesystem::path dump_root;

		// Adds a "dump_YYYYmmdd_HHMMSS" folder.
		bool make_subdirectory = true;

		bool synchronize_before_copy = true;
		bool write_csv_preview = true;
		std::size_t csv_preview_count = 256;
		bool write_basic_stats = true;
	};

	inline std::string get_current_timestamp()
	{
		static std::mutex mtx;
		std::lock_guard<std::mutex> lock(mtx);

		std::time_t t = std::time(nullptr);
		std::tm* time = std::gmtime(&t);
		if (!time)
		{
			return "unknown_time";
		}

		std::ostringstream oss;
		oss << std::put_time(time, "%Y%m%d_%H%M%S");
		return oss.str();
	}

	template <typename T>
	struct TypeTag;

	template <>
	struct TypeTag<std::uint8_t> { static constexpr const char* name = "u8"; };

	template <>
	struct TypeTag<float> { static constexpr const char* name = "f32"; };

	template <>
	struct TypeTag<int> { static constexpr const char* name = "i32"; };

	inline void ensure_directory_exists(const std::filesystem::path& p)
	{
		std::error_code ec;
		std::filesystem::create_directories(p, ec);

		if (ec)
		{
			throw std::runtime_error(
				"Failed to create dump directory: " + p.string());
		}
	}

	inline void write_text_file(
		const std::filesystem::path& path,
		const std::string& text)
	{
		std::ofstream out(path, std::ios::binary);
		if (!out)
		{
			throw std::runtime_error(
				"Failed to open file for writing: " + path.string());
		}
		out.write(text.data(), static_cast<std::streamsize>(text.size()));
	}

	template <typename T>
	inline void write_bin_file(
		const std::filesystem::path& path,
		const T* data, std::size_t count)
	{
		std::ofstream out(path, std::ios::binary);
		if (!out)
		{
			throw std::runtime_error(
				"Failed to open file for writing: " + path.string());
		}
		out.write(reinterpret_cast<const char*>(data),
			static_cast<std::streamsize>(count * sizeof(T)));
	}

	template <typename T>
	inline void write_csv_preview(
		const std::filesystem::path& path,
		const T* data,
		std::size_t count,
		std::size_t preview_count)
	{
		std::ofstream out(path, std::ios::binary);
		if (!out)
		{
			throw std::runtime_error(
				"Failed to open file for writing: " + path.string());
		}

		const std::size_t n = std::min(preview_count, count);
		out << "index,value\n";
		for (std::size_t i = 0; i < n; ++i)
		{
			if constexpr (std::is_same<T, std::uint8_t>::value)
			{
				out << i << "," << static_cast<unsigned>(data[i]) << "\n";
			}
			else
			{
				out << i << "," << data[i] << "\n";
			}
		}
	}

	template <typename T>
	struct BasicStats
	{
		T min{};
		T max{};
		double mean{};
		bool valid = false;
	};

	template <typename T>
	inline BasicStats<T> compute_stats(const T* data, std::size_t count)
	{
		BasicStats<T> stats{};
		if (count == 0)
		{
			return stats;
		}

		if constexpr (std::is_floating_point<T>::value)
		{
			T minimum = std::numeric_limits<T>::infinity();
			T maximum = -std::numeric_limits<T>::infinity();

			long double accumulator = 0.0L;
			for (std::size_t i = 0; i < count; ++i)
			{
				const T v = data[i];
				minimum = std::min(minimum, v);
				maximum = std::max(maximum, v);
				accumulator += static_cast<long double>(v);
			}
			stats.min = minimum;
			stats.max = maximum;
			stats.mean = static_cast<double>(accumulator / count);
			stats.valid = true;
		}
		return stats;
	}

	template <typename T>
	inline std::vector<T> copy_device_array(const T* d_ptr, std::size_t count)
	{
		std::vector<T> host(count);
		cuda_check(
			cudaMemcpy(
				host.data(), d_ptr, sizeof(T) * count, cudaMemcpyDeviceToHost),
			"cudaMemcpy(D->H) failed in dump");

		return host;
	}

	template <typename T>
	inline void dump_array(const std::filesystem::path& root,
		std::ofstream& meta,
		const char* logical_name,
		const T* d_ptr,
		std::size_t count,
		const Options& opt)
	{
		const std::string type_tag = TypeTag<T>::name;
		const std::string base = std::string(logical_name) + "." + type_tag;

		std::vector<T> host = copy_device_array(d_ptr, count);

		const auto bin_path = root / (base + ".bin");
		write_bin_file(bin_path, host.data(), host.size());

		if (opt.write_csv_preview)
		{
			const auto csv_path = root / (base + ".csv");
			write_csv_preview(csv_path, host.data(), host.size(),
				opt.csv_preview_count);
		}

		meta << "buffer: " << logical_name << "\n";
		meta << "  type: " << type_tag << "\n";
		meta << "  count: " << count << "\n";
		meta << "  bytes: " << (count * sizeof(T)) << "\n";
		meta << "  file_bin: " << bin_path.filename().string() << "\n";
		if (opt.write_csv_preview)
		{
			meta << "  file_csv: " << (base + ".csv") << "\n";
		}

		if (opt.write_basic_stats)
		{
			auto stats = compute_stats<T>(host.data(), host.size());
			if (stats.valid)
			{
				meta << "  stats:\n";
				meta << "    min: " << stats.min << "\n";
				meta << "    max: " << stats.max << "\n";
				meta << "    mean: " << stats.mean << "\n";
			}
		}

		meta << "\n";
	}
} // End of Dump namespace

#endif // DEVICE_DUMP_H

