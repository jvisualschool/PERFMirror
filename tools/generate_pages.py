#!/usr/bin/env python3
"""Generate the ESP32 page/knob tables from a PERF-1 v1.1.0 source checkout."""

import argparse
import json
import re
import sys
from pathlib import Path


def block(source, name):
    start = re.search(rf"\b{name}\[[^\]]+\](?:\[[^\]]+\])*\s*=\s*\{{", source).end()
    depth = 1
    for end in range(start, len(source)):
        depth += (source[end] == "{") - (source[end] == "}")
        if depth == 0:
            return source[start:end]
    raise ValueError(f"Unclosed table: {name}")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("perf", type=Path)
    args = parser.parse_args()
    perf = args.perf.resolve()
    sys.path.insert(0, str(perf / "tools"))
    from make_params import param_enum, strip_comments

    indices = param_enum()
    params = json.loads((perf / "build/params.json").read_text())["params"]
    source = strip_comments((perf / "firmware/src/app/ui.c").read_text())
    names = re.findall(r'"([^"]*)"', block(source, "VIEW_NAME"))
    knobs = re.findall(r"\{([^{}]+)\}", block(source, "VIEW_KNOB"))
    labels = [re.findall(r'"([^"]*)"', row) for row in re.findall(r"\{([^{}]+)\}", block(source, "KNOB_LABEL"))]
    assert len(names) == len(knobs) == len(labels) == 40
    aliases = {"K_GENRE": -2, "K_PLRT": indices["P_PL_RATE"], "K_DLRT": indices["P_DL_RATE"]}
    out = [
        "#pragma once",
        "// Generated from PERF-1 v1.1.0 via tools/generate_pages.py.",
        "struct Parameter { const char *const *names; uint8_t count; int16_t low, high; };",
        "struct Knob { const char *label; int16_t parameter; };",
        "struct Page { const char *name; Knob knobs[4]; };",
    ]
    for i, param in enumerate(params):
        if param.get("t"):
            out.append(f"constexpr const char *Values{i}[] = " + "{" + ", ".join(map(json.dumps, param["t"])) + "};")
    out.append("constexpr Parameter Parameters[] = {")
    for i, param in enumerate(params):
        names_count = len(param.get("t", []))
        values = f"Values{i}" if names_count else "nullptr"
        out.append(f'  {{{values}, {names_count}, {param["min"]}, {param["max"]}}},')
    out.append("};")
    out.append("constexpr Page Pages[] = {")
    for name, row, captions in zip(names, knobs, labels):
        slots = row.split(",")
        assert len(slots) == len(captions) == 4
        cells = [f"{{{json.dumps(caption)}, {indices.get(slot.strip(), aliases.get(slot.strip(), -1))}}}"
                 for slot, caption in zip(slots, captions)]
        out.append(f"  {{{json.dumps(name)}, {{{', '.join(cells)}}}}},")
    out.append("};")
    out.append(f'constexpr int ParameterCount = {len(params)}, PageCount = {len(labels)};')
    out.append("enum PerfParameter {")
    for key in ("PAD", "BASS", "ACID", "CM_LVL", "PULSE", "TEMPO", "ROOT", "MODE", "TUNE",
                "PL_SHAPE", "DL_SHAPE", "PL_DEPTH", "DL_DEPTH", "PE_ATK", "PE_HOLD", "PE_REL",
                "DE_ATK", "DE_DEC", "AC_CUT", "AC_RES", "DR_CUT", "DR_RES", "SWING", "THEME",
                "BRIGHT", "PATTERN", "ECHO", "REVERB", "MC_THR", "ML_CEIL"):
        out.append(f"  {key} = {indices['P_' + key]},")
    out.append("};")
    Path("ScreenMirror/Pages.h").write_text("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
