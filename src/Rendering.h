#ifndef RENDERING_H
#define RENDERING_H

#include "Parameters.h"
#include "Types.h"

// Raylib naming wrappers
namespace rl
{
	inline void init_window(int w, int h, const char* title) { InitWindow(w, h, title); }
	inline void set_target_fps(int fps) { SetTargetFPS(fps); }
	inline bool window_should_close() { return WindowShouldClose(); }
	inline float frame_time() { return GetFrameTime(); }
	inline void clear_background(Color c) { ClearBackground(c); }
	inline void close_window() { CloseWindow(); }

	struct drawing_scope {
		drawing_scope() { BeginDrawing(); }
		~drawing_scope() { EndDrawing(); }
		drawing_scope(const drawing_scope&) = delete;
		drawing_scope& operator=(const drawing_scope&) = delete;
	};

} // namespace rl

void render_units(Units& units)
{
	for (size_t i = 0; i < Swarm::NUM_UNITS; ++i)
	{
		const Entity entity_type = units.entity_types[i];

		DrawCircleV(
			units.positions[i],
			Swarm::RADIUS[idx(entity_type)],
			Swarm::COLOR[idx(entity_type)]);

		DrawCircleV(
			units.positions[i],
			Swarm::AURA_RADIUS[idx(entity_type)],
			Fade(Swarm::COLOR[idx(entity_type)], Swarm::AURA_FADE[idx(entity_type)]));
	}
}

void render_static_attractors()
{
	DrawCircleV(
		Swarm::CENTER_POSITION,
		Swarm::RADIUS[idx(Entity::GreyHole)],
		Fade(Swarm::COLOR[idx(Entity::GreyHole)], Swarm::AURA_FADE[idx(Entity::GreyHole)]));
}

#endif // RENDERING_H
