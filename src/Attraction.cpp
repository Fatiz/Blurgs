#include "Attraction.h"

#include <raymath.h>

void apply_attractor(
    float& entity_x_velocity,
    float& entity_y_velocity,
    const float& entity_x_position,
    const float& entity_y_position,
	const float& attractor_x_position,
    const float& attractor_y_position,
    float strength,
    float max_square_attraction_distance,
    float time_delta)
{
	const float direction_x = attractor_x_position - entity_x_position;
	const float direction_y = attractor_y_position - entity_y_position;

	const float square_distance = direction_x * direction_x + direction_y * direction_y;

    if (square_distance >= max_square_attraction_distance)
        return;

    const float square_distance_with_epsilon = square_distance + Param::MINIMUM_SQUARE_DISTANCE_EPSILON;

    float inverse_distance = 1.0f / sqrtf(square_distance_with_epsilon);

    // Normalize direction using reciprocal sqrt (one sqrt).
    const float normalized_direction_x = direction_x * inverse_distance;
    const float normalized_direction_y = direction_y * inverse_distance;

    const float acceleration_magnitude = strength / square_distance_with_epsilon;

    const float velocity_change_magnitude = acceleration_magnitude * time_delta;

    entity_x_velocity += normalized_direction_x * velocity_change_magnitude;
    entity_y_velocity += normalized_direction_y * velocity_change_magnitude;
}

void resolve_attraction(Entities& entities, float time_delta)
{
    for (std::size_t i = 0; i < Param::NUM_ENTITIES; ++i)
    {
        for (std::size_t j = 0; j < Param::NUM_ENTITIES; ++j)
        {
            const float strength = Param::ATTRACTION[idx(entities.entity_types[i])][idx(entities.entity_types[j])];
            if (strength != 0.f && i != j)
            {
                apply_attractor(
                    entities.x_velocities[i],
                    entities.y_velocities[i],
                    entities.x_positions[i],
                    entities.y_positions[i],
                    entities.x_positions[j],
                    entities.y_positions[j],
                    strength,
                    Param::MAX_SQUARE_ATTRACTION_DISTANCE[idx(entities.entity_types[j])],
                    time_delta
                );
            }
        }
    }
}
