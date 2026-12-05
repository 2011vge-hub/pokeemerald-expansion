#!/usr/bin/env python3
"""Standalone Lavaridge shrine staging asset; no production IDs allocated."""
from pathlib import Path
from PIL import Image, ImageDraw
import struct, json
out=Path(__file__).parent/'generated'
out.mkdir(exist_ok=True)
# RGB555-aligned palette, index zero transparent
p=[(0,0,0),(49,41,41),(82,49,41),(132,65,49),(189,90,65),(230,140,90),(247,197,132),(74,82,90),(115,123,132),(165,173,173),(222,222,206),(49,82,57),(82,132,74),(132,173,99),(206,115,140),(247,181,197)]
im=Image.new('P',(32,32)); im.putpalette([c for rgb in p for c in rgb]+[0]*720)
d=ImageDraw.Draw(im)
# Torii, front-facing, four 16x16 metatiles
d.polygon([(0,5),(4,3),(27,3),(31,5),(30,9),(1,9)],fill=1)
d.rectangle((2,5,29,7),fill=4)
d.line((4,4,27,4),fill=5)
for x in (5,24):
    d.rectangle((x,8,x+3,29),fill=2)
    d.rectangle((x,9,x+1,27),fill=4)
    d.rectangle((x-1,28,x+4,31),fill=7)
    d.line((x-1,28,x+4,28),fill=9)
d.rectangle((2,12,29,15),fill=2)
d.line((2,12,29,12),fill=5)
d.rectangle((14,8,17,14),fill=3)
im.save(out/'torii.png',bits=4,transparency=0)
raw=bytearray()
for ty in range(0,32,8):
    for tx in range(0,32,8):
        for y in range(ty,ty+8):
            for x in range(tx,tx+8,2):
                raw.append(im.getpixel((x,y)) | im.getpixel((x+1,y))<<4)
assert len(raw)==512 and max(im.getdata())<16
for i in range(1024):
    t,q=divmod(i,64); y,x=divmod(q,8)
    assert ((raw[i//2]>>(4*(i%2)))&15)==im.getpixel((t%4*8+x,t//4*8+y))
(out/'torii.4bpp').write_bytes(raw)
(out/'torii.gbapal').write_bytes(b''.join(struct.pack('<H',(r>>3)|((g>>3)<<5)|((b>>3)<<10)) for r,g,b in p))
(out/'torii.pal').write_text('JASC-PAL\n0100\n16\n'+'\n'.join(' '.join(map(str,c)) for c in p)+'\n')
im.resize((256,256),Image.Resampling.NEAREST).save(out/'torii_preview.png',transparency=0)
# Local tile indices only; collision is a proposal, not engine flags.
(out/'metatile_staging.json').write_text(json.dumps({'tile_order':'row-major 8x8','palette_slot':None,'metatiles':[{'local_tiles':[0,1,4,5],'collision':'solid'},{'local_tiles':[2,3,6,7],'collision':'solid'},{'local_tiles':[8,9,12,13],'collision':'solid'},{'local_tiles':[10,11,14,15],'collision':'solid'}],'warps':[]},indent=2))
print('Verified 16 tiles, 512 bytes, 16 palette entries, pixel roundtrip')
