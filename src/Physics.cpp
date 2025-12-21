#include "Physics.h"

#include "Parameters.h"
#include "Types.h"

#include <raymath.h>

#include <array>
#include <cmath>

static constexpr int float_to_grid_scale(float v)
{
    return (v >= 0.0f) ? (int)(v * Swarm::COLLISION_GRID_SCALE + 0.5f) : (int)(v * Swarm::COLLISION_GRID_SCALE - 0.5f);
}

constexpr int SCREEN_WIDTH_GS = float_to_grid_scale(Swarm::SCREEN_WIDTH);
constexpr int SCREEN_HEIGHT_GS = float_to_grid_scale(Swarm::SCREEN_HEIGHT);
constexpr int UNIT_RADIUS_GS = float_to_grid_scale(Swarm::UNIT_RADIUS);
static_assert(SCREEN_WIDTH_GS > 0 && SCREEN_HEIGHT_GS > 0 && UNIT_RADIUS_GS > 0, "Arena and unit radius must be positive.");

constexpr int CELL_SIZE_GS = 2 * UNIT_RADIUS_GS;
constexpr int NUM_CELLS_X = (SCREEN_WIDTH_GS + CELL_SIZE_GS - 1) / CELL_SIZE_GS;
constexpr int NUM_CELLS_Y = (SCREEN_HEIGHT_GS + CELL_SIZE_GS - 1) / CELL_SIZE_GS;
constexpr int CELL_COUNT = NUM_CELLS_X * NUM_CELLS_Y;
static_assert(NUM_CELLS_X > 0 && NUM_CELLS_Y > 0, "Grid dimensions must be positive.");
static_assert(CELL_COUNT > 0, "Cell count must be positive.");


int get_cell_index(const Vector2& position)
{
    int X_GS = float_to_grid_scale(position.x);
    int Y_GS = float_to_grid_scale(position.y);

    int x_cell = X_GS / CELL_SIZE_GS;
    int y_cell = Y_GS / CELL_SIZE_GS;

    x_cell = (x_cell < 0) ? 0 : (x_cell > NUM_CELLS_X - 1 ? NUM_CELLS_X - 1 : x_cell);
    y_cell = (y_cell < 0) ? 0 : (y_cell > NUM_CELLS_Y - 1 ? NUM_CELLS_Y - 1 : y_cell);

    return x_cell + y_cell * NUM_CELLS_X;
}

void collide_unit_pair(Vector2* pos, Vector2* vel, int a_idx, int b_idx)
{
	float dx = pos[b_idx].x - pos[a_idx].x;
	float dy = pos[b_idx].y - pos[a_idx].y;
	float square_distance = dx * dx + dy * dy;

	constexpr float min_collision_distance = 2.0f * Swarm::UNIT_RADIUS;
    constexpr float min_square_distance = min_collision_distance * min_collision_distance;

    if (square_distance > min_square_distance)
    {
        return;
    }

	float distance = std::sqrt(square_distance);

	float normal_x, normal_y;
	if (distance > Swarm::PERFECT_OVERLAP_TOLERANCE)
    {
		float inverse_distance = 1.0f / distance;
		normal_x = dx * inverse_distance;
		normal_y = dy * inverse_distance;
	}
	else
    {
		normal_x = 1.0f; normal_y = 0.0f;
		distance = 0.0f;
	}

	float half_pennetration_distance = 0.5f * (min_collision_distance - distance);

	pos[a_idx].x -= normal_x * half_pennetration_distance; 
    pos[a_idx].y -= normal_y * half_pennetration_distance;

	pos[b_idx].x += normal_x * half_pennetration_distance;
    pos[b_idx].y += normal_y * half_pennetration_distance;

	float relative_vel_x = vel[b_idx].x - vel[a_idx].x;
	float relative_vel_y = vel[b_idx].y - vel[a_idx].y;

	float normal_velocity = relative_vel_x * normal_x + relative_vel_y * normal_y;
    if (normal_velocity >= 0.0f)
    {
        return;
    }

    float impulse = -(1.0f + Swarm::RESTITUTION) * normal_velocity * 0.5f;

	vel[a_idx].x -= normal_x * impulse; 
    vel[a_idx].y -= normal_y * impulse;

	vel[b_idx].x += normal_x * impulse;
    vel[b_idx].y += normal_y * impulse;
}

