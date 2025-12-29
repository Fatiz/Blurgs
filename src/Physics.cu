#include "Physics.h"

#include <array>
#include <cmath>

#include <cuda_runtime.h>

#include "ThrustWarning.h"
THRUST_MSVC_WARNINGS_PUSH
#include <thrust/device_ptr.h>
#include <thrust/transform_reduce.h>
#include <thrust/iterator/counting_iterator.h>
THRUST_MSVC_WARNINGS_POP

#include "Attraction.h"
#include "CudaUtilities.h"
#include "Temperature.h"
#include "Types.h"
#include "World.h"

bool physics_constants_initialized = false;
__constant__ float c_x_min;
__constant__ float c_y_min;
__constant__ float c_z_min;
__constant__ float c_x_max;
__constant__ float c_y_max;
__constant__ float c_z_max;
__constant__ float c_restitution;
__constant__ float c_friction_factor;

void initialize_physics_constants()
{
	float x_min = Constants::UNIT_RADIUS;
	float y_min = Constants::UNIT_RADIUS;
	float z_min = Constants::UNIT_RADIUS;
	float x_max = Constants::WORLD_WIDTH - Constants::UNIT_RADIUS;
	float y_max = Constants::WORLD_HEIGHT - Constants::UNIT_RADIUS;
	float z_max = Constants::WORLD_DEPTH - Constants::UNIT_RADIUS;

	cuda_check(
		cudaMemcpyToSymbol(
			c_x_min,
			&x_min,
			sizeof(float)),
		"cudaMemcpyToSymbol c_c_x_min failed.");

	cuda_check(
		cudaMemcpyToSymbol(
			c_y_min,
			&y_min,
			sizeof(float)),
		"cudaMemcpyToSymbol c_y_min failed.");

	cuda_check(
		cudaMemcpyToSymbol(
			c_x_max,
			&x_max,
			sizeof(float)),
		"cudaMemcpyToSymbol c_x_max failed.");

	cuda_check(
		cudaMemcpyToSymbol(
			c_y_max,
			&y_max,
			sizeof(float)),
		"cudaMemcpyToSymbol c_y_max failed.");

	if (Constants::ENABLE_3D)
	{
		cuda_check(
			cudaMemcpyToSymbol(
				c_z_min,
				&z_min,
				sizeof(float)),
			"cudaMemcpyToSymbol c_z_min failed.");

		cuda_check(
			cudaMemcpyToSymbol(
				c_z_max,
				&z_max,
				sizeof(float)),
			"cudaMemcpyToSymbol c_z_max failed.");
	}

	float friction_factor = 1.0f - Constants::WALL_FRICTION;
	cuda_check(
		cudaMemcpyToSymbol(
			c_friction_factor,
			&friction_factor,
			sizeof(float)),
		"cudaMemcpyToSymbol c_friction failed.");

	float restitution = Constants::RESTITUTION;
	cuda_check(
		cudaMemcpyToSymbol(
			c_restitution,
			&restitution,
			sizeof(float)),
		"cudaMemcpyToSymbol c_restitution failed.");

	physics_constants_initialized = true;
}

struct SquareVelocityFunctor
{
	const float* vx;
	const float* vy;
	const float* vz;

	__host__ __device__
	double operator()(int i) const
	{
		double x = static_cast<double>(vx[i]);
		double y = static_cast<double>(vy[i]);
		double z = static_cast<double>(vz[i]);
		return x * x + y * y + z * z;
	}
};

float calculate_temperature(
	const float* d_vel_x,
	const float* d_vel_y,
	const float* d_vel_z,
	int N)
{
	auto first = thrust::make_counting_iterator<int>(0);
	auto last = first + N;

	auto sum_square_velocities = thrust::transform_reduce(first, last,
			SquareVelocityFunctor{ d_vel_x, d_vel_y, d_vel_z },
			0.0,
			thrust::plus<double>());

	return static_cast<float>(sum_square_velocities)
		* Constants::TEMPERATURE_PROXY_SCALE;
}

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

	// Back wall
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

