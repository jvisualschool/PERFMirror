#!/bin/zsh
set -eu
cd "${0:A:h}"
: "${ARDUINO_DATA:?Set ARDUINO_DATA to the Arduino directory containing packages/esp32.}"
library_home="${ARDUINO_USER:-$HOME/Documents/Arduino}"
mkdir -p .build/downloads
python3 - "$ARDUINO_DATA" "$library_home" > .build/arduino-cli.yaml <<'PY'
import json
import sys
from pathlib import Path
print(json.dumps({"directories": {"data": str(Path(sys.argv[1]).resolve()),
                                  "user": str(Path(sys.argv[2]).resolve()),
                                  "downloads": str(Path(".build/downloads").resolve())}}))
PY
python3 tools/stage.py
arduino-cli --config-file .build/arduino-cli.yaml compile \
  --fqbn 'esp32:esp32:esp32s3:FlashSize=16M,PartitionScheme=huge_app,PSRAM=opi,USBMode=hwcdc,CDCOnBoot=default' \
  --build-property "compiler.c.extra_flags=-ffp-contract=off" \
  --build-path .build/esp .build/source/ScreenMirror
