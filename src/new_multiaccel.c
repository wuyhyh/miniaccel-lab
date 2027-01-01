/******************************************************************************
 *
 * Name: new_multiaccel.c - Description
 * Created on 2026/12/31
 * Copyright (C) 2022 - 2026, wyh.
 *
 *****************************************************************************/

#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>

struct chip {
	int64_t accumulator;
};

static void device_reset(struct chip *device)
{
	device->accumulator = 0;
}

static void device_write(struct chip *device, const int32_t value)
{
	device->accumulator += value;
}

static int64_t device_read(struct chip *device)
{
	return device->accumulator;
}

struct compute_task {
	struct chip *device;
	int32_t *data;
	size_t count;
};

static int64_t compute_chip(struct chip *device, const int32_t *subdata,
			    size_t count)
{
	device_reset(device);
	for (size_t i = 0; i < count; i++)
		device_write(device, subdata[i]);
	return device_read(device);
}

enum { CHIP_COUNT = 3 };

int64_t accel_sum(const int32_t *data, size_t count)
{
	struct chip chips[CHIP_COUNT];
	size_t base = count / CHIP_COUNT;
	size_t extra = count % CHIP_COUNT;
	size_t offset = 0;
	size_t len = 0;
	int64_t total = 0;

	for (size_t i = 0; i < CHIP_COUNT; i++) {
		len = base + ((i < extra) ? 1 : 0);
		const int32_t *subdata = data + offset;
		total += compute_chip(&chips[i], subdata, len);
		offset += len;
	}

	return total;
}

int main()
{
	int32_t data[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
	int64_t result = accel_sum(data, 8);
	printf("%" PRId64 "\n", result);
	return 0;
}
