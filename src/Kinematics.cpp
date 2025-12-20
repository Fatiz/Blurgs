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

void resolve_attraction(Units& units, float time_delta)
{
    for (std::size_t i = 0; i < Swarm::NUM_UNITS; ++i)
    {
		apply_attractor(
            units.velocities[i],
            units.positions[i],
            Swarm::CENTER_POSITION,
            Swarm::ATTRACTION[idx(units.entity_types[i])][idx(Entity::GreyHole)],
			Swarm::MAX_ATTRACTION_DISTANCE[idx(Entity::GreyHole)],
            time_delta
        );

		for (std::size_t j = 0; j < Swarm::NUM_UNITS; ++j)
        {
            if (i != j)
            {
                apply_attractor(
                    units.velocities[i],
                    units.positions[i],
                    units.positions[j],
                    Swarm::ATTRACTION[idx(units.entity_types[i])][idx(units.entity_types[j])],
                    Swarm::MAX_ATTRACTION_DISTANCE[idx(units.entity_types[j])],
					time_delta
                );
            }
        }
	}
}

void update_positions(Units& units, float time_delta)
{
	resolve_attraction(units, time_delta);

    for (std::size_t i = 0; i < Swarm::NUM_UNITS; ++i)
    {
        units.positions[i] += Vector2Scale(units.velocities[i], time_delta);

        resolve_wall_collision(units.positions[i], units.velocities[i]);
    }

    resolve_unit_collisions(units);
}
