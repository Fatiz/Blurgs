#include "DeviceDump.h"

#include <stdexcept>

#include "DeviceManager.h"
#include "Physics.h"

using namespace Dump;

void DeviceManager::dump_buffers() const
{
	Dump::Options opt;
	std::filesystem::path out_dir = opt.dump_root;

	if (opt.make_subdirectory)
	{
		out_dir /= ("dump_" + get_current_timestamp());
	}
	ensure_directory_exists(out_dir);

	if (opt.synchronize_before_copy)
	{
		cuda_check(cudaDeviceSynchronize(),
			"cudaDeviceSynchronize failed before dump");
	}

	const auto metadata_path = out_dir / "dump.meta.txt";

	std::ofstream meta(metadata_path, std::ios::binary);
	if (!meta)
	{
		throw std::runtime_error(
			"Failed to open meta file: " + metadata_path.string());
	}

	meta << "DeviceManager buffer dump\n";
	meta << "N: " << DeviceManager::N << "\n";
	meta << "ENABLE_3D: " << (Constants::ENABLE_3D ? "true" : "false") << "\n";
	meta << "CELL_COUNT: " << Constants::CELL_COUNT << "\n";
	meta << "format:\n";
	meta << "  meta: dump.meta.txt\n";
	meta << "  binaries: <name>.<type>.bin (raw little-endian)\n";
	meta << "  csv: <name>.<type>.csv (optional preview)\n";
	meta << "\n";

	dump_array<std::uint8_t>(out_dir, meta, "types", d_types, N, opt);

	dump_array<float>(out_dir, meta, "pos_x", d_pos_x, N, opt);
	dump_array<float>(out_dir, meta, "pos_y", d_pos_y, N, opt);
	if (Constants::ENABLE_3D)
	{
		dump_array<float>(out_dir, meta, "pos_z", d_pos_z, N, opt);
	}

	dump_array<float>(out_dir, meta, "vel_x", d_vel_x, N, opt);
	dump_array<float>(out_dir, meta, "vel_y", d_vel_y, N, opt);
	if (Constants::ENABLE_3D)
	{
		dump_array<float>(out_dir, meta, "vel_z", d_vel_z, N, opt);
	}

	dump_array<float>(out_dir, meta, "dpos_x", d_dpos_x, N, opt);
	dump_array<float>(out_dir, meta, "dpos_y", d_dpos_y, N, opt);
	if (Constants::ENABLE_3D)
	{
		dump_array<float>(out_dir, meta, "dpos_z", d_dpos_z, N, opt);
	}

	dump_array<float>(out_dir, meta, "dvel_x", d_dvel_x, N, opt);
	dump_array<float>(out_dir, meta, "dvel_y", d_dvel_y, N, opt);
	if (Constants::ENABLE_3D)
	{
		dump_array<float>(out_dir, meta, "dvel_z", d_dvel_z, N, opt);
	}

	dump_array<int>(out_dir, meta, "keys", d_keys, N, opt);
	dump_array<int>(out_dir, meta, "indices", d_indices, N, opt);

	dump_array<int>(out_dir, meta, "cell_start", d_cell_start, Constants::CELL_COUNT, opt);
	dump_array<int>(out_dir, meta, "cell_end", d_cell_end, Constants::CELL_COUNT, opt);

	meta << "done\n";
}
