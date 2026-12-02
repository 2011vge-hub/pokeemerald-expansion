#!/usr/bin/env python3
"""Local-only libretro GBA input replay. Never writes the input ROM or save.
Usage: python3 gba_input_qa.py --core mgba_libretro.so --rom candidate.gba
       --save COPY.sav --out qa-run --steps 180:NONE,1:START,60:NONE,1:A,120:NONE
Frames and screenshots establish input execution, not semantic gameplay success.
"""
import argparse
import ctypes as C
import hashlib
import json
import os
from pathlib import Path

P=C.c_void_p
U=C.c_uint
class Game(C.Structure):
    _fields_=[("path",C.c_char_p),("data",P),("size",C.c_size_t),("meta",C.c_char_p)]

ENV=C.CFUNCTYPE(C.c_bool,U,P)
VIDEO=C.CFUNCTYPE(None,P,U,U,C.c_size_t)
AUDIO=C.CFUNCTYPE(None,C.c_int16,C.c_int16)
BATCH=C.CFUNCTYPE(C.c_size_t,P,C.c_size_t)
POLL=C.CFUNCTYPE(None)
INPUT=C.CFUNCTYPE(C.c_int16,U,U,U,U)
BUTTONS={"B":0,"SELECT":2,"START":3,"UP":4,"DOWN":5,"LEFT":6,"RIGHT":7,"A":8,"L":10,"R":11}

def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--core",required=True,type=Path)
    p.add_argument("--rom",required=True,type=Path)
    p.add_argument("--save",type=Path)
    p.add_argument("--out",required=True,type=Path)
    p.add_argument("--steps",default="180:NONE,1:START,60:NONE,1:A,120:NONE")
    p.add_argument("--require-changing-video",action="store_true")
    a=p.parse_args()
    a.out.mkdir(parents=True,exist_ok=False)
    rom=a.rom.resolve()
    save=a.save.resolve() if a.save else None
    before=digest(save) if save else None
    rom_hash=digest(rom)
    # Give the core a separate working directory, even if it uses file-based saves.
    work=a.out.resolve()
    rom_copy=work/"input.gba"
    rom_copy.write_bytes(rom.read_bytes())
    save_data=save.read_bytes() if save else None
    core=C.CDLL(str(a.core.resolve()))
    def bind(name,restype,*args):
        f=getattr(core,name); f.restype=restype; f.argtypes=list(args); return f
    pixel=0
    mask=0
    picture=None
    count=0
    directory=os.fsencode(work)
    @ENV
    def environment(cmd,data):
        nonlocal pixel
        if not data:return False
        if cmd in (9,31): # system/save directory
            C.cast(data,C.POINTER(C.c_char_p))[0]=directory
            return True
        if cmd==10:
            fmt=C.cast(data,C.POINTER(C.c_int))[0]
            if fmt not in (0,1,2):return False
            pixel=fmt
            return True
        if cmd==3:
            C.cast(data,C.POINTER(C.c_bool))[0]=True
            return True
        if cmd==17:
            C.cast(data,C.POINTER(C.c_bool))[0]=False
            return True
        return False
    @VIDEO
    def video(data,w,h,pitch):
        nonlocal picture,count
        if data and w and h:
            bpp=4 if pixel==1 else 2
            picture=(w,h,pixel,b"".join(C.string_at(data+y*pitch,w*bpp) for y in range(h)))
            count+=1
    @AUDIO
    def audio(l,r):pass
    @BATCH
    def batch(data,n):return n
    @POLL
    def poll():pass
    @INPUT
    def input_state(port,device,index,ident):
        if port or device!=1 or index:return 0
        if ident==256:return mask
        return int(bool(mask & (1<<ident))) if ident<16 else 0
    for name,typ,cb in [("environment",ENV,environment),("video_refresh",VIDEO,video),("audio_sample",AUDIO,audio),("audio_sample_batch",BATCH,batch),("input_poll",POLL,poll),("input_state",INPUT,input_state)]:
        bind("retro_set_"+name,None,typ)(cb)
    if bind("retro_api_version",U)()!=1:raise RuntimeError("unsupported libretro API")
    bind("retro_init",None)()
    loaded=False
    results=[]
    try:
        rom_bytes=rom_copy.read_bytes()
        buf=C.create_string_buffer(rom_bytes)
        game=Game(os.fsencode(rom_copy),C.cast(buf,P),len(rom_bytes),None)
        loaded=bind("retro_load_game",C.c_bool,C.POINTER(Game))(C.byref(game))
        if not loaded:raise RuntimeError("ROM rejected")
        memsize=bind("retro_get_memory_size",C.c_size_t,U)
        memdata=bind("retro_get_memory_data",P,U)
        if save_data is not None:
            n=memsize(0)
            addr=memdata(0)
            if n!=len(save_data) or not addr:
                raise RuntimeError(f"save RAM mismatch: core {n} bytes, file {len(save_data)} bytes; no forced conversion")
            C.memmove(addr,save_data,n)
            if C.string_at(addr,n)!=save_data:raise RuntimeError("save copy verification failed")
        run=bind("retro_run",None)
        for i,step in enumerate(a.steps.split(",")):
            number,buttons=step.split(":",1)
            frames=int(number)
            if not 1<=frames<=36000:raise ValueError("invalid frame count")
            mask=0
            for button in buttons.upper().split("+"):
                if button!="NONE":mask|=1<<BUTTONS[button]
            for _ in range(frames):run()
            if picture is None:raise RuntimeError("no video produced")
            w,h,fmt,raw=picture
            rgb=bytearray()
            bpp=4 if fmt==1 else 2
            for off in range(0,len(raw),bpp):
                c=int.from_bytes(raw[off:off+bpp],"little")
                if fmt==1:rgb.extend(((c>>16)&255,(c>>8)&255,c&255))
                elif fmt==2:rgb.extend((((c>>11)&31)*255//31,((c>>5)&63)*255//63,(c&31)*255//31))
                else:rgb.extend((((c>>10)&31)*255//31,((c>>5)&31)*255//31,(c&31)*255//31))
            snap=work/f"frame-{i:03d}.ppm"
            snap.write_bytes(f"P6\n{w} {h}\n255\n".encode()+rgb)
            results.append({"step":step,"frames":frames,"video_callbacks":count,"screenshot":snap.name,"sha256":digest(snap)})
        if a.require_changing_video and len({r["sha256"] for r in results})<2:
            raise RuntimeError("video never changed")
        if save_data is not None:
            n=memsize(0)
            addr=memdata(0)
            if n and addr:(work/"post-run.sav").write_bytes(C.string_at(addr,n))
    finally:
        if loaded:bind("retro_unload_game",None)()
        bind("retro_deinit",None)()
        if save and digest(save)!=before:raise RuntimeError("input save changed")
        if digest(rom)!=rom_hash:raise RuntimeError("input ROM changed")
    report={"rom_sha256":rom_hash,"input_save_sha256":before,"save_copied_into_core":save_data is not None,"steps":results,"scope":"input-driven frame execution only; inspect screenshots for gameplay semantics"}
    (work/"report.json").write_text(json.dumps(report,indent=2)+"\n")
    print(json.dumps(report,indent=2))

if __name__=="__main__":main()
