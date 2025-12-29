#ifndef ATTRACTION_CONSTANTS_H
#define ATTRACTION_CONSTANTS_H

#include "../Types.h"

struct Parameters;

extern __constant__ float c_max_d2[NUM_ENTITY_TYPES];
extern __constant__ float c_attraction[NUM_ENTITY_TYPES][NUM_ENTITY_TYPES];
extern __constant__ float c_min_d2_eps;

void update_attraction_constants(const Parameters& params);

#endif // ATTRACTION_CONSTANTS_H
