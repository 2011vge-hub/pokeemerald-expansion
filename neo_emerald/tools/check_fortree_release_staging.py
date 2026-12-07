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
# Eight-gate puzzle retained by explicit user approval. No shared TEMP writes
# in the new entrance script.
assert "special RotatingGate_InitPuzzle" in gym
assert "special RotatingGate_InitPuzzleAndGraphics" in gym
for n in (1, 2):
    flag = f"FLAG_NEO_NULL_ENTRY_GUARD{n}"
    trainer = f"TRAINER_NEO_NULL_ENTRY_GUARD{n}"
    encounter = block(gym, f"FortreeCity_Gym_NeoNullGuard{n}::")
    victory = block(gym, f"FortreeCity_Gym_NeoGuard{n}Victory:")
    assert encounter.index("call FortreeCity_Gym_NeoNullPrerequisites") < encounter.index("cleartrainerflag " + trainer) < encounter.index("trainerbattle ")
    assert victory.index("goto_if_not_defeated " + trainer) < victory.index("setflag " + flag)
    assert map_data("FortreeCity_Gym")["object_events"][n-1]["flag"] == flag
    assert "VAR_TEMP_" not in encounter + victory
hatch = block(gym, "FortreeCity_Gym_NeoHatch::")
assert all("goto_if_unset FLAG_NEO_NULL_ENTRY_GUARD" + str(n) in hatch for n in (1, 2))
assert "warp " not in hatch
assert "setmetatile 15, 2, 0x250, TRUE" in gym
assert len((ROOT / "data/tilesets/secondary/fortree_gym/metatiles.bin").read_bytes()) == 82 * 16
assert len((ROOT / "data/tilesets/secondary/fortree_gym/metatile_attributes.bin").read_bytes()) == 82 * 2
# Staged physical pair; release remains explicitly false.
warps = map_data("FortreeCity_Gym")["warp_events"]
assert len(warps) == 3
assert all(w["dest_map"] == "MAP_FORTREE_CITY" for w in warps[:2])
assert warps[2] == dict(x=15, y=2, elevation=0, dest_map="MAP_FORTREE_NULL_BASE_B1F", dest_warp_id="0")
assert map_data("FortreeNullBase_B1F")["warp_events"][0]["dest_warp_id"] == "2"
assert "#define NEO_FORTREE_DESCENT_RELEASED FALSE" in (ROOT / "include/constants/neo_ranger.h").read_text()
control = (ROOT / "src/field_control_avatar.c").read_text()
assert "LAYOUT_FORTREE_CITY_GYM && i == 2" in control
assert "LAYOUT_FORTREE_NULL_BASE_B1F && warpEventId == 0" in control
assert "setmetatile 15, 2, 0x251, FALSE" in gym
attrs = (ROOT / "data/tilesets/secondary/fortree_gym/metatile_attributes.bin").read_bytes()
assert int.from_bytes(attrs[-2:], "little") == 0x1061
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
opponents = (ROOT / "include/constants/opponents.h").read_text()
if "TRAINER_NEO_VESTA_MT_PYRE" in opponents:
    assert len(summit["object_events"]) == 13
    c17 = summit["object_events"][11:]
    assert [(o["local_id"], o["graphics_id"]) for o in c17] == [
        ("LOCALID_NEO_PYRE_VESTA", "OBJ_EVENT_GFX_NEO_VESTA"),
        ("LOCALID_NEO_PYRE_CASPIAN", "OBJ_EVENT_GFX_NEO_CASPIAN"),
    ]
    assert all(o["script"] == "MtPyre_Summit_NeoC17Encounter" and o["flag"] == "FLAG_TEMP_2"
               and o["trainer_type"] == "TRAINER_TYPE_NONE" for o in c17)
else:
    assert len(summit["object_events"]) == 11
phoebe = summit["object_events"][8]
assert phoebe["local_id"] == "LOCALID_NEO_MT_PYRE_PHOEBE"
assert phoebe["graphics_id"] == "OBJ_EVENT_GFX_PHOEBE"
assert phoebe["script"] == "MtPyre_Summit_NeoPhoebe"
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

