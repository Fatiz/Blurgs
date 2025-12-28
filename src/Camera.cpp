#include "Camera.h"

#include "RaylibAdapter.h"
#include "World.h"

Camera create_camera()
{
	Vector3 direction = {
		cosf(Constants::CAMERA_PITCH) * cosf(Constants::CAMERA_YAW),
		sinf(Constants::CAMERA_PITCH),
		cosf(Constants::CAMERA_PITCH) * sinf(Constants::CAMERA_YAW)
	};

	Vector3 center = {
		Constants::CENTER_X,
		Constants::CENTER_Y,
		Constants::CENTER_Z
	};

	Camera3D camera = { 0 };
	camera.target = center;
	camera.up = { 0, 1, 0 };
	camera.fovy = 60.0f;
	camera.projection = CAMERA_PERSPECTIVE;

	camera.position = rl::vec3_add(center,
		rl::vec3_scale(direction, Constants::CAMERA_DISTANCE));

	return camera;
};
