/******************************************************************************
 *
 * Name: new_multiaccel.c - Description
 * Created on 2026/12/31
 * Copyright (C) 2022 - 2026, wyh.
 *
 *****************************************************************************/

#include "accel.h"

#ifndef CHIP_COUNT
#define CHIP_COUNT 3
#endif

#if CHIP_COUNT <= 0
#error "CHIP_COUNT must be greater than zero"
#endif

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

static int64_t device_read(const struct chip *device)
{
	return device->accumulator;
}

static int64_t compute_chip(struct chip *device, const int32_t *subdata,
			    const size_t count)
{
	device_reset(device);
	for (size_t i = 0; i < count; i++)
		device_write(device, subdata[i]);
	return device_read(device);
}

int64_t accel_sum(const int32_t *data, size_t count)
{
	if (count == 0)
		return 0;

	struct chip chips[CHIP_COUNT];
	/* Give every chip base elements; the first extra chips get one more. */
	size_t base = count / CHIP_COUNT;
	size_t extra = count % CHIP_COUNT;
	size_t offset = 0;
	int64_t total = 0;

	for (size_t i = 0; i < CHIP_COUNT; i++) {
		size_t len = base + ((i < extra) ? 1 : 0);
		const int32_t *subdata = data + offset;
		total += compute_chip(&chips[i], subdata, len);
		offset += len;
	}

	return total;
}
