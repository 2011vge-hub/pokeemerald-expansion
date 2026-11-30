#!/usr/bin/env python3
"""Read-only dependency inventory. No file deletion or map ID renumbering."""
import json
import re
import subprocess
from pathlib import Path
from collections import Counter
from struct import iter_unpack

ROOT = Path(__file__).resolve().parents[2]
files = subprocess.check_output(["git", "ls-files", "-z"], cwd=ROOT).decode().split("\0")
files = [f for f in files if f]
layouts = json.loads((ROOT / "data/layouts/layouts.json").read_text())["layouts"]
maps = {}
for f in files:
    if f.startswith("data/maps/") and f.endswith("/map.json"):
        j = json.loads((ROOT / f).read_text())
        maps[j["id"]] = (f, j)
patterns = {
    "truck_opening": r"\bMAP_INSIDE_OF_TRUCK\b|\bLAYOUT_INSIDE_OF_TRUCK\b|InsideOfTruck|inside_of_truck|STEP_CB_TRUCK|LOCALID_TRUCK_|OBJ_EVENT_GFX_MOVING_BOX",
    "littleroot_intro": r"VAR_LITTLEROOT_INTRO_STATE|LittlerootTown_EventScript_(StepOffTruck|GoInsideWithMom)|PlayersHouse_2F_EventScript_BlockStairsUntilClockIsSet",
    "littleroot_houses": r"MAP_LITTLEROOT_TOWN_(BRENDANS|MAYS)_HOUSE|LAYOUT_LITTLEROOT_TOWN_(BRENDANS|MAYS)_HOUSE|HEAL_LOCATION_LITTLEROOT_TOWN_(BRENDANS|MAYS)_HOUSE|PlayersHouse_[12]F_",
    "littleroot_lab": r"MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB|LAYOUT_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB|NeoArchive_|ProfBirch_EventScript_UpdateLocation",
    "dewford_surface": r"\bMAP_DEWFORD_TOWN\b|\bLAYOUT_DEWFORD_TOWN\b|DewfordTown_EventScript_|LOCALID_DEWFORD_|gTileset_Dewford\b",
    "dewford_legacy_interiors": r"MAP_DEWFORD_TOWN_(HALL|HOUSE[12])|DewfordTown_(Hall|House[12])|TrendyPhrase|DewfordHall|FLAG_RECEIVED_SILK_SCARF",
    "dewford_underground": r"MAP_GRANITE_CAVE|DewfordUnderground|DewfordTrail|DewfordTown_Neo|MAP_DEWFORD_TOWN_GYM|MAP_DEWFORD_TOWN_POKEMON_CENTER",
    "old_mossdeep_layout": r"\bLAYOUT_MOSSDEEP_CITY\b|\bMossdeepCity_Layout\b|data/layouts/MossdeepCity/",
    "retired_mossdeep_gym": r"\bMAP_MOSSDEEP_CITY_GYM\b|\bLAYOUT_MOSSDEEP_CITY_GYM\b|MossdeepCity_Gym|MossdeepGym|mossdeep_gym|warpmossdeepgym",
    "older_relicrest_asset": r"relicrest_central|RelicrestCentral|RELICREST_CENTRAL",
    "rustboro_apartments": r"MAP_RUSTBORO_CITY_FLAT[12]_|LAYOUT_RUSTBORO_CITY_FLAT[12]_|RustboroCity_Flat[12]_",
    "game_corners": r"MAP_(MOSSDEEP|MAUVILLE)_CITY_GAME_CORNER|LAYOUT_(MOSSDEEP|MAUVILLE)_CITY_GAME_CORNER",
}
compiled = {k: re.compile(p, re.I) for k,p in patterns.items()}
hits = {k: {} for k in patterns}
suffixes = {".c", ".h", ".s", ".S", ".inc", ".json", ".mk", ".ld", ".txt", ".py", ".yml", ".yaml"}
for f in files:
    if f.startswith(("neo_emerald/", ".github/", "docs/", "test/")):
        continue
    p = ROOT / f
    if p.suffix not in suffixes and p.name != "Makefile":
        continue
    try:
        lines = p.read_text().splitlines()
    except (UnicodeDecodeError, OSError):
        continue
    for k, pattern in compiled.items():
        match = [(i, line.strip()[:200]) for i,line in enumerate(lines,1) if pattern.search(line)]
        if match:
            hits[k][f] = match
users = Counter(t for l in layouts for t in (l["primary_tileset"], l["secondary_tileset"]))
layout_users = Counter(j["layout"] for _,j in maps.values())
incoming = {}
for target in ["MAP_INSIDE_OF_TRUCK","MAP_LITTLEROOT_TOWN","MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F","MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F","MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB","MAP_MOSSDEEP_CITY_GYM","MAP_DEWFORD_TOWN","MAP_DEWFORD_TOWN_HALL","MAP_DEWFORD_TOWN_HOUSE1","MAP_DEWFORD_TOWN_HOUSE2","MAP_GRANITE_CAVE_1F","MAP_DEWFORD_TOWN_POKEMON_CENTER_1F","MAP_DEWFORD_TOWN_GYM","MAP_RUSTBORO_CITY_FLAT1_1F","MAP_RUSTBORO_CITY_FLAT2_1F","MAP_MAUVILLE_CITY_GAME_CORNER","MAP_MOSSDEEP_CITY_GAME_CORNER_1F"]:
    incoming[target] = [(mid, i) for mid,(_,j) in maps.items() for i,w in enumerate(j.get("warp_events") or []) if w.get("dest_map")==target]
selected = []
for l in layouts:
    if l["name"] in ["MossdeepCity_Layout","MossdeepCity_Storm_Layout","MossdeepCity_Gym_Layout","Relicrest_Layout","MauvilleCity_Layout"] or l["name"].startswith(("NeoRustboroUniversity","LittlerootTown","InsideOfTruck","DewfordTown","GraniteCave")):
        ids = set()
        for k in ["blockdata_filepath","border_filepath"]:
            data = (ROOT / l[k]).read_bytes()
            ids.update(v[0] & 0x3ff for v in iter_unpack("<H",data))
        selected.append({"name":l["name"],"map_headers":layout_users[l["id"]],"secondary":l["secondary_tileset"],"secondary_layout_users":users[l["secondary_tileset"]],"map_and_border_ids":len(ids),"used_ids":sorted(ids)})
report = {"registered_layouts":len(layouts),"map_headers":len(maps),"layout_versions":dict(Counter(l.get("layout_version") for l in layouts)),"incoming_warps":incoming,"selected_layouts":selected,"references":hits}
(ROOT / "asset-audit.json").write_text(json.dumps(report,indent=2)+"\n")
print("Registered layouts:",len(layouts),"map headers:",len(maps),"versions:",report["layout_versions"])
for k,v in incoming.items():
    print("INCOMING",k,v)
for l in selected:
    print("LAYOUT", {k:v for k,v in l.items() if k!="used_ids"})
for k, matches in hits.items():
    print("REFERENCE CATEGORY",k,"files",len(matches))
    for f, lines in matches.items():
        print(" ",f,"count",len(lines),"first",lines[:2])
print("Audit is static; dynamic references and compatibility require review. No assets were deleted.")
