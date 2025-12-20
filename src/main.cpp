#include "Initialization.h"
#include "Kinematics.h"
#include "Parameters.h" 
#include "Rendering.h"
#include "Units.h"

#include "raylib.h"

#include <cstdlib>

int main(void)
{
    rl::init_window(Swarm::SCREEN_WIDTH, Swarm::SCREEN_HEIGHT, "Blurgs");
	rl::set_target_fps(Swarm::FRAME_RATE);

    Units units;
    initialize_units(units);

    while (!WindowShouldClose())
    {
		const float time_delta = rl::frame_time();

        update_positions(units, time_delta);

        rl::drawing_scope draw;
        rl::clear_background(BLACK);

		render_static_attractors();
		render_units(units);
    }
    rl::close_window();

    return EXIT_SUCCESS;
}
