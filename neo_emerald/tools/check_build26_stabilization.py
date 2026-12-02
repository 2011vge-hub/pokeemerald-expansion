#!/usr/bin/env python3
"""Non-mutating source and compiled-ROM regression checks for Build 26."""
import argparse
import hashlib
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
def read(path):
    return (ROOT / path).read_text(encoding="utf-8")

def require(condition, message):
    if not condition:
        raise SystemExit(message)

def trainer(id):
    return read("src/data/trainers.party").split("=== " + id + " ===", 1)[1].split("===", 1)[0]

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--rom", type=Path)
    args = parser.parse_args()
    for id, name, size, stone in [
        ("TRAINER_ROXANNE_1", "ROXANNE", 3, None),
        ("TRAINER_NEO_FLINT", "CAYTON", 6, None),
        ("TRAINER_MAXIE_MT_CHIMNEY", "VESTA", 4, "Camerupt @ Cameruptite"),
        ("TRAINER_FLANNERY_1", "FLANNERY", 6, "Houndoom @ Houndoominite"),
        ("TRAINER_NEO_STERN", "STERN", 6, "Sharpedo @ Sharpedonite"),
        ("TRAINER_WATTSON_1", "WATTSON", 6, "Manectric @ Manectite"),
        ("TRAINER_NORMAN_1", "WALLY", 6, "Gallade @ Galladite"),
    ]:
        body = trainer(id)
        require("Name: " + name in body, id + " incorrect identity")
        require(len(re.findall(r"^Level:", body, re.M)) == size, id + " incorrect party size")
        require(stone is None or stone in body, id + " missing Mega Stone")
    require("Double Battle: Yes" in trainer("TRAINER_NORMAN_1"), "Wally must be a double battle")
    wally_script = read("data/maps/PetalburgCity_Gym/scripts.inc")
    require("trainerbattle_double TRAINER_NORMAN_1" in wally_script, "Wally double battle script missing")
    require("goto_if_not_defeated TRAINER_NORMAN_1, PetalburgCity_Gym_NeoWallyNoBattle" in wally_script, "Wally badge guard missing")
    # Build 27.1 Wally-first campaign contract. These are source checks, not
    # evidence of actual battle execution, movement, or old-save compatibility.
    wally = wally_script.split("PetalburgCity_Gym_EventScript_NeoWally::", 1)[1].split("PetalburgCity_Gym_EventScript_NeoWallyReward:", 1)[0]
    for badge in range(1, 6):
        require(f"goto_if_unset FLAG_BADGE{badge:02d}_GET" in wally, "Wally badge prerequisite missing")
    require("FLAG_NEO_LILYCOVE_REPORT" not in wally, "Old pre-Wally Lilycove dependency restored")
    require(wally.index("goto_if_not_defeated TRAINER_NORMAN_1") < wally.index("setflag FLAG_BADGE06_GET"), "Wally reward before victory check")
    mauville = read("data/maps/MauvilleCity/scripts.inc")
    wattson = read("data/maps/MauvilleCity_Gym/scripts.inc")
    east = read("data/scripts/neo_east_campaign.inc")
    require("call NeoEast_IncomingDispatch" not in wattson, "Dispatch incorrectly inside Gym")
    require("call_if_set FLAG_BADGE05_GET, Mauville_NeoQueueEastCall" in mauville and "map_script_2 VAR_TEMP_F, 2, Mauville_NeoIncomingEastCall" in mauville, "Outdoor dispatch missing")
    require("goto_if_set FLAG_NEO_EAST_DISPATCH, Common_EventScript_NopReturn" in east and "Earn WALLY's sixth GYM BADGE" in east, "Dispatch repeat or incorrect objective")
    require("goto NeoEast_LogAfterArchive" in read("data/scripts/neo_littleroot.inc"), "Archive eastern handoff missing")
    cycling = read("data/maps/NeoCoastalCyclingRoad/scripts.inc")
    require(cycling.count("goto_if_unset FLAG_BADGE06_GET, NeoCoastal_GateClosed") == 2, "Cycling bypass or exit regression")
    retreat = cycling.split("NeoCoastal_LegacyRetreat:", 1)[1].split("NeoCoastal_LegacyRetreatText:", 1)[0]
    require("goto_if_unset FLAG_BADGE06_GET, NeoCoastal_LegacyRetreat" in cycling and "warp MAP_SLATEPORT_CITY, 23, 10" in retreat, "Legacy cycling retreat missing")
    require("MAP_LILYCOVE_CITY" not in retreat, "Legacy retreat must not grant eastern access")
    institute = read("data/maps/Route119_WeatherInstitute_1F/scripts.inc")
    quiet = institute.split("NeoWeatherInstitute_QuietResearchFlags::", 1)[1].split("Route119_WeatherInstitute_1F_EventScript_SetLittleBoyPos::", 1)[0]
    require("setflag FLAG_HIDE_ROUTE_119_TEAM_AQUA" in quiet and "clearflag FLAG_HIDE_WEATHER_INSTITUTE_1F_WORKERS" in quiet, "Legacy siege visible")
    require("TRAINER_" not in quiet and "VAR_WEATHER_INSTITUTE_STATE" not in quiet and "FLAG_RECEIVED_CASTFORM" not in quiet, "Quiet research grants unearned progress")
    fly = read("src/region_map.c")
    for city in ("FORTREE", "LILYCOVE"):
        require(f"FlagGet(FLAG_BADGE06_GET) && FlagGet(FLAG_VISITED_{city}_CITY)" in fly, "Premature Fly destination")
    require("sFlyLocations[i].mapsec != MAPSEC_LILYCOVE_CITY) || FlagGet(FLAG_BADGE06_GET)" in fly, "Fly icon gate inconsistent")
    fortree = read("data/maps/FortreeCity_Gym/scripts.inc")
    for flag in ("FLAG_BADGE06_GET", "FLAG_NEO_FORTREE_REPORT", "FLAG_NEO_ARCHIVE_REPORTED"):
        require("goto_if_unset " + flag in fortree, "Fortree prerequisite missing")
    # Keep the interactive Annex contacts reachable, not merely the NPC cells.
    annex_map = json.loads(read("data/maps/GraniteCave_ResidentialAnnex/map.json"))
    require({e["script"]: (e["x"], e["y"]) for e in annex_map["bg_events"]} ==
            {"GraniteCave_NeoSupplies": (3, 8), "GraniteCave_AnnexRoster": (18, 5)},
            "Annex contact anchors no longer match the reachable furnishings")
    # Native reconstruction keeps the original ladders, dry dock and room event anchors.
    for name, width, height, start, anchors in (
        ("GraniteCave_ResidentialAnnex", 21, 15, (10, 12), [(4, 4), (13, 4), (7, 11), (17, 8)]),
        ("GraniteCave_RefugeHall", 19, 13, (9, 10), [(6, 6), (12, 5), (16, 6), (9, 7)]),
        ("Route109", 40, 63, (21, 24), [(20, 0), (22, 0), (21, 25)]),
    ):
        raw = (ROOT / "data/layouts" / name / "map.bin").read_bytes()
        require(len(raw) == width * height * 2, name + " native size mismatch")
        def traversable(x, y):
            if not (0 <= x < width and 0 <= y < height):
                return False
            offset = (y * width + x) * 2
            return int.from_bytes(raw[offset:offset + 2], "little") & 0xFC00 == 0x3000
        seen = set()
        pending = [start]
        while pending:
            x, y = pending.pop()
            if (x, y) in seen or not traversable(x, y):
                continue
            seen.add((x, y))
            pending.extend(((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)))
        require(all(anchor in seen for anchor in anchors), name + " disconnected event or landing")
        if name == "Route109":
            require(all(traversable(x, y) for x in range(20, 23) for y in range(26)), "Briney causeway regression")
            require(raw[(26 * width + 21) * 2:(26 * width + 21) * 2 + 2] == b"\x70\x11", "Boat water overwritten")
            def block(x, y):
                off = (y * width + x) * 2
                return int.from_bytes(raw[off:off + 2], "little")
            require(all(block(x, y) == 0x1170 for y in range(13, 26)
                        for x in range(8, 35) if not 20 <= x <= 22),
                    "Submerged beach restored to walkable shallow-water floor")
            route = json.loads(read("data/maps/Route109/map.json"))
            for event in route["object_events"]:
                if event["y"] <= 25:
                    require(traversable(event["x"], event["y"]), "Dock NPC stranded")
            for event in route["bg_events"]:
                if event["type"] == "hidden_item" and event["y"] <= 25:
                    require(traversable(event["x"], event["y"]), "Wharf item stranded")
    # Route118 native repair and narrowly scoped Route103 encounter rebalance.
    bridge = (ROOT / "data/layouts/Route118/map.bin").read_bytes()
    require(len(bridge) == 80 * 20 * 2, "Route118 layout dimensions changed")
    def bridge_block(x, y):
        off = (y * 80 + x) * 2
        return int.from_bytes(bridge[off:off + 2], "little")
    require(bridge_block(36, 8) == bridge_block(36, 7) == 0x300E, "Route118 lower landing regressed")
    for y in (7, 8):
        require(all(bridge_block(x, y) & 0xFC00 == 0x3000 for x in range(12, 39)), "Route118 deck collision or elevation regressed")
    route118 = json.loads(read("data/maps/Route118/map.json"))
    require(not any(e["y"] in (7, 8) and 13 <= e["x"] <= 35
                    for e in route118["object_events"]), "NPC obstructs Route118 deck")
    interviews = [e for e in route118["object_events"] if e["script"].startswith("GabbyAndTy_EventScript_")]
    require(len(interviews) == 6 and {(e["x"], e["y"]) for e in interviews} == {(39, 10), (40, 10)},
            "Route118 interview variants lost or misplaced")
    require(any(e["script"] == "Route118_EventScript_GoodRodFisherman" and
                (e["x"], e["y"]) == (43, 10) for e in route118["object_events"]),
            "Good Rod contact no longer on eastern dry ground")
    route103 = next(e for e in json.loads(read("src/data/wild_encounters.json"))["wild_encounter_groups"][0]["encounters"] if e["map"] == "MAP_ROUTE103")
    grass = route103["land_mons"]["mons"]
    require(len(grass) == 12 and len({m["species"] for m in grass}) >= 10, "Route103 grass diversity regressed")
    require(all(6 <= m["min_level"] <= m["max_level"] <= 11 for m in grass), "Early Route103 grass power creep")
    for id in ("DAISY", "ANDREW", "MARCOS", "RHETT", "PETE", "ISABELLE"):
        require(len(re.findall(r"^Level:", trainer("TRAINER_" + id), re.M)) == 3, "Route103 ordinary trainer roster regressed")
    for id in ("AMY_AND_LIV_2", "AMY_AND_LIV_4", "AMY_AND_LIV_5", "AMY_AND_LIV_6"):
        require(len(re.findall(r"^Level:", trainer("TRAINER_" + id), re.M)) == 4, "Route103 twins rematch roster regressed")
    for id in ("MIGUEL_2", "MIGUEL_3", "MIGUEL_4", "MIGUEL_5"):
        require(len(re.findall(r"^Level:", trainer("TRAINER_" + id), re.M)) == 2, "Route103 Miguel rematch roster regressed")
    require("Double Battle: Yes" in trainer("TRAINER_RACHEL"), "Rachel battle mismatch")
    require("trainerbattle_double TRAINER_RACHEL" in read("data/maps/Route119/scripts.inc"), "Rachel script mismatch")
    field = read("src/fieldmap.c")
    gate = field.split("static bool32 IsNeoMapConnectionAvailable", 1)[1].split("static void InitBackupMapLayoutConnections", 1)[0]
    require("MAP_FALLARBOR_TOWN" in gate and "!FlagGet(FLAG_SYS_GAME_CLEAR)" in gate, "Fallarbor gate missing")
    require(field.count("IsNeoMapConnectionAvailable(connection)") >= 3, "Fallarbor gate not applied consistently")
    equipment = read("data/scripts/field_move_scripts.inc")
    require("FLAG_NEO_PLAYER_CUTTER" in equipment and "FLAG_NEO_MAUVILLE_BRIEFED, NeoRanger_RockBreaker" in equipment, "Ranger equipment gate missing")
    archive = json.loads(read("data/maps/LittlerootTown/map.json"))
    require(not any(e.get("var") == "VAR_LITTLEROOT_TOWN_STATE" for e in archive["coord_events"]), "Legacy Littleroot event reintroduced")
    archive_source = read("data/maps/LittlerootTown/scripts.inc")
    archive_scripts = archive_source.split("\n\n", 1)[0]
    # Only the deterministic, flag-only legacy NPC suppression hook is permitted.
    # Never permit an automatic story scene, movement, warp, or other load hook.
    registered = [line.strip() for line in archive_scripts.splitlines() if line.strip()]
    expected = ["LittlerootTown_MapScripts::",
                "map_script MAP_SCRIPT_ON_TRANSITION, LittlerootTown_OnTransition",
                "map_script MAP_SCRIPT_ON_LOAD, LittlerootTown_NeoHideLegacy",
                ".byte 0"]
    require(registered == expected, "Unsafe Littleroot automatic load/entry hook reintroduced")
    hide_body = archive_source.split("LittlerootTown_NeoHideLegacy:\n", 1)
    require(len(hide_body) == 2, "Littleroot legacy suppression hook missing")
    hide_ops = [line.strip() for line in hide_body[1].split("\n\n", 1)[0].splitlines() if line.strip()]
    require(hide_ops == ["setflag FLAG_TEMP_1", "end"], "Unsafe Littleroot load hook body")
    transition_body = archive_source.split("LittlerootTown_OnTransition:\n", 1)
    require(len(transition_body) == 2, "Littleroot transition hook missing")
    transition_ops = [line.strip() for line in transition_body[1].split("LittlerootTown_NeoHideLegacy:", 1)[0].splitlines() if line.strip()]
    require(transition_ops == ["setvar VAR_TEMP_4, 0", "setflag FLAG_VISITED_LITTLEROOT_TOWN"], "Unsafe Littleroot transition hook body")
    arrival = [e for e in archive["coord_events"] if e.get("script") == "NeoArchive_TownOnFrame"]
    require({(e["x"], e["y"]) for e in arrival} == {(10, 1), (11, 1)}, "Littleroot north entry scene missing")
    require(any(o.get("script") == "NeoArchive_ArrivalMarker" for o in archive["object_events"]), "Littleroot arrival fallback marker missing")
    shops = read("data/scripts/neo_relicrest_progression.inc")
    for name in ["Relicrest_BazaarRareBerriesStock", "Relicrest_BazaarBattleGearStock", "Relicrest_BazaarGroundTmsStock", "Relicrest_BazaarGroundTmsLateStock", "Relicrest_BazaarTypeGearStock"]:
        body = shops.split(name + ":", 1)[1].split("pokemartlistend", 1)[0]
        items = re.findall(r"^\s*\.2byte (ITEM_\w+)", body, re.M)
        require(bool(items) and len(set(items)) == len(items), name + " invalid stock")
    # Bram's stock survives save/reload and is independent of bag possession.
    shop_code = read("src/shop.c")
    flags = read("include/constants/flags.h")
    for item in ("FOCUS_SASH", "FOCUS_BAND", "QUICK_CLAW", "SCOPE_LENS", "EXPERT_BELT"):
        flag = "FLAG_NEO_BRAM_SOLD_" + item
        require(flag in flags and "case ITEM_" + item + ": return " + flag in shop_code, "Bram stock flag missing: " + item)
    require("itemsForSale == Relicrest_BazaarBattleGearStock" in shop_code, "Bram shop identity missing")
    require("BramStockFlag(itemId) != 0 || GetItemImportance(itemId)" in shop_code, "Bram quantity bypass missing")
    require("FlagSet(stockFlag)" in shop_code, "Bram stock persistence missing")
    weather = read("src/field_weather.c")
    require("if (spritePaletteIndex >= 16)" in weather, "Invalid palette weather guard missing")
    sprite = read("src/sprite.c")
    require("if (paletteNum >= ARRAY_COUNT(sSpritePaletteTags))" in sprite, "Palette tag bounds guard missing")
    objects = read("src/event_object_movement.c")
    require("goto restore_failed;" in objects and "objectEvent->spriteId = MAX_SPRITES;" in objects, "Object restoration failure guard missing")
    require("Reserve player resources before optional NPCs" in objects, "Player-first restoration missing")
    require("i < ARRAY_COUNT(gSaveBlock1Ptr->mapView)" in field and "i < sizeof(gSaveBlock1Ptr->mapView)" not in field, "Saved map view overread")
    # All native ordinary trainer object scripts on Routes101–120 must have
    # a direct table entry and rematch opcode. Exclude retired pre-Heat cast
    # and one-time eastern Null scouts; never turn story battles into rematches.
    rematch_code = read("src/battle_setup.c")
    route_entries = {(trainer_id, map_id) for trainer_id, map_id in re.findall(
        r"\[\s*REMATCH_\w+\s*\]\s*=\s*REMATCH\(\s*(TRAINER_\w+)\s*,[^\n]*?,\s*(MAP_ROUTE\d+)\s*\)",
        rematch_code)}
    ordinary_ids = set()
    for number in range(101, 121):
        route = f"Route{number}"
        objects = json.loads(read(f"data/maps/{route}/map.json"))["object_events"]
        scripts = read(f"data/maps/{route}/scripts.inc")
        for obj in objects:
            if obj["trainer_type"] not in ("TRAINER_TYPE_NORMAL", "TRAINER_TYPE_BURIED"):
                continue
            if number == 117 and obj["flag"] == "FLAG_TEMP_3":
                continue
            if obj["flag"] in ("FLAG_NEO_HIDE_ROUTE119_NULL", "FLAG_NEO_HIDE_ROUTE120_NULL"):
                continue
            label = obj["script"]
            match = re.search(r"^" + re.escape(label) + r"::?\s*\n\s*trainerbattle_(single|double)\s+(TRAINER_\w+),", scripts, re.M)
            require(match is not None, f"{route}: ordinary trainer script needs explicit audit: {label}")
            battle_kind, trainer_id = match.groups()
            require((trainer_id, f"MAP_ROUTE{number}") in route_entries, f"{route}: missing Vs Seeker entry {trainer_id}")
            rematch_command = "trainerbattle_rematch_double" if battle_kind == "double" else "trainerbattle_rematch"
            require(re.search(r"^\s*" + rematch_command + r"\s+" + trainer_id + r",", scripts, re.M) is not None, f"{route}: missing native rematch opcode {trainer_id}")
            ordinary_ids.add(trainer_id)
    require(len(ordinary_ids) >= 177, "Ordinary route rematch coverage regressed")
    require(not any(trainer_id in ("TRAINER_FABIAN", "TRAINER_LEONEL") for trainer_id, _ in route_entries), "One-time Null scout became repeatable")
    print(f"Native ordinary route rematch identities: {len(ordinary_ids)}")
    if args.rom:
        rom = args.rom.read_bytes()
        require(len(rom) == 32 * 1024 * 1024, "Unexpected ROM size")
        require(rom[0xBD] == ((-sum(rom[0xA0:0xBD]) - 0x19) & 255), "Invalid GBA header checksum")
        print("ROM SHA256:", hashlib.sha256(rom).hexdigest())
    print("Build 26 source invariants passed; continuous campaign gameplay is not covered.")

if __name__ == "__main__":
    main()
