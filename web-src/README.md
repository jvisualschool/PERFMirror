# PERF-1 Mirror LCD renderer

The included WebAssembly module is built from the same C renderer as the ESP32 display and runs in the browser. PERF-1 v1.1.0 is by deamonSLINKY, based on HYP-1 by RedtailWorks, AMB-1 by Charles Vestal and Felucca by Hügelton Instruments. See vendor/perf-1/LICENSING.md and vendor/perf-1/LICENSE. The web rendering adapters are distributed under GPL-3.0-only.

Build from the repository root with Zig 0.14.1 and Node.js:

```sh
sh tools/build_web_lcd.sh
node tools/web_checkpoints.mjs
```

The .perf performance file is the recorded input. The MP3 is stereo audio from the physical FM-1. The renderer can seek without checkpoints by replaying input events. Checkpoints shorten the work needed for a seek. Both SVGs refer to the same paths, generated from current LCD colors. The master clock is audio.currentTime. The renderer processes performance events at 120 Hz, preserving the original visualizer simulation's 30 Hz cadence.
