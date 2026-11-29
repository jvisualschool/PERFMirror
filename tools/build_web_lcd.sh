#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
"${ZIG:-zig}" cc -target wasm32-wasi -mexec-model=reactor -O2 -ffp-contract=off \
  -ffunction-sections -fdata-sections -Wl,--strip-all -Wl,-z,stack-size=262144 \
  -Ivendor/perf-1/firmware/src -IScreenMirror web-src/lcd.c \
  ScreenMirror/PerfDisplay.c ScreenMirror/PerfEngine.c -o web/assets/lcd.wasm
