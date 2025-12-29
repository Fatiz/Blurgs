#include "naive_attraction.cuh"

#include <cuda_runtime.h>

#include "attraction_constants.cuh"

__global__
void naive_attraction_kernel(
	const float* __restrict__ pos_x,
	const float* __restrict__ pos_y,
	const float* __restrict__ pos_z,
	float* __restrict__ vel_x,
	float* __restrict__ vel_y,
	float* __restrict__ vel_z,
	const uint8_t* __restrict__ type,
	int N,
	float dt)
{
	int i = blockIdx.x * blockDim.x + threadIdx.x;
	if (i >= N)
	{
		return;
	}

	float p_x = pos_x[i];
	float p_y = pos_y[i];
	float p_z = pos_z[i];

	float v_x = vel_x[i];
	float v_y = vel_y[i];
	float v_z = vel_z[i];

	uint8_t type_i = type[i];

	for (int j = 0; j < N; ++j)
	{
		if (i == j)
		{
			continue;
		}
		uint8_t type_j = type[j];

		float mag_A = c_attraction[type_i][type_j];
		if (mag_A == 0.0f)
		{
			continue;
		}

		float d_x = pos_x[j] - p_x;
		float d_y = pos_y[j] - p_y;
		float d_z = pos_z[j] - p_z;
		float d2 = d_x * d_x + d_y * d_y + d_z * d_z;

		if (d2 > 0.0f && d2 <= c_max_d2_attraction[type[j]])
		{
			d2 += c_min_d2_attraction_eps;

			float inv_d = rsqrtf(d2);
			float inv_d2 = inv_d * inv_d;
			float inv_d3 = inv_d2 * inv_d;

			float mag_F = mag_A * dt * inv_d3;

			v_x += mag_F * d_x;
			v_y += mag_F * d_y;
			v_z += mag_F * d_z;
		}
	}
	vel_x[i] = v_x;
	vel_y[i] = v_y;
	vel_z[i] = v_z;
}