void resolve_unit_collisions(Entities& units)
{
	TraceLog(LOG_INFO, "Resolving unit collisions using spatial grid with %d x %d cells.", NUM_CELLS_X, NUM_CELLS_Y);

    static std::array<int, CELL_COUNT> head;
    static std::array<int, Swarm::NUM_ENTITIES>  next;

    head.fill(-1);

    for (int i = 0; i < Swarm::NUM_ENTITIES; ++i)
    {
        if (!Swarm::COLLIDABLE[idx(units.entity_types[i])])
        {
            continue;
        }
        int cell = get_cell_index(units.positions[i]);
        next[i] = head[cell];
        head[cell] = i;
    }

    // Capture units 
	auto resolve_between_cells = [&](int c0, int c1)
    {
        for (int a = head[c0]; a != -1; a = next[a])
            for (int b = head[c1]; b != -1; b = next[b])
                collide_unit_pair(units.positions.get(), units.velocities.get(), a, b);
    };

    // Interates a few times to make clumps stable
    for (int it = 0; it < Swarm::UNIT_COLLISION_ITERATIONS; ++it) {
        for (int cy = 0; cy < NUM_CELLS_Y; ++cy) {
            for (int cx = 0; cx < NUM_CELLS_X; ++cx) {
                int c = cx + cy * NUM_CELLS_X;

                // Within-cell pairs
                for (int a = head[c]; a != -1; a = next[a])
                    for (int b = next[a]; b != -1; b = next[b])
                        collide_unit_pair(units.positions.get(), units.velocities.get(), a, b);

                // Neighbor subset
                if (cx + 1 < NUM_CELLS_X)                             resolve_between_cells(c, (cx + 1) + cy * NUM_CELLS_X);
                if (cy + 1 < NUM_CELLS_Y)                             resolve_between_cells(c, cx + (cy + 1) * NUM_CELLS_X);
                if (cx + 1 < NUM_CELLS_X && cy + 1 < NUM_CELLS_Y)     resolve_between_cells(c, (cx + 1) + (cy + 1) * NUM_CELLS_X);
                if (cx - 1 >= 0 && cy + 1 < NUM_CELLS_Y)              resolve_between_cells(c, (cx - 1) + (cy + 1) * NUM_CELLS_X);
            }
        }
    }
}

void resolve_wall_collision(Vector2& position, Vector2& velocities)
{
    const float minX = Swarm::UNIT_RADIUS, maxX = Swarm::SCREEN_WIDTH - Swarm::UNIT_RADIUS;
    const float minY = Swarm::UNIT_RADIUS, maxY = Swarm::SCREEN_HEIGHT - Swarm::UNIT_RADIUS;

    // Left wall
    if (position.x < minX)
    {
        position.x = minX;

        if (velocities.x < 0.0f)
        {
            velocities.x = -velocities.x * Swarm::RESTITUTION;
        }
        velocities.y *= (1.0f - Swarm::WALL_FRICTION);
    }
    else if (position.x > maxX)
    {
        position.x = maxX;

        if (velocities.x > 0.0f)
        {
            velocities.x = -velocities.x * Swarm::RESTITUTION;
        }
        velocities.y *= (1.0f - Swarm::WALL_FRICTION);
    }

    // Bottom wall
    if (position.y < minY)
    {
        position.y = minY;

        if (velocities.y < 0.0f)
        {
            velocities.y = -velocities.y * Swarm::RESTITUTION;
        }
        velocities.x *= (1.0f - Swarm::WALL_FRICTION);
    }
    else if (position.y > maxY)
    {
        position.y = maxY;

        if (velocities.y > 0.0f)
        {
            velocities.y = -velocities.y * Swarm::RESTITUTION;
        }
        velocities.x *= (1.0f - Swarm::WALL_FRICTION);
    }
}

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

void advance_entities(Entities& units, float delta_time)
{
	resolve_attraction(units, delta_time);

    for (std::size_t i = 0; i < Swarm::NUM_ENTITIES; ++i)
    {
        units.positions[i] += Vector2Scale(units.velocities[i], delta_time);

        resolve_wall_collision(units.positions[i], units.velocities[i]);
    }

    resolve_unit_collisions(units);
}
