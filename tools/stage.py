"""Arduino copies a sketch before preprocessing. Resolve external unity includes in that copy."""
from pathlib import Path
import re
import shutil
root = Path(__file__).resolve().parents[1]
target = root / ".build/source/ScreenMirror"
target.mkdir(parents=True, exist_ok=True)
vendor = root / "vendor/perf-1/firmware/src"
for path in (root / "ScreenMirror").iterdir():
    if path.suffix not in {".ino", ".c", ".h"}:
        continue
    dest = target / path.name
    if path.suffix != ".c":
        shutil.copyfile(path, dest)
        continue
    def resolve(match):
        source = vendor / match[1]
        return f'#include "{source}"' if source.is_file() else match[0]
    dest.write_text(re.sub(r'^#include "([^"]+)"', resolve, path.read_text(), flags=re.M))
