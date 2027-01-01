#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for chips in 3 5; do
    "${CC:-cc}" -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Werror \
        -DCHIP_COUNT="$chips" -Iinclude \
        src/new_multiaccel.c tests/serial_cases.c -o "$tmp/test"
    "$tmp/test"
done
