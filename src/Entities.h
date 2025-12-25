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
		x_positions =  std::make_unique<float[]>(Blurgs::NUM_ENTITIES);
		y_positions =  std::make_unique<float[]>(Blurgs::NUM_ENTITIES);
		x_velocities = std::make_unique<float[]>(Blurgs::NUM_ENTITIES);
		y_velocities = std::make_unique<float[]>(Blurgs::NUM_ENTITIES);
		entity_types = std::make_unique<Entity[]>(Blurgs::NUM_ENTITIES);
	}

	Entities(const Entities&) = delete;
	Entities& operator=(const Entities&) = delete;

	float*   get_x_positions()  { return x_positions.get(); }
	float*   get_y_positions()  { return y_positions.get(); }
	float*   get_x_velocities() { return x_velocities.get(); }
	float*   get_y_velocities() { return y_velocities.get(); }

	uint8_t* get_entity_types()
	{
		return reinterpret_cast<uint8_t*>(entity_types.get());
	}

	std::unique_ptr<float[]>    x_positions;
	std::unique_ptr<float[]>    y_positions;
	std::unique_ptr<float[]>    x_velocities;
	std::unique_ptr<float[]>    y_velocities;
	std::unique_ptr<Entity[]>   entity_types;
};

#endif // ENTITIES_H
