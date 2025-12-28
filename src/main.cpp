#include <cstdlib>

#include "raylib.h"
#include "raymath.h"

#include "Camera.h"
#include "Entities.h"
#include "Initialization.h"
#include "Parameters.h"
#include "Physics.h"
#include "Rendering.h"

int main(void)
{
	Hud hud;
	Entities entities;
	Parameters parameters;
	SystemProperties properties;
	Camera camera = create_camera();

	initialize_entities(entities);

	rl::WindowScope window("Blurgs");
	while ( ! rl::window_should_close())
	{
		rl::FrameScope frame;

		const float delta_time = rl::frame_time();
		properties = advance_entities(entities, parameters, delta_time);
		hud.update(properties);

		if (Constants::ENABLE_3D)
		{
			rl::CameraScope scene(camera);
			render_wireframe();
			render_entities(entities);
		}
		else
		{
			render_entities(entities);
		}

		render_hud(hud);
	}
	return EXIT_SUCCESS;
}
