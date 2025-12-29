#ifndef COLLISION_CONSTANTS_H
#define COLLISION_CONSTANTS_H

#include <cuda_runtime.h>

extern __constant__ float c_x_min;
extern __constant__ float c_y_min;
extern __constant__ float c_z_min;
extern __constant__ float c_x_max;
extern __constant__ float c_y_max;
extern __constant__ float c_z_max;
extern __constant__ float c_restitution;
extern __constant__ float c_friction_factor;

#endif // COLLISION_CONSTANTS_H
