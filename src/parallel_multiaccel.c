/******************************************************************************
 *
 * Name: parallel_multiaccel.c - Description
 * Created on 2027/01/01
 * Copyright (C) 2022 - 2027, wyh.
 *
 *****************************************************************************/

#include <stdint.h>
#include <stdio.h>

struct chip {
	int64_t accumulator;
};

struct compute_task {
	struct chip *device;
	int32_t *data;
	size_t count;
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

int64_t accel_sum(const int32_t *data, size_t count)
{

}

int main ()
{

	return 0;
}
