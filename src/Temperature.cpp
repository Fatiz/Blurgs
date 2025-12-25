#include "Temperature.h"

#include <cmath>

void temperature_feedback(Parameters& params, const SystemProperties& properties)
{
	const float temperature_error =
		Constants::TARGET_TEMPERATURE - properties.temperature;

	const float temperature_error_factor =
		std::abs(temperature_error) / Constants::TARGET_TEMPERATURE;
	
	if (temperature_error_factor > Constants::TEMPERATURE_TOLERANCE)
	{
		float next_attraction =
			(1 + temperature_error) * params.get_attraction(Entity::Blurg,
															Entity::Zurg);

		params.set_attraction(Entity::Blurg, Entity::Zurg, next_attraction);
	}
}
