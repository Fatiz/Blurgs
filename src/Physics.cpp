#include "Physics.h"

#include <array>
#include <cmath>

#include <raymath.h>

#include "Attraction.h"
#include "Temperature.h"
#include "Types.h"
#include "World.h"

static constexpr int float_to_grid_scale(float v)
{
	return (v >= 0.0f)
		? (int)(v * Constants::COLLISION_GRID_SCALE + 0.5f)
		: (int)(v * Constants::COLLISION_GRID_SCALE - 0.5f);
}

constexpr int WORLD_WIDTH_GS = float_to_grid_scale(Constants::WORLD_WIDTH);
constexpr int WORLD_HEIGHT_GS = float_to_grid_scale(Constants::WORLD_HEIGHT);
constexpr int WORLD_DEPTH_GS = float_to_grid_scale(Constants::WORLD_DEPTH);

constexpr int UNIT_RADIUS_GS = float_to_grid_scale(Constants::UNIT_RADIUS);

static_assert(WORLD_WIDTH_GS > 0 && WORLD_HEIGHT_GS > 0 && UNIT_RADIUS_GS > 0,
	"Arena and unit radius must be positive.");

constexpr int CELL_SIZE_GS = 2 * UNIT_RADIUS_GS;

constexpr int NUM_CELLS_X =
	(WORLD_WIDTH_GS + CELL_SIZE_GS - 1) / CELL_SIZE_GS;

constexpr int NUM_CELLS_Y =
	(WORLD_HEIGHT_GS + CELL_SIZE_GS - 1) / CELL_SIZE_GS;

constexpr int NUM_CELLS_Z = (Constants::ENABLE_3D)
	? (WORLD_DEPTH_GS + CELL_SIZE_GS - 1) / CELL_SIZE_GS
	: 1;

constexpr int CELL_COUNT = NUM_CELLS_X * NUM_CELLS_Y * NUM_CELLS_Z;

static_assert(NUM_CELLS_X > 0 && NUM_CELLS_Y > 0,
	"Grid dimensions must be positive.");

static_assert(CELL_COUNT > 0,
	"Cell count must be positive.");


int get_cell_index(float x_pos, float y_pos, float z_pos)
{
	int X_GS = float_to_grid_scale(x_pos);
	int Y_GS = float_to_grid_scale(y_pos);
	int Z_GS = float_to_grid_scale(z_pos);

	int x_cell = X_GS / CELL_SIZE_GS;
	int y_cell = Y_GS / CELL_SIZE_GS;
	int z_cell = Z_GS / CELL_SIZE_GS;

	x_cell = (x_cell < 0)
		? 0
		: (x_cell > NUM_CELLS_X - 1 ? NUM_CELLS_X - 1 : x_cell);

	y_cell = (y_cell < 0)
		? 0
		: (y_cell > NUM_CELLS_Y - 1 ? NUM_CELLS_Y - 1 : y_cell);

	z_cell = (z_cell < 0)
		? 0
		: (z_cell > NUM_CELLS_Z - 1 ? NUM_CELLS_Z - 1 : z_cell);

	return x_cell + y_cell * NUM_CELLS_X + z_cell * NUM_CELLS_X * NUM_CELLS_Y;
}

void collide_unit_pair(
	float* x_pos,
	float* y_pos,
	float* z_pos,
	float* x_vel,
	float* y_vel,
	float* z_vel,
	int a_idx,
	int b_idx)
{
	float dx = x_pos[b_idx] - x_pos[a_idx];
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

	x_pos[a_idx] -= normal_x * half_pennetration_distance; 
	y_pos[a_idx] -= normal_y * half_pennetration_distance;
	z_pos[a_idx] -= normal_z * half_pennetration_distance;

	x_pos[b_idx] += normal_x * half_pennetration_distance;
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
	static std::array<int, CELL_COUNT> head;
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
		for (int cz = 0; cz < NUM_CELLS_Z; ++cz)
		{
			for (int cy = 0; cy < NUM_CELLS_Y; ++cy)
			{
				for (int cx = 0; cx < NUM_CELLS_X; ++cx)
				{
					int c =
						cx + cy * NUM_CELLS_X + cz * NUM_CELLS_Y * NUM_CELLS_Z;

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
					if (cx + 1 < NUM_CELLS_X)
					{
						resolve_between_cells(
							c, (cx + 1) + cy * NUM_CELLS_X);
					}

					if (cy + 1 < NUM_CELLS_Y)
					{
						resolve_between_cells(
							c, cx + (cy + 1) * NUM_CELLS_X);
					}

					if (cx + 1 < NUM_CELLS_X && cy + 1 < NUM_CELLS_Y)
					{
						resolve_between_cells(
							c, (cx + 1) + (cy + 1) * NUM_CELLS_X);
					}

					if (cx - 1 >= 0 && cy + 1 < NUM_CELLS_Y)
					{
						resolve_between_cells(
							c, (cx - 1) + (cy + 1) * NUM_CELLS_X);
					}
				}
			}
		}
	}
}

