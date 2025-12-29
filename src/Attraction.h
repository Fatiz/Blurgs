#ifndef ATTRACTION_H
#define ATTRACTION_H

#include "DeviceManager.h"
#include "Entities.h"
#include "Parameters.h"

namespace Constants
{
	static constexpr AttractionKernel ATTRACTION_KERNEL =
		AttractionKernel::Naive;

	static constexpr float MAX_SQUARE_ATTRACTION_DISTANCE[NUM_ENTITY_TYPES] =
	{ 1e4f, 1e4f, 1e6f, std::numeric_limits<float>::max() };

} // End of Constants namespace

void update_device_constants(const Parameters& params);

void resolve_attraction(
	const DeviceManager& device_manager,
	Entities& entities,
	const Parameters& params,
	float time_delta);

#endif // ATTRACTION_H
