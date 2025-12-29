#include "collide_neighbours.cuh"

#include <cuda_runtime.h>

#include "collision_constants.cuh"
#include "collision_deltas.cuh"

__device__ __forceinline__ void cell_to_xyz(int cell, int& cx, int& cy, int& cz)
{
    int xy = c_num_cells_x * c_num_cells_y;
    cz = cell / xy;
    int rem = cell - cz * xy;
    cy = rem / c_num_cells_x;
    cx = rem - cy * c_num_cells_x;
}

__device__ __forceinline__ int xyz_to_cell(int cx, int cy, int cz)
{
    return cx + cy * c_num_cells_x + cz * c_num_cells_x * c_num_cells_y;
}

__global__ void collide_sorted_neighbors(
    const float* __restrict__ pos_x,
    const float* __restrict__ pos_y,
    const float* __restrict__ pos_z,
    const float* __restrict__ vel_x,
    const float* __restrict__ vel_y,
    const float* __restrict__ vel_z,
    float* __restrict__ dpos_x,
    float* __restrict__ dpos_y,
    float* __restrict__ dpos_z,
    float* __restrict__ dvel_x,
    float* __restrict__ dvel_y,
    float* __restrict__ dvel_z,
    const int* __restrict__ sorted_keys,
    const int* __restrict__ sorted_indices,
    const int* __restrict__ cell_start,
    const int* __restrict__ cell_end,
    int N)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= N)
    {
        return;
    }

    int cell = sorted_keys[i];
    if (cell < 0)
    {
        return;
    }

    int a = sorted_indices[i];

    int start = cell_start[cell];
    int end = cell_end[cell];

    if (start >= 0)
    {
        for (int t = max(i + 1, start); t < end; ++t)
        {
            int b = sorted_indices[t];
            collision_deltas(pos_x, pos_y, pos_z, vel_x, vel_y, vel_z,
                dpos_x, dpos_y, dpos_z, dvel_x, dvel_y, dvel_z,
                a, b);
        }
    }

    int cx, cy, cz;
    cell_to_xyz(cell, cx, cy, cz);

    // 13 forward neighbors to avoid double counting in 3D
    const int off[13][3] = {
        {+1,  0,  0}, { 0, +1,  0}, { 0,  0, +1},
        {+1, +1,  0}, {-1, +1,  0},
        {+1,  0, +1}, { 0, +1, +1}, {+1, +1, +1},
        {-1, +1, +1}, {+1, -1, +1}, { 0, -1, +1},
        {-1,  0, +1}, {-1, -1, +1}
    };

    #pragma unroll
    for (int k = 0; k < 13; ++k)
    {
        int nx = cx + off[k][0];
        int ny = cy + off[k][1];
        int nz = cz + off[k][2];

        if ((unsigned)nx >= (unsigned)c_num_cells_x)
        {
            continue;
        }

        if ((unsigned)ny >= (unsigned)c_num_cells_y)
        {
            continue;
        }

        if ((unsigned)nz >= (unsigned)c_num_cells_z)
        {
            continue;
        }

        int ncell = xyz_to_cell(nx, ny, nz);
        int ns = cell_start[ncell];
        if (ns < 0)
        {
            continue;
        }

        int ne = cell_end[ncell];

        for (int t = ns; t < ne; ++t)
        {
            int b = sorted_indices[t];
            collision_deltas(pos_x, pos_y, pos_z, vel_x, vel_y, vel_z,
                dpos_x, dpos_y, dpos_z, dvel_x, dvel_y, dvel_z,
                a, b);
        }
    }
}
