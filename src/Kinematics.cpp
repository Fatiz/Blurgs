#include "Kinematics.h"

#include "Collisions.h"
#include "Parameters.h"
#include "Types.h"

#include <raymath.h>

void apply_attractor(
    Vector2& unit_velocity,
    const Vector2& unit_position,
    const Vector2& attractor_position,
    float strength,
    float max_attraction_distance,
    float time_delta)
{
    Vector2 direction = Vector2Subtract(attractor_position, unit_position);

    float distance = Vector2Length(direction);

    if (0 < distance < max_attraction_distance)
    {
        Vector2 normalized_direction = Vector2Scale(direction, 1.0f / distance);
        Vector2 acceleration = Vector2Scale(normalized_direction, strength / (distance * distance));
        unit_velocity = Vector2Add(unit_velocity, Vector2Scale(acceleration, time_delta));
    }
}

void resolve_attraction(Entities& units, float time_delta)
{
    for (std::size_t i = 0; i < Swarm::NUM_ENTITIES; ++i)
    {
		for (std::size_t j = 0; j < Swarm::NUM_ENTITIES; ++j)
        {
            const float strength = Swarm::ATTRACTION[idx(units.entity_types[i])][idx(units.entity_types[j])];
            if (strength != 0.f && i != j)
            {
                apply_attractor(
                    units.velocities[i],
                    units.positions[i],
                    units.positions[j],
                    strength,
                    Swarm::MAX_ATTRACTION_DISTANCE[idx(units.entity_types[j])],
					time_delta
                );
            }
        }
	}
}

void update_positions(Entities& units, float time_delta)
{
	resolve_attraction(units, time_delta);

    for (std::size_t i = 0; i < Swarm::NUM_ENTITIES; ++i)
    {
        units.positions[i] += Vector2Scale(units.velocities[i], time_delta);

        resolve_wall_collision(units.positions[i], units.velocities[i]);
    }

    resolve_unit_collisions(units);
}
