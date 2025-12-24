#ifndef ATTRACTION_H
#define ATTRACTION_H

#include "Entities.h"

void update_device_constants();

void resolve_attraction(Entities& units, float time_delta);

#endif // ATTRACTION_H
