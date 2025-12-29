#ifndef DEVICE_MANAGER_H
#define DEVICE_MANAGER_H

#include <cstdint>

#include "Entities.h"
#include "Parameters.h"

class DeviceManager
{
public:
	DeviceManager();
	~DeviceManager();

	void update_types(const Entities& types);
	void update_positions(const Entities& entities);
	void update_velocities(const Entities& entities);

	void get_positions(Entities& entities) const;
	void get_positions(float* pos_x, float* pos_y, float* pos_z) const;

	void get_velocities(Entities& entities) const;
	void get_velocities(float* vel_x, float* vel_y, float* vel_z) const;

	float* d_pos_x;
	float* d_pos_y;
	float* d_pos_z;

	float* d_vel_x;
	float* d_vel_y;
	float* d_vel_z;

	float* d_dpos_x;
	float* d_dpos_y;
	float* d_dpos_z;

	float* d_dvel_x;
	float* d_dvel_y;
	float* d_dvel_z;

	uint8_t* d_types;

	static constexpr int N = Constants::NUM_ENTITIES;

private:
	void allocate_device_memory();
	void free_device_memory();
};

#endif // DEVICE_MANAGER_H
