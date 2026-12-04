#!/usr/bin/env python3
"""Build 27.3 staging contracts; not runtime or campaign qualification."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
def scripts(map_name):
    return (ROOT / "data/maps" / map_name / "scripts.inc").read_text()
def map_data(map_name):
    return json.loads((ROOT / "data/maps" / map_name / "map.json").read_text())
def block(text, label):
    return text.split(label + "\n", 1)[1].split("\n\n", 1)[0]

gym = scripts("FortreeCity_Gym")
gate = block(gym, "FortreeCity_Gym_NeoNullPrerequisites:")
for flag in ("FLAG_BADGE06_GET", "FLAG_NEO_ARCHIVE_REPORTED",
             "FLAG_NEO_FORTREE_REPORT", "FLAG_NEO_LILYCOVE_REPORT"):
    assert "goto_if_unset " + flag + "," in gate, flag
# This is the current release hold; replace with earned-guard and reciprocal
# warp assertions when the public entrance is intentionally qualified.
assert all(w["dest_map"] == "MAP_FORTREE_CITY"
           for w in map_data("FortreeCity_Gym")["warp_events"])
b1 = scripts("FortreeNullBase_B1F")
door = block(b1, "FortreeNullBase_B1F_Gate::")
for flag in ("FLAG_NEO_NULL_B1F_BLUE", "FLAG_NEO_NULL_B1F_GREEN",
             "FLAG_NEO_NULL_B1F_KEY"):
    assert door.index("goto_if_unset " + flag) < door.index("setflag FLAG_NEO_NULL_B1F_DOOR")
assert door.index("goto_if_set FLAG_NEO_NULL_B1F_DOOR") < door.index("goto_if_unset FLAG_NEO_NULL_B1F_BLUE")
route = scripts("Route121")
assert "MAP_SCRIPT_ON_RESUME, Route121_NeoResume" in route
assert "We're to move out to MT. PYRE!" not in route
cleanup = block(route, "Route121_NeoRemoveAqua:")
for n in range(1, 4):
    assert f"removeobject LOCALID_ROUTE121_GRUNT_{n}" in cleanup
summit = map_data("MtPyre_Summit")
assert not summit["coord_events"]
assert len(summit["warp_events"]) == 3
assert len(summit["object_events"]) == 8
for o in summit["object_events"]:
    if o.get("local_id", "").startswith("LOCALID_MT_PYRE_SUMMIT_GRUNT_"):
        assert o["trainer_type"] == "TRAINER_TYPE_NONE"
mt = scripts("MtPyre_Summit")
assert "MAP_SCRIPT_ON_RESUME, MtPyre_Summit_NeoResume" in mt
for family in ("TeamAquaTrigger", "ArchieMaxieTrigger"):
    for i in range(3):
        entry = block(mt, f"MtPyre_Summit_EventScript_{family}{i}::")
        assert "goto MtPyre_Summit_NeoRetiredScene" in entry
        assert "giveitem" not in entry
print("PASS: Fortree release staging, B1F door prerequisites and retired eastern scenes (source only)")
