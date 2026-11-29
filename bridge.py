#!/usr/bin/env python3
"""Forward read-only PERF-1 v1.1.0 state from CoreMIDI to the ESP32."""
import argparse
import binascii
import collections
import struct
import time
from pathlib import Path
import serial

PROFILE = (0x7D, 0x50)
STATE = struct.Struct("<5B40I176h")
ROOT = Path(__file__).resolve().parent


def packet(payload):
    crc = binascii.crc_hqx(payload, 0xffff)
    return b"@" + (payload + struct.pack("<H", crc)).hex().encode() + b"\n"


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


def genre_object(genre):
    return 0 if genre == 0 else genre + (4 if genre < 19 else 7)


class Records:
    """One outstanding flash read. A missing fragment retries the entire object."""
    def __init__(self):
        self.todo = collections.deque()
        self.current = None
        self.data = bytearray()
        self.last = 0

    def queue(self, *ids):
        for obj in ids:
            if obj not in self.todo and obj != self.current:
                self.todo.append(obj)

    def poll(self, now, send):
        if self.current is not None and now - self.last > 1.2:
            self.todo.append(self.current)
            self.current = None
        if self.current is None and self.todo:
            self.current = self.todo.popleft()
            self.data.clear()
            self.last = now
            send(0x42, 1, self.current)

    def receive(self, data, port, now):
        if len(data) < 4 or data[3] != self.current:
            return
        if data[2] == 0x44:
            if tuple(data[4:]) == (0x7e, 1):
                port.write(packet(bytes((ord("O"), self.current))))
                self.current = None
            return
        if len(data) < 11 or sum(data[3:]) & 127:
            return
        idx, total, size = (data[i] * 128 + data[i+1] for i in (4, 6, 8))
        if (idx*64 != len(self.data) or size != min(64, total-len(self.data)) or
                total > 3840 or len(data) != 11+2*size or any(v > 15 for v in data[10:-1])):
            return
        self.data.extend(data[k]*16 + data[k+1] for k in range(10, 10+2*size, 2))
        self.last = now
        if len(self.data) == total:
            port.write(packet(bytes((ord("O"), self.current)) + self.data))
            self.current = None


def smoke_test(port, on_frame=None):
    # Generated with the unmodified upstream host renderer. Each fixture is a complete state.
    with open(ROOT / "tests/reference.bin", "rb") as f:
        for i in range(120):
            case = f.read(STATE.size+2)
            checksum, = struct.unpack("<I", f.read(4))
            view = case[0]
            port.write(packet(b"T" + case))
            end = time.monotonic() + 3
            while time.monotonic() < end:
                line = port.readline().strip()
                if line.startswith(b"FRAME "):
                    expected = f"FRAME {view} {checksum:08x}".encode()
                    if line != expected:
                        raise RuntimeError(f"page {i}: got {line!r}, expected {expected!r}")
                    if on_frame:
                        on_frame(i, case, checksum)
                    else:
                        print(line.decode(), flush=True)
                    break
            else:
                raise RuntimeError(f"No ESP32 reply for page {i}")
        assert not f.read(1)


def reset_display(port):
    port.reset_input_buffer()
    end = time.monotonic() + 4
    while time.monotonic() < end:
        port.write(packet(b"R"))
        if port.readline().strip() == b"READY PERF1 2":
            return
    raise RuntimeError("ESP32 did not acknowledge the PERF-1 display protocol")


