#!/usr/bin/env python3
"""Build the 20x20 Neo Littleroot exterior using the original donor assets."""
from pathlib import Path
from struct import unpack, pack
from collections import Counter, deque
import hashlib
import base64
import sys

ROOT = Path(__file__).resolve().parents[2]
def words(path, count):
    data = (ROOT / path).read_bytes()
    assert len(data) == 2 * count, (path, len(data), 2*count)
    return list(unpack("<" + "H" * count, data))

woods = words("data/layouts/PetalburgWoods/map.bin", 48*44)
border = words("data/layouts/PetalburgWoods/border.bin", 4)
route = words("data/layouts/Route119/map.bin", 40*140)
city = words("data/layouts/RustboroCity/map.bin", 40*60)
grass = 0x3001
longgrass = 0x3015
assert longgrass in route and grass in route
# Use the exact paired forest border blocks, forcing collision on the perimeter.
def tree(x,y):
    return border[(y%2)*2+x%2] | 0x400
# The same General/Rustboro tilesets are used by Petalburg Woods and Rustboro City.
# Choose a plain walkable Woods ground block, keeping elevation 3.
ground = next((v for v,n in Counter(woods).most_common() if v == grass), grass)
a = [ground]*400
def put(x,y,v):
    assert 0<=x<20 and 0<=y<20
    a[y*20+x]=v
def rect(x1,y1,x2,y2,fn):
    for y in range(y1,y2+1):
        for x in range(x1,x2+1):
            put(x,y,fn(x,y))
rect(0,0,19,19,tree)
rect(3,2,16,17,lambda x,y: ground)
# The northern path aligns with Route101's campaign gate at x10-11.
rect(9,0,12,5,lambda x,y: ground)
# Tall grass encroaches on the remaining clearing, with a central walkable trail.
for x1,y1,x2,y2 in [(3,3,7,4),(13,3,16,5),(3,10,6,12),(13,10,16,12),(10,15,15,17),(3,16,4,17)]:
    rect(x1,y1,x2,y2,lambda x,y: longgrass)
# Irregular forest fingers and ruined home foundations. The old house warps are
# still blocked by NeoArchive_TownOnLoad; no old Petalburg secondary IDs survive.
for x1,y1,x2,y2 in [(3,5,4,7),(15,6,16,8),(3,13,3,15),(16,15,16,17)]:
    rect(x1,y1,x2,y2,tree)
for cx in (5,14):
    for dx,dy in [(-1,-2),(0,-2),(1,-2),(-1,-1),(1,-1),(-1,0),(0,0),(1,0)]:
        put(cx+dx,8+dy,0x047c)
    put(cx,7,longgrass)
# Sample the existing Rustboro school facade around its actual door (27,34).
# Same tileset; exact door block and graphics remain engine-native.
for dy in range(-3,1):
    for dx in range(-2,3):
        put(7+dx,16+dy,city[(34+dy)*40+27+dx])
# Clear path from north to the archive door and the Kleavor investigation sign.
rect(9,1,11,12,lambda x,y: ground)
rect(8,12,14,12,lambda x,y: ground)
rect(12,13,13,15,lambda x,y: ground)
put(14,14,ground)
put(7,17,ground)
put(8,17,ground)
put(9,17,ground)
rect(9,13,9,17,lambda x,y: ground)
# Keep all three warp indices and coordinates; the two house doors are sealed.
assert a[16*20+7] == city[34*40+27]
assert a[17*20+7] == ground
# Check geometric traversal to the two investigation positions without relying
# on the door's intentional collision or hidden legacy NPCs.
def walkable(x,y):
    return (a[y*20+x] & 0xc00) == 0
seen={(10,0)}
q=deque(seen)
while q:
    x,y=q.popleft()
    for xx,yy in ((x+1,y),(x-1,y),(x,y+1),(x,y-1)):
        if 0<=xx<20 and 0<=yy<20 and (xx,yy) not in seen and walkable(xx,yy):
            seen.add((xx,yy)); q.append((xx,yy))
assert {(7,17),(13,14),(10,3)} <= seen, "archive routes blocked"
assert longgrass in a and len(a)==400
out=pack("<400H",*a)
target = ROOT/"data/layouts/LittlerootTown/map.bin"
if "--check" in sys.argv:
    assert target.read_bytes() == out, "tracked Littleroot map differs from deterministic generator"
else:
    target.write_bytes(out)
print("LITTLEROOT_MAP_SHA256",hashlib.sha256(out).hexdigest())
print("LITTLEROOT_MAP_BASE64",base64.b64encode(out).decode())
print("LITTLEROOT_LAYOUT",len(a),"cells;",a.count(longgrass),"long grass cells;",len(seen),"reachable cells; lab door",hex(a[16*20+7]))
