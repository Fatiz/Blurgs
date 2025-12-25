#include <cstdlib>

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

	initialize_entities(entities);

	rl::WindowScope window("Blurgs");
	while ( ! rl::window_should_close())
	{
		rl::FrameScope frame;

		const float delta_time = rl::frame_time();
		properties = advance_entities(entities, parameters, delta_time);
		hud.update(properties);

		render_entities(entities);
		render_hud(hud);
	}
	return EXIT_SUCCESS;
}
