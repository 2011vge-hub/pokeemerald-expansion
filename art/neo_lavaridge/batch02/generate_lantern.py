"""Original Lavaridge stone lantern; isolated candidate, not installed."""
from pathlib import Path
from PIL import Image
import struct
out = Path(__file__).parent / "generated"
out.mkdir(exist_ok=True)
rows = [".......11.......","......1221......",".....123321.....","....12333321....","...1111111111...","....14444441....","....14566541....","....14566541....","....14444441....",".....111111.....","......1221......","......1231......","......1231......",".....112211.....","....12222221....","...1111111111..."]
palette = [[0,0,0],[48,48,56],[112,112,112],[168,168,160],[72,64,64],[248,184,80],[248,232,152]]
palette += [[0,0,0]] * (16-len(palette))
pixels = [[0 if c == "." else int(c) for c in row] for row in rows]
assert len(pixels)==16 and all(len(row)==16 for row in pixels)
assert all(0<=v<16 for row in pixels for v in row)
im=Image.new("P",(16,16))
im.putpalette([v for rgb in palette for v in rgb]+[0]*720)
im.putdata([v for row in pixels for v in row])
im.save(out/"lantern.png",bits=4,transparency=0)
im.resize((128,128),Image.Resampling.NEAREST).save(out/"lantern_preview.png")
raw=bytes(pixels[y][x]|(pixels[y][x+1]<<4) for ty in (0,8) for tx in (0,8) for y in range(ty,ty+8) for x in range(tx,tx+8,2))
assert len(raw)==128
(out/"lantern.4bpp").write_bytes(raw)
(out/"lantern.gbapal").write_bytes(b"".join(struct.pack("<H",(r>>3)|((g>>3)<<5)|((b>>3)<<10)) for r,g,b in palette))
(out/"lantern.pal").write_text("JASC-PAL\n0100\n16\n"+"".join(f"{r} {g} {b}\n" for r,g,b in palette))
