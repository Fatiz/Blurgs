#ifndef RENDERING_H
#define RENDERING_H

#include "Constants.h"
#include "Entities.h"
#include "Hud.h"
#include "Types.h"

// Raylib naming wrappers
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

	class FrameScope
	{
		FrameScope()
		{
			BeginDrawing();
			ClearBackground(BLACK);
		}
		~FrameScope() { EndDrawing(); }
		FrameScope(const FrameScope&) = delete;
		FrameScope& operator=(const FrameScope&) = delete;
	};

	class WindowScope
	{
		WindowScope(const char* title);
		~WindowScope() { CloseWindow(); }
		WindowScope(const WindowScope&) = delete;
		WindowScope& operator=(const WindowScope&) = delete;
	};

} // namespace rl

void render_entities(Entities& entities);

void render_hud(const Hud& hud);

#endif // RENDERING_H
