#ifndef UTILITIES_H
#define UTILITIES_H

#include <type_traits>

struct EveryN
{
	unsigned N;
	unsigned remaining;

	explicit EveryN(unsigned N) : N(N), remaining(N) {};

	void reset()
	{
		remaining = N;
	}

	void tick()
	{
		if (remaining > 0)
		{
			--remaining;
		}
	}

	bool ready() const
	{
		return remaining == 0;
	}
};

template <typename T, std::size_t ARRAY_SIZE>
constexpr bool sums_to_x(const T(&array)[ARRAY_SIZE],
	T target,
	T tolerance = T(1e-4))
{
	static_assert(std::is_arithmetic_v<T>,
		"sums_to requires arithmetic element type");

	T sum = 0;
	for (std::size_t i = 0; i < ARRAY_SIZE; ++i)
	{
		sum += array[i];
	}

	if constexpr (std::is_floating_point_v<T>)
	{
		return (sum > target - tolerance) && (sum < target + tolerance);
	}
	else
	{
		return sum == target;
	}
}

#endif // UTILITIES_H
