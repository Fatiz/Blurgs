#include "Initialization.h"
#include "Physics.h"
#include "Parameters.h" 
#include "Rendering.h"
#include "Utilities.h"
#include "Entities.h"

#include "raylib.h"

#include <cstdlib>

int main(void)
{
#if defined(__APPLE__) && defined(__MACH__)
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
#endif

    rl::init_window(Param::SCREEN_WIDTH, Param::SCREEN_HEIGHT, "Blurgs");
	rl::set_target_fps(Param::FRAME_RATE);

    Entities entities;
    initialize_units(entities);

    Hud hud;
	SystemProperties system_properties;
    EveryN should_update_hud(Hud::REFRESH_RATE);
    while ( ! rl::window_should_close())
    {
        should_update_hud.tick();
		const float delta_time = rl::frame_time();

        system_properties = advance_entities(entities, delta_time);

        rl::drawing_scope draw;
        rl::clear_background(BLACK);

		render_entities(entities);

        if (should_update_hud.ready())
        {
			hud.temperature = system_properties.temperature;
			hud.frames_per_second = GetFPS();
            should_update_hud.reset();
		}
        render_hud(hud);
    }
    rl::close_window();

    return EXIT_SUCCESS;
}
