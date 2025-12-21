#include "Attraction.h"

#include <cuda_runtime.h>

#include <stdexcept>

__constant__ float c_max_square_attraction_distance[NUM_ENTITY_TYPES];
__constant__ float c_attraction[NUM_ENTITY_TYPES][NUM_ENTITY_TYPES];
__constant__ float c_minimum_square_distance_epsilon;

__global__ void naive_attraction_kernel(
    const float* __restrict__ pos_x,
    const float* __restrict__ pos_y,
    float* __restrict__ vel_x,
    float* __restrict__ vel_y,
    const uint8_t* __restrict__ type,
    int N,
    float time_delta)
{
}

void resolve_attraction(Entities& units, float time_delta)
{
    cudaMemcpyToSymbol(c_attraction, Param::ATTRACTION, NUM_ENTITY_TYPES * sizeof(float));
    cudaMemcpyToSymbol(c_max_attraction_distance, Param::MAX_SQUARE_ATTRACTION_DISTANCE, NUM_ENTITY_TYPES * sizeof(float));

    switch (Param::ATTRACTION_KERNEL)
    {
		case AttractionKernel::Naive:
			break;
		default:
			throw std::runtime_error("Unknown attraction kernel");
	}
}