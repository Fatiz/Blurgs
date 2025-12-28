#ifndef INITIALIZATION_H
#define INITIALIZATION_H

#include <vector>

#include "Entities.h"
#include "Physics.h"
#include "Types.h"
#include "Utilities.h"
#include "World.h"

namespace Constants
{
	static constexpr bool CENTRAL_GREY_HOLE = false;
	static constexpr float MAX_INITIAL_SPEED = 100.0f;

	static constexpr StartPositionMode UNIT_START_POSITION_MODE =
		StartPositionMode::Random;

	static constexpr float ENTITY_DISTRIBUTION[NUM_ENTITY_TYPES] =
	{ 0.5f, 0.5f, 0.0f, 0.0f };

	static_assert(sums_to<float, NUM_ENTITY_TYPES>(1.0f, ENTITY_DISTRIBUTION),
		"ENTITY_DISTRIBUTION must sum to 1.0f");

} // End of Constants namespace

void initialize_entities(Entities& entities)
{
	/// @warning Only Random mode is currently supported.
	static_assert(
		Constants::UNIT_START_POSITION_MODE == StartPositionMode::Random,
		"The start position mode must be set to Random.");

	constexpr int RAND_SCALE = 1000;

	std::vector<int> thresholds;
	thresholds.reserve(NUM_ENTITY_TYPES);

	int accumulate = 0;
	for (float p : Constants::ENTITY_DISTRIBUTION) {
		accumulate += static_cast<int>(p * RAND_SCALE);
		thresholds.push_back(accumulate);
	}
	thresholds.back() = RAND_SCALE;

	for (std::size_t i = 0; i < Constants::NUM_ENTITIES; ++i)
	{
		if (Constants::CENTRAL_GREY_HOLE && i == 0)
		{
			entities.x_positions[0] = Constants::CENTER_X;
			entities.y_positions[0] = Constants::CENTER_Y;
			entities.z_positions[0] = Constants::CENTER_Z;

			entities.x_velocities[0] = 0.0f;
			entities.y_velocities[0] = 0.0f;
			entities.z_velocities[0] = 0.0f;

			entities.entity_types[0] = Entity::GreyHole;

			continue;
		}

		const int random_value = GetRandomValue(0, RAND_SCALE - 1);

		Entity entity_type = Entity::Blurg;
		for (std::size_t j = 0; j < thresholds.size(); ++j)
		{
			if (random_value < thresholds[j])
			{
				entity_type = static_cast<Entity>(j);
				break;
			}
		}
		entities.entity_types[i] = entity_type;

		const float radius = Constants::RADIUS[idx(entity_type)];
		entities.x_positions[i] = static_cast<float>(
			GetRandomValue(static_cast<int>(radius),
				static_cast<int>(Constants::WORLD_WIDTH - radius)));

		entities.y_positions[i] = static_cast<float>(
			GetRandomValue(static_cast<int>(radius),
				static_cast<int>(Constants::WORLD_HEIGHT - radius)));

		entities.z_positions[i] = static_cast<float>(
			GetRandomValue(static_cast<int>(radius),
				static_cast<int>(Constants::WORLD_DEPTH - radius)));

		entities.x_velocities[i] = static_cast<float>(
			GetRandomValue(static_cast<int>(-Constants::MAX_INITIAL_SPEED),
				static_cast<int>(Constants::MAX_INITIAL_SPEED)));

		entities.y_velocities[i] = static_cast<float>(
			GetRandomValue(static_cast<int>(-Constants::MAX_INITIAL_SPEED),
				static_cast<int>(Constants::MAX_INITIAL_SPEED)));

		entities.z_velocities[i] = 0.0f;
	}
}

#endif // INITIALIZATION_H
