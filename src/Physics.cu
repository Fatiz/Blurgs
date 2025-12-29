#include "Physics.h"

#include <array>
#include <cmath>

#include <cuda_runtime.h>

#include "Attraction.h"
#include "CudaUtilities.h"
#include "Temperature.h"
#include "Types.h"
#include "World.h"

#include "kernels/apply_deltas.cuh"
#include "kernels/cell_sort.cuh"
#include "kernels/collide_neighbours.cuh"
#include "kernels/collision_constants.cuh"
#include "kernels/collision_deltas.cuh"
#include "kernels/sum_square_velocity.cuh"
#include "kernels/update_positions.cuh"

bool physics_constants_initialized = false;
__constant__ float c_x_min;
__constant__ float c_y_min;
__constant__ float c_z_min;
__constant__ float c_x_max;
__constant__ float c_y_max;
__constant__ float c_z_max;

__constant__ int c_num_cells_x;
__constant__ int c_num_cells_y;
__constant__ int c_num_cells_z;
__constant__ int c_cell_count;
__constant__ int c_cell_size_gs;

__constant__ float c_unit_radius;
__constant__ float c_restitution;
__constant__ float c_friction_factor;
__constant__ float c_min_d2_collision_epsilon;
__constant__ bool* c_collidable[NUM_ENTITY_TYPES];

void initialize_physics_constants()
{
	float x_min = Constants::UNIT_RADIUS;
	float y_min = Constants::UNIT_RADIUS;
	float z_min = Constants::UNIT_RADIUS;
	float x_max = Constants::WORLD_WIDTH - Constants::UNIT_RADIUS;
	float y_max = Constants::WORLD_HEIGHT - Constants::UNIT_RADIUS;
	float z_max = Constants::WORLD_DEPTH - Constants::UNIT_RADIUS;

	cuda_check(cudaMemcpyToSymbol(c_x_min, &x_min, sizeof(float)),
		"cudaMemcpyToSymbol c_c_x_min failed.");

	cuda_check(cudaMemcpyToSymbol(c_y_min, &y_min, sizeof(float)),
		"cudaMemcpyToSymbol c_y_min failed.");

	cuda_check(cudaMemcpyToSymbol(c_x_max, &x_max, sizeof(float)),
		"cudaMemcpyToSymbol c_x_max failed.");

	cuda_check(cudaMemcpyToSymbol(c_y_max, &y_max, sizeof(float)),
		"cudaMemcpyToSymbol c_y_max failed.");

	if (Constants::ENABLE_3D)
	{
		cuda_check(cudaMemcpyToSymbol(c_z_min, &z_min, sizeof(float)),
			"cudaMemcpyToSymbol c_z_min failed.");

		cuda_check(cudaMemcpyToSymbol(c_z_max, &z_max, sizeof(float)),
			"cudaMemcpyToSymbol c_z_max failed.");
	}

	float friction_factor = 1.0f - Constants::WALL_FRICTION;
	cuda_check(
		cudaMemcpyToSymbol(c_friction_factor, &friction_factor, sizeof(float)),
		"cudaMemcpyToSymbol c_friction failed.");

	float restitution = Constants::RESTITUTION;
	cuda_check(
		cudaMemcpyToSymbol(c_restitution, &restitution, sizeof(float)),
		"cudaMemcpyToSymbol c_restitution failed.");

	float unit_radius = Constants::UNIT_RADIUS;
	cuda_check(
		cudaMemcpyToSymbol(c_unit_radius, &unit_radius, sizeof(float)),
		"cudaMemcpyToSymbol c_unit_radius failed.");

	int cell_size_gs = Constants::CELL_SIZE_GS;
	cuda_check(
		cudaMemcpyToSymbol(c_cell_size_gs, &cell_size_gs, sizeof(int)),
		"cudaMemcpyToSymbol c_cell_size_gs failed.");

	int cell_count = Constants::CELL_COUNT;
	cuda_check(cudaMemcpyToSymbol(c_cell_count, &cell_count, sizeof(int)),
		"cudaMemcpyToSymbol c_cell_count failed.");

	int num_cells_x = Constants::NUM_CELLS_X;
	cuda_check(
		cudaMemcpyToSymbol(c_num_cells_x, &num_cells_x, sizeof(int)),
		"cudaMemcpyToSymbol c_num_cells_x failed.");

	int num_cells_y = Constants::NUM_CELLS_Y;
	cuda_check(
		cudaMemcpyToSymbol(c_num_cells_y, &num_cells_y, sizeof(int)),
		"cudaMemcpyToSymbol c_num_cells_y failed.");

	int num_cells_z = Constants::NUM_CELLS_Z;
	cuda_check(
		cudaMemcpyToSymbol(c_num_cells_z, &num_cells_z, sizeof(int)),
		"cudaMemcpyToSymbol c_num_cells_z failed.");

	float min_d2_collision_epsilon = Constants::MINIMUM_SQUARE_DISTANCE_EPSILON;
	cuda_check(
		cudaMemcpyToSymbol(c_min_d2_collision_epsilon,
			&min_d2_collision_epsilon,
			sizeof(float)),
		"cudaMemcpyToSymbol c_min_d2_collision_epsilon failed.");

	cuda_check(
		cudaMemcpyToSymbol(c_collidable,
			Constants::COLLIDABLE,
			sizeof(bool) * NUM_ENTITY_TYPES),
		"cudaMemcpyToSymbol c_collidable failed.");

	physics_constants_initialized = true;
}