void update_positions(const DeviceManager& device_manager, float dt)
{
	constexpr int threads = 256;
	constexpr int blocks = (DeviceManager::N + threads - 1) / threads;
	update_positions_kernel<<<blocks, threads>>>(
		device_manager.d_vel_x,
		device_manager.d_vel_y,
		device_manager.d_vel_z,
		device_manager.d_pos_x,
		device_manager.d_pos_y,
		device_manager.d_pos_z,
		DeviceManager::N,
		dt);

	cuda_check(cudaGetLastError(), "update_positions kernel launch failed.");
}

int get_cell_index(float pos_x, float y_pos, float z_pos)
{
	int X_GS = Constants::float_to_grid_scale(pos_x);
	int Y_GS = Constants::float_to_grid_scale(y_pos);
	int Z_GS = Constants::float_to_grid_scale(z_pos);

	int x_cell = X_GS / Constants::CELL_SIZE_GS;
	int y_cell = Y_GS / Constants::CELL_SIZE_GS;
	int z_cell = Z_GS / Constants::CELL_SIZE_GS;

	x_cell = (x_cell < 0)
		? 0
		: (x_cell > Constants::NUM_CELLS_X - 1
			? Constants::NUM_CELLS_X - 1
			: x_cell);

	y_cell = (y_cell < 0)
		? 0
		: (y_cell > Constants::NUM_CELLS_Y - 1
			? Constants::NUM_CELLS_Y - 1
			: y_cell);

	z_cell = (z_cell < 0)
		? 0
		: (z_cell > Constants::NUM_CELLS_Z - 1
			? Constants::NUM_CELLS_Z - 1
			: z_cell);

	return x_cell
		+ y_cell * Constants::NUM_CELLS_X
		+ z_cell * Constants::NUM_CELLS_X * Constants::NUM_CELLS_Y;
}

void collide_unit_pair(
	float* pos_x,
	float* y_pos,
	float* z_pos,
	float* x_vel,
	float* y_vel,
	float* z_vel,
	int a_idx,
	int b_idx)
{
	float dx = pos_x[b_idx] - pos_x[a_idx];
	float dy = y_pos[b_idx] - y_pos[a_idx];
	float dz = z_pos[b_idx] - z_pos[a_idx];

	float square_distance = dx * dx + dy * dy + dz * dz;

	constexpr float min_collision_distance = 2.0f * Constants::UNIT_RADIUS;

	constexpr float min_square_distance =
		min_collision_distance * min_collision_distance;

	if (square_distance > min_square_distance)
	{
		return;
	}

	float distance = std::sqrt(square_distance);

	float normal_x;
	float normal_y;
	float normal_z;
	if (distance > Constants::MINIMUM_SQUARE_DISTANCE_EPSILON)
	{
		float inverse_distance = 1.0f / distance;
		normal_x = dx * inverse_distance;
		normal_y = dy * inverse_distance;
		normal_z = dz * inverse_distance;
	}
	else
	{
		normal_x = 1.0f;
		normal_y = 0.0f;
		normal_z = 0.0f;
		distance = 0.0f;
	}

	float half_pennetration_distance =
		0.5f * (min_collision_distance - distance);

	pos_x[a_idx] -= normal_x * half_pennetration_distance; 
	y_pos[a_idx] -= normal_y * half_pennetration_distance;
	z_pos[a_idx] -= normal_z * half_pennetration_distance;

	pos_x[b_idx] += normal_x * half_pennetration_distance;
	y_pos[b_idx] += normal_y * half_pennetration_distance;
	z_pos[b_idx] += normal_z * half_pennetration_distance;

	float relative_vel_x = x_vel[b_idx] - x_vel[a_idx];
	float relative_vel_y = y_vel[b_idx] - y_vel[a_idx];
	float relative_vel_z = z_vel[b_idx] - z_vel[a_idx];

	float normal_velocity =
		relative_vel_x * normal_x +
		relative_vel_y * normal_y +
		relative_vel_z * normal_z;

	if (normal_velocity >= 0.0f)
	{
		return;
	}

	float impulse = -(1.0f + Constants::RESTITUTION) * normal_velocity * 0.5f;

	x_vel[a_idx] -= normal_x * impulse; 
	y_vel[a_idx] -= normal_y * impulse;
	z_vel[a_idx] -= normal_z * impulse;

	x_vel[b_idx] += normal_x * impulse;
	y_vel[b_idx] += normal_y * impulse;
	z_vel[b_idx] += normal_z * impulse;
}

