#include <cstdlib>

#include "RaylibAdapter.h"

#include "Camera.h"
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
	Camera camera = create_camera();

	initialize_entities(entities);

	WindowScope window("Blurgs");
	while ( ! window_should_close())
	{
		FrameScope frame;

		properties = advance_entities(entities, parameters, frame_time());
		hud.update(properties);

		if (Constants::ENABLE_3D)
		{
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
