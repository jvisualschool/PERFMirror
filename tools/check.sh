#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p .build tests
cc -O2 -ffp-contract=off -std=c11 -ffunction-sections -fdata-sections -Wl,-dead_strip \
   -Ivendor/perf-1/firmware/src -IScreenMirror tools/check_reference.c \
   ScreenMirror/PerfDisplay.c ScreenMirror/PerfEngine.c -o .build/check-reference
if [ "$#" -gt 0 ]; then
    src="$1"
    cc -O2 -ffp-contract=off -std=c11 -DEN_HOST -D_POSIX_C_SOURCE=200809L -DEN_VERSION='"1.1.0"' \
       -I"$src" -I"$src/firmware/src" -I"$src/build/gen" \
       tools/oracle.c tools/oracle_engine.c -o .build/oracle
    .build/oracle .build/upstream-reference.bin
    .build/check-reference .build/upstream-reference.bin
    cp .build/upstream-reference.bin tests/reference.bin
else
    .build/check-reference tests/reference.bin
fi
