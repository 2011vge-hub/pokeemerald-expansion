#!/usr/bin/env python3
"""Check registered map layouts against the engine's padded field map capacity."""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
header = (ROOT / "include/fieldmap.h").read_text()
def decimal_define(name):
    match = re.search(r"^#define\s+" + re.escape(name) + r"\s+(\d+)\s*$", header, re.M)
    if not match:
        raise SystemExit(f"Cannot resolve {name} from fieldmap.h")
    return int(match[1])

capacity = decimal_define("MAX_MAP_DATA_SIZE")
offset = decimal_define("MAP_OFFSET")
# Keep the check in lockstep with the engine's padding formulas.
for expected in (r"^#define\s+MAP_OFFSET_W\s+\(MAP_OFFSET \* 2 \+ 1\)\s*$",
                 r"^#define\s+MAP_OFFSET_H\s+\(MAP_OFFSET \* 2\)\s*$"):
    if not re.search(expected, header, re.M):
        raise SystemExit("Field map padding formula changed; update the validator")
layouts = json.loads((ROOT / "data/layouts/layouts.json").read_text())["layouts"]
if not layouts:
    raise SystemExit("No registered map layouts")
sizes = []
errors = []
for layout in layouts:
    w, h = int(layout["width"]), int(layout["height"])
    cells = (w + 2 * offset + 1) * (h + 2 * offset)
    sizes.append((cells, layout["name"]))
    if w <= 0 or h <= 0 or cells > capacity:
        errors.append(f'{layout["name"]}: {w}x{h}, padded cells {cells}/{capacity}')
for cells, name in sorted(sizes, reverse=True)[:10]:
    print(f"{name}: {cells}/{capacity}")
print(f"Checked {len(layouts)} registered layouts; {len(errors)} violations")
if errors:
    raise SystemExit("\n".join(errors))
