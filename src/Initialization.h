#ifndef INITIALIZATION_H
#define INITIALIZATION_H

#include "Parameters.h"
#include "Entities.h"
#include "Types.h"

void initialize_units(Entities& entities)
{
	/// @warning Only Random mode is currently supported.
	static_assert(Param::UNIT_START_POSITION_MODE == StartPositionMode::Random);

	for (std::size_t i = 0; i < Param::NUM_ENTITIES; ++i)
	{
		if (Param::CENTRAL_GREY_HOLE && i == 0)
		{
			entities.x_positions[0] = Param::CENTER_POSITION.x;
			entities.y_positions[0] = Param::CENTER_POSITION.y;

			entities.x_velocities[0] = 0.0f;
			entities.y_velocities[0] = 0.0f;

			entities.entity_types[0] = Entity::GreyHole;

			continue;
		}

		const Entity entity_type = static_cast<Entity>(GetRandomValue(0, 2));
		entities.entity_types[i] = entity_type;

		const float radius = Param::RADIUS[idx(entity_type)];
		entities.x_positions[i] = static_cast<float>(
			GetRandomValue(radius,
				Param::SCREEN_WIDTH - radius));

		entities.y_positions[i] = static_cast<float>(
			GetRandomValue(radius,
				Param::SCREEN_HEIGHT - radius));

		entities.x_velocities[i] = static_cast<float>(
			GetRandomValue(-Param::MAX_INITIAL_SPEED,
				Param::MAX_INITIAL_SPEED));

		entities.y_velocities[i] = static_cast<float>(
			GetRandomValue(-Param::MAX_INITIAL_SPEED,
				Param::MAX_INITIAL_SPEED));
	}
}

#endif // INITIALIZATION_H
