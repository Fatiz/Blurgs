#include "DeviceManager.h"

#include <cuda_runtime.h>

#include "CudaUtilities.h"
#include "DeviceDump.h"
#include "Physics.h"
#include "World.h"


void DeviceManager::allocate_device_memory()
{
	cuda_check(
		cudaMalloc(&d_types, sizeof(uint8_t) * DeviceManager::N),
		"cudaMalloc(d_types) failed");

	cuda_check(
		cudaMalloc(&d_pos_x, sizeof(float) * DeviceManager::N),
		"cudaMalloc(d_pos_x) failed");

	cuda_check(
		cudaMalloc(&d_pos_y, sizeof(float) * DeviceManager::N),
		"cudaMalloc(d_pos_y) failed");

	cuda_check(
		cudaMalloc(&d_vel_x, sizeof(float) * DeviceManager::N),
		"cudaMalloc(d_vel_x) failed");

	cuda_check(
		cudaMalloc(&d_vel_y, sizeof(float) * DeviceManager::N),
		"cudaMalloc(d_vel_y) failed");

	if(Constants::ENABLE_3D)
	{
		cuda_check(
			cudaMalloc(&d_pos_z, sizeof(float) * DeviceManager::N),
			"cudaMalloc(d_pos_z) failed");

		cuda_check(
			cudaMalloc(&d_vel_z, sizeof(float) * DeviceManager::N),
			"cudaMalloc(d_vel_z) failed");
	}

	cuda_check(
		cudaMalloc(&d_dpos_x, sizeof(float) * DeviceManager::N),
		"cudaMalloc(d_dpos_x) failed");

	cuda_check(
		cudaMalloc(&d_dpos_y, sizeof(float) * DeviceManager::N),
		"cudaMalloc(d_dpos_y) failed");

	cuda_check(
		cudaMalloc(&d_dvel_x, sizeof(float) * DeviceManager::N),
		"cudaMalloc(d_dvel_x) failed");

	cuda_check(
		cudaMalloc(&d_dvel_y, sizeof(float) * DeviceManager::N),
		"cudaMalloc(d_dvel_y) failed");

	if (Constants::ENABLE_3D)
	{
		cuda_check(
			cudaMalloc(&d_dpos_z, sizeof(float) * DeviceManager::N),
			"cudaMalloc(d_dpos_z) failed");

		cuda_check(
			cudaMalloc(&d_dvel_z, sizeof(float) * DeviceManager::N),
			"cudaMalloc(d_dvel_z) failed");
	}

	cuda_check(cudaMalloc(&d_keys, sizeof(int) * DeviceManager::N),
		"cudaMalloc(d_keys) failed");

	cuda_check(cudaMalloc(&d_indices, sizeof(int) * DeviceManager::N),
		"cudaMalloc(d_indices) failed");

	cuda_check(cudaMalloc(&d_cell_start, sizeof(int) * Constants::CELL_COUNT),
		"cudaMalloc(d_cell_start) failed");

	cuda_check(cudaMalloc(&d_cell_end, sizeof(int) * Constants::CELL_COUNT),
		"cudaMalloc(d_cell_end) failed");
}

void DeviceManager::free_device_memory()
{
	cuda_check(cudaFree(d_types), "cudaFree(d_types) failed");

	cuda_check(cudaFree(d_pos_x), "cudaFree(d_pos_x) failed");
	cuda_check(cudaFree(d_pos_y), "cudaFree(d_pos_y) failed");
	cuda_check(cudaFree(d_vel_x), "cudaFree(d_vel_x) failed");
	cuda_check(cudaFree(d_vel_y), "cudaFree(d_vel_y) failed");

	cuda_check(cudaFree(d_dpos_x), "cudaFree(d_dpos_x) failed");
	cuda_check(cudaFree(d_dpos_y), "cudaFree(d_dpos_y) failed");
	cuda_check(cudaFree(d_dvel_x), "cudaFree(d_dvel_x) failed");
	cuda_check(cudaFree(d_dvel_y), "cudaFree(d_dvel_y) failed");

	if (Constants::ENABLE_3D)
	{
		cuda_check(cudaFree(d_pos_z), "cudaFree(d_pos_z) failed");
		cuda_check(cudaFree(d_vel_z), "cudaFree(d_vel_z) failed");
		cuda_check(cudaFree(d_dpos_z), "cudaFree(d_dpos_z) failed");
		cuda_check(cudaFree(d_dvel_z), "cudaFree(d_dvel_z) failed");
	}

	cuda_check(cudaFree(d_keys), "cudaFree(d_keys) failed");
	cuda_check(cudaFree(d_indices), "cudaFree(d_indices) failed");
	cuda_check(cudaFree(d_cell_start), "cudaFree(d_cell_start) failed");
	cuda_check(cudaFree(d_cell_end), "cudaFree(d_cell_end) failed");
}

DeviceManager::DeviceManager()
{
	allocate_device_memory();
}

DeviceManager::~DeviceManager()
{
	dump_buffers();
	free_device_memory();
}

