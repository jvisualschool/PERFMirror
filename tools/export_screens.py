#!/usr/bin/env python3
"""Save all verified panel frames as individually named 480x480 PNGs in a ZIP."""
import argparse
import io
import re
import struct
import sys
import tempfile
import zipfile
from pathlib import Path

from PIL import Image
import serial

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from bridge import packet, reset_display, smoke_test


def catalog():
    text = (ROOT / "vendor/perf-1/firmware/src/app/ui.c").read_text()
    def strings(table):
        body = re.search(r"\b"+table+r"\[\w+\]\s*=\s*\{(.*?)\};", text, re.S)[1]
        return re.findall(r'"([^"]+)"', body)
    fx = re.search(r"\} FXP\[NFXP\] = \{(.*?)\n\};", text, re.S)[1]
    effects = re.findall(r'^\s*\{"([^"]+)"\s*,\s*(?:FX_\w+|\d+)\s*,', fx, re.M)
    groups = [
        ("01 Pages", strings("VIEW_NAME")),
        ("02 FX Banks", ["FX", "Beat FX", "Flex Beat", "DJ Snips"]),
        ("03 FX Editors", effects),
        ("04 Visualizers", strings("VZ_NAME")),
        ("05 Help", strings("BTN_LABEL")),
        ("06 Panel", ["Shift", "Mix", "Zoom K1", "Zoom K2", "Zoom K3", "Zoom K4",
                      "Remote Waiting", "Remote Connected", "Boot RedtailWorks", "Boot PERF-1",
                      "Screensaver"]),
    ]
    sizes = [len(names) for _, names in groups]
    if sizes != [40,4,41,10,14,11]:
        raise ValueError(f"Unexpected PERF-1 catalog: {sizes}")
    return [f"{folder}/{i:02} {name.replace('/', '-')}.png"
            for folder,names in groups for i,name in enumerate(names, 1)]


def read_exact(port, size):
    result = bytearray()
    while len(result) < size:
        chunk = port.read(size-len(result))
        if not chunk:
            raise TimeoutError("Incomplete ESP32 screenshot")
        result.extend(chunk)
    return bytes(result)


def capture(port, checksum):
    port.write(packet(b"I"))
    if port.readline().strip() != b"IMAGE 480 480 RGB565LE":
        raise RuntimeError("No ESP32 screenshot header")
    rows = []
    while len(rows) < 480:
        repeat, pairs = struct.unpack("<HH", read_exact(port,4))
        if not 1 <= repeat <= 480-len(rows) or not 1 <= pairs <= 480:
            raise ValueError("Bad panel row header")
        raw = read_exact(port,pairs*4)
        row = bytearray()
        for count,color in struct.iter_unpack("<HH",raw):
            if not 1 <= count <= (960-len(row))//2:
                raise ValueError("Bad panel run")
            row += struct.pack("<H",color)*count
        if len(row) != 960:
            raise ValueError("Truncated panel row")
        rows.extend([bytes(row)]*repeat)

    # Check all four physical pixels per source pixel, plus the official reference hash.
    h = 2166136261
    for y in range(0,480,2):
        if rows[y] != rows[y+1]:
            raise ValueError("Vertical scaling differs from reference")
        for a,b in struct.iter_unpack("<HH",rows[y]):
            if a != b:
                raise ValueError("Horizontal scaling differs from reference")
            h = ((h ^ a)*16777619) & 0xffffffff
    if h != checksum:
        raise ValueError(f"Captured pixels differ from original: {h:08x}")
    # Expand the original RGB565 levels using the upstream host's integer conversion.
    channels = [bytearray(),bytearray(),bytearray()]
    for color, in struct.iter_unpack("<H", b"".join(rows)):
        channels[0].append((color>>11)*255//31)
        channels[1].append(((color>>5)&63)*255//63)
        channels[2].append((color&31)*255//31)
    img = Image.merge("RGB", [Image.frombytes("L",(480,480),bytes(c)) for c in channels])
    out = io.BytesIO()
    img.save(out, format="PNG")
    return out.getvalue()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("zipfile", type=Path)
    parser.add_argument("--port", default="/dev/cu.wchusbserial10")
    args = parser.parse_args()
    names = catalog()
    destination = args.zipfile.resolve()
    if destination.exists():
        parser.error(f"Archive already exists: {destination}")
    port = serial.Serial(port=None, baudrate=460800, timeout=2, write_timeout=2, exclusive=True)
    port.port = args.port
    port.dtr = port.rts = False
    with tempfile.TemporaryDirectory(dir=destination.parent) as scratch:
        temp = Path(scratch)/"screens.zip"
        with port, zipfile.ZipFile(temp,"w") as archive:
            reset_display(port)
            def save(i, case, checksum):
                archive.writestr(names[i], capture(port, checksum))
                if (i+1)%10 == 0:
                    print(f"{i+1}/{len(names)}",flush=True)
            smoke_test(port,save)
        with zipfile.ZipFile(temp) as archive:
            if archive.namelist() != names or archive.testzip():
                raise RuntimeError("Archive verification failed")
        temp.rename(destination)
    print(destination, flush=True)


if __name__ == "__main__":
    main()
