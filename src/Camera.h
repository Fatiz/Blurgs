#ifndef CAMERA_H
#define CAMERA_H

#include "Raylib.h"

#include "Entities.h"
#include "Parameters.h"
#include "RaylibAdapter.h"
#include "World.h"

class SceneCamera
{
public:
	SceneCamera()
		: yaw(PI / 4.0f),
		  pitch(PI / 6.0f),
		  distance(0.5f * MAX_DISTANCE)
	{
		camera.target =
		{Constants::CENTER_X, Constants::CENTER_Y, Constants::CENTER_Z};

		camera.up = { 0, 1, 0 };
		camera.fovy = 60.0f;
		camera.projection = CAMERA_PERSPECTIVE;

		update_direction();
	}

	void apply_user_input()
	{
		bool should_update_position = false;

		if (rl::is_key_down(KEY_D) || rl::is_key_down(KEY_RIGHT))
		{
			increase_yaw();
			should_update_position = true;
		}

		if (rl::is_key_down(KEY_A) || rl::is_key_down(KEY_LEFT))
		{
			decrease_yaw();
			should_update_position = true;
		}

		if (rl::is_key_down(KEY_UP) || rl::is_key_down(KEY_W))
		{
			increase_pitch();
			should_update_position = true;
		}

		if (rl::is_key_down(KEY_DOWN) || rl::is_key_down(KEY_S))
		{
			decrease_pitch();
			should_update_position = true;
		}

		if (rl::is_key_down(KEY_J))
		{
			zoom_in();
			should_update_position = true;
		}

		if (rl::is_key_down(KEY_K))
		{
			zoom_out();
			should_update_position = true;
		}

		if (should_update_position)
		{
			update_direction();
		}
	}

	void update_direction()
	{
		Vector3 direction = {
			cosf(pitch) * cosf(yaw),
			sinf(pitch),
			cosf(pitch) * sinf(yaw)
		};

		camera.position =
			rl::vec3_add(camera.target, rl::vec3_scale(direction, distance));
	}

	void increase_yaw()
	{
		yaw += ANGLE_DELTA;

		if (yaw > 2.0f * PI)
		{
			yaw -= (2.0f * PI);
		}
	}

	void decrease_yaw()
	{
		yaw -= ANGLE_DELTA;

		if (yaw < 0.0f)
		{
			yaw += (2.0f * PI);
		}
	}

	void increase_pitch()
	{
		pitch += ANGLE_DELTA;

		if (pitch > PI / 2.1f )
		{
			pitch = PI / 2.1f;
		}
	}

	void decrease_pitch()
	{
		pitch -= ANGLE_DELTA;

		if (pitch < 0.0f)
		{
			pitch = 0.0f;
		}
	}

	void zoom_in()
	{
		distance /= ZOOM_FACTOR;
	}

	void zoom_out()
	{
		distance *= ZOOM_FACTOR;
		if (distance > MAX_DISTANCE)
		{
			distance = MAX_DISTANCE;
		}
	}

	Camera3D camera;

private:
	float yaw;
	float pitch;
	float distance;

	static constexpr float ZOOM_FACTOR = 1.1f;
	static constexpr float ANGLE_DELTA = PI / 60.0f;
	static constexpr float MAX_DISTANCE = 4.0f * Constants::BOX_DIM_3D;
};

#endif // CAMERA_H
