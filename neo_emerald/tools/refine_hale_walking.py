#!/usr/bin/env python3
"""Hand-pixelled Commander Hale head pass from approved November 28 reference.
Retains native Expert-derived body/stride and palette; no resize or palette swap.
Battle, dialogue and special poses are separate outstanding assets.
"""
from pathlib import Path
from PIL import Image
FRONT=(
'0000700070000000',
'0000777777000000',
'0077d7d7d7700000',
'0007dd5ddd777000',
'007dd5dddddd7000',
'007ddddd777d7000',
'007d7721117d7000',
'0073211111237000',
'00321f11f1230000',
'0032111111230000',
'0003212212300000',
'0000433334000000',
)
BACK=(
'0000700070000000',
'0000777777000000',
'0077d7d7d7700000',
'0007dd5ddd777000',
'007dd5dddddd7000',
'007ddddd5ddd7000',
'007ddd5dddd77000',
'007ddddddd777000',
'007dd7ddd7777000',
'0007d77777700000',
'0000777777000000',
'0000322230000000',
)
SIDE=(
'0000070000000000',
'0000770770000000',
'0007d7d7d7700000',
'007dd5dddd777000',
'007dd5dddddd7000',
'0077721dddd77000',
'0032111dddd77000',
'0032f11d7dd77000',
'032211123dd70000',
'0032111237770000',
'0003323347000000',
'0000444440000000',
)
def main():
    root=Path(__file__).resolve().parents[2]
    path=root/'graphics/object_events/pics/people/neo_hale_walking.png'
    with Image.open(path) as img:
        assert img.mode=='P' and img.size==(144,32)
        assert img.getpalette()[21:24]==[16,24,49], 'Hale palette changed'
        out=img.copy()
        for i,design in enumerate((FRONT,BACK,SIDE,FRONT,FRONT,BACK,BACK,SIDE,SIDE)):
            dy=0 if i<3 else 1
            for y,row in enumerate(design,10+dy):
                assert len(row)==16
                for x,c in enumerate(row):
                    out.putpixel((i*16+x,y),int(c,16))
        assert max(out.getdata())<16
        assert out.getpalette()==img.getpalette()
    out.save(path,bits=4,transparency=0)
    print('Hale: nine native indexed walk frames refined; runtime review pending.')
if __name__=='__main__':
    main()
