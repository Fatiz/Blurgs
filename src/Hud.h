#ifndef HUD_H
#define HUD_H

#include "raylib.h"

#include "Constants.h"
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
	static constexpr unsigned REFRESH_RATE = 60;

	static constexpr int POSITION_Y = Constants::SCREEN_HEIGHT - HEIGHT;
	static constexpr int TEMPERATURE_POSITION_X = Constants::SCREEN_WIDTH - 230;
	static constexpr int FPS_POSITION_X = Constants::SCREEN_WIDTH - 85;

	float temperature = 0.0f;
	int frames_per_second = 0;
	EveryN should_update{ REFRESH_RATE };

	void update(const SystemProperties& system_properties)
	{
		should_update.tick();
		if (should_update.ready())
		{
			temperature = system_properties.temperature;
			frames_per_second = GetFPS();
			should_update.reset();
		}
	}
};

#endif // HUD_H
