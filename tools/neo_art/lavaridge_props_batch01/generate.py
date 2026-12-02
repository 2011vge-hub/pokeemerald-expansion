"""Original 4bpp Lavaridge prop source; standalone staging, not a live tileset.
Run with Python 3 and Pillow. Outputs indexed PNG, GBA tile bytes, JASC palette,
and a rendered contact sheet. Local tile indices require relocation before use.
"""
from pathlib import Path
from PIL import Image, ImageDraw
import struct, json
out=Path(__file__).resolve().parent / "generated"
out.mkdir(exist_ok=True)
palette=[(0,0,0),(48,40,48),(80,72,80),(120,112,112),(168,160,144),(224,216,192),(112,64,48),(168,88,64),(208,128,96),(144,56,96),(208,96,144),(248,160,192),(248,216,224),(64,112,88),(112,160,104),(248,224,144)]
im=Image.new("P",(64,32),0)
im.putpalette([v for rgb in palette for v in rgb]+[0]*720)
d=ImageDraw.Draw(im)
# Stone lantern, 16x32
d.polygon([(0,12),(7,5),(15,12),(13,14),(2,14)],fill=2)
d.line([(2,12),(7,7),(13,12)],fill=4)
d.rectangle((4,15,11,20),fill=3); d.rectangle((6,16,9,19),fill=15)
d.rectangle((6,21,9,27),fill=3); d.rectangle((3,28,12,30),fill=2)
d.line((4,28,11,28),fill=5)
# Torii, 32x32
d.rectangle((20,10,23,30),fill=6); d.rectangle((40,10,43,30),fill=6)
d.line((21,11,21,29),fill=8); d.line((41,11,41,29),fill=8)
d.rectangle((18,13,45,16),fill=7)
d.polygon([(16,4),(23,7),(40,7),(47,4),(46,10),(17,10)],fill=1)
d.rectangle((18,10,45,12),fill=7); d.rectangle((30,10,33,15),fill=8)
# Sakura sapling, 16x32
d.rectangle((55,15,57,30),fill=6); d.line((56,20,51,15),fill=6)
for x,y in [(49,8),(55,4),(60,8),(52,12),(59,13)]:
    d.ellipse((x-2,y-3,min(63,x+4),y+4),fill=9)
    d.ellipse((x-1,y-2,min(63,x+3),y+2),fill=11)
    d.point((x,y-1),fill=12)
d.rectangle((54,29,58,30),fill=6)
assert im.mode=="P" and max(im.getdata())<16
im.save(out/"props.png",bits=4,transparency=0)
raw=bytearray()
for ty in range(0,32,8):
    for tx in range(0,64,8):
        for y in range(ty,ty+8):
            for x in range(tx,tx+8,2):
                raw.append(im.getpixel((x,y)) | (im.getpixel((x+1,y))<<4))
assert len(raw)==1024
(out/"props.4bpp").write_bytes(raw)
(out/"props.pal").write_text("JASC-PAL\n0100\n16\n"+"".join("%d %d %d\n"%rgb for rgb in palette))
# Four 16x16 columns, two rows; upper layer uses local tile indices.
meta=[]
for y in range(2):
    for x in range(4):
        t=y*16+x*2
        meta.append({"local_tiles":[t,t+1,t+8,t+9],"collision":"solid" if y==1 else "requires_layer_review"})
(out/"metatile_staging.json").write_text(json.dumps(meta,indent=2))
preview=Image.new("RGB",im.size,(104,128,96))
preview.paste(im.convert("RGB"),mask=im.point(lambda p:255 if p else 0,mode="L"))
preview.resize((384,192),Image.Resampling.NEAREST).save(out/"preview.png")
print("32 tiles, 1024 bytes, 16 palette entries; staging only")
