#ifndef UPDATE_POSITIONS_H
#define UPDATE_POSITIONS_H

__global__
void update_positions_kernel(
	float* d_vel_x,
	float* d_vel_y,
	float* d_vel_z,
	float* d_pos_x,
	float* d_pos_y,
	float* d_pos_z,
	int N,
	float dt);

#endif // UPDATE_POSITIONS_H
