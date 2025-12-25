#ifndef ATTRACTION_H
#define ATTRACTION_H

#include "Entities.h"
#include "Parameters.h"

void update_device_constants(const Parameters& params);

void resolve_attraction(Entities& entities, const Parameters& params, float time_delta);

#endif // ATTRACTION_H
