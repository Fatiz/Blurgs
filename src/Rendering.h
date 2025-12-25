#ifndef RENDERING_H
#define RENDERING_H

#include "Hud.h"
#include "Parameters.h"
#include "Types.h"

// Raylib naming wrappers
namespace rl
{
	inline void init_window(int w, int h, const char* title)
	{
		InitWindow(w, h, title);
	}

	inline void set_target_fps(int fps)
	{
		SetTargetFPS(fps);
	}

	inline bool window_should_close()
	{
		return WindowShouldClose();

	}

	inline float frame_time()
	{
		return GetFrameTime();
	}

	inline void clear_background(Color c)
	{
		ClearBackground(c);
	}

	inline void close_window()
	{
		CloseWindow();
	}

	struct drawing_scope
	{
		drawing_scope() { BeginDrawing(); }
		~drawing_scope() { EndDrawing(); }
		drawing_scope(const drawing_scope&) = delete;
		drawing_scope& operator=(const drawing_scope&) = delete;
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
