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
    if args.rom:
        rom = args.rom.read_bytes()
        require(len(rom) == 32 * 1024 * 1024, "Unexpected ROM size")
        require(rom[0xBD] == ((-sum(rom[0xA0:0xBD]) - 0x19) & 255), "Invalid GBA header checksum")
        print("ROM SHA256:", hashlib.sha256(rom).hexdigest())
    print("Build 26 source invariants passed; continuous campaign gameplay is not covered.")

if __name__ == "__main__":
    main()
