#!/usr/bin/env python3
"""Show the 40 main PERF-1 pages using the Mirror MIDI map and an active bridge."""
import argparse
import struct
import sys
import time
from pathlib import Path

import mido

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from bridge import PROFILE, unpack_seven


def latest_page(inputs):
    page = None
    for message in inputs.iter_pending():
        if (message.type == "sysex" and len(message.data) == 186
                and message.data[:3] == (*PROFILE, 0x46)):
            flags, = struct.unpack_from("<I", unpack_seven(message.data[3:]), 44)
            page = (flags >> 1) & 127
    return page


def wait_page(inputs, wanted=None):
    deadline = time.monotonic() + 3
    last = None
    while time.monotonic() < deadline:
        page = latest_page(inputs)
        if page is not None:
            last = page
            if wanted is None or page == wanted:
                return page
        time.sleep(0.01)
    raise RuntimeError(f"No confirmation for page {wanted} (last page: {last}). Check bridge.py and the MIDI map.")


def tour(inputs, output):
    def control(cc, value):
        output.send(mido.Message("control_change", channel=14, control=cc, value=value))

    def press(cc, duration=0.12):
        control(cc, 127)
        try:
            time.sleep(duration)
        finally:
            control(cc, 0)

    def show(page):
        wait_page(inputs, page)
        print(f"{page + 1:02d}/40", flush=True)
        start = last_seen = time.monotonic()
        while time.monotonic() - start < 3:
            current = latest_page(inputs)
            if current is not None:
                if current != page:
                    raise RuntimeError("The FM-1 changed pages during the tour.")
                last_seen = time.monotonic()
            if time.monotonic() - last_seen > 1.5:
                raise RuntimeError("Lost the FM-1 state stream.")
            time.sleep(0.01)

    initial = wait_page(inputs)
    if initial == 39:
        press(21)
        wait_page(inputs, 38)
    if initial != 0:
        time.sleep(0.55)
        press(21)
    show(0)
    for page in range(1, 37):
        control(20, 65)
        show(page)
    press(22, 0.6)
    show(37)
    press(21)
    wait_page(inputs, 0)
    time.sleep(0.55)
    press(21)
    show(38)
    press(21)
    time.sleep(0.1)
    press(21)
    show(39)
    press(21)
    wait_page(inputs, 38)
    time.sleep(0.55)
    press(21)
    wait_page(inputs, 0)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--midi", default="HYP-1 FM-1")
    args = parser.parse_args()
    try:
        with mido.open_input(args.midi) as inputs, mido.open_output(args.midi) as output:
            inputs._rt.ignore_types(sysex=False, timing=True, active_sense=True)
            tour(inputs, output)
    except (OSError, RuntimeError) as error:
        parser.exit(1, f"{error}\n")
    except KeyboardInterrupt:
        parser.exit(130)


if __name__ == "__main__":
    main()
