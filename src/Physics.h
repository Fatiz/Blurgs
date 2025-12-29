#ifndef PHYSICS_H
#define PHYSICS_H

#include "DeviceManager.h"
#include "Entities.h"
#include "Parameters.h"
#include "SystemProperties.h"

namespace Constants
{
	static constexpr int COLLISION_GRID_SCALE = 1024;
	static constexpr int float_to_grid_scale(float v)
	{
		return (v >= 0.0f)
			? (int)(v * Constants::COLLISION_GRID_SCALE + 0.5f)
			: (int)(v * Constants::COLLISION_GRID_SCALE - 0.5f);
	}

	static constexpr unsigned UNIT_COLLISION_ITERATIONS = 4;

	static constexpr float WALL_FRICTION = 0.0f;
	static constexpr float RESTITUTION = 0.5f;
	static constexpr float MINIMUM_SQUARE_DISTANCE_EPSILON = 1e-6f;

	static constexpr bool  COLLIDABLE[NUM_ENTITY_TYPES] =
	{ true, true, true, false };

	/// @warning All collidables must have UNIT_RADIUS
	static constexpr float RADIUS[NUM_ENTITY_TYPES] =
	{ UNIT_RADIUS, UNIT_RADIUS, UNIT_RADIUS, 10.0f };

	constexpr int WORLD_WIDTH_GS =
		float_to_grid_scale(Constants::WORLD_WIDTH);
	constexpr int WORLD_HEIGHT_GS =
		float_to_grid_scale(Constants::WORLD_HEIGHT);
	constexpr int WORLD_DEPTH_GS =
		float_to_grid_scale(Constants::WORLD_DEPTH);
	constexpr int UNIT_RADIUS_GS =
		float_to_grid_scale(Constants::UNIT_RADIUS);

	static_assert(WORLD_WIDTH_GS > 0
		&& WORLD_HEIGHT_GS > 0
		&& UNIT_RADIUS_GS > 0,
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

} // End of Constants namespace

SystemProperties advance_entities(
	DeviceManager& device_manager,
	Entities& entities,
	const Parameters& params,
	float delta_time);

#endif // PHYSICS_H
