#include "collision_deltas.cuh"

#include <cuda_runtime.h>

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

__device__ __forceinline__ void collision_deltas(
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
    int a,
    int b)
{
    float dx = pos_x[b] - pos_x[a];
    float dy = pos_y[b] - pos_y[a];
    float dz = pos_z[b] - pos_z[a];

    float d2 = dx * dx + dy * dy + dz * dz;

    const float min_d = 2.0f * c_unit_radius;
    const float min_d2 = min_d * min_d;

    if (d2 > min_d2)
    {
        return;
    }


    float d, nx, ny, nz;
    if (d2 > c_min_d2_collision_epsilon)
    {
        d = sqrtf(d2);

        float inv_d = 1.0f / d;

        nx = dx * inv_d;
        ny = dy * inv_d;
        nz = dz * inv_d;
    }
    else
    {
        nx = 1.0f;
        ny = 0.0f;
        nz = 0.0f;
        d = 0.0f;
    }

    float half_penn = 0.5f * (min_d - d);
    float cpx = nx * half_penn;
    float cpy = ny * half_penn;
    float cpz = nz * half_penn;

    atomicAdd(&dpos_x[a], -cpx);
    atomicAdd(&dpos_y[a], -cpy);
    atomicAdd(&dpos_z[a], -cpz);
    atomicAdd(&dpos_x[b], +cpx);
    atomicAdd(&dpos_y[b], +cpy);
    atomicAdd(&dpos_z[b], +cpz);

    float rvx = vel_x[b] - vel_x[a];
    float rvy = vel_y[b] - vel_y[a];
    float rvz = vel_z[b] - vel_z[a];

    float vn = rvx * nx + rvy * ny + rvz * nz;
    if (vn >= 0.0f)
    {
        return;
    }

    float impulse = -(1.0f + c_restitution) * vn * 0.5f;
    float ivx = nx * impulse;
    float ivy = ny * impulse;
    float ivz = nz * impulse;

    atomicAdd(&dvel_x[a], -ivx);
    atomicAdd(&dvel_y[a], -ivy);
    atomicAdd(&dvel_z[a], -ivz);
    atomicAdd(&dvel_x[b], +ivx);
    atomicAdd(&dvel_y[b], +ivy);
    atomicAdd(&dvel_z[b], +ivz);
}
