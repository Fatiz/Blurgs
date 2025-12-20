#ifndef INITIALIZATION_H
#define INITIALIZATION_H

#include "Parameters.h"
#include "Entities.h"
#include "Types.h"

void initialize_units(Entities& entities)
{
	/// @warning Only Random mode is currently supported.
	static_assert(Swarm::UNIT_START_POSITION_MODE == StartPositionMode::Random);

	for (std::size_t i = 0; i < Swarm::NUM_ENTITIES; ++i)
	{
		if (Swarm::CENTRAL_GREY_HOLE && i == 0)
		{
			entities.positions[0] = Swarm::CENTER_POSITION;
			entities.velocities[0] = { 0.0f, 0.0f };
			entities.entity_types[0] = Entity::GreyHole;
			continue;
		}

		entities.positions[i] = {
			static_cast<float>(GetRandomValue(static_cast<int>(Swarm::UNIT_RADIUS), static_cast<int>(Swarm::SCREEN_WIDTH - Swarm::UNIT_RADIUS))),
			static_cast<float>(GetRandomValue(static_cast<int>(Swarm::UNIT_RADIUS), static_cast<int>(Swarm::SCREEN_HEIGHT - Swarm::UNIT_RADIUS)))
		};

		entities.velocities[i] = {
			static_cast<float>(GetRandomValue(-Swarm::MAX_INITIAL_SPEED, Swarm::MAX_INITIAL_SPEED)),
			static_cast<float>(GetRandomValue(-Swarm::MAX_INITIAL_SPEED, Swarm::MAX_INITIAL_SPEED))
		};

		entities.entity_types[i] = static_cast<Entity>(GetRandomValue(0, 1));
	}
}

#endif // INITIALIZATION_H
