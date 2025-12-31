#include "Rendering.h"

#include <array>
#include <cmath>
#include <vector>

#define RLIGHTS_IMPLEMENTATION
#include "external/rlights.h"

#include "World.h"

using namespace rl;

static Mesh g_meshes[NUM_ENTITY_TYPES];
static Material g_materials[NUM_ENTITY_TYPES];
static bool g_meshes_initialized = false;

WindowScope::WindowScope(const char* title)
{
#if defined(__APPLE__) && defined(__MACH__)
	SetConfigFlags(FLAG_WINDOW_HIGHDPI);
#endif
	initialize_window(Constants::SCREEN_WIDTH, Constants::SCREEN_HEIGHT, title);
	set_target_fps(Constants::FRAME_RATE);
}

static void initialize_sphere_meshes()
{
	if (g_meshes_initialized)
	{
		return;
	}

	Shader shader = load_shader(
		"resources/shaders/instancing_lit.vs",
		"resources/shaders/lighting.fs");

	shader.locs[SHADER_LOC_MATRIX_MVP] =
		get_shader_location(shader, "mvp");

	shader.locs[SHADER_LOC_VECTOR_VIEW] =
		get_shader_location(shader, "viewPos");

	int ambient_loc = get_shader_location(shader, "ambient");

	constexpr float ambient_color[4] = {0.2f, 0.2f, 0.2f, 1.0f};
	SetShaderValue(shader, ambient_loc, ambient_color, SHADER_UNIFORM_VEC4);

	constexpr Vector3 light_position = {
		Constants::WORLD_WIDTH / 2.0f,
		1.25f * Constants::WORLD_HEIGHT,
		Constants::WORLD_DEPTH / 2.0f
	};
	CreateLight(LIGHT_DIRECTIONAL, light_position, vec3_zero(), WHITE, shader);

	for (int t = 0; t < NUM_ENTITY_TYPES; ++t)
	{
		g_meshes[t] = generate_sphere_mesh(
			Constants::RADIUS[t],
			Constants::SPHERE_RINGS[t],
			Constants::SPHERE_SLICES[t]);

		upload_mesh(&g_meshes[t], false);
		g_materials[t] = load_default_material();
		g_materials[t].shader = shader;
		g_materials[t].maps[MATERIAL_MAP_ALBEDO].color = Constants::COLOR[t];
	}
	g_meshes_initialized = true;
}

bool out_of_bounds(float x, float y, float z)
{
	return (
		x < 0.f ||
		x > Constants::WORLD_WIDTH ||
		y < 0.f ||
		y > Constants::WORLD_HEIGHT ||
		(Constants::ENABLE_3D && (z < 0.f || z > Constants::WORLD_DEPTH)));
}

void render_entities_3d(const Entities& entities)
{
	initialize_sphere_meshes();

	std::array<std::vector<Matrix>, NUM_ENTITY_TYPES> transforms;
	for (int t = 0; t < NUM_ENTITY_TYPES; ++t)
	{
		const int expected_number = static_cast<std::size_t>(std::ceil(
				Constants::NUM_ENTITIES * Constants::ENTITY_DISTRIBUTION[t]));

		transforms[t].reserve(expected_number);
	}

	for (size_t i = 0; i < Constants::NUM_ENTITIES; ++i)
	{
		const uint8_t t = idx(entities.entity_types[i]);
		const float x = entities.x_positions[i];
		const float y = entities.y_positions[i];
		const float z = entities.z_positions[i];

		if (out_of_bounds(x, y, z))
		{
			TraceLog(LOG_WARNING,
				"Entity %u is out of bounds. Skipping render.", i);
			continue;
		}

		transforms[t].push_back(get_translation_matrix(x, y, z));
	}

	for (int t = 0; t < NUM_ENTITY_TYPES; ++t)
	{
		if (!transforms[t].empty())
		{
			draw_mesh_instanced(g_meshes[t], g_materials[t],
				transforms[t].data(),
				static_cast<int>(transforms[t].size()));
		}
	}
}

void render_wireframe()
{
	draw_cube_wires_v(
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
		fade(Constants::WIRE_COLOR, Constants::WIRE_FADE));
}

void render_entities_2d(const Entities& entities)
{
	for (size_t i = 0; i < Constants::NUM_ENTITIES; ++i)
	{
		const uint8_t entity_index = idx(entities.entity_types[i]);

		draw_circle({ entities.x_positions[i], entities.y_positions[i] },
			Constants::RADIUS[entity_index],
			Constants::COLOR[entity_index]);

		const float aura_radius = Constants::AURA_RADIUS[entity_index];
		if (aura_radius != 0.f)
		{
			draw_circle({ entities.x_positions[i], entities.y_positions[i] },
			aura_radius,
			fade(Constants::COLOR[entity_index],
				Constants::AURA_FADE[entity_index]));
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

	Color color = fade(BLACK, Hud::ALPHA);
	draw_rectangle(hud_rectangle, color);

	draw_text(format_text("FPS: %d", hud.frames_per_second),
		Constants::SCREEN_WIDTH - Hud::FPS_X_OFFSET,
		Constants::SCREEN_HEIGHT - Hud::HEIGHT,
		Hud::FONT_SIZE,
		Hud::FONT_COLOR);

	draw_text(format_text("TEMP: %5.3g", hud.temperature),
		Constants::SCREEN_WIDTH - Hud::TEMPERATURE_X_OFFSET,
		Constants::SCREEN_HEIGHT - Hud::HEIGHT,
		Hud::FONT_SIZE,
		Hud::FONT_COLOR);
}
