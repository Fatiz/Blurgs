#ifndef PARAMETERS_H
#define PARAMETERS_H

#include "Types.h"
#include "Utilities.h"

#include "raylib.h"

#include <limits>

namespace Blurgs
{
	static constexpr unsigned NUM_ENTITIES = 2000;
	static constexpr unsigned FRAME_RATE = 120;
	static constexpr unsigned SCREEN_WIDTH = 1200;
	static constexpr unsigned SCREEN_HEIGHT = 600;
	static constexpr bool CENTRAL_GREY_HOLE = false;

	static constexpr Vector2 CENTER_POSITION =
		{ SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };

	static constexpr float UNIT_RADIUS = 2.0f;
	static constexpr unsigned UNIT_COLLISION_ITERATIONS = 4;
	static constexpr StartPositionMode UNIT_START_POSITION_MODE =
		StartPositionMode::Random;

	static constexpr int COLLISION_GRID_SCALE = 1024;
	static constexpr float WALL_FRICTION = 0.0f;
	static constexpr float RESTITUTION = 0.5f;
	static constexpr float MAX_INITIAL_SPEED = 100.0f;
	static constexpr float MINIMUM_SQUARE_DISTANCE_EPSILON = 1e-6f;
	static constexpr float TEMPERATURE_PROXY_SCALE =
		1e-2f / (2.0f * NUM_ENTITIES - 1.0f);

	static constexpr Color COLOR[NUM_ENTITY_TYPES] =
	{
		{ 40,  180, 255, 255 },
		{ 255, 100, 10,  255 },
		{ 255, 255, 255, 255 },
		{ 200, 200, 200, 255 },
	};
	
	static constexpr bool  COLLIDABLE[NUM_ENTITY_TYPES] =
	{ true, true, true, false };

	/// @warning All colliables must have UNIT_RADIUS
	static constexpr float RADIUS[NUM_ENTITY_TYPES] =
	{ UNIT_RADIUS, UNIT_RADIUS, UNIT_RADIUS, 10.0f };

	static constexpr float AURA_RADIUS[NUM_ENTITY_TYPES] =
	{ 10.0f, 5.0f, 0.0f, 20.0f };

	static constexpr float AURA_FADE[NUM_ENTITY_TYPES] =
	{ 0.1f, 0.1f, 0.0f, 0.4f };

	static constexpr float ATTRACTION[NUM_ENTITY_TYPES][NUM_ENTITY_TYPES] =
	{
	//                      Blurg     Zurg   Unit Attractor   Grey Hole
	/* Blurg          */  { 1e5f,     0.f,   -100.f,          1e6f            },
	/* Zurg           */  { -100.f,   1e-0f, 1e5f,            1e6f            },
	/* Unit Attractor */  { 1000.f,   0.f,   1e5f,            0.f             },
	/* Grey Hole      */  { 0.f,      0.f,   0.f,             0.f             },
	};

	static constexpr AttractionKernel ATTRACTION_KERNEL =
		AttractionKernel::Naive;

	static constexpr float MAX_SQUARE_ATTRACTION_DISTANCE[NUM_ENTITY_TYPES] =
	{ 1e4f, 1e4f, 1e6f, std::numeric_limits<float>::max() };

	static constexpr float ENTITY_DISTRIBUTION[NUM_ENTITY_TYPES] =
	{ 0.8f, 0.2f, 0.0f, 0.0f };

	static_assert(sums_to<float, NUM_ENTITY_TYPES>(1.0f, ENTITY_DISTRIBUTION),
		"ENTITY_DISTRIBUTION must sum to 1.0f");

} // namespace Blurgs

#endif // PARAMETERS_H
