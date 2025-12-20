#ifndef COLLISIONS_H
#define COLLISIONS_H

#include "Entities.h"

#include "raylib.h"

void resolve_unit_collisions(Entities& entities);

void resolve_wall_collision(Vector2& position, Vector2& velocities);

#endif // COLLISIONS_H
