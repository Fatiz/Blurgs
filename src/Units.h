#ifndef UNITS_H
#define UNITS_H

#include "Parameters.h"
#include "Types.h"

#include "raylib.h"

#include <memory>

class Units
{
public:

	Units()
	{
		positions = std::make_unique<Vector2[]>(Swarm::NUM_UNITS);
		velocities = std::make_unique<Vector2[]>(Swarm::NUM_UNITS);
		entity_types = std::make_unique<Entity[]>(Swarm::NUM_UNITS);
	}

	Units(const Units&) = delete;
	Units& operator=(const Units&) = delete;

	std::unique_ptr<Entity[]>  entity_types;
	std::unique_ptr<Vector2[]> positions;
	std::unique_ptr<Vector2[]> velocities;
};

#endif // UNITS_H