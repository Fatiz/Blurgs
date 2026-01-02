#ifndef RENDERING_H
#define RENDERING_H

#include "Camera.h"
#include "Entities.h"
#include "Hud.h"
#include "RaylibAdapter.h"
#include "Types.h"
#include "World.h"

namespace Constants
{
	static constexpr unsigned FRAME_RATE = 60;

	static constexpr Color COLOR[NUM_ENTITY_TYPES] =
	{
		{ 40,  180, 255, 255 },
		{ 255, 100, 10,  255 },
		{ 255, 255, 255, 255 },
		{ 200, 200, 200, 255 },
	};

	static constexpr float AURA_RADIUS[NUM_ENTITY_TYPES] =
	{ 4.0f * UNIT_RADIUS, 3.0f * UNIT_RADIUS, 0.0f, 20.0f };

	static constexpr float AURA_FADE[NUM_ENTITY_TYPES] =
	{ 0.1f, 0.1f, 0.0f, 0.4f };

	static constexpr float WIRE_THICKNESS = 1.0f;
	static constexpr Color WIRE_COLOR = { 200, 200, 200, 255 };
	static constexpr float WIRE_FADE = 0.2f;

	static constexpr int SPHERE_RINGS[NUM_ENTITY_TYPES] = { 12, 12, 8, 8 };
	static constexpr int SPHERE_SLICES[NUM_ENTITY_TYPES] = {
		2 * SPHERE_RINGS[0],
		2 * SPHERE_RINGS[1],
		2 * SPHERE_RINGS[2],
		2 * SPHERE_RINGS[3]
	};

	static constexpr Vector3 CENTRE = { CENTER_X, CENTER_Y, CENTER_Z };

} // End of Constants namespace

class CameraScope
{
public:
	CameraScope(const SceneCamera& scene_camera)
	{
		rl::start_3D_scene(scene_camera.camera);
	}
	~CameraScope()
	{
		rl::end_3D_scene();
	}
	CameraScope(const CameraScope&) = delete;
	CameraScope& operator=(const CameraScope&) = delete;
};

class FrameScope
{
public:
	FrameScope()
	{
		rl::begin_drawing();
		rl::clear_background(BLACK);
	}
	~FrameScope()
	{
		rl::end_drawing();
	}
	FrameScope(const FrameScope&) = delete;
	FrameScope& operator=(const FrameScope&) = delete;
};

class WindowScope
{
public:
	WindowScope(const char* title);
	~WindowScope() { rl::close_window(); }
	WindowScope(const WindowScope&) = delete;
	WindowScope& operator=(const WindowScope&) = delete;
};

void render_wireframe();

void render_entities(const Entities& entities);

void render_hud(const Hud& hud);

#endif // RENDERING_H
