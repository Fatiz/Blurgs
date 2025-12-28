#include "Rendering.h"

#include <array>
#include <cmath>
#include <vector>

#include "raylib.h"
#include "raymath.h"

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
	InitWindow(Constants::SCREEN_WIDTH, Constants::SCREEN_HEIGHT, title);
	SetTargetFPS(Constants::FRAME_RATE);
}

static void InitSphereMeshes()
{
	if (g_meshes_initialized)
	{
		return;
	}

	Shader shader = LoadShader(
		"resources/shaders/instancing_unlit.vs",
		"resources/shaders/instancing_unlit.fs");
	shader.locs[SHADER_LOC_MATRIX_MVP] = GetShaderLocation(shader, "mvp");
	shader.locs[SHADER_LOC_VECTOR_VIEW] = GetShaderLocation(shader, "viewPos");

	for (int t = 0; t < NUM_ENTITY_TYPES; ++t)
	{
		g_meshes[t] = GenMeshSphere(
			Constants::RADIUS[t],
			Constants::SPHERE_RINGS[t],
			Constants::SPHERE_SLICES[t]);

		UploadMesh(&g_meshes[t], false);
		g_materials[t] = LoadMaterialDefault();
		g_materials[t].shader = shader;
		g_materials[t].maps[MATERIAL_MAP_ALBEDO].color = Constants::COLOR[t];
	}
	g_meshes_initialized = true;
}

void render_entities_3d(const Entities& entities)
{
	InitSphereMeshes();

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

		transforms[t].push_back(MatrixTranslate(x, y, z));
	}

	for (int t = 0; t < NUM_ENTITY_TYPES; ++t)
	{
		if (!transforms[t].empty())
		{
			DrawMeshInstanced(g_meshes[t], g_materials[t],
				transforms[t].data(),
				static_cast<int>(transforms[t].size()));
		}
	}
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
