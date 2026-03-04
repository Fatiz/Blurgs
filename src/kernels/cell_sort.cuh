#ifndef CELL_SORT_H
#define CELL_SORT_H
#include <cstdint>

__global__ void compute_cell_keys(
	const uint8_t* __restrict__ type_id,
    const float* __restrict__ pos_x,
    const float* __restrict__ pos_y,
    const float* __restrict__ pos_z,
    int N,
    int* __restrict__ keys,
    int* __restrict__ indices);

__global__ void find_cell_ranges(
    const int* __restrict__ keys_sorted,
    int N,
    int* __restrict__ cell_start,
    int* __restrict__ cell_end);

void sort_by_key(int* d_keys, int* d_indices, int N);

#endif // CELL_SORT_H
