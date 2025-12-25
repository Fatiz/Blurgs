#ifndef PARAMETERS_H
#define PARAMETERS_H

#include "Constants.h"
#include "Types.h"

class Parameters
{
public:
	void set_attraction(Entity A, Entity B, float magnitude)
	{
		attraction[idx(A)][idx(B)] = magnitude;
	}

	float get_attraction(Entity A, Entity B) const
	{
		return attraction[idx(A)][idx(B)];
	}

	const float* get_attractions_array() const
	{
		return &attraction[0][0];
	}

private:
	float attraction[NUM_ENTITY_TYPES][NUM_ENTITY_TYPES]
	{
	//                      Blurg     Zurg   Unit Attractor   Grey Hole
	/* Blurg          */  { 1e5f,     0.f,   -100.f,          1e6f            },
	/* Zurg           */  { -100.f,   1e-0f, 1e5f,            1e6f            },
	/* Unit Attractor */  { 1000.f,   0.f,   1e5f,            0.f             },
	/* Grey Hole      */  { 0.f,      0.f,   0.f,             0.f             },
	};
};

#endif // PARAMETERS_H
