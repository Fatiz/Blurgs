#ifndef PHYSICS_H
#define PHYSICS_H

#include "Entities.h"

struct SystemProperties
{
	float temperature;
};

SystemProperties advance_entities(Entities& entities, float delta_time);

#endif // PHYSICS_H
