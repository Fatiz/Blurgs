#include "Attraction.h"

#include "Parameters.h"
#include "Utilities.h"

#include <cuda_runtime.h>

#include <stdexcept>
#include <crt/math_functions.h>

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
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= N) return;

    float position_i_x = pos_x[i];
    float position_i_y = pos_y[i];
    float velocity_i_x = vel_x[i];
    float velocity_i_y = vel_y[i];
    uint8_t type_index_i = type[i];

    for (int j = 0; j < N; ++j)
    {
        if (i == j)
        {
            continue;
        }

        uint8_t type_index_j = type[j];
        float strength = c_attraction[type_index_i][type_index_j];

        if (strength == 0.0f)
        {
            continue;
        }

        float position_j_x = pos_x[j];
        float position_j_y = pos_y[j];

        float distance_x = position_j_x - position_i_x;
        float distance_y = position_j_y - position_i_y;

        float square_distance = distance_x * distance_x + distance_y * distance_y;

        if (square_distance > 0.0f && square_distance <= c_max_square_attraction_distance[type_index_j])
        {
		    square_distance += c_minimum_square_distance_epsilon;

            float inverse_distance = rsqrtf(square_distance);
            float inverse_square_distance = inverse_distance * inverse_distance;
            float inverse_cube_distance = inverse_square_distance * inverse_distance;

            float force_magnitude = strength * time_delta * inverse_cube_distance;
            velocity_i_x += force_magnitude * distance_x;
            velocity_i_y += force_magnitude * distance_y;
        }
    }

    vel_x[i] = velocity_i_x;
    vel_y[i] = velocity_i_y;
}

void resolve_attraction(Entities& units, float time_delta)
{
    const int N = Param::NUM_ENTITIES;

    cuda_check(
        cudaMemcpyToSymbol(
            c_attraction,
            Param::ATTRACTION,
            NUM_ENTITY_TYPES * NUM_ENTITY_TYPES * sizeof(float)),
        "cudaMemcpyToSymbol c_attraction failed.");

    cuda_check(
        cudaMemcpyToSymbol(
            c_max_square_attraction_distance,
            Param::MAX_SQUARE_ATTRACTION_DISTANCE,
            NUM_ENTITY_TYPES * sizeof(float)),
        "cudaMemcpyToSymbol c_max_square_attraction_distance.");

	float min_eps = Param::MINIMUM_SQUARE_DISTANCE_EPSILON;
    cuda_check(
        cudaMemcpyToSymbol(
            c_minimum_square_distance_epsilon,
            &min_eps,
            sizeof(float)),
        "cudaMemcpyToSymbol c_minimum_square_distance_epsilon.");

    float* d_pos_x = nullptr;
    float* d_pos_y = nullptr;
    float* d_vel_x = nullptr;
    float* d_vel_y = nullptr;
    uint8_t* d_type = nullptr;

    cuda_check(cudaMalloc(&d_pos_x, sizeof(float) * N), "cudaMalloc(d_pos_x) failed");
    cuda_check(cudaMalloc(&d_pos_y, sizeof(float) * N), "cudaMalloc(d_pos_y) failed");
    cuda_check(cudaMalloc(&d_vel_x, sizeof(float) * N), "cudaMalloc(d_vel_x) failed");
    cuda_check(cudaMalloc(&d_vel_y, sizeof(float) * N), "cudaMalloc(d_vel_y) failed");
    cuda_check(cudaMalloc(&d_type, sizeof(uint8_t) * N), "cudaMalloc(d_type) failed");

    cuda_check(
        cudaMemcpy(d_pos_x, units.get_x_positions(), sizeof(float) * N, cudaMemcpyHostToDevice),
        "cudaMemcpy(pos_x H->D) failed"
    );

    cuda_check(
        cudaMemcpy(d_pos_y, units.get_y_positions(), sizeof(float) * N, cudaMemcpyHostToDevice),
        "cudaMemcpy(pos_y H->D) failed"
    );

    cuda_check(
        cudaMemcpy(d_vel_x, units.get_x_velocities(), sizeof(float) * N, cudaMemcpyHostToDevice),
        "cudaMemcpy(vel_x H->D) failed"
    );

    cuda_check(
        cudaMemcpy(d_vel_y, units.get_y_velocities(), sizeof(float) * N, cudaMemcpyHostToDevice),
        "cudaMemcpy(vel_y H->D) failed"
    );

    cuda_check(
        cudaMemcpy(d_type, units.get_entity_types(), sizeof(uint8_t) * N, cudaMemcpyHostToDevice),
        "cudaMemcpy(type H->D) failed"
    );

    constexpr int threads = 256;
    constexpr int blocks = (N + threads - 1) / threads;

    switch (Param::ATTRACTION_KERNEL)
    {
		case AttractionKernel::Naive:
            naive_attraction_kernel<<<blocks, threads>>>(
                d_pos_x, d_pos_y, d_vel_x, d_vel_y, d_type, N, time_delta);
			break;
		default:
			throw std::runtime_error("Unknown attraction kernel");
	}

    cuda_check(cudaGetLastError(), "Kernel launch failed");
    cuda_check(cudaDeviceSynchronize(), "Kernel execution failed");

    cuda_check(cudaMemcpy(units.get_x_velocities(), d_vel_x, sizeof(float) * N, cudaMemcpyDeviceToHost),
        "cudaMemcpy(vel_x D->H) failed"
    );

    cuda_check(
        cudaMemcpy(units.get_y_velocities(), d_vel_y, sizeof(float) * N, cudaMemcpyDeviceToHost),
        "cudaMemcpy(vel_y D->H) failed"
    );

    cuda_check(cudaFree(d_pos_x), "cudaFree(d_pos_x) failed");
    cuda_check(cudaFree(d_pos_y), "cudaFree(d_pos_y) failed");
    cuda_check(cudaFree(d_vel_x), "cudaFree(d_vel_x) failed");
    cuda_check(cudaFree(d_vel_y), "cudaFree(d_vel_y) failed");
    cuda_check(cudaFree(d_type), "cudaFree(d_type) failed");
}
