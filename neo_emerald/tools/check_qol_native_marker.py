#!/usr/bin/env python3
"""Static regression checks; not runtime qualification."""
import json
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
def read(path):
    return (ROOT / path).read_text()
petal = json.loads(read("data/maps/PetalburgCity/map.json"))
assert not any(o.get("script") == "NeoEast_NormanMemorial" for o in petal["object_events"])
assert sum(e.get("script") == "NeoEast_NormanMemorial" and (e["x"], e["y"]) == (12, 14) for e in petal["bg_events"]) == 1
layout = (ROOT / "data/layouts/PetalburgCity/map.bin").read_bytes()
assert len(layout) == 30 * 30 * 2
# Existing visible city sign has native metatile 3.
assert struct.unpack_from("<H", layout, (9 * 30 + 8) * 2)[0] & 0x3ff == 3
assert "map_script MAP_SCRIPT_ON_LOAD, PetalburgCity_NeoTributeTile" in read("data/maps/PetalburgCity/scripts.inc")
assert "setmetatile 12, 14, 0x403, FALSE" in read("data/maps/PetalburgCity/scripts.inc")
assert "goto_if_unset FLAG_BADGE06_GET, NeoEast_MemorialInscription" in read("data/scripts/neo_east_campaign.inc")
assert "case MAP_ROUTE120: region = 12;" in read("src/start_menu.c")
assert "case 12, NeoNav_StevenRoute120" in read("data/scripts/neo_field_log.inc")
print("PASS: native Petalburg marker and Route120 hint source contract; runtime verification still required")
