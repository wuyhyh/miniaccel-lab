#include "accel.h"

#include <assert.h>
#include <stdio.h>

#ifndef CHIP_COUNT
#error "Compile tests with -DCHIP_COUNT=<positive integer>"
#endif

int main(void)
{
	int32_t data[1024] = { 0 };
	int64_t expected = 0;
	assert(accel_sum(NULL, 0) == 0);
	for (size_t i = 0; i < 1024; i++) {
		data[i] = (int32_t)(i + 1);
		expected += data[i];
		assert(accel_sum(data, i + 1) == expected);
	}

	expected = 0;
	for (size_t i = 0; i < 1024; i++) {
		data[i] = i % 3 == 0 ? INT32_MIN : INT32_MAX;
		expected += data[i];
		assert(accel_sum(data, i + 1) == expected);
	}

	printf("PASS  chips=%d  length=0..1024\n", CHIP_COUNT);
	return 0;
}
