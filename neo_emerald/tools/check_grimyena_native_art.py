#!/usr/bin/env python3
"""Strict native Grimyena resource acceptance for the isolated artwork branch."""
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
GFX = ROOT / "graphics/pokemon/grimyena"

def palette(name):
    lines = (GFX / name).read_text().splitlines()
    assert lines[:3] == ["JASC-PAL", "0100", "16"], name
    colors = [tuple(map(int, row.split())) for row in lines[3:]]
    assert len(colors) == 16
    assert all(len(c) == 3 and all(0 <= x <= 248 and x % 8 == 0 for x in c) for c in colors)
    return colors

def sprite(name, size):
    p = GFX / name
    raw = p.read_bytes()
    assert raw[:8] == b"\x89PNG\r\n\x1a\n"
    assert raw[24:26] == bytes((4, 3)), name
    im = Image.open(p)
    assert im.mode == "P" and im.size == size and im.info.get("transparency") == 0, name
    assert max(im.getdata()) < 16
    return im

front = sprite("anim_front.png", (64, 128))
back = sprite("back.png", (64, 64))
icon = sprite("icon.png", (32, 64))
normal = palette("normal.pal")
shiny = palette("shiny.pal")
blue = palette("shiny_blue_candidate.pal")
assert normal != shiny and shiny != blue
for im in (front, back):
    p = im.getpalette()
    assert [tuple(p[i:i+3]) for i in range(0, 48, 3)] == normal
a, b = front.crop((0, 0, 64, 64)), front.crop((0, 64, 64, 128))
assert a.tobytes() != b.tobytes(), "duplicate battle animation frames"
assert a.getbbox() and b.getbbox()
with Image.open(ROOT / "graphics/pokemon/mightyena/icon_gba.png") as original:
    assert original.getpalette()[:48] == icon.getpalette()[:48]
print("PASS indexed sprites, shared battle palette, two distinct frames, existing icon palette ABI; visual gameplay acceptance still required")
