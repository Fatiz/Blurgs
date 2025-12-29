#ifndef TEMPERATURE_H
#define TEMPERATURE_H

#include "Parameters.h"
#include "SystemProperties.h"
#include "World.h"

namespace Constants
{
	static constexpr float TARGET_TEMPERATURE = { 200.f };
	static constexpr float TEMPERATURE_TOLERANCE = { 0.01f };
	static constexpr float TEMPERATURE_PROXY_SCALE =
		1e-2f / (2.0f * NUM_ENTITIES - 1.0f);

} // End of Constants namespace

void temperature_feedback(
	Parameters& params,
	const SystemProperties& properties);

#endif // TEMPERATURE_H
