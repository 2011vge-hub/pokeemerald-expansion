#!/usr/bin/env python3
"""Generate native Lavaridge dojo/sakura metatiles, preserving old IDs and warps.

Run from the repository root: python3 neo_emerald/tools/install_lavaridge_sakura.py --apply
Without --apply, validates the real source data and prints the proposed footprint.
Requires Pillow. No changes are written unless all checks pass.
"""
import argparse
import json
import struct
from pathlib import Path
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[2]
TS = ROOT / "data/tilesets/secondary/lavaridge"
MAP = ROOT / "data/layouts/LavaridgeTown/map.bin"
EVENTS = ROOT / "data/maps/LavaridgeTown/map.json"
PRIMARY = 512
WIDTH = HEIGHT = 20
COLLISION = 0x0C00
METATILE_MASK = 0x03FF
MARKER = ROOT / "neo_emerald/tools/lavaridge_sakura_installed.json"

def words(data):
    assert len(data) % 2 == 0
    return list(struct.unpack("<" + "H" * (len(data) // 2), data))

def pack(values):
    return struct.pack("<" + "H" * len(values), *values)

def dojo():
    # Native palette 11: muted plum roof, dark timber and cream shoji.
    im = Image.new("P", (80, 64), 0)
    d = ImageDraw.Draw(im)
    d.polygon([(2, 30), (12, 14), (20, 5), (59, 5), (68, 14), (78, 30)], fill=4)
    d.polygon([(5, 27), (16, 13), (22, 8), (57, 8), (64, 13), (75, 27)], fill=3)
    d.polygon([(10, 25), (22, 12), (57, 12), (69, 25)], fill=4)
    for x in range(17, 66, 7):
        d.line([(x, 13), (max(7, x-7), 27)], fill=3)
    d.rectangle((18, 4, 61, 7), fill=6)
    d.line((20, 4, 59, 4), fill=2, width=1)
    d.polygon([(0, 29), (10, 27), (69, 27), (79, 29), (79, 32), (0, 32)], fill=6)
    d.rectangle((7, 33, 73, 58), fill=6)
    d.rectangle((10, 34, 70, 55), fill=9)
    for x in (10, 25, 40, 55, 70):
        d.rectangle((x, 33, x+2, 58), fill=6)
    for x in (13, 28, 43, 58):
        d.rectangle((x, 38, x+10, 51), fill=1)
        d.line((x+5, 38, x+5, 51), fill=3)
        d.line((x, 44, x+10, 44), fill=3)
    # Door is deliberately retained as the original native warp metatile.
    d.rectangle((30, 33, 51, 36), fill=14)
    d.rectangle((6, 56, 73, 59), fill=8)
    d.rectangle((3, 60, 76, 62), fill=15)
    d.line((5, 62, 74, 62), fill=6)
    return im

def sakura():
    im = Image.new("P", (48, 48), 0)
    d = ImageDraw.Draw(im)
    d.polygon([(19, 45), (22, 28), (16, 19), (20, 17), (25, 27),
               (31, 17), (34, 20), (27, 32), (28, 45)], fill=6)
    d.line((25, 30, 24, 44), fill=5, width=2)
    for x,y,r in [(12,20,11),(24,12,12),(35,20,11),(10,11,8),(35,10,9),
                  (21,23,13),(35,27,8),(10,28,8)]:
        d.ellipse((x-r,y-r,x+r,y+r), fill=3)
    for x,y,r in [(11,13,8),(23,9,9),(34,13,8),(18,21,10),(32,23,9),(8,23,6)]:
        d.ellipse((x-r,y-r,x+r,y+r), fill=2)
        d.ellipse((x-r+2,y-r+1,x+2,y+1), fill=4)
    for x,y in [(8,9),(15,7),(22,4),(28,9),(35,8),(39,16),(9,20),(17,15),
                (24,19),(31,17),(36,25),(14,27),(23,29),(5,15)]:
        d.point((x,y), fill=1)
        d.point((x+1,y), fill=1)
        d.point((x,y+1), fill=1)
    d.line((18,46,29,46), fill=6, width=1)
    return im

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true")
    args=parser.parse_args()
    if MARKER.exists():
        print("Already installed; no files changed.")
        return
    raw=MAP.read_bytes()
    assert len(raw)==WIDTH*HEIGHT*2, "Unexpected map geometry; stop rather than alter a stale map."
    blocks=words(raw)
    metas=words((TS/"metatiles.bin").read_bytes())
    attrs=words((TS/"metatile_attributes.bin").read_bytes())
    assert len(metas)==len(attrs)*8 and len(attrs)<=512
    tiles=Image.open(TS/"tiles.png")
    assert tiles.mode=="P" and tiles.width%8==0 and tiles.height%8==0
    assert max(tiles.getdata())<16, "Expected 4bpp indexed source."
    events=json.loads(EVENTS.read_text())
    gym=next(e for e in events["warp_events"] if e["dest_map"]=="MAP_LAVARIDGE_TOWN_GYM_1F")
    assert (gym["x"],gym["y"])==(5,15), "Gym moved; inspect map before installing."
    protected={(e["x"],e["y"]) for kind in ("object_events","warp_events","bg_events","coord_events") for e in events[kind]}
    # The sign and existing door remain intact; all other occupied cells abort.
    dojo_cells={(x,y) for y in range(12,16) for x in range(3,8)}
    keep={(5,15),(7,15)}
    assert not ((dojo_cells-keep)&protected), "Dojo overlaps an event."
    def cell(x,y): return blocks[y*WIDTH+x]
    def walkable(x,y): return not (cell(x,y)&COLLISION)
    candidates=[]
    for y in range(7,12):
        for x in range(7,13):
            cells={(xx,yy) for yy in range(y,y+3) for xx in range(x,x+3)}
            if cells & (protected|dojo_cells): continue
            if all(walkable(xx,yy) for xx,yy in cells):
                candidates.append((abs(x+1-10)+abs(y+1-10),x,y))
    assert candidates, "No unobstructed central 3x3 area; manual map review needed."
    _,tx,ty=min(candidates)
    # Reuse only tile indices not referenced by ANY existing secondary metatile.
    used={v&1023 for v in metas}
    free=[v for v in range(PRIMARY,1024) if v not in used]
    assert len(free)>=100 and len(attrs)+27<=512
    cols=tiles.width//8
    full=Image.new("P",(tiles.width,((512+cols-1)//cols)*8),0)
    full.putpalette(tiles.getpalette())
    full.paste(tiles,(0,0))
    cache={}
    def allocate(image, x,y,palette):
        data=tuple(image.crop((x,y,x+8,y+8)).getdata())
        if data not in cache:
            tile=free.pop(0)
            index=tile-PRIMARY
            patch=Image.new("P",(8,8)); patch.putdata(data)
            full.paste(patch,((index%cols)*8,(index//cols)*8))
            cache[data]=tile
        return cache[data]|(palette<<12)
    # Preserve the existing ground layer under the artwork. IDs appended, not renumbered.
    def install(image, palette, mx,my,x,y,blocked):
        offset=y*WIDTH+x
        old=blocks[offset]
        index=old&METATILE_MASK
        # Prefer a known nearby path metatile from the native primary map.
        # Existing primary grass/path is retained when possible.
        if index>=PRIMARY:
            low=(index-PRIMARY)*8
            bottom=metas[low:low+4]
            attr=attrs[index-PRIMARY]
        else:
            primary_dir=ROOT/"data/tilesets/primary/general"
            primary_m=words((primary_dir/"metatiles.bin").read_bytes())
            primary_a=words((primary_dir/"metatile_attributes.bin").read_bytes())
            bottom=primary_m[index*8:index*8+4]
            attr=primary_a[index]
        assert len(bottom)==4
        new=PRIMARY+len(attrs)
        upper=[allocate(image,mx*16+dx,my*16+dy,palette)
               for dy in (0,8) for dx in (0,8)]
        metas.extend(bottom+upper)
        attrs.append(attr)
        blocks[offset]=(old&~METATILE_MASK)|new
        if blocked: blocks[offset]=(blocks[offset]&~COLLISION)|0x0400
    d=dojo()
    for my in range(4):
        for mx in range(5):
            x,y=3+mx,12+my
            if (x,y) not in keep:
                install(d,11,mx,my,x,y,True)
    s=sakura()
    for my in range(3):
        for mx in range(3):
            install(s,12,mx,my,tx+mx,ty+my,(mx,my)==(1,2))
    assert blocks[15*WIDTH+5]==words(raw)[15*WIDTH+5]
    assert all(blocks[y*WIDTH+x]==words(raw)[y*WIDTH+x] for x,y in protected)
    assert len(attrs)<=512
    report={"dojo":[3,12,5,4],"sakura":[tx,ty,3,3],
            "new_tiles":len(cache),"new_metatiles":27,"gym_warp_preserved":True}
    print(json.dumps(report,indent=2))
    if not args.apply: return
    # Every check above runs before touching native files.
    full.save(TS/"tiles.png",bits=4)
    (TS/"metatiles.bin").write_bytes(pack(metas))
    (TS/"metatile_attributes.bin").write_bytes(pack(attrs))
    MAP.write_bytes(pack(blocks))
    MARKER.write_text(json.dumps(report,indent=2)+"\n")

if __name__=="__main__":
    main()
