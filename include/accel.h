#ifndef MINIACCEL_ACCEL_H
#define MINIACCEL_ACCEL_H

#include <stddef.h>
#include <stdint.h>

/* Sum count elements. data may be NULL only when count is zero. */
int64_t accel_sum(const int32_t *data, size_t count);

#endif
