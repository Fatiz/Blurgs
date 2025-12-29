#include "cell_sort.cuh"

#include <cuda_runtime.h>

#include "ThrustWarning.h"
THRUST_MSVC_WARNINGS_PUSH
#include <thrust/sort.h>
#include <thrust/device_ptr.h>
#include <thrust/execution_policy.h>
THRUST_MSVC_WARNINGS_POP

#include "../Physics.h"

#include "collision_constants.cuh"

__device__ __forceinline__ int clampi(int v, int lo, int hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

__device__ __forceinline__ int float_to_grid_scale(float x)
{
    return Constants::float_to_grid_scale(x);
}

__device__ __forceinline__ int get_cell_index(float px, float py, float pz)
{
    int X_GS = float_to_grid_scale(px);
    int Y_GS = float_to_grid_scale(py);
    int Z_GS = float_to_grid_scale(pz);

    int cx = clampi(X_GS / c_cell_size_gs, 0, c_num_cells_x - 1);
    int cy = clampi(Y_GS / c_cell_size_gs, 0, c_num_cells_y - 1);
    int cz = clampi(Z_GS / c_cell_size_gs, 0, c_num_cells_z - 1);

    return cx + cy * c_num_cells_x + cz * c_num_cells_x * c_num_cells_y;
}

__global__ void compute_cell_keys(
    const uint8_t* __restrict__ type_id,
    const float* __restrict__ pos_x,
    const float* __restrict__ pos_y,
    const float* __restrict__ pos_z,
    int N,
    int* __restrict__ keys,
    int* __restrict__ indices)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= N)
    {
        return;
    }

    indices[i] = i;
    keys[i] = c_collidable[type_id[i]]
        ? get_cell_index(pos_x[i], pos_y[i], pos_z[i])
        : -1;
}

__global__ void find_cell_ranges(
    const int* __restrict__ keys_sorted,
    int N,
    int* __restrict__ cell_start,
    int* __restrict__ cell_end)
{

    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= N)
    {
        return;
    }

    int key = keys_sorted[i];
    if (key < 0)
    {
        return;
    }

    int prev = (i > 0) ? keys_sorted[i - 1] : -2;
    int next = (i < N - 1) ? keys_sorted[i + 1] : -2;

    if (i == 0 || key != prev)
    {
        cell_start[key] = i;
    }

    if (i == N - 1 || key != next)
    {
        cell_end[key] = i + 1;
    }
}

void sort_by_key(int* d_keys, int* d_indices, int N)
{
    auto keys = thrust::device_pointer_cast(d_keys);
    auto indices = thrust::device_pointer_cast(d_indices);
    thrust::sort_by_key(thrust::device, keys, keys + N, indices);
}
