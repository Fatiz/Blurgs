#ifndef COLLISIONS_H
#define COLLISIONS_H

#include "Units.h"

#include "raylib.h"

void resolve_unit_collisions(Units& units);

void resolve_wall_collision(Vector2& position, Vector2& velocities);

#endif // COLLISIONS_H
