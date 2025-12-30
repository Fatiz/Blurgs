#include "DeviceManager.h"

#include <vector>
#include <string>

DeviceManager::DeviceManager()
{
	// We don't currently do any device management in the CPU case.
}

DeviceManager::~DeviceManager() noexcept
{
	// We don't currently do any device management in the CPU case.
}

void DeviceManager::allocate_device_memory()
{
	// We don't currently do any device management in the CPU case.
}

void DeviceManager::free_device_memory()
{
	// We don't currently do any device management in the CPU case.
}

void DeviceManager::zero_deltas()
{
	// We don't currently do any device management in the CPU case.
}

void DeviceManager::dump_buffers() const
{
	// We don't currently do any device management in the CPU case.
}

void DeviceManager::update_types(const Entities& types)
{
	// We don't currently do any device management in the CPU case.
}

void DeviceManager::update_positions(const Entities& entities)
{
	// We don't currently do any device management in the CPU case.
}

void DeviceManager::update_velocities(const Entities& entities)
{
	// We don't currently do any device management in the CPU case.
}

void DeviceManager::get_positions(Entities& entities) const
{
	// We don't currently do any device management in the CPU case.
}

void DeviceManager::get_positions(
	float* pos_x,
	float* pos_y,
	float* pos_z) const
{
	// We don't currently do any device management in the CPU case.
}

void DeviceManager::get_velocities(Entities& entities) const
{
	// We don't currently do any device management in the CPU case.
}

void DeviceManager::get_velocities(
	float* vel_x,
	float* vel_y,
	float* vel_z) const
{
	// We don't currently do any device management in the CPU case.
}
