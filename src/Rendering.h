#ifndef RENDERING_H
#define RENDERING_H

#include "Constants.h"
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

	struct FrameScope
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

	struct WindowScope
	{
		WindowScope(const char* title)
		{
		#if defined(__APPLE__) && defined(__MACH__)
			SetConfigFlags(FLAG_WINDOW_HIGHDPI);
		#endif
			InitWindow(Blurgs::SCREEN_WIDTH, Blurgs::SCREEN_HEIGHT, title);
			SetTargetFPS(Blurgs::FRAME_RATE);
		}
		~WindowScope() { CloseWindow(); }
		WindowScope(const WindowScope&) = delete;
		WindowScope& operator=(const WindowScope&) = delete;
	};

} // namespace rl

void render_entities(Entities& entities)
{
	for (size_t i = 0; i < Blurgs::NUM_ENTITIES; ++i)
	{
		const uint8_t entity_index = idx(entities.entity_types[i]);

		DrawCircleV({ entities.x_positions[i], entities.y_positions[i] },
			Blurgs::RADIUS[entity_index],
			Blurgs::COLOR[entity_index]);

		const float aura_radius = Blurgs::AURA_RADIUS[entity_index];
		if (aura_radius != 0.f)
		{
			DrawCircleV({ entities.x_positions[i], entities.y_positions[i] },
				aura_radius,
				Fade(
					Blurgs::COLOR[entity_index],
					Blurgs::AURA_FADE[entity_index]));
		}
	}
}

void render_hud(const Hud& hud)
{
	Rectangle hud_rectangle = {
		static_cast<float>(Blurgs::SCREEN_WIDTH - Hud::WIDTH),
		static_cast<float>(Blurgs::SCREEN_HEIGHT - Hud::HEIGHT),
		static_cast<float>(Blurgs::SCREEN_WIDTH),
		static_cast<float>(Hud::HEIGHT)
	};

	Color hud_color = Fade(BLACK, Hud::ALPHA);
	DrawRectangleRec(hud_rectangle, hud_color);

	DrawText(TextFormat("FPS: %d", hud.frames_per_second),
		Hud::FPS_POSITION_X,
		Hud::POSITION_Y,
		Hud::FONT_SIZE,
		Hud::FONT_COLOR);

	DrawText(TextFormat("TEMP: %5.3g", hud.temperature),
		Hud::TEMPERATURE_POSITION_X,
		Hud::POSITION_Y,
		Hud::FONT_SIZE,
		Hud::FONT_COLOR);
}

#endif // RENDERING_H
