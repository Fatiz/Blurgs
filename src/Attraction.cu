#include "Attraction.h"

#include <cuda_runtime.h>

#include "CudaUtilities.h"
#include "DeviceManager.h"
#include "Physics.h"

#include "kernels/attraction_constants.cuh"
#include "kernels/naive_attraction.cuh"

bool attraction_constants_initialized = false;
__constant__ float c_max_d2_attraction[NUM_ENTITY_TYPES];
__constant__ float c_attraction[NUM_ENTITY_TYPES][NUM_ENTITY_TYPES];
__constant__ float c_min_d2_attraction_eps;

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
			c_max_d2_attraction,
			Constants::MAX_SQUARE_ATTRACTION_DISTANCE,
			NUM_ENTITY_TYPES * sizeof(float)),
		"cudaMemcpyToSymbol c_max_d2_attraction failed.");

	float min_eps = Constants::MINIMUM_SQUARE_DISTANCE_EPSILON;
	cuda_check(
		cudaMemcpyToSymbol(
			c_min_d2_attraction_eps,
			&min_eps,
			sizeof(float)),
		"cudaMemcpyToSymbol c_min_d2_attraction_eps failed.");

	attraction_constants_initialized = true;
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
