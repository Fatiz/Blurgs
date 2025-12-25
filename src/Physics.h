#ifndef PHYSICS_H
#define PHYSICS_H

#include "Entities.h"
#include "Parameters.h"

struct SystemProperties
{
	float temperature;
};

SystemProperties advance_entities(Entities& entities, const Parameters& params, float delta_time);

#endif // PHYSICS_H
