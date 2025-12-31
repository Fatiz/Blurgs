#include <cstdlib>

#include "RaylibAdapter.h"

#include "Camera.h"
#include "DeviceManager.h"
#include "Entities.h"
#include "Initialization.h"
#include "Parameters.h"
#include "Physics.h"
#include "Rendering.h"

using namespace rl;

int main(void)
{
	Hud hud;
	Entities entities;
	Parameters parameters;
	SystemProperties properties;
	DeviceManager device_manager;
	SceneCamera camera;

	initialize_entities(entities);
	device_manager.update_types(entities);
	device_manager.update_positions(entities);
	device_manager.update_velocities(entities);

	WindowScope window("Blurgs");
	while ( ! window_should_close())
	{
		FrameScope frame;

		properties = advance_entities(
			device_manager,
			entities,
			parameters,
			frame_time());

		hud.update(properties);

		if (Constants::ENABLE_3D)
		{
			camera.apply_user_input();

			CameraScope scene(camera);
			render_wireframe();
			render_entities_3d(entities);
		}
		else
		{
			render_entities_2d(entities);
		}

		render_hud(hud);
	}
	return EXIT_SUCCESS;
}