void resolve_wall_collision(
	float& x_pos,
	float& y_pos,
	float& z_pos,
	float& x_vel,
	float& y_vel,
	float& z_vel,
	Entity entity_type)
{
	const float entity_radius = Constants::RADIUS[idx(entity_type)];

	const float x_min = entity_radius;
	const float y_min = entity_radius;
	const float z_min = entity_radius;

	const float x_max = Constants::WORLD_WIDTH - entity_radius;
	const float y_max = Constants::WORLD_HEIGHT - entity_radius;
	const float z_max = Constants::WORLD_DEPTH - entity_radius;

	// Left wall
	if (x_pos < x_min)
	{
		x_pos = x_min;

		if (x_vel < 0.0f)
		{
			x_vel = -x_vel * Constants::RESTITUTION;
		}
		y_vel *= (1.0f - Constants::WALL_FRICTION);
		z_vel *= (1.0f - Constants::WALL_FRICTION);
	}
	else if (x_pos > x_max)
	{
		x_pos = x_max;

		if (x_vel > 0.0f)
		{
			x_vel = -x_vel * Constants::RESTITUTION;
		}
		y_vel *= (1.0f - Constants::WALL_FRICTION);
		z_vel *= (1.0f - Constants::WALL_FRICTION);
	}

	// Bottom wall
	if (y_pos < y_min)
	{
		y_pos = y_min;

		if (y_vel < 0.0f)
		{
			y_vel = -y_vel * Constants::RESTITUTION;
		}
		x_vel *= (1.0f - Constants::WALL_FRICTION);
		z_vel *= (1.0f - Constants::WALL_FRICTION);
	}
	else if (y_pos > y_max)
	{
		y_pos = y_max;

		if (y_vel > 0.0f)
		{
			y_vel = -y_vel * Constants::RESTITUTION;
		}
		x_vel *= (1.0f - Constants::WALL_FRICTION);
		z_vel *= (1.0f - Constants::WALL_FRICTION);
	}

	// Back wall
	if (z_pos < z_min)
	{
		z_pos = z_min;

		if (z_vel < 0.0f)
		{
			z_vel = -z_vel * Constants::RESTITUTION;
		}
		x_vel *= (1.0f - Constants::WALL_FRICTION);
		y_vel *= (1.0f - Constants::WALL_FRICTION);
	}
	else if (z_pos > z_max)
	{
		z_pos = z_max;

		if (z_vel > 0.0f)
		{
			z_vel = -z_vel * Constants::RESTITUTION;
		}
		x_vel *= (1.0f - Constants::WALL_FRICTION);
		y_vel *= (1.0f - Constants::WALL_FRICTION);
	}
}

SystemProperties advance_entities(
	DeviceManager& device_manager,
	Entities& entities,
	const Parameters& params,
	float delta_time)
{
	SystemProperties properties;

	resolve_attraction(device_manager, entities, params, delta_time);

	float sum_square_velocities = 0.0f;
	for (std::size_t i = 0; i < Constants::NUM_ENTITIES; ++i)
	{
		sum_square_velocities +=
			entities.x_velocities[i] * entities.x_velocities[i] +
			entities.y_velocities[i] * entities.y_velocities[i] +
			entities.z_velocities[i] * entities.z_velocities[i];

		entities.x_positions[i] += entities.x_velocities[i] * delta_time;
		entities.y_positions[i] += entities.y_velocities[i] * delta_time;
		entities.z_positions[i] += entities.z_velocities[i] * delta_time;

		resolve_wall_collision(
			entities.x_positions[i],
			entities.y_positions[i],
			entities.z_positions[i],
			entities.x_velocities[i],
			entities.y_velocities[i],
			entities.z_velocities[i],
			entities.entity_types[i]
		);
	}
	properties.temperature =
		sum_square_velocities * Constants::TEMPERATURE_PROXY_SCALE;

	resolve_unit_collisions(entities);

	device_manager.update_positions(entities);
	device_manager.update_velocities(entities);

	return properties;
}
