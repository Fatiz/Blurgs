#ifndef COLLISION_DELTAS_H
#define COLLISION_DELTAS_H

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
    int b);

#endif // COLLISION_DELTAS_H
