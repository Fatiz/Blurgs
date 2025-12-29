#ifndef PHYSICS_H
#define PHYSICS_H

#include "DeviceManager.h"
#include "Entities.h"
#include "Parameters.h"
#include "SystemProperties.h"

namespace Constants
{
	static constexpr unsigned UNIT_COLLISION_ITERATIONS = 4;

	static constexpr int COLLISION_GRID_SCALE = 1024;
	static constexpr float WALL_FRICTION = 0.0f;
	static constexpr float RESTITUTION = 0.5f;
	static constexpr float MINIMUM_SQUARE_DISTANCE_EPSILON = 1e-6f;

	static constexpr bool  COLLIDABLE[NUM_ENTITY_TYPES] =
	{ true, true, true, false };

	/// @warning All collidables must have UNIT_RADIUS
	static constexpr float RADIUS[NUM_ENTITY_TYPES] =
	{ UNIT_RADIUS, UNIT_RADIUS, UNIT_RADIUS, 10.0f };

} // End of Constants namespace

SystemProperties advance_entities(
	DeviceManager& device_manager,
	Entities& entities,
	const Parameters& params,
	float delta_time);

#endif // PHYSICS_H
