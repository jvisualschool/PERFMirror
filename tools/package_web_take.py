"""Convert a timestamped FM-1 USB take to audio and rendering inputs for the web player."""
import argparse
import json
import struct
import subprocess
from pathlib import Path

import numpy as np


def unpack(data):
    packed = sum(x << (i * 7) for i, x in enumerate(data))
    return packed.to_bytes(160, "little")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("take", type=Path, help="audio.f32, stamps.tsv, records.json and events.tsv")
    parser.add_argument("assets", type=Path)
    options = parser.parse_args()
    take, assets = options.take, options.assets
    stamps = np.loadtxt(take / "stamps.tsv")
    if np.any(np.diff(stamps[:, 2]) != np.diff(stamps[:, 0])):
        raise ValueError("Discontinuous audio capture")
    events, clocks, diagnostics, kicks = [], [], [], []
    for line in (take / "events.tsv").read_text().splitlines():
        host, raw = line.split()
        msg = bytes.fromhex(raw)
        # Median kick onset measured from the instrument's USB audio relative to its MIDI.
        t = np.interp(float(host), stamps[:, 1], stamps[:, 0] / 44100) + .017
        if msg == b'\xf8':
            clocks.append(t)
        elif msg[:4] == bytes([240, 125, 80, 90]):
            words = struct.unpack("<40I", unpack(msg[4:-1]))
            if words[9]:
                diagnostics.append((t, words[10] & 15))
        elif msg[:2] == bytes([0x99, 36]) and msg[2]:
            kicks.append(t)
        events.append((t, msg))
    clocks = np.asarray(clocks)
    diag_ticks = np.searchsorted(clocks, [t-.125 for t, _ in diagnostics], side="right")
    diag_steps = [s for _, s in diagnostics]

    def phase_error(phase):
        distance = abs(((diag_ticks + phase) % 96) // 6 - diag_steps)
        return np.minimum(distance, 16-distance).mean()

    phase = min(range(96), key=phase_error)

    def step(t):
        # Clock and note messages from the same USB poll can arrive in either order.
        return int((np.searchsorted(clocks, t + .002, side="right") + phase) % 96 // 6)

    start = min((t for t in kicks if 3 < t < 9), key=lambda t: (min(step(t), 16-step(t)), t))
    start = round(start*44100) / 44100
    preroll = int(start*120)
    full = 120*120
    records = json.loads((take / "records.json").read_text())
    with (assets / "house-04.perf").open("wb") as stream:
        stream.write(struct.pack("<4sHHIB", b"PFM1", 120, preroll, full, len(records)))
        for key, value in records.items():
            data = bytes.fromhex(value)
            stream.write(struct.pack("<BH", int(key), len(data)) + data)
        pos = 0
        stats = params = last_stats = last_params = None
        stats_time = 0
        section = old_section = 0
        staging = []
        for tick in range(-preroll, full):
            t = start + tick/120
            notes = bytearray()
            while pos < len(events) and events[pos][0] <= t:
                ts, m = events[pos]
                pos += 1
                if m[:4] == bytes([240,125,80,70]):
                    stats = unpack(m[4:-1])
                    stats_time = ts
                elif m[:4] == bytes([240,125,80,90]):
                    w = struct.unpack("<40I", unpack(m[4:-1]))
                    if w[9]:
                        section = (w[10] >> 17) & 3
                elif m[:4] == bytes([240,125,80,81]):
                    idx, n = m[4]*128+m[5], m[6]
                    if idx == 0:
                        staging = []
                    if len(staging) == idx and len(m) == 8+2*n:
                        staging.extend(m[i]*128+m[i+1]-8192 for i in range(7,7+2*n,2))
                        if len(staging) == 176:
                            params = struct.pack("<176h", *staging)
                elif m[0] >> 4 in (8, 9):
                    notes.extend((m[0]&15, m[1], m[2] if m[0]>>4 == 9 else 0, step(ts)))
            if stats is None or params is None:
                if tick >= 0:
                    raise ValueError("Song state missing")
                stream.write(bytes(7))
                continue
            words = struct.unpack("<40I", stats)
            if (words[20], words[21], words[11]&1) != (2, 3, 1):
                raise ValueError("Unexpected song or transport")
            flags = int(stats != last_stats) | (int(params != last_params) << 1) | (int(section != old_section) << 2)
            ms = words[1] + round((t-stats_time)*1000)
            stream.write(struct.pack("<IBBB", ms, step(t), flags, len(notes)//4))
            if flags & 1: stream.write(stats)
            if flags & 2: stream.write(params)
            if flags & 4: stream.write(bytes([section]))
            stream.write(notes)
            last_stats, last_params, old_section = stats, params, section
    pcm = np.memmap(take / "audio.f32", dtype="<f4", mode="r").reshape(-1,2)
    lo = round(start*44100)
    hi = lo + 120*44100
    if hi > len(pcm): raise ValueError("Incomplete take")
    gain = 10**(-1.6/20) / np.max(np.abs(pcm[lo:hi]))
    filters = f"atrim=start_sample={lo}:end_sample={hi},asetpts=PTS-STARTPTS,volume={gain:.6f},afade=t=in:d=.008,afade=t=out:st=119.95:d=.05".replace("d=.", "d=0.")
    subprocess.run(["ffmpeg", "-nostdin", "-v", "error", "-y", "-f", "f32le", "-ar", "44100", "-ac", "2",
                    "-i", str(take / "audio.f32"), "-af", filters, "-c:a", "libmp3lame", "-b:a", "256k",
                    str(assets / "house-04.mp3")], check=True)


if __name__ == "__main__":
    main()
