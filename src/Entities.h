#ifndef ENTITIES_H
#define ENTITIES_H

#include "Parameters.h"
#include "Types.h"

#include "raylib.h"

#include <memory>

class Entities
{
public:

	Entities()
	{
		positions = std::make_unique<Vector2[]>(Swarm::NUM_ENTITIES);
		velocities = std::make_unique<Vector2[]>(Swarm::NUM_ENTITIES);
		entity_types = std::make_unique<Entity[]>(Swarm::NUM_ENTITIES);
	}

	Entities(const Entities&) = delete;
	Entities& operator=(const Entities&) = delete;

	std::unique_ptr<Entity[]>  entity_types;
	std::unique_ptr<Vector2[]> positions;
	std::unique_ptr<Vector2[]> velocities;
};

#endif // ENTITIES_H