void resolve_unit_collisions(Entities& units)
{
	static std::array<int, Constants::CELL_COUNT> head;
	static std::array<int, Constants::NUM_ENTITIES>  next;

	head.fill(-1);

	for (int i = 0; i < Constants::NUM_ENTITIES; ++i)
	{
		if (!Constants::COLLIDABLE[idx(units.entity_types[i])])
		{
			continue;
		}
		int cell = get_cell_index(units.x_positions[i],
			units.y_positions[i],
			units.z_positions[i]);

		next[i] = head[cell];
		head[cell] = i;
	}

	// Capture entities
	auto resolve_between_cells = [&](int c0, int c1)
	{
		for (int a = head[c0]; a != -1; a = next[a])
			for (int b = head[c1]; b != -1; b = next[b])
				collide_unit_pair(
					units.get_x_positions(),
					units.get_y_positions(),
					units.get_z_positions(),
					units.get_x_velocities(),
					units.get_y_velocities(),
					units.get_z_velocities(),
					a,
					b
				);
	};


	// Interates a few times to make clumps stable
	for (int it = 0; it < Constants::UNIT_COLLISION_ITERATIONS; ++it)
	{
		for (int cz = 0; cz < Constants::NUM_CELLS_Z; ++cz)
		{
			for (int cy = 0; cy < Constants::NUM_CELLS_Y; ++cy)
			{
				for (int cx = 0; cx < Constants::NUM_CELLS_X; ++cx)
				{
					int c = cx
						+ cy * Constants::NUM_CELLS_X
						+ cz * Constants::NUM_CELLS_Y * Constants::NUM_CELLS_Z;

					for (int a = head[c]; a != -1; a = next[a])
					{
						for (int b = next[a]; b != -1; b = next[b])
						{
							collide_unit_pair(
								units.get_x_positions(),
								units.get_y_positions(),
								units.get_z_positions(),
								units.get_x_velocities(),
								units.get_y_velocities(),
								units.get_z_velocities(),
								a,
								b
							);
						}
					}

					// Neighbor subset
					if (cx + 1 < Constants::NUM_CELLS_X)
					{
						resolve_between_cells(
							c, (cx + 1) + cy * Constants::NUM_CELLS_X);
					}

					if (cy + 1 < Constants::NUM_CELLS_Y)
					{
						resolve_between_cells(
							c, cx + (cy + 1) * Constants::NUM_CELLS_X);
					}

					if (cx + 1 < Constants::NUM_CELLS_X
						&& cy + 1 < Constants::NUM_CELLS_Y)
					{
						resolve_between_cells(
							c, (cx + 1) + (cy + 1) * Constants::NUM_CELLS_X);
					}

					if (cx - 1 >= 0
						&& cy + 1 < Constants::NUM_CELLS_Y)
					{
						resolve_between_cells(
							c, (cx - 1) + (cy + 1) * Constants::NUM_CELLS_X);
					}
				}
			}
		}
	}
}

SystemProperties advance_entities(
	DeviceManager& device_manager,
	Entities& entities,
	const Parameters& params,
	float delta_time)
{
	SystemProperties properties;

	if (!physics_constants_initialized)
	{
		initialize_physics_constants();
	}

	properties.temperature = calculate_temperature(
		device_manager.d_vel_x,
		device_manager.d_vel_y,
		device_manager.d_vel_z,
		DeviceManager::N);

	resolve_attraction(device_manager, entities, params, delta_time);
	update_positions(device_manager, delta_time);

	device_manager.get_positions(entities);
	device_manager.get_velocities(entities);

	resolve_unit_collisions(entities);

	device_manager.update_positions(entities);
	device_manager.update_velocities(entities);

	return properties;
}
