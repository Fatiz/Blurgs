#include "apply_deltas.cuh"

#include <cuda_runtime.h>

__global__ void apply_deltas(
    float* __restrict__ pos_x,
    float* __restrict__ pos_y,
    float* __restrict__ pos_z,
    float* __restrict__ vel_x,
    float* __restrict__ vel_y,
    float* __restrict__ vel_z,
    float* __restrict__ dpos_x,
    float* __restrict__ dpos_y,
    float* __restrict__ dpos_z,
    float* __restrict__ dvel_x,
    float* __restrict__ dvel_y,
    float* __restrict__ dvel_z,
    int N)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= N)
    {
        return;
    }

    pos_x[i] += dpos_x[i];
    pos_y[i] += dpos_y[i];
    pos_z[i] += dpos_z[i];

    vel_x[i] += dvel_x[i];
    vel_y[i] += dvel_y[i];
    vel_z[i] += dvel_z[i];

	dpos_x[i] = 0.0f;
	dpos_y[i] = 0.0f;
	dpos_z[i] = 0.0f;

	dvel_x[i] = 0.0f;
	dvel_y[i] = 0.0f;
	dvel_z[i] = 0.0f;
}
