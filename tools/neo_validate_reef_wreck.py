#!/usr/bin/env python3
"""Static native layout and passage audit. Does not qualify executable gameplay."""
import json
import pathlib
import re
import struct

ROOT = pathlib.Path(__file__).resolve().parents[1]
DATA = ROOT / "data"
layouts = {x["id"]: x for x in json.loads((DATA / "layouts/layouts.json").read_text())["layouts"]}

def load_map(name):
    m = json.loads((DATA / "maps" / name / "map.json").read_text())
    l = layouts[m["layout"]]
    raw = (ROOT / l["blockdata_filepath"]).read_bytes()
    assert len(raw) == l["width"] * l["height"] * 2, name
    def word(x, y):
        assert 0 <= x < l["width"] and 0 <= y < l["height"], (name, x, y)
        return struct.unpack_from("<H", raw, 2 * (y*l["width"]+x))[0]
    return m, word

def passage(name, trigger, arrival, trigger_word, arrival_word, label, destination):
    m, word = load_map(name)
    assert m["map_type"] == "MAP_TYPE_UNDERWATER"
    assert word(*trigger) == trigger_word
    assert word(*arrival) == arrival_word
    assert (arrival_word & 0xC00) == 0 and (arrival_word >> 12) == 3
    assert sum(abs(x-y) for x,y in zip(trigger,arrival)) == 1
    events = [e for e in m["bg_events"] if (e["x"],e["y"]) == trigger]
    assert len(events) == 1 and events[0]["script"] == label and events[0]["elevation"] == 3
    assert not any((w["x"],w["y"]) in (trigger,arrival) for w in m["warp_events"])
    script = (DATA / "maps" / name / "scripts.inc").read_text()
    block = script.split(label + "::",1)[1]
    for flag in ("FLAG_NEO_NULL_DEBRIEF_DONE", "FLAG_BADGE07_GET",
                 "FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED", "FLAG_NEO_DEEPWATER_CERTIFIED"):
        assert block.index("goto_if_unset " + flag + ",") < block.index("MSGBOX_YESNO") < block.index(destination)
    assert destination in block and "MSGBOX_YESNO" in block
    # Each denial must lead to a terminal path without any warp, and only
    # explicit YES may cross the passage (including unexpected menu results).
    entry = block.split("\n\n", 1)[0]
    prompt = entry.index("MSGBOX_YESNO")
    cancel = re.search(r"goto_if_ne VAR_RESULT, YES, (\w+)", entry)
    assert cancel and prompt < cancel.start() < entry.index(destination)
    for target in re.findall(r"goto_if_unset FLAG_\w+, (\w+)", entry) + [cancel.group(1)]:
        tail = script.split("\n" + target + ":\n", 1)[1].split("\n\tend", 1)[0]
        commands = [line.strip() for line in tail.splitlines() if line.startswith("\t")]
        assert commands and commands[-1] == "releaseall", (name, target, commands)
        assert all(command == "releaseall" or command.startswith("msgbox ") for command in commands), (name, target, commands)
    assert "\n\tlockall" in entry
    return m

reef = passage("Underwater_Route124", (30,31), (30,32), 0x3216, 0x3216,
               "Underwater_Route124_NeoWreckPassage", "warp MAP_ABANDONED_SHIP_UNDERWATER1, 3, 4")
wreck = passage("AbandonedShip_Underwater1", (3,3), (3,4), 0x32D3, 0x32C9,
                "AbandonedShip_Underwater1_NeoReefPassage", "warp MAP_UNDERWATER_ROUTE124, 30, 32")
surface, sw = load_map("Route124")
assert sw(30,31) == sw(30,32) == 0x114F
assert any(c["direction"]=="dive" and c["map"]==reef["id"] for c in surface["connections"])
assert any(c["direction"]=="emerge" and c["map"]==surface["id"] for c in reef["connections"])
assert [(w["x"],w["y"],w["dest_map"],w["dest_warp_id"]) for w in wreck["warp_events"]] == [
    (3,7,"MAP_ABANDONED_SHIP_UNDERWATER2","0"), (4,7,"MAP_ABANDONED_SHIP_UNDERWATER2","0")]
print("PASS: native reef/wreck passage coordinates, reciprocal surface connections, gating and original ship warp IDs")

# Independent optional encounter: original passage and exits are not reused.
wreck_map, ww = load_map("AbandonedShip_Underwater1")
cargo = [e for e in wreck_map["bg_events"] if (e["x"], e["y"]) == (4,5)]
assert len(cargo) == 1 and cargo[0]["script"] == "AbandonedShip_Underwater1_NeoAquaCargo"
assert cargo[0]["type"] == "sign" and cargo[0]["elevation"] == 3
assert (ww(4,4) & 0xC00) == 0 and (ww(4,4) >> 12) == 3
assert not any((w["x"],w["y"]) == (4,5) for w in wreck_map["warp_events"])
script = (DATA / "maps/AbandonedShip_Underwater1/scripts.inc").read_text()
entry = script.split("AbandonedShip_Underwater1_NeoAquaCargo::",1)[1].split("AbandonedShip_Underwater1_NeoAquaCargoExit:",1)[0]
for flag in ("FLAG_NEO_NULL_DEBRIEF_DONE", "FLAG_BADGE07_GET",
             "FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED", "FLAG_NEO_DEEPWATER_CERTIFIED"):
    assert entry.index("goto_if_unset " + flag + ",") < entry.index("MSGBOX_YESNO")
assert entry.index("MSGBOX_YESNO") < entry.index("goto_if_ne VAR_RESULT, YES, AbandonedShip_Underwater1_NeoAquaCargoExit") < entry.index("setwildbattle SPECIES_CRAWDAUNT, 42") < entry.index("dowildbattle")
assert not any(re.search(r"(?m)^\s*" + op + r"\b", entry) for op in ("setflag","clearflag","setvar","warp","trainerbattle","giveitem"))
assert script.split("AbandonedShip_Underwater1_NeoAquaCargoExit:\n",1)[1].startswith("\treleaseall\n\tend")
print("PASS: optional salvage encounter source contract; combat/retry/persistence require runtime")
