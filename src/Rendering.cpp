#include "Rendering.h"

#include "World.h"

using namespace rl;

WindowScope::WindowScope(const char* title)
{
#if defined(__APPLE__) && defined(__MACH__)
	SetConfigFlags(FLAG_WINDOW_HIGHDPI);
#endif
	InitWindow(Constants::SCREEN_WIDTH, Constants::SCREEN_HEIGHT, title);
	SetTargetFPS(Constants::FRAME_RATE);
}

void render_wireframe()
{
	DrawCubeWiresV(
		{
			Constants::CENTER_X,
			Constants::CENTER_Y,
			Constants::CENTER_Z
		},
		{
			Constants::WORLD_WIDTH,
			Constants::WORLD_HEIGHT,
			Constants::WORLD_DEPTH
		},
		Fade(Constants::WIRE_COLOR, Constants::WIRE_FADE));
}

void render_entities(Entities& entities)
{
	for (size_t i = 0; i < Constants::NUM_ENTITIES; ++i)
	{
		const uint8_t entity_index = idx(entities.entity_types[i]);

		if (Constants::WORLD_DEPTH == 0.0f)
		{
			DrawCircleV({entities.x_positions[i],
						 entities.y_positions[i]},
				Constants::RADIUS[entity_index],
				Constants::COLOR[entity_index]);
		}
		else
		{
			DrawSphere({entities.x_positions[i],
						entities.y_positions[i],
						entities.z_positions[i]},
				Constants::RADIUS[entity_index],
				Constants::COLOR[entity_index]);
		}

		const float aura_radius = Constants::AURA_RADIUS[entity_index];
		if (aura_radius != 0.f)
		{
			if (Constants::WORLD_DEPTH == 0.0f)
			{
				DrawCircleV({ entities.x_positions[i], entities.y_positions[i] },
				aura_radius,
				Fade(
				Constants::COLOR[entity_index],
				Constants::AURA_FADE[entity_index]));
			}
			else
			{
				DrawSphere({ entities.x_positions[i],
							 entities.y_positions[i],
							 entities.z_positions[i] },
					aura_radius,
					Fade(
						Constants::COLOR[entity_index],
						Constants::AURA_FADE[entity_index]));
			}
		}
	}
}

void render_hud(const Hud& hud)
{
	Rectangle hud_rectangle = {
		static_cast<float>(Constants::SCREEN_WIDTH - Hud::WIDTH),
		static_cast<float>(Constants::SCREEN_HEIGHT - Hud::HEIGHT),
		static_cast<float>(Constants::SCREEN_WIDTH),
		static_cast<float>(Hud::HEIGHT)
	};

	Color color = Fade(BLACK, Hud::ALPHA);
	DrawRectangleRec(hud_rectangle, color);

	DrawText(TextFormat("FPS: %d", hud.frames_per_second),
		Constants::SCREEN_WIDTH - Hud::FPS_X_OFFSET,
		Constants::SCREEN_HEIGHT - Hud::HEIGHT,
		Hud::FONT_SIZE,
		Hud::FONT_COLOR);

	DrawText(TextFormat("TEMP: %5.3g", hud.temperature),
		Constants::SCREEN_WIDTH - Hud::TEMPERATURE_X_OFFSET,
		Constants::SCREEN_HEIGHT - Hud::HEIGHT,
		Hud::FONT_SIZE,
		Hud::FONT_COLOR);
}
