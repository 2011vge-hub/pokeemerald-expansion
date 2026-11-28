#!/usr/bin/env python3
"""Native Relicrest scenery pass; deterministic build-time assets, not concept art.
Only the dedicated Relicrest facade tiles and new cave slots are modified.
No map IDs, event coordinates, collision flags, warp IDs or palettes change.
"""
from pathlib import Path
from PIL import Image, ImageDraw
import struct
import re
import json

ROOT = Path(__file__).resolve().parents[2]
def words(path):
    raw = path.read_bytes()
    assert len(raw) % 2 == 0
    return list(struct.unpack("<%dH" % (len(raw)//2), raw))
def write(path, data):
    path.write_bytes(struct.pack("<%dH" % len(data), *data))
def canvas(bg):
    im = Image.new("P", (16,16), bg)
    return im, ImageDraw.Draw(im)
def put(atlas, start, im):
    for k in range(4):
        x,y=(k%2)*8,(k//2)*8
        slot=start+k
        atlas.paste(im.crop((x,y,x+8,y+8)), ((slot%16)*8,(slot//16)*8))
def save(atlas, path):
    assert atlas.mode=="P" and max(atlas.getdata())<16
    atlas.save(path, bits=4)
def atlas(path, height):
    with Image.open(path) as src:
        src.load()
        assert src.mode=="P" and src.width==128 and src.height<=height
        out=Image.new("P",(128,height),0)
        out.putpalette(src.getpalette())
        out.paste(src,(0,0))
    return out

# Relicrest-specific sandstone facade: repeating raised roof ribs and
# staggered ashlar blocks with shaded mortar, using existing bank 6.
def roof():
    im,d=canvas(13)
    for y in (0,8):
        d.line((0,y,15,y),fill=14)
        d.line((0,y+1,15,y+1),fill=12)
        d.line((0,y+2,15,y+2),fill=11)
        for x in ((0,8) if y==0 else (4,12)):
            d.line((x,y+3,x,y+7),fill=14)
    return im
def wall():
    im,d=canvas(12)
    for y in (0,8):
        d.line((0,y,15,y),fill=14)
        d.line((0,y+1,15,y+1),fill=11)
        for x in ((0,8) if y==0 else (4,12)):
            d.line((x,y+2,x,y+7),fill=14)
            d.point((x+1,y+2),fill=11)
    return im

def prop(kind):
    # Existing cave bank 6 has cream sandstone, dark brown and ivory.
    im,d=canvas(3)
    d.line((0,15,15,15),fill=5)
    if kind=="ammonite":
        d.ellipse((2,1,13,13),fill=6,outline=7)
        d.ellipse((3,2,12,12),fill=2,outline=5)
        d.arc((4,3,11,10),0,325,fill=6,width=1)
        d.arc((6,5,10,9),20,345,fill=5,width=1)
        d.point((8,7),fill=7)
        d.line((4,12,11,12),fill=1)
    elif kind=="rib":
        d.rectangle((1,1,14,13),fill=5,outline=7)
        d.rectangle((2,2,13,12),fill=3)
        d.line((3,4,12,4),fill=1,width=2)
        for x in (4,6,8,10):
            d.line((x,5,x+1,8,x,10),fill=8)
            d.point((x+1,9),fill=2)
        d.line((2,13,13,13),fill=2)
    elif kind=="case":
        d.rectangle((1,2,14,13),fill=6,outline=7)
        d.rectangle((2,3,13,9),fill=2)
        d.line((3,4,12,4),fill=8)
        d.polygon([(5,8),(7,5),(10,6),(11,8)],fill=1,outline=5)
        d.rectangle((3,11,12,12),fill=4)
        d.point((7,11),fill=8)
    elif kind=="bench":
        d.rectangle((1,5,14,13),fill=6,outline=7)
        d.rectangle((1,3,14,7),fill=4,outline=5)
        d.line((2,4,13,4),fill=2)
        d.rectangle((4,5,6,6),fill=8)
        d.line((9,5,12,6),fill=1)
        d.line((3,9,3,13),fill=7)
        d.line((12,9,12,13),fill=7)
    elif kind=="support":
        d.rectangle((1,2,14,4),fill=5,outline=7)
        d.rectangle((2,5,4,14),fill=6,outline=7)
        d.rectangle((11,5,13,14),fill=6,outline=7)
        d.line((4,6,7,4),fill=2)
        d.line((11,6,8,4),fill=2)
        d.line((3,6,3,12),fill=4)
        d.line((12,6,12,12),fill=4)
    elif kind=="lantern":
        d.rectangle((5,4,10,11),fill=6,outline=7)
        d.rectangle((6,5,9,9),fill=1)
        d.line((6,6,9,6),fill=8)
        d.line((5,3,10,3),fill=7)
        d.arc((6,0,9,5),180,360,fill=7)
        d.rectangle((4,12,11,13),fill=5,outline=7)
    else:
        raise ValueError(kind)
    return im

def main():
    mau=ROOT/"data/tilesets/secondary/mauville"
    m=words(mau/"metatiles.bin")
    assert len(m)==512*8
    assert m[-16:-12]==[0x63f7,0x63f8,0x63f9,0x63fa]
    assert m[-8:-4]==[0x63fb,0x63fc,0x63fd,0x63fe]
    assert not any(1015 <= (x&1023) <= 1022 for x in m[:-16]), "Facade slots shared"
    p=mau/"tiles.png"
    a=atlas(p,256)
    put(a,503,roof())
    put(a,507,wall())
    save(a,p)

    cave=ROOT/"data/tilesets/secondary/cave"
    p=cave/"tiles.png"
    m=words(cave/"metatiles.bin")
    attrs=words(cave/"metatile_attributes.bin")
    names=["ammonite","rib","case","bench","support","lantern"]
    assert len(m) in (433*8,439*8) and len(attrs)==len(m)//8
    assert max(x&1023 for x in m[:433*8]) < 512+485
    a=atlas(p,256)
    new=[]
    for i,name in enumerate(names):
        slot=485+i*4
        put(a,slot,prop(name))
        new.extend([0x6000|512|(slot+j) for j in range(4)]+[0]*4)
    if len(m)==439*8:
        assert m[433*8:]==new and attrs[433:]==[0]*6, "Conflicting metatiles"
    else:
        write(cave/"metatiles.bin",m+new)
        write(cave/"metatile_attributes.bin",attrs+[0]*6)
    save(a,p)
    header=ROOT/"src/data/tilesets/graphics.h"
    src=header.read_text()
    src,n=re.subn(r'(gTilesetTiles_Cave\[\].*?-num_tiles )(485|509)(?= )',r'\g<1>509',src)
    assert n==1
    header.write_text(src)

    # Replace pre-existing blocked decorative props, preserving upper
    # collision/elevation bits. No new obstacles on the playable route.
    placements={
        "Relicrest_Lab":(18,14,[(3,3,0x3a8,0),(4,3,0x3a9,2),(5,3,0x3aa,1),(7,3,0x3a8,0),(8,3,0x3a9,2),(9,3,0x3aa,1),(11,3,0x3a8,0),(12,3,0x3a9,2),(13,3,0x3aa,1),(2,5,0x3ae,3),(15,5,0x3ae,3)]),
        "Relicrest_Gym":(18,22,[(3,3,0x3aa,1),(4,3,0x3a9,0),(13,3,0x3aa,1),(14,3,0x3a9,0),(3,6,0x3a8,2),(14,6,0x3a8,2),(2,12,0x3aa,1),(15,12,0x3aa,1)]),
        "Relicrest_Excavation":(24,20,[(3,3,0x3a8,0),(20,3,0x3aa,1),(10,2,0x3a9,3),(14,2,0x3a9,3),(7,4,0x3af,4),(17,4,0x3af,4),(7,8,0x3af,4),(17,8,0x3af,4),(7,11,0x3af,4),(17,11,0x3af,4),(3,12,0x3ae,5),(20,12,0x3ae,5)])
    }
    for name,(w,h,items) in placements.items():
        mp=ROOT/"data/layouts"/name/"map.bin"
        data=words(mp)
        assert len(data)==w*h
        events=json.loads((ROOT/"data/maps"/name/"map.json").read_text())
        reserved={(o["x"],o["y"]) for key in ("object_events","warp_events","coord_events","bg_events") for o in events[key]}
        for x,y,old,k in items:
            assert (x,y) not in reserved,(name,x,y)
            idx=y*w+x
            new_id=0x3b1+k
            assert (data[idx]&1023) in (old,new_id),(name,x,y,hex(data[idx]))
            assert (data[idx]>>10)&3,(name,x,y,"must remain blocked")
            data[idx]=(data[idx]&0xfc00)|new_id
        write(mp,data)
        print(name, len(items), "decorative placements, event coordinates unchanged")
    print("Relicrest sandstone facade + six indexed cave props installed; 509/512 secondary tile slots.")

if __name__=="__main__":
    main()
