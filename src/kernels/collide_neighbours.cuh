#ifndef COLLIDE_NEIGHBOURS_H
#define COLLIDE_NEIGHBOURS_H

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
    int N);

#endif // COLLIDE_NEIGHBOURS_H
