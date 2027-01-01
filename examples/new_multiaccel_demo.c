#include "accel.h"

#include <inttypes.h>
#include <stdio.h>

int main(void)
{
	const int32_t data[] = { 1, 2, 3, 4, 5, 6, 7, 8 };
	int64_t result = accel_sum(data, sizeof data / sizeof data[0]);
	printf("%" PRId64 "\n", result);
	return 0;
}
