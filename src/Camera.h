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
		  distance(2.0f * Constants::BOX_DIM_3D)
	{
		Vector3 direction = {
			cosf(pitch) * cosf(yaw),
			sinf(pitch),
			cosf(pitch) * sinf(yaw)
		};

		camera.target =
		{Constants::CENTER_X, Constants::CENTER_Y, Constants::CENTER_Z};

		camera.up = { 0, 1, 0 };
		camera.fovy = 60.0f;
		camera.projection = CAMERA_PERSPECTIVE;
		camera.position =
			rl::vec3_add(camera.target, rl::vec3_scale(direction, distance));
	}
	Camera3D camera;

private:
	float yaw;
	float pitch;
	float distance;
	static constexpr float angle_delta = PI / 60.0f;
};

#endif // CAMERA_H
