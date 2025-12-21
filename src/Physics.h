#ifndef PHYSICS_H
#define PHYSICS_H

#include "Entities.h"

#include "raylib.h"

void resolve_unit_collisions(Entities& entities);

void resolve_wall_collision(Vector2& position, Vector2& velocities);

void update_positions(Entities& entities, float time_delta);

#endif // PHYSICS_H
