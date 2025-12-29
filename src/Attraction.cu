#include "Attraction.h"

#include <cuda_runtime.h>

#include "CudaUtilities.h"
#include "DeviceManager.h"
#include "Physics.h"

#include "kernels/attraction_constants.cuh"

bool attraction_constants_initialized = false;
__constant__ float c_max_d2[NUM_ENTITY_TYPES];
__constant__ float c_attraction[NUM_ENTITY_TYPES][NUM_ENTITY_TYPES];
__constant__ float c_min_d2_eps;

void update_attraction_constants(const Parameters& params)
{
	cuda_check(
		cudaMemcpyToSymbol(
			c_attraction,
			params.get_attractions_array(),
			static_cast<unsigned long long>(NUM_ENTITY_TYPES *
				NUM_ENTITY_TYPES) * sizeof(float)),
		"cudaMemcpyToSymbol c_attraction failed.");

	cuda_check(
		cudaMemcpyToSymbol(
			c_max_d2,
			Constants::MAX_SQUARE_ATTRACTION_DISTANCE,
			NUM_ENTITY_TYPES * sizeof(float)),
		"cudaMemcpyToSymbol c_max_d2 failed.");

	float min_eps = Constants::MINIMUM_SQUARE_DISTANCE_EPSILON;
	cuda_check(
		cudaMemcpyToSymbol(
			c_min_d2_eps,
			&min_eps,
			sizeof(float)),
		"cudaMemcpyToSymbol c_min_d2_eps failed.");

	attraction_constants_initialized = true;
}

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

		if (d2 > 0.0f && d2 <= c_max_d2[type[j]])
		{
			d2 += c_min_d2_eps;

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

void resolve_attraction(
	const DeviceManager& device_manager,
	Entities& entities,
	const Parameters& params,
	float time_delta)
{
	if (!attraction_constants_initialized)
	{
		update_attraction_constants(params);
	}

	constexpr int threads = 256;
	constexpr int blocks = (DeviceManager::N + threads - 1) / threads;

	switch (Constants::ATTRACTION_KERNEL)
	{
	case AttractionKernel::Naive:
		naive_attraction_kernel <<<blocks, threads>>> (
			device_manager.d_pos_x,
			device_manager.d_pos_y,
			device_manager.d_pos_z,
			device_manager.d_vel_x,
			device_manager.d_vel_y,
			device_manager.d_vel_z,
			device_manager.d_types,
			device_manager.N,
			time_delta);
		break;
	default:
		throw std::runtime_error("Unknown attraction kernel");
	}

	cuda_check(cudaGetLastError(), "Kernel launch failed");
	cuda_check(cudaDeviceSynchronize(), "Kernel execution failed");

	//todo: Remove
	device_manager.get_velocities(entities);
}
