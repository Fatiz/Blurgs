#ifndef COLLISION_CONSTANTS_H
#define COLLISION_CONSTANTS_H

#include "../Types.h"

// Collision bounary constants
extern __constant__ float c_x_min;
extern __constant__ float c_y_min;
extern __constant__ float c_z_min;
extern __constant__ float c_x_max;
extern __constant__ float c_y_max;
extern __constant__ float c_z_max;

// Grid boundary constants
extern __constant__ int c_num_cells_x;
extern __constant__ int c_num_cells_y;
extern __constant__ int c_num_cells_z;
extern __constant__ int c_cell_count;
extern __constant__ int c_cell_size_gs;

// Collision response constants
extern __constant__ float c_unit_radius;
extern __constant__ float c_restitution;
extern __constant__ float c_friction_factor;
extern __constant__ float c_min_d2_collision_epsilon;
extern __constant__ bool* c_collidable[NUM_ENTITY_TYPES];

#endif // COLLISION_CONSTANTS_H
