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
assert (root / "data/tilesets/secondary/neo_null_facility/metatile_attributes.bin").read_bytes()[-4:] == bytes([0x61, 0x10, 0x61, 0x10])
for map_id in [b1["id"], b2["id"], b3["id"]]:
    assert map_id not in read("src/data/wild_encounters.json")
print("Fortree Null structural checks passed; runtime gameplay not tested.")

# Detention story and HQ native landing invariants.
assert len(b3["bg_events"]) == 4
assert b3["object_events"][1]["flag"] == "FLAG_NEO_NULL_BIRCH_RESCUED"
assert all(k[y*17+x] & 0xc00 for x,y in [(10,8),(14,8),(10,10),(8,11)])
hq = obj("data/maps/MossdeepCity_RangerBase_2F/map.json")
hq_grid = blocks("data/layouts/MossdeepCity_RangerBase_2F/map.bin", 16, 10)
assert not hq_grid[7*16+7] & 0xc00
assert all(not hq_grid[o["y"]*16+o["x"]] & 0xc00 for o in hq["object_events"] if o.get("local_id","").startswith("LOCALID_NULL_DEBRIEF_"))
stan = read("src/data/trainers.party").split("=== TRAINER_NICHOLAS ===",1)[1].split("=== TRAINER_",1)[0]
assert all(x in stan for x in ["Gardevoir (F)", "Lopunny (F)", "Vaporeon (F)", "Muk (F)", "- Minimize", "Kirlia (M)"])
assert "trainerbattle_single TRAINER_NICHOLAS" not in read("data/maps/MossdeepCity_Gym/scripts.inc")
assert "settrainerflag TRAINER_NICHOLAS" not in read("data/scripts/set_gym_trainers.inc")


# Reconstruct the real collision grid using the same setmetatile semantics as the engine.
# This is a static cardinal reachability model, not a GBA emulator.
from collections import deque
labels = {n:int(v,16) for n,v in re.findall(r"^#define (METATILE_\w+)\s+(0x[0-9A-Fa-f]+)",read("include/constants/metatile_labels.h"),re.M)}
def floor_script(n):
    return read(f"data/maps/FortreeNullBase_B{n}F/scripts.inc")
def script_body(src,label):
    return re.split(r"^\w+::?\s*$",src.split(label+":\n",1)[1],maxsplit=1,flags=re.M)[0]
def mutate(grid,w,src,label):
    for x,y,t,blocked in re.findall(r"setmetatile (\d+), (\d+), (\w+), (TRUE|FALSE)",script_body(src,label)):
        i=int(y)*w+int(x)
        value=int(t,16) if t.startswith("0x") else labels[t]
        grid[i]=(grid[i]&0xf000)|value|(0xc00 if blocked=="TRUE" else 0)
def flood(grid,w,start,objects=()):
    height=len(grid)//w
    seen={start}
    queue=deque([start])
    objects=set(objects)
    while queue:
        x,y=queue.popleft()
        for a,b in ((x+1,y),(x-1,y),(x,y+1),(x,y-1)):
            if not (0<=a<w and 0<=b<height) or (a,b) in seen or (a,b) in objects:
                continue
            tile=grid[b*w+a]
            if tile&0xc00 or tile>>12 not in (0,3):
                continue
            seen.add((a,b));queue.append((a,b))
    return seen
def positions(map_data):
    return [(o["x"],o["y"]) for o in map_data["object_events"]]
def adjacent(seen,x,y):
    return any(p in seen for p in ((x+1,y),(x-1,y),(x,y+1),(x,y-1)))
