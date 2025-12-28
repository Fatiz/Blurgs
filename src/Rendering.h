#ifndef RENDERING_H
#define RENDERING_H

#include "Entities.h"
#include "Hud.h"
#include "Types.h"

namespace Constants
{
	static constexpr unsigned FRAME_RATE = 120;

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

} // End of Constants namespace

namespace rl
{
	inline bool window_should_close()
	{
		return WindowShouldClose();

	}

	inline float frame_time()
	{
		return GetFrameTime();
	}

	class CameraScope
	{
		public:
		CameraScope(const Camera& camera)
		{
			BeginMode3D(camera);
		}
		~CameraScope()
		{
			EndMode3D();
		}
		CameraScope(const CameraScope&) = delete;
		CameraScope& operator=(const CameraScope&) = delete;
	};

	class FrameScope
	{
	public:
		FrameScope()
		{
			BeginDrawing();
			ClearBackground(BLACK);
		}
		~FrameScope()
		{
			EndDrawing();
		}
		FrameScope(const FrameScope&) = delete;
		FrameScope& operator=(const FrameScope&) = delete;
	};

	class WindowScope
	{
	public:
		WindowScope(const char* title);
		~WindowScope() { CloseWindow(); }
		WindowScope(const WindowScope&) = delete;
		WindowScope& operator=(const WindowScope&) = delete;
	};

} // namespace rl

void render_wireframe();

void render_entities(Entities& entities);

void render_hud(const Hud& hud);

#endif // RENDERING_H
