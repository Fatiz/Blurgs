#ifndef ENTITIES_H
#define ENTITIES_H

#include <memory>

#include "raylib.h"

#include "Types.h"
#include "World.h"

namespace Constants
{
	static constexpr float UNIT_RADIUS = 6.0f;

} // End of Constants namespace

class Entities
{
public:

	Entities()
	{
		x_positions = std::make_unique<float[]>(Constants::NUM_ENTITIES);
		y_positions =  std::make_unique<float[]>(Constants::NUM_ENTITIES);
		z_positions =  std::make_unique<float[]>(Constants::NUM_ENTITIES);

		x_velocities = std::make_unique<float[]>(Constants::NUM_ENTITIES);
		y_velocities = std::make_unique<float[]>(Constants::NUM_ENTITIES);
		z_velocities = std::make_unique<float[]>(Constants::NUM_ENTITIES);

		entity_types = std::make_unique<Entity[]>(Constants::NUM_ENTITIES);
	}

	Entities(const Entities&) = delete;
	Entities& operator=(const Entities&) = delete;

	float*   get_x_positions()  { return x_positions.get(); }
	float*   get_y_positions()  { return y_positions.get(); }
	float*   get_z_positions()  { return z_positions.get(); }

	float*   get_x_velocities() { return x_velocities.get(); }
	float*   get_y_velocities() { return y_velocities.get(); }
	float*   get_z_velocities() { return z_velocities.get(); }

	uint8_t* get_entity_types()
	{
		return reinterpret_cast<uint8_t*>(entity_types.get());
	}

	std::unique_ptr<float[]>    x_positions;
	std::unique_ptr<float[]>    y_positions;
	std::unique_ptr<float[]>    z_positions;

	std::unique_ptr<float[]>    x_velocities;
	std::unique_ptr<float[]>    y_velocities;
	std::unique_ptr<float[]>    z_velocities;

	std::unique_ptr<Entity[]>   entity_types;
};

#endif // ENTITIES_H