# Scope: source contracts only; do not interpret this as native traversal or earned combat.
assert "goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, MtPyre_Summit_NeoPhoebeInvestigation" in mt
assert "setflag" not in block(mt, "MtPyre_Summit_NeoPhoebe::")
nav = (ROOT / "data/scripts/neo_field_log.inc").read_text()
menus = (ROOT / "src/data/script_menu.h").read_text()
start = (ROOT / "src/start_menu.c").read_text()
for menu in ("HOME", "COMMS_NESSA", "COMMS_VERN", "TIPS"):
    assert "MULTI_NEO_NAV_" + menu in menus
    assert "MULTI_NEO_NAV_" + menu in nav
panel = (ROOT / "src/script_menu.c").read_text()
assert "DrawNeoNavPanel" in panel and "InitMenuNormal(windowId, FONT_NORMAL, 3, 33" in panel
assert "VarGet(VAR_NEO_RANGER_RANK)" in panel and "VarGet(VAR_NEO_RANGER_MISSIONS)" in panel
assert "case MAP_FORTREE_CITY_GYM: region = 16;" in start
assert "case 1, NeoNav_Comms" in nav
assert "case 2, NeoNav_Tips" in nav
assert "goto_if_eq VAR_RESULT, MALE, NeoNav_CommsNessa" in nav
assert "goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, NeoNav_NoSignal" in nav
status = nav.split("NeoNav_NullStatus:\n", 1)[1]
for command in ("setflag ", "clearflag ", "cleartrainerflag ", "giveitem ", "setvar ", "warp "):
    assert "\n\t" + command not in status, command
for number in (1, 2, 3):
    assert f"case MAP_FORTREE_NULL_BASE_B{number}F: region = {12 + number};" in start
for n in range(1, 6):
    name = f"LilycoveCity_DepartmentStore_{n}F"
    m = map_data(name)
    directory = [e for e in m["bg_events"] if (e["x"], e["y"]) == (2, 2)]
    assert len(directory) == 1 and directory[0]["type"] == "sign"
    assert directory[0]["script"] + "::" in scripts(name)
    assert m["show_map_name"]
    assert not any((w["x"], w["y"]) == (2, 2) for w in m["warp_events"])
    native = (ROOT / f"data/layouts/{name}/map.bin").read_bytes()
    assert len(native) == 18 * 8 * 2
    assert int.from_bytes(native[2*(3*18+2):2*(3*18+2)+2], "little") & 0xc00 == 0
print("PASS: staged Nav submenus, read-only Null objectives, Phoebe and lift-side store directories (source only)")

