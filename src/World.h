#ifndef WORLD_H
#define WORLD_H

#include <algorithm>

namespace Constants
{
	static constexpr unsigned SCREEN_HEIGHT = 600;
	static constexpr unsigned SCREEN_WIDTH = 1.118f * SCREEN_HEIGHT;
	static constexpr unsigned BOX_DIM_3D = 1000;

	static constexpr unsigned NUM_ENTITIES = 200;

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

} // End of Constants namespace

#endif // WORLD_H
