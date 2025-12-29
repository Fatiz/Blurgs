#ifndef ATTRACTION_CONSTANTS_H
#define ATTRACTION_CONSTANTS_H

#include <cuda_runtime.h>

#include "../Types.h"

extern __constant__ float c_max_d2_attraction[NUM_ENTITY_TYPES];
extern __constant__ float c_attraction[NUM_ENTITY_TYPES][NUM_ENTITY_TYPES];
extern __constant__ float c_min_d2_attraction_eps;

#endif // ATTRACTION_CONSTANTS_H
