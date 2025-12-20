#ifndef INITIALIZATION_H
#define INITIALIZATION_H

#include "Parameters.h"
#include "Units.h"
#include "Types.h"

void initialize_units(Units& units)
{
	/// @warning Only Random mode is currently supported.
	static_assert(Swarm::UNIT_START_POSITION_MODE == StartPositionMode::Random);

	for (std::size_t i = 0; i < Swarm::NUM_UNITS; ++i)
	{
		units.positions[i] = {
			static_cast<float>(GetRandomValue(static_cast<int>(Swarm::UNIT_RADIUS), static_cast<int>(Swarm::SCREEN_WIDTH - Swarm::UNIT_RADIUS))),
			static_cast<float>(GetRandomValue(static_cast<int>(Swarm::UNIT_RADIUS), static_cast<int>(Swarm::SCREEN_HEIGHT - Swarm::UNIT_RADIUS)))
		};

		units.velocities[i] = {
			static_cast<float>(GetRandomValue(-Swarm::MAX_INITIAL_SPEED, Swarm::MAX_INITIAL_SPEED)),
			static_cast<float>(GetRandomValue(-Swarm::MAX_INITIAL_SPEED, Swarm::MAX_INITIAL_SPEED))
		};

		units.entity_types[i] = static_cast<Entity>(GetRandomValue(0, 2));
	}
}

#endif // INITIALIZATION_H