def mirror(port, endpoint):
    import mido
    with mido.open_input(endpoint) as inputs, mido.open_output(endpoint) as output:
        inputs._rt.ignore_types(sysex=False, timing=False, active_sense=True)

        def send(*body):
            output.send(mido.Message("sysex", data=(*PROFILE, *body)))

        records = Records()
        params = None
        staging = []
        stats = None
        piece_id = None
        last_status = last_dump = last_tel = last_flush = last_clk = 0
        tick = 0
        transport_aligned = False
        peak_step, peak_time = 0, 0
        events = bytearray()
        print(f"{endpoint} -> {port.port}", flush=True)
        try:
            while True:
                now = time.monotonic()
                if now - last_tel >= 2:
                    send(0x46, 1)
                    last_tel = now
                if now - last_dump >= 0.35:
                    send(0x50, 2)
                    last_dump = now
                records.poll(now, send)
                for msg in inputs.iter_pending():
                    if msg.type == "sysex":
                        data = msg.data
                        if data[:2] != PROFILE or len(data) < 3:
                            continue
                        if data[2] == 0x46 and len(data) == 186:
                            words = struct.unpack("<40I", unpack_seven(data[3:]))
                            genre, piece = words[20:22]
                            if genre >= 22 or piece >= 10 or ((words[11] >> 1) & 127) >= 40:
                                continue
                            # A new boot or USB reconnection invalidates a half-read parameter dump.
                            reconnect = now - last_status > 1.5 or (stats and words[1] < stats[1])
                            if reconnect:
                                reset_display(port)
                                records = Records()
                                records.queue(4, 2, 3, 23, 25)
                                piece_id = None
                                tick = 0
                                peak_time = 0
                                transport_aligned = False
                                events.clear()
                            if stats and stats[12] != words[12]:
                                records.queue(4, 2, 3, genre_object(genre), 23, 25)
                            if piece_id != (genre, piece):
                                records.queue(genre_object(genre))
                                params, staging, last_dump = None, [], 0
                                piece_id = genre, piece
                            stats, last_status = words, now
                        elif data[2] == 0x5a and len(data) == 186:
                            extra = struct.unpack("<40I", unpack_seven(data[3:]))
                            if extra[9]:
                                info = extra[10]
                                section = (info >> 17) & 3
                                port.write(packet(bytes((ord("D"), section))))
                                # This is the step at the heaviest render in the preceding 250 ms.
                                peak_step, peak_time = info & 15, now - 0.125
                                if not transport_aligned and params:
                                    tick = ((peak_step + round(0.125*params[5]/15)) % 16)*6
                                    transport_aligned = True
                        elif data[2] == 0x51 and len(data) >= 6:
                            idx, n = data[3]*128 + data[4], data[5]
                            if idx == 0:
                                staging = []
                            if idx != len(staging) or not n or idx+n > 176 or len(data) != 6+2*n:
                                staging = []
                                continue
                            staging.extend(data[k]*128 + data[k+1]-8192 for k in range(6, len(data), 2))
                            if len(staging) == 176:
                                params = tuple(staging)
                        elif data[2] in (0x43, 0x44):
                            records.receive(data, port, now)
                    elif msg.type == "control_change" and msg.control in (74,71,12,13,116):
                        port.write(packet(bytes((ord("C"), msg.channel, msg.control, msg.value))))
                    elif msg.type == "start":
                        transport_aligned = True
                        tick = 0
                        last_clk = now
                    elif msg.type == "clock":
                        tick = (tick+1) % 96
                        last_clk = now
                    elif msg.type in ("note_on", "note_off"):
                        events.extend((msg.channel, msg.note, msg.velocity if msg.type == "note_on" else 0,
                                       tick//6))
                if now - last_flush >= 0.06 and stats and params and now-last_status < 1.25:
                    elapsed = int(1000*(now-last_status))
                    estimated = list(stats)
                    estimated[1] = (stats[1] + elapsed) & 0xffffffff
                    view = stats[11] >> 1 & 127
                    playing = stats[11] & 1
                    step = tick//6
                    if playing and now-last_clk > 0.3:
                        step = (peak_step + round((now-peak_time)*params[5]/15)) % 16 if peak_time else tick//6
                    state = STATE.pack(view, *piece_id, playing, step, *estimated, *params)
                    port.write(packet(b"S"+state))
                    for start in range(0, len(events), 1024):
                        port.write(packet(b"N"+events[start:start+1024]))
                    events.clear()
                    last_flush = now
                if not stats or now-last_status >= 1.25:
                    events.clear()
                if port.in_waiting:
                    print(port.readline().decode(errors="replace").strip(), flush=True)
                time.sleep(0.003)
        finally:
            send(0x46, 0)


def main():
    cli = argparse.ArgumentParser()
    cli.add_argument("--port", default="/dev/cu.wchusbserial10")
    cli.add_argument("--midi", default="HYP-1 FM-1")
    cli.add_argument("--test", action="store_true")
    args = cli.parse_args()
    port = serial.Serial(port=None, baudrate=460800, timeout=0.25, write_timeout=1, exclusive=True)
    port.port = args.port
    port.dtr = port.rts = False
    with port:
        reset_display(port)
        if args.test:
            smoke_test(port)
        else:
            try:
                mirror(port, args.midi)
            except KeyboardInterrupt:
                pass


if __name__ == "__main__":
    main()
