#!/usr/bin/env python3
"""Generate original 4bpp-compatible horizontal sprite strips. Requires Pillow."""
from pathlib import Path
from PIL import Image, ImageDraw
import math, random
OUT = Path(__file__).resolve().parents[1] / "graphics" / "cinematic"
SPECS = {"lightning":(32,64,6), "arc":(32,32,8), "steam":(32,32,8), "shockwave":(32,32,8), "flame":(32,32,8), "dark_energy":(32,32,8)}
PALETTES = {
"lightning":[(48,88,176),(112,192,248),(248,248,248)],
"arc":[(48,88,176),(112,192,248),(248,248,248)],
"steam":[(88,112,128),(168,192,200),(232,240,240)],
"shockwave":[(112,80,48),(208,160,88),(248,224,160)],
"flame":[(176,40,24),(248,112,24),(248,232,104)],
"dark_energy":[(48,24,88),(112,48,168),(216,128,248)]}
def generate(name,w,h,n):
    sheet=Image.new("P",(w*n,h))
    palette=[(0,0,0)]+PALETTES[name]+[(0,0,0)]*12
    sheet.putpalette([v for c in palette for v in c])
    for i in range(n):
        im=Image.new("P",(w,h)); im.putpalette(sheet.getpalette())
        d=ImageDraw.Draw(im); rng=random.Random(2600+i)
        if name in ("lightning","arc"):
            pts=[(w//2,1)] if name=="lightning" else [(1,h//2)]
            for j in range(1,7):
                pts.append((w//2+rng.randint(-9,9),min(h-2,j*(h-2)//6)) if name=="lightning" else (min(w-2,j*(w-2)//6),h//2+rng.randint(-9,9)))
            if i<n-1:
                for width,c in [(5,1),(3,2),(1,3)]: d.line(pts,fill=c,width=width)
        elif name=="shockwave":
            r=3+i*2
            d.ellipse((16-r,16-r,16+r,16+r),outline=1,width=2)
            if i<6: d.ellipse((16-r,16-r,16+r,16+r),outline=3)
        else:
            for j in range(7):
                x=16+rng.randint(-8,8); y=27-(i*3+j*3)%25
                if name=="dark_energy":
                    a=j*math.tau/7+i*.5; x=16+int(math.cos(a)*(5+i)); y=16+int(math.sin(a)*(5+i))
                r=max(1,4-i//3)
                d.ellipse((x-r,y-r,x+r,y+r),fill=1)
                d.ellipse((x-r+1,y-r+1,x+r-1,y+r-1),fill=2)
                d.point((x,y),fill=3)
        sheet.paste(im,(i*w,0))
    assert sheet.mode=="P" and max(sheet.getdata())<16
    OUT.mkdir(parents=True,exist_ok=True)
    sheet.save(OUT/(name+".png"),bits=4,transparency=0)
if __name__=="__main__":
    for name,spec in SPECS.items(): generate(name,*spec)