p1="FortreeNullBase_B1F_"
s1=floor_script(1)
o1=positions(b1)
v=list(g)
mutate(v,41,s1,p1+"CloseBlue")
mutate(v,41,s1,p1+"CloseGreen")
mutate(v,41,s1,p1+"CloseGate")
r0=flood(v,41,(32,33),o1)
assert (30,38) in r0
mutate(v,41,s1,p1+"OpenBlue")
r1=flood(v,41,(32,33),o1)
assert (18,36) in r1
mutate(v,41,s1,p1+"OpenGreen")
r2=flood(v,41,(32,33),o1)
assert (29,5) in r2 and adjacent(r2,27,6) and (31,5) not in r2
mutate(v,41,s1,p1+"OpenGate")
r3=flood(v,41,(32,33),o1)
assert (32,5) in r3 and (35,5) not in r3
r4=flood(v,41,(32,33),o1[:-2]+o1[-1:])
assert (35,5) in r4 and (37,5) not in r4
v[4*41+38]&=~0xc00
assert (38,4) in flood(v,41,(32,33),o1[:4])
assert (32,33) in flood(v,41,(38,4),o1[:4])
p2="FortreeNullBase_B2F_"
s2=floor_script(2)
o2=positions(b2)
v=list(h)
a=flood(v,17,(8,1),o2)
assert (8,4) in a and adjacent(a,8,3) and (8,6) not in a
mutate(v,17,s2,p2+"OpenGate")
a=flood(v,17,(8,1),o2)
assert (8,6) in a and (8,8) not in a
a=flood(v,17,(8,1),o2[:3]+o2[-1:])
assert (8,8) in a and (8,10) not in a
v[10*17+8]&=~0xc00
assert (8,10) in flood(v,17,(8,1),o2[:3])
assert (8,1) in flood(v,17,(8,10),o2[:3])
p3="FortreeNullBase_B3F_"
s3=floor_script(3)
o3=positions(b3)
v=list(k)
a=flood(v,17,(8,1),o3)
assert (8,4) in a and (4,8) not in a and (12,8) not in a
mutate(v,17,s3,p3+"OpenCells")
a=flood(v,17,(8,1),o3[1:])
assert (4,8) in a and (12,8) in a
assert all(adjacent(a,e["x"],e["y"]) for e in b3["bg_events"])
assert adjacent(a,*o3[-1])
assert not v[10*17+12]&0xc00 and (12,10) not in o3
assert (8,1) in flood(v,17,(4,8),o3[1:])
# Explicit victory callbacks must check the engine trainer flag before granting clearance.
for n,expected in [(1,6),(2,5),(3,2)]:
    src=floor_script(n)
    calls=re.findall(r"^\s*trainerbattle (.+)$",src,re.M)
    assert len(calls)==expected
    for call in calls:
        args=[x.strip() for x in call.split(",")]
        trainer=args[1]
        callback=args[4]
        assert callback.endswith("Victory") and callback!="NULL"
        body=script_body(src,callback)
        assert body.lstrip().startswith(f"goto_if_not_defeated {trainer},")
        assert "setflag FLAG_NEO_NULL_" in body
    assert "MAP_SCRIPT_ON_LOAD" in src and "MAP_SCRIPT_ON_RESUME" in src
    assert "HasEnoughMonsForDoubleBattle" in src
# Stair behaviors and original New Mauville native tileset remain unchanged.
attrs=(root/"data/tilesets/secondary/neo_null_facility/metatile_attributes.bin").read_bytes()
assert attrs[496:500]==bytes([0x61,0x10,0x61,0x10])
original=(root/"data/tilesets/secondary/bike_shop/metatile_attributes.bin").read_bytes()
assert attrs[:len(original)]==original
assert g[33*41+32]&0x3ff==0x276
assert original[(0x276-512)*2]==0x60
print("Fortree three-floor collision, gate sequencing, retreat and explicit victory callbacks passed (static).")

assert '\nName: STAN\n' in stan, 'Fixed-width trainer name must remain short; full title belongs in dialogue.'


# Route 117 active identities and existing rematch slot preservation.
rematches=read("src/battle_setup.c")
route117=read("data/maps/Route117/scripts.inc")
parties=read("src/data/trainers.party")
for name, label in [("DYLAN","Dylan"),("MARIA","Maria"),("ISAAC","Isaac"),("LYDIA","Lydia"),("ANNA_AND_MEG","Anna")]:
    assert f"REMATCH(TRAINER_{name}_2, TRAINER_{name}_5, 0, 0, 0, MAP_ROUTE117)" in rematches
    script=route117.split(f"Route117_Neo_{label}::",1)[1].split(f"Route117_Neo_{label}Intro:",1)[0]
    assert f"goto_if_defeated TRAINER_{name}_2," in script
    assert re.search(r"trainerbattle_rematch(?:_double)? TRAINER_"+name+r"_2,",script)
    assert "goto_if_unset FLAG_BADGE05_GET" in script
    assert len(re.findall(r"^Level: ",parties.split(f"=== TRAINER_{name}_5 ===",1)[1].split("=== TRAINER_",1)[0],re.M))>=4
for name in ("DUSTY","ROSE","EDWIN"):
    for tier in range(2,6):
        party=parties.split(f"=== TRAINER_{name}_{tier} ===",1)[1].split("=== TRAINER_",1)[0]
        assert 3<=len(re.findall(r"^Level: ",party,re.M))<=6
print("Rematch identity and roster regression checks passed (static).")
