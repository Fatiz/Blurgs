#ifndef APPLY_DELTAS_H
#define APPLY_DELTAS_H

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
    int N);

#endif // APPLY_DELTAS_H
