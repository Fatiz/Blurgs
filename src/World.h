#ifndef WORLD_H
#define WORLD_H

#include <algorithm>

#include "Utilities.h"

namespace Constants
{
	static constexpr unsigned NUM_ENTITIES = 7500;
	static constexpr float ENTITY_DISTRIBUTION[NUM_ENTITY_TYPES] =
	{ 0.5f, 0.5f, 0.0f, 0.0f };

	static_assert(sums_to<float, NUM_ENTITY_TYPES>(1.0f, ENTITY_DISTRIBUTION),
		"ENTITY_DISTRIBUTION must sum to 1.0f");

	static constexpr unsigned SCREEN_HEIGHT = 600;
	static constexpr unsigned SCREEN_WIDTH =
		static_cast<unsigned>(1.118f * SCREEN_HEIGHT);
	static constexpr unsigned BOX_DIM_3D = 500;

	static constexpr bool ENABLE_3D = true;
	static constexpr unsigned WORLD_WIDTH =
		(ENABLE_3D ? BOX_DIM_3D : SCREEN_WIDTH);
	static constexpr unsigned WORLD_HEIGHT =
		(ENABLE_3D ? BOX_DIM_3D : SCREEN_HEIGHT);
	static constexpr unsigned WORLD_DEPTH =
		(ENABLE_3D ? BOX_DIM_3D : 0u);

	static constexpr float CENTER_X = WORLD_WIDTH / 2.0f;
	static constexpr float CENTER_Y = WORLD_HEIGHT / 2.0f;
	static constexpr float CENTER_Z = WORLD_DEPTH / 2.0f;

	static constexpr float UNIT_RADIUS = 4.0f;

} // End of Constants namespace

#endif // WORLD_H