void update_positions(DeviceManager& device_manager, float dt)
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

void resolve_collisions(DeviceManager& device_manager)
{
	constexpr int threads = 256;
	constexpr int blocks = (DeviceManager::N + threads - 1) / threads;

	compute_cell_keys<<<blocks, threads>>>(
		device_manager.d_types,
		device_manager.d_pos_x,
		device_manager.d_pos_y,
		device_manager.d_pos_z,
		DeviceManager::N,
		device_manager.d_keys,
		device_manager.d_indices);
	cuda_check(cudaGetLastError(), "compute_cell_keys launch failed");
	cuda_check(cudaDeviceSynchronize(), "compute_cell_keys execution failed");

	sort_by_key(device_manager.d_keys,
		device_manager.d_indices,
		DeviceManager::N);
	cuda_check(cudaGetLastError(), "sort_by_key launch failed");
	cuda_check(cudaDeviceSynchronize(), "sort_by_key execution failed");

	cuda_check(cudaMemset(device_manager.d_cell_start, 0xFF,
		sizeof(int) * Constants::CELL_COUNT),
		"cudaMemset(d_cell_start) failed");

	cuda_check(cudaMemset(device_manager.d_cell_end, 0xFF,
		sizeof(int) * Constants::CELL_COUNT),
		"cudaMemset(d_cell_end) failed");

	find_cell_ranges<<<blocks, threads>>>(
		device_manager.d_keys,
		DeviceManager::N,
		device_manager.d_cell_start,
		device_manager.d_cell_end);
	cuda_check(cudaGetLastError(), "find_cell_ranges launch failed");
	cuda_check(cudaDeviceSynchronize(), "find_cell_ranges execution failed");

	for (int it = 0; it < Constants::UNIT_COLLISION_ITERATIONS; ++it)
	{
		collide_sorted_neighbors<<<blocks, threads>>>(
			device_manager.d_pos_x,
			device_manager.d_pos_y,
			device_manager.d_pos_z,
			device_manager.d_vel_x,
			device_manager.d_vel_y,
			device_manager.d_vel_z,
			device_manager.d_dpos_x,
			device_manager.d_dpos_y,
			device_manager.d_dpos_z,
			device_manager.d_dvel_x,
			device_manager.d_dvel_y,
			device_manager.d_dvel_z,
			device_manager.d_keys,
			device_manager.d_indices,
			device_manager.d_cell_start,
			device_manager.d_cell_end,
			DeviceManager::N);
		cuda_check(cudaGetLastError(),
			"collide_sorted_neighbours launch failed");
		cuda_check(cudaDeviceSynchronize(),
			"collide_sorted_neighbours execution failed");

		apply_deltas<<<blocks, threads>>>(
			device_manager.d_pos_x,
			device_manager.d_pos_y,
			device_manager.d_pos_z,
			device_manager.d_vel_x,
			device_manager.d_vel_y,
			device_manager.d_vel_z,
			device_manager.d_dpos_x,
			device_manager.d_dpos_y,
			device_manager.d_dpos_z,
			device_manager.d_dvel_x,
			device_manager.d_dvel_y,
			device_manager.d_dvel_z,
			DeviceManager::N);
		cuda_check(cudaGetLastError(),
			"apply_deltas launch failed");
		cuda_check(cudaDeviceSynchronize(),
			"apply_deltas execution failed");
	}
}

SystemProperties advance_entities(
	DeviceManager& device_manager,
	Entities& entities,
	const Parameters& params,
	float delta_time)
{
	if (!physics_constants_initialized)
	{
		initialize_physics_constants();
	}
	
	SystemProperties properties;
	properties.temperature = static_cast<float>(sum_square_velocity(
		device_manager.d_vel_x,
		device_manager.d_vel_y,
		device_manager.d_vel_z,
		DeviceManager::N)) * Constants::TEMPERATURE_PROXY_SCALE;

	resolve_attraction(device_manager, entities, params, delta_time);
	update_positions(device_manager, delta_time);
	resolve_collisions(device_manager);

	device_manager.get_positions(entities);
	device_manager.get_velocities(entities);

	return properties;
}
