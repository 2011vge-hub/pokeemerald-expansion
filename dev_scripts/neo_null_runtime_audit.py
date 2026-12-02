"""Static Fortree B1F/B2F invariants; no emulator or save mutation."""
import json
import pathlib
import re
import struct
import subprocess
import hashlib

root = pathlib.Path(__file__).resolve().parents[1]
def read(path): return (root / path).read_text()
def obj(path): return json.loads(read(path))
def blocks(path, width, height):
    data = (root / path).read_bytes()
    assert len(data) == width * height * 2
    return struct.unpack("<" + str(width * height) + "H", data)
native = (root / "data/layouts/NewMauville_Inside/map.bin").read_bytes()
assert hashlib.sha1(b"blob " + str(len(native)).encode() + b"\0" + native).hexdigest() == "78d1e39ce9fbbc08b4863afc9775788a92f7deb1"
b1 = obj("data/maps/FortreeNullBase_B1F/map.json")
b2 = obj("data/maps/FortreeNullBase_B2F/map.json")
g = blocks("data/layouts/FortreeNullBase_B1F/map.bin", 41, 41)
h = blocks("data/layouts/FortreeNullBase_B2F/map.bin", 17, 13)
assert g[5*41+30] & 0xc00 and g[4*41+38] & 0xc00
assert g[4*41+38] & 0x3ff == 0x2f8 and h[17+8] == 0x32f9
assert all(g[o["y"]*41+o["x"]] & 0xc00 == 0 for o in b1["object_events"])
assert len(b1["object_events"]) == 6
assert b1["warp_events"][1]["dest_map"] == b2["id"] and b1["warp_events"][1]["dest_warp_id"] == "0"
assert b2["warp_events"][0]["dest_map"] == b1["id"] and b2["warp_events"][0]["dest_warp_id"] == "1"
assert not any(w["dest_map"] == b1["id"] for w in obj("data/maps/FortreeCity_Gym/map.json")["warp_events"])
assert len(re.findall(r"^=== TRAINER_.* ===$", read("src/data/trainers.party"), re.M)) == 864
old_gym = read("data/scripts/set_gym_trainers.inc").split("FortreeCity_Gym_SetGymTrainers::", 1)[1].split("\treturn", 1)[0]
assert "settrainerflag" not in old_gym
b3 = obj("data/maps/FortreeNullBase_B3F/map.json")
k = blocks("data/layouts/FortreeNullBase_B3F/map.bin", 17, 13)
assert len(b2["object_events"]) == 5 and len(b3["object_events"]) == 4
assert h[5*17+8] & 0xc00 and h[10*17+8] & 0xc00
assert b2["warp_events"][1]["dest_map"] == b3["id"] and b2["warp_events"][1]["dest_warp_id"] == "0"
assert b3["warp_events"][0]["dest_map"] == b2["id"] and b3["warp_events"][0]["dest_warp_id"] == "1"
assert k[7*17+4] & 0xc00 and k[7*17+12] & 0xc00
assert all(h[o["y"]*17+o["x"]] & 0xc00 == 0 for o in b2["object_events"])
assert all(k[o["y"]*17+o["x"]] & 0xc00 == 0 for o in b3["object_events"])
assert (root / "data/tilesets/secondary/neo_null_facility/metatile_attributes.bin").read_bytes()[496:500] == bytes([0x61, 0x10, 0x61, 0x10])
assert len(b3["bg_events"]) == 5
assert k[11*17+8] & 0xc00
assert all(k[e["y"]*17+e["x"]] & 0xc00 for e in b3["bg_events"])
stan = read("src/data/trainers.party").split("=== TRAINER_NICHOLAS ===",1)[1].split("=== TRAINER_",1)[0]
assert all(x in stan for x in ["Gardevoir (F)", "Lopunny (F)", "Vaporeon (F)", "Muk (F)", "Kirlia (M)", "- Minimize"])
hq = obj("data/maps/MossdeepCity_RangerBase_2F/map.json")
hqgrid = blocks("data/layouts/MossdeepCity_RangerBase_2F/map.bin",16,10)
assert hqgrid[8*16+7] & 0xc00 == 0
guests = [o for o in hq["object_events"] if o.get("local_id","").startswith("LOCALID_NEO_DEBRIEF_")]
assert len(guests) == 5 and all(hqgrid[o["y"]*16+o["x"]] & 0xc00 == 0 for o in guests)
assert all(o["flag"] == "FLAG_TEMP_6" for o in guests)
assert "trainerbattle_single TRAINER_NICHOLAS" not in read("data/maps/MossdeepCity_Gym/scripts.inc")
assert "settrainerflag TRAINER_NICHOLAS" not in read("data/scripts/set_gym_trainers.inc")
for map_id in [b1["id"], b2["id"], b3["id"]]:
    assert map_id not in read("src/data/wild_encounters.json")
print("Fortree Null structural checks passed; runtime gameplay not tested.")