/// @note If performance matters, zero inside the kernel.
void DeviceManager::zero_deltas()
{
	cuda_check(
		cudaMemset(d_dpos_x, 0, sizeof(float) * N),
		"cudaMemset(d_dpos_x) failed"
	);
	cuda_check(
		cudaMemset(d_dpos_y, 0, sizeof(float) * N),
		"cudaMemset(d_dpos_y) failed"
	);
	cuda_check(
		cudaMemset(d_dvel_x, 0, sizeof(float) * N),
		"cudaMemset(d_dvel_x) failed"
	);
	cuda_check(
		cudaMemset(d_dvel_y, 0, sizeof(float) * N),
		"cudaMemset(d_dvel_y) failed"
	);
	if (Constants::ENABLE_3D)
	{
		cuda_check(
			cudaMemset(d_dpos_z, 0, sizeof(float) * N),
			"cudaMemset(d_dpos_z) failed"
		);
		cuda_check(
			cudaMemset(d_dvel_z, 0, sizeof(float) * N),
			"cudaMemset(d_dvel_z) failed"
		);
	}
}

void DeviceManager::update_types(const Entities& entities)
{
	cuda_check(
		cudaMemcpy(d_types,
			entities.get_entity_types(),
			sizeof(uint8_t) * N,
			cudaMemcpyHostToDevice),
		"cudaMemcpy(type H->D) failed"
	);
}

void DeviceManager::update_positions(const Entities& entities)
{
	cuda_check(
		cudaMemcpy(d_pos_x,
			entities.get_x_positions(),
			sizeof(float) * N,
			cudaMemcpyHostToDevice),
		"cudaMemcpy(pos_x H->D) failed"
	);

	cuda_check(
		cudaMemcpy(d_pos_y,
			entities.get_y_positions(),
			sizeof(float) * N,
			cudaMemcpyHostToDevice),
		"cudaMemcpy(pos_y H->D) failed"
	);

	if (Constants::ENABLE_3D)
	{
		cuda_check(
			cudaMemcpy(d_pos_z,
				entities.get_z_positions(),
				sizeof(float) * N,
				cudaMemcpyHostToDevice),
			"cudaMemcpy(pos_z H->D) failed"
		);
	}
}

void DeviceManager::update_velocities(const Entities& entities)
{
	cuda_check(
		cudaMemcpy(d_vel_x,
			entities.get_x_velocities(),
			sizeof(float) * N,
			cudaMemcpyHostToDevice),
		"cudaMemcpy(vel_x H->D) failed"
	);

	cuda_check(
		cudaMemcpy(d_vel_y,
			entities.get_y_velocities(),
			sizeof(float) * N,
			cudaMemcpyHostToDevice),
		"cudaMemcpy(vel_y H->D) failed"
	);

	if (Constants::ENABLE_3D)
	{
		cuda_check(
			cudaMemcpy(d_vel_z,
				entities.get_z_velocities(),
				sizeof(float) * N,
				cudaMemcpyHostToDevice),
			"cudaMemcpy(vel_z H->D) failed"
		);
	}
}

void DeviceManager::get_positions(Entities& entities) const
{
	get_positions(
		entities.get_x_positions(),
		entities.get_y_positions(),
		entities.get_z_positions());
}

void DeviceManager::get_positions(
	float* pos_x,
	float* pos_y,
	float* pos_z) const
{
	cuda_check(
		cudaMemcpy(pos_x,
			d_pos_x, sizeof(float) * N,
			cudaMemcpyDeviceToHost),
		"cudaMemcpy(pos_x D->H) failed"
	);

	cuda_check(
		cudaMemcpy(pos_y,
			d_pos_y, sizeof(float) * N,
			cudaMemcpyDeviceToHost),
		"cudaMemcpy(pos_y D->H) failed"
	);

	if (Constants::ENABLE_3D)
	{
		cuda_check(
			cudaMemcpy(pos_z,
				d_pos_z, sizeof(float) * N,
				cudaMemcpyDeviceToHost),
			"cudaMemcpy(pos_z D->H) failed"
		);
	}
}

void DeviceManager::get_velocities(Entities& entities) const
{
	get_velocities(
		entities.get_x_velocities(),
		entities.get_y_velocities(),
		entities.get_z_velocities());
}

void DeviceManager::get_velocities(
	float* vel_x,
	float* vel_y,
	float* vel_z) const
{
	cuda_check(
		cudaMemcpy(vel_x,
			d_vel_x, sizeof(float) * N,
			cudaMemcpyDeviceToHost),
		"cudaMemcpy(vel_x D->H) failed"
	);

	cuda_check(
		cudaMemcpy(vel_y,
			d_vel_y, sizeof(float) * N,
			cudaMemcpyDeviceToHost),
		"cudaMemcpy(vel_y D->H) failed"
	);

	if (Constants::ENABLE_3D)
	{
		cuda_check(
			cudaMemcpy(vel_z,
				d_vel_z, sizeof(float) * N,
				cudaMemcpyDeviceToHost),
			"cudaMemcpy(vel_z D->H) failed"
		);
	}
}
