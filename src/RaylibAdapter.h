#ifndef RAYLIB_ADAPTER_H
#define RAYLIB_ADAPTER_H

#include "raylib.h"
#include "Raymath.h"

// The TextFormat function has a variadic argument list we can't easily forward.
#define format_text TextFormat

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

	inline void set_target_fps(int target_fps)
	{
		SetTargetFPS(target_fps);
	}

	inline void initialize_window(int width, int height, const char* title)
	{
		InitWindow(width, height, title);
	}

	inline void start_3D_scene(Camera camera)
	{
		BeginMode3D(camera);
	}

	inline void end_3D_scene()
	{
		EndMode3D();
	}

	inline void clear_background(Color color)
	{
		ClearBackground(color);
	}

	inline void begin_drawing()
	{
		BeginDrawing();
	}

	inline void end_drawing()
	{
		EndDrawing();
	}

	inline void close_window()
	{
		CloseWindow();
	}

	inline int get_fps()
	{
		return GetFPS();
	}

	inline Shader load_shader(const char* vs_file, const char* fs_file)
	{
		return LoadShader(vs_file, fs_file);
	}

	inline int get_shader_location(Shader shader, const char* uniform_name)
	{
		return GetShaderLocation(shader, uniform_name);
	}

	inline void upload_mesh(Mesh* mesh, bool dynamic)
	{
		UploadMesh(mesh, dynamic);
	}

	inline Material load_default_material()
	{
		return LoadMaterialDefault();
	}

	inline void draw_mesh_instanced(
		Mesh mesh,
		Material material,
		Matrix* transforms,
		int count)
	{
		DrawMeshInstanced(mesh, material, transforms, count);
	}

	inline Mesh generate_sphere_mesh(
		float radius,
		int rings,
		int slices)
	{
		return GenMeshSphere(radius, rings, slices);
	}

	inline Matrix get_translation_matrix(float x, float y, float z)
	{
		return MatrixTranslate(x, y, z);
	}

	inline Color fade(Color color, float alpha)
	{
		return Fade(color, alpha);
	}

	inline void draw_cube_wires_v(
		Vector3 center,
		Vector3 size,
		Color color)
	{
		DrawCubeWiresV(center, size, color);
	}

	inline void draw_circle(
		Vector2 center,
		float radius,
		Color color)
	{
		DrawCircleV(center, radius, color);
	}

	inline void draw_text(
		const char* text,
		int posX,
		int posY,
		int fontSize,
		Color color)
	{
		DrawText(text, posX, posY, fontSize, color);
	}

	inline void draw_rectangle(Rectangle rec, Color color)
	{
		DrawRectangleRec(rec, color);
	}

	inline Vector3 vec3_add(Vector3 v1, Vector3 v2)
	{
		return Vector3Add(v1, v2);
	}

	inline Vector3 vec3_scale(Vector3 v, float scale)
	{
		return Vector3Scale(v, scale);
	}

	inline Vector3 vec3_zero()
	{
		return Vector3Zero();
	}

	inline bool is_key_down(int key)
	{
		return IsKeyDown(key);
	}

} // End of rl namespace

#endif // RAYLIB_ADAPTER_H
