#ifndef CAMERA_H
#define CAMERA_H

#include "Raylib.h"

#include "Entities.h"
#include "Parameters.h"

namespace Constants
{
	static constexpr float CAMERA_YAW = PI / 4.0f;
	static constexpr float CAMERA_PITCH = PI / 6.0f;
	static constexpr float CAMERA_DISTANCE = 2.0f * Constants::BOX_DIM_3D;

} // End of Constants namespace

Camera create_camera();

#endif // CAMERA_H
