#include "update_positions.cuh"

#include <cuda_runtime.h>

#include "collision_constants.cuh"

__global__
void update_positions_kernel(
	float* d_vel_x,
	float* d_vel_y,
	float* d_vel_z,
	float* d_pos_x,
	float* d_pos_y,
	float* d_pos_z,
	int N,
	float dt)
{
	int i = blockIdx.x * blockDim.x + threadIdx.x;
	if (i >= N)
	{
		return;
	}

	float pos_x = 0.0f;
	float pos_y = 0.0f;
	float pos_z = 0.0f;

	float vel_x = d_vel_x[i];
	float vel_y = d_vel_y[i];
	float vel_z = d_vel_z[i];

	pos_x = fmaf(vel_x, dt, d_pos_x[i]);
	pos_y = fmaf(vel_y, dt, d_pos_y[i]);
	pos_z = fmaf(vel_z, dt, d_pos_z[i]);

	if (pos_x < c_x_min)
	{
		pos_x = c_x_min;

		if (vel_x < 0.0f)
		{
			vel_x = -vel_x * c_restitution;
		}
		vel_y *= c_friction_factor;
		vel_z *= c_friction_factor;
	}
	else if (pos_x > c_x_max)
	{
		pos_x = c_x_max;

		if (vel_x > 0.0f)
		{
			vel_x = -vel_x * c_restitution;
		}
		vel_y *= c_friction_factor;
		vel_z *= c_friction_factor;
	}

	if (pos_y < c_y_min)
	{
		pos_y = c_y_min;

		if (vel_y < 0.0f)
		{
			vel_y = -vel_y * c_restitution;
		}
		vel_x *= c_friction_factor;
		vel_x *= c_friction_factor;
	}
	else if (pos_y > c_y_max)
	{
		pos_y = c_y_max;

		if (vel_y > 0.0f)
		{
			vel_y = -vel_y * c_restitution;
		}
		vel_x *= c_friction_factor;
		vel_z *= c_friction_factor;
	}

	if (pos_z < c_z_min)
	{
		pos_z = c_z_min;

		if (vel_z < 0.0f)
		{
			vel_z = -vel_z * c_restitution;
		}
		vel_x *= c_friction_factor;
		vel_y *= c_friction_factor;
	}
	else if (pos_z > c_z_max)
	{
		pos_z = c_z_max;

		if (vel_z> 0.0f)
		{
			vel_z = -vel_z * c_restitution;
		}
		vel_x *= c_friction_factor;
		vel_y *= c_friction_factor;
	}

	d_pos_x[i] = pos_x;
	d_pos_y[i] = pos_y;
	d_pos_z[i] = pos_z;

	d_vel_x[i] = vel_x;
	d_vel_y[i] = vel_y;
	d_vel_z[i] = vel_z;
}
