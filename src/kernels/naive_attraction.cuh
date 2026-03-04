#ifndef NAIVE_ATTRACTION_H
#define NAIVE_ATTRACTION_H
#include <cstdint>

__global__
void naive_attraction_kernel(
	const float* __restrict__ pos_x,
	const float* __restrict__ pos_y,
	const float* __restrict__ pos_z,
	float* __restrict__ vel_x,
	float* __restrict__ vel_y,
	float* __restrict__ vel_z,
	const uint8_t* __restrict__ type,
	int N,
	float dt);

#endif // NAIVE_ATTRACTION_H
