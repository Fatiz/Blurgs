#include <cuda_runtime.h>

#include "ThrustWarning.h"
THRUST_MSVC_WARNINGS_PUSH
#include <thrust/device_ptr.h>
#include <thrust/transform_reduce.h>
#include <thrust/iterator/counting_iterator.h>
THRUST_MSVC_WARNINGS_POP

struct SquareVelocityFunctor
{
	const float* vx;
	const float* vy;
	const float* vz;

	__host__ __device__
	double operator()(int i) const
	{
		double x = static_cast<double>(vx[i]);
		double y = static_cast<double>(vy[i]);
		double z = static_cast<double>(vz[i]);
		return x * x + y * y + z * z;
	}
};

double sum_square_velocity(
	const float* d_vel_x,
	const float* d_vel_y,
	const float* d_vel_z,
	int N)
{
	auto first = thrust::make_counting_iterator<int>(0);
	auto last = first + N;

	return thrust::transform_reduce(first, last,
			SquareVelocityFunctor{ d_vel_x, d_vel_y, d_vel_z },
			0.0,
			thrust::plus<double>());
}
