#!/bin/sh
# The lab baseline fixes CHIP_COUNT in the source. Vary it in temporary copies.
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for chips in 3 5; do
    sed -e "s/CHIP_COUNT = 3/CHIP_COUNT = $chips/" \
        -e '/^int main(/,$d' src/new_multiaccel.c > "$tmp/serial.c"
    echo "_Static_assert(CHIP_COUNT == $chips, \"unexpected chip count\");" >> "$tmp/serial.c"
    cat >> "$tmp/serial.c" <<'END'
#include <assert.h>

int main(void)
{
    int32_t data[1024] = {0};
    int64_t expected = 0;
    assert(accel_sum(data, 0) == 0);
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
END
    "${CC:-cc}" -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Werror \
        "$tmp/serial.c" -o "$tmp/test"
    "$tmp/test"
done
