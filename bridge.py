#!/usr/bin/env python3
"""Bridge PERF-1 v1.1.0 MIDI state to the ESP32 demonstration."""

import argparse
import struct
import time
from pathlib import Path

import serial

PROFILE = (0x7D, 0x50)
TELEMETRY = (*PROFILE, 0x46)
DUMP = (*PROFILE, 0x50, 0x02)
PARAMETERS = (5, 71, 72, 6, 7, 8, 10, 84, 40, 99, 85)
PARAMETER_COUNT = 176
PAGE_COUNT = 40
NOTE_LANES = {0: 5, 1: 7, 2: 4, 3: 6}
DRUM_LANES = {36: 0, 38: 1, 39: 1, 42: 2, 46: 2}


def unpack_seven(data):
    bits = count = 0
    result = bytearray()
    for value in data:
        bits |= value << count
        count += 7
        if count >= 8:
            result.append(bits & 255)
            count -= 8
            bits >>= 8
    return result


def state_message(status, parameters, view, step):
    fields = [view, status[20], status[21], status[11] & 1, step]
    return ("S " + " ".join(map(str, fields + [parameters[i] for i in PARAMETERS])) + "\n").encode()


def parameter_messages(parameters):
    return b"".join(
        ("P " + " ".join(map(str, [start] + parameters[start:start + 16])) + "\n").encode()
        for start in range(0, len(parameters), 16)
    )


def setlist_fragment(data, chunks):
    if len(data) < 11 or data[:4] != (*PROFILE, 0x43, 4):
        return None
    part, total, count = (data[4] << 7) | data[5], (data[6] << 7) | data[7], (data[8] << 7) | data[9]
    if len(data) != 11 + 2 * count or any(i > 15 for i in data[10:-1]) or sum(data[3:]) % 128:
        return None
    if part == 0:
        chunks.clear()
    if part != len(chunks) // 64 or total > 100:
        return None
    chunks.extend((data[i] << 4) | data[i + 1] for i in range(10, len(data) - 1, 2))
    if total == 0:
        return bytes(16)
    if len(chunks) == total and total >= 28 and chunks.startswith(b"PMGL"):
        return bytes(chunks[12:28])
    return None


def open_display(path):
    port = serial.Serial(port=None, baudrate=115200, timeout=0.04, write_timeout=0.5, exclusive=True)
    port.port = path
    port.dtr = False
    port.rts = False
    port.open()
    return port


def mirror(port, endpoint):
    import mido

    parameters = []
    published = []
    pending = {}
    setlist_data = bytearray()
    setlist = None
    status = None
    view = ticks = 0
    last_status = last_telemetry = last_dump = last_flush = last_setlist = 0
    events = []
    print(f"PERF-1 {endpoint} -> {port.port}", flush=True)
    with mido.open_input(endpoint) as inputs, mido.open_output(endpoint) as output:
        inputs._rt.ignore_types(sysex=False, timing=False, active_sense=True)
        try:
            while True:
                now = time.monotonic()
                if now - last_telemetry >= 2:
                    output.send(mido.Message("sysex", data=(*TELEMETRY, 1)))
                    last_telemetry = now
                if now - last_dump >= 0.45:
                    output.send(mido.Message("sysex", data=DUMP))
                    last_dump = now
                if view == 34 and now - last_setlist >= 1.2:
                    output.send(mido.Message("sysex", data=(*PROFILE, 0x42, 0x01, 4)))
                    last_setlist = now
                for msg in inputs.iter_pending():
                    if msg.type == "sysex":
                        data = msg.data
                        if data[:3] == TELEMETRY:
                            raw = unpack_seven(data[3:])
                            if len(raw) >= 22 * 4:
                                status = struct.unpack_from("<22I", raw)
                                last_status = now
                                page = (status[11] >> 1) & 127
                                if 0 <= page < PAGE_COUNT:
                                    view = page
                        elif data[:3] == (*PROFILE, 0x51) and len(data) >= 6:
                            idx = (data[3] << 7) | data[4]
                            count = data[5]
                            if len(data) != 6 + count * 2:
                                continue
                            if idx == 0:
                                pending.clear()
                            for offset in range(count):
                                p = 6 + offset * 2
                                pending[idx + offset] = ((data[p] << 7) | data[p + 1]) - 8192
                            if all(param in pending for param in range(PARAMETER_COUNT)):
                                parameters = [pending[param] for param in range(PARAMETER_COUNT)]
                        elif data[:4] == (*PROFILE, 0x43, 4):
                            setlist = setlist_fragment(data, setlist_data)
                    elif msg.type == "clock":
                        ticks = (ticks + 1) % 96
                    elif msg.type == "start":
                        ticks = 0
                    elif msg.type in ("note_on", "note_off"):
                        lane = DRUM_LANES.get(msg.note, 3) if msg.channel == 9 else NOTE_LANES.get(msg.channel)
                        if lane is not None:
                            velocity = msg.velocity if msg.type == "note_on" else 0
                            events.append(f"N {lane} {msg.note} {velocity} {ticks // 6}\n")
                if now - last_flush >= 0.10:
                    if status and parameters and now - last_status < 1:
                        port.write(state_message(status, parameters, view, ticks // 6))
                        if parameters != published:
                            port.write(parameter_messages(parameters))
                            published = parameters
                        if setlist is not None:
                            port.write(("L " + " ".join(map(str, setlist)) + "\n").encode())
                            setlist = None
                        if events:
                            port.write("".join(events).encode())
                    else:
                        published = []
                    events.clear()
                    last_flush = now
                if port.in_waiting:
                    print(port.readline().decode(errors="replace").rstrip(), flush=True)
                time.sleep(0.008)
        finally:
            output.send(mido.Message("sysex", data=(*TELEMETRY, 0)))


def smoke_test(port):
    status = [0] * 22
    status[11] = 1
    status[20], status[21] = 12, 6
    params = [44] * PARAMETER_COUNT
    for index, value in zip(PARAMETERS, (118, 9, 5, 42, 62, 46, 1, 1, 4, 3, 8)):
        params[index] = value
    port.write(parameter_messages(params))
    port.write(b"L 121 129 137 140 0 0 0 0 0 0 0 0 0 0 0 0\n")
    fingerprints = set()
    for view in range(PAGE_COUNT):
        port.write(state_message(status, params, view, 5))
        port.write(b"N 0 36 104 5\nN 4 45 86 5\nN 5 69 75 5\n?\n")
        deadline = time.monotonic() + 3
        while time.monotonic() < deadline:
            answer = port.readline().strip()
            if answer.startswith(b"STATUS "):
                *fields, pixels = answer.split()
                assert b" ".join(fields) == f"STATUS LIVE {view} 12 6 118 1".encode(), answer
                assert pixels not in fingerprints, (view, pixels)
                fingerprints.add(pixels)
                print(answer.decode(), flush=True)
                break
        else:
            raise RuntimeError(f"The display did not confirm page {view}")
    print(f"{len(fingerprints)} rendered pages confirmed.", flush=True)


def main():
    cli = argparse.ArgumentParser()
    cli.add_argument("--port", default="/dev/cu.wchusbserial10")
    cli.add_argument("--midi", default="HYP-1 FM-1")
    cli.add_argument("--test", action="store_true", help="Test the 40 PERF-1 pages on the ESP32")
    args = cli.parse_args()
    if not Path(args.port).exists():
        cli.error(f"ESP32 serial port is absent: {args.port}")
    with open_display(args.port) as port:
        if args.test:
            smoke_test(port)
        else:
            try:
                mirror(port, args.midi)
            except KeyboardInterrupt:
                pass


if __name__ == "__main__":
    main()
