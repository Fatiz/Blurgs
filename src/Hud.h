#ifndef HUD_H
#define HUD_H

#include "raylib.h"

#include "Physics.h"
#include "Utilities.h"

class Hud
{
public:
	static constexpr int HEIGHT = 20;
	static constexpr int WIDTH = 251;
	static constexpr int PADDING = 14;
	static constexpr int FONT_SIZE = 18;
	static constexpr Color FONT_COLOR = { 57, 255, 20, 255 };
	static constexpr float ALPHA = 0.55f;
	static constexpr unsigned REFRESH_RATE = 30;

	static constexpr int TEMPERATURE_X_OFFSET = 230;
	static constexpr int FPS_X_OFFSET = 85;

	float temperature = 0.0f;
	int frames_per_second = 0;

	float aggregate_temperature = 0.0f;
	int aggregate_frames_per_second = 0;

	EveryN should_update{ REFRESH_RATE };

	void update(const SystemProperties& system_properties)
	{
		aggregate_temperature += system_properties.temperature;
		aggregate_frames_per_second += GetFPS();

		should_update.tick();
		if (should_update.ready())
		{
			temperature = aggregate_temperature / REFRESH_RATE;
			frames_per_second = aggregate_frames_per_second / REFRESH_RATE;

			aggregate_temperature = 0.0f;
			aggregate_frames_per_second = 0;
			should_update.reset();
		}
	}
};

#endif // HUD_H
