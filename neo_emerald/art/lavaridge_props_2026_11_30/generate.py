"""Original Lavaridge prop pack; Pillow required. No runtime IDs allocated."""
from pathlib import Path
from PIL import Image, ImageDraw
import struct, json, hashlib
def main():
    out=Path(__file__).parent/'generated_lavaridge_props'
    out.mkdir(exist_ok=True)
    pal=[(0,0,0),(48,32,48),(88,48,64),(144,72,96),(200,104,136),(248,160,184),(248,216,216),(104,64,40),(160,104,64),(216,160,104),(48,48,56),(88,88,96),(144,144,152),(200,200,200),(248,224,136),(248,248,224)]
    im=Image.new('P',(64,32)); im.putpalette([v for rgb in pal for v in rgb]+[0]*720)
    d=ImageDraw.Draw(im)
    # Sakura: asymmetric clusters, dark outline and branching trunk.
    d.polygon([(13,30),(14,20),(9,15),(12,14),(16,19),(20,12),(23,13),(18,23),(19,30)],fill=7)
    d.line([(16,29),(16,20),(21,14)],fill=8,width=2)
    for x,y,w,h in [(2,7,14,13),(9,1,15,15),(18,5,13,15),(5,12,15,11),(15,11,14,11)]:
        d.ellipse((x,y,x+w-1,y+h-1),fill=2)
        d.ellipse((x+1,y+1,x+w-2,y+h-3),fill=4)
        d.ellipse((x+2,y+1,x+w-4,y+h-5),fill=5)
        d.point((x+4,y+3),fill=6)
    # stone lantern, 16x32
    d.polygon([(34,12),(39,6),(42,6),(46,12),(47,14),(33,14)],fill=10)
    d.line([(35,12),(40,8),(45,12)],fill=12,width=2)
    d.rectangle((36,15,44,21),fill=11);d.rectangle((38,16,42,19),fill=14)
    d.rectangle((39,22,41,27),fill=12);d.rectangle((35,28,45,30),fill=10)
    d.line((36,28,44,28),fill=13)
    # torii gate segment: red lacquer and dark roof cap
    d.rectangle((50,9,53,30),fill=3);d.rectangle((59,9,62,30),fill=3)
    d.line((51,10,51,29),fill=5);d.line((60,10,60,29),fill=5)
    d.rectangle((48,12,63,14),fill=2);d.line((49,12,62,12),fill=4)
    d.polygon([(48,4),(52,6),(59,6),(63,4),(63,9),(48,9)],fill=1)
    d.line((49,7,62,7),fill=3)
    im.save(out/'tiles.png',transparency=0,bits=4)
    raw=bytearray()
    for ty in range(0,32,8):
        for tx in range(0,64,8):
            for y in range(ty,ty+8):
                for x in range(tx,tx+8,2):
                    raw.append(im.getpixel((x,y)) | im.getpixel((x+1,y))<<4)
    assert len(raw)==1024 and max(im.getdata())<16
    (out/'tiles.4bpp').write_bytes(raw)
    (out/'palette.gbapal').write_bytes(b''.join(struct.pack('<H',(r>>3)|((g>>3)<<5)|((b>>3)<<10)) for r,g,b in pal))
    (out/'palette.pal').write_text('JASC-PAL\n0100\n16\n'+'\n'.join(' '.join(map(str,c)) for c in pal)+'\n')
    preview=Image.new('RGB',im.size,(112,100,84)); preview.paste(im.convert('RGB'),mask=im.point(lambda p:255 if p else 0).convert('L'));preview.resize((256,128),Image.Resampling.NEAREST).save(out/'preview.png')
    meta={'tile_order':'row-major 8x8','metatiles':[{'name':name,'cells':[[[y*16+x*2,y*16+x*2+1,y*16+x*2+8,y*16+x*2+9] for x in range(start,start+width)] for y in range(2)],'collision':collision} for name,start,width,collision in [('sakura',0,2,[[0,0],[1,1]]),('lantern',2,1,[[0],[1]]),('torii',3,1,[[0],[1]])]],'notes':'Local tile indices only; allocate palette bank and tile IDs after checking secondary tileset. Upper cells require foreground overlay. Preserve all existing map warps and events. Torii is decorative, not a traversable gate.'}
    (out/'metatiles.json').write_text(json.dumps(meta,indent=2))
    (out/'sha256.json').write_text(json.dumps({p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in sorted(out.iterdir()) if p.name!='sha256.json'},indent=2))
if __name__=='__main__': main()