# Candidate guard slots only. Report exact symbolic references in the checked-out
# production tree; this is not authorization to reuse the trainer defeat flags.
import re
for symbol in ("TRAINER_GRUNT_MT_PYRE_1", "TRAINER_GRUNT_MT_PYRE_2"):
    needle = re.compile(r"\b" + symbol + r"\b")
    refs = []
    for directory in ("data", "include", "src", "test"):
        for file in (ROOT / directory).rglob("*"):
            if not file.is_file() or file.suffix not in (".inc", ".s", ".h", ".c", ".json", ".party"):
                continue
            for number, line in enumerate(file.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
                if needle.search(line):
                    refs.append(f"{file.relative_to(ROOT)}:{number}")
    print(f"Candidate {symbol}: {', '.join(refs) or 'no symbolic references'}; stale-save and indirect-ID audit still required")

# Native bell assets are staged only: no premature quest or map activation.
from hashlib import sha1
bell_dir = ROOT / "data/tilesets/secondary/pacifidlog"
bell_metatiles = (bell_dir / "metatiles.bin").read_bytes()
attrs = (bell_dir / "metatile_attributes.bin").read_bytes()
assert len(bell_metatiles) == 205 * 16 and len(attrs) == 205 * 2
assert sha1(b"blob 3248\0" + bell_metatiles[:3248]).hexdigest() == "f89ed3d808f2ca0a8b92ae947a45de95fb7309f6"
assert sha1(b"blob 406\0" + attrs[:406]).hexdigest() == "ab0dd0712665e7ef5a91ecbc682aeca8b75e0254"
assert [int.from_bytes(bell_metatiles[i:i+2], "little") & 1023 for i in list(range(3248+8,3248+16,2))+list(range(3248+24,3248+32,2))] == list(range(1016,1024))
print("PASS: native staged Water Bell metatiles and original metatile prefix integrity")

# The next chapter remains staged; no synthetic completion flag or ritual credit.
scene = block(mt, "MtPyre_Summit_NeoPhoebeInvestigation:")
assert mt.count("setflag FLAG_NEO_PYRE_INVESTIGATION_COMPLETE") == 1
assert scene.index("msgbox MtPyre_Summit_NeoAgentMagmaText") < scene.index("msgbox MtPyre_Summit_NeoAgentAquaText") < scene.index("msgbox MtPyre_Summit_NeoPhoebeSkyText") < scene.index("setflag FLAG_NEO_PYRE_INVESTIGATION_COMPLETE")
assert "trainerbattle" not in scene and "giveitem" not in scene
for actor, gfx in zip(summit["object_events"][9:], ("OBJ_EVENT_GFX_MAGMA_MEMBER_M", "OBJ_EVENT_GFX_AQUA_MEMBER_M")):
    assert actor["graphics_id"] == gfx and actor["flag"] == "FLAG_TEMP_1"
    assert actor["trainer_type"] == "TRAINER_TYPE_NONE"
    assert actor["script"] == "MtPyre_Summit_NeoAgent"
if "MtPyre_Summit_NeoCheckShowAgents:" in mt:
    assert "call_if_unset FLAG_NEO_SKY_BELL_TAKEN, MtPyre_Summit_NeoCheckShowAgents" in mt
    assert "goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE" in block(mt, "MtPyre_Summit_NeoCheckShowAgents:")
    assert "goto_if_set FLAG_NEO_SKY_BELL_TAKEN, MtPyre_Summit_NeoHideAgents" in mt
else:
    assert "call_if_set FLAG_NEO_NULL_DEBRIEF_DONE, MtPyre_Summit_NeoShowAgentsFlag" in mt
assert "goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, MtPyre_Summit_NeoResumeAgents" in mt
assert "goto_if_set FLAG_NEO_PYRE_INVESTIGATION_COMPLETE, MtPyre_Summit_NeoPhoebeAfterInvestigation" in mt
outside = scripts("SkyPillar_Outside")
assert "goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, SkyPillar_Outside_NeoKeepClosed" in outside
assert "goto_if_unset FLAG_NEO_PYRE_INVESTIGATION_COMPLETE, SkyPillar_Outside_NeoKeepClosed" in outside
assert "sRankNames" in panel and "RANGER_RANK_ROOKIE" in panel
print("PASS: staged Sky Pillar clearance and named rank display (source only)")

# Clean floors retain their original native warp indices.
for n in range(1, 6):
    name = f"SkyPillar_{n}F"
    m = map_data(name)
    assert m["layout"] == f"LAYOUT_SKY_PILLAR_{n}F_CLEAN"
    layout = (ROOT / f"data/layouts/{name}_Clean/map.bin").read_bytes()
    assert len(layout) == 14 * 14 * 2
    cells = [int.from_bytes(layout[i:i+2], "little") for i in range(0, len(layout), 2)]
    def passable(x, y):
        return 0 <= x < 14 and 0 <= y < 14 and not cells[y*14+x] & 0xc00
    warps = [(w["x"], w["y"]) for w in m["warp_events"]]
    assert all(passable(*p) for p in warps), (name, warps)
    seen = {warps[0]}
    todo = list(seen)
    while todo:
        x,y = todo.pop()
        for q in ((x-1,y),(x+1,y),(x,y-1),(x,y+1)):
            if q not in seen and passable(*q):
                seen.add(q)
                todo.append(q)
    assert all(p in seen for p in warps), (name, warps)
    if n in (2,4):
        assert "MAP_SCRIPT_ON_FRAME_TABLE, CaveHole_CheckFallDownHole" not in scripts(name)
        assert f"MAP_SCRIPT_ON_RESUME, {name}_SetHoleWarp" not in scripts(name)
print("PASS: Sky Pillar clean floor collision reachability (source only)")
