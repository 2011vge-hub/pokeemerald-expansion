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
    p.add_argument("--steps-file",type=Path,help="Text file with comma-separated frame:button steps")
    p.add_argument("--checkpoint-every",type=int,default=0,help="Write private emulator state every N steps (0 disables)")
    p.add_argument("--resume",type=Path,help="Checkpoint JSON from the same ROM and core; never resume from a SAVING screen")
    p.add_argument("--guard-native-save",action="store_true",help="Require one uninterrupted native save, intact backup and stable battery; publish final checkpoint only")
    p.add_argument("--inspect-memory",action="store_true",help="Report read-only memory sizes and SHA-256 at each step")
    a=p.parse_args()
    if a.checkpoint_every < 0: p.error("checkpoint interval must be nonnegative")
    if a.resume and a.save: p.error("resume and battery save are mutually exclusive")
    steps=a.steps_file.read_text().strip() if a.steps_file else a.steps
    if a.guard_native_save:
        if not (a.save or a.resume) or a.checkpoint_every:
            p.error("guarded native save needs an input battery/checkpoint and no interval checkpoints")
        from check_native_save_transition import inspect, verify
    core_hash=digest(a.core)
    resume_data=json.loads(a.resume.read_text()) if a.resume else None
    if resume_data and (resume_data.get("version")!=1 or resume_data.get("core_sha256")!=core_hash or resume_data.get("rom_sha256")!=digest(a.rom)):
        p.error("checkpoint ROM/core mismatch")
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
        serialize_size=bind("retro_serialize_size",C.c_size_t)
        serialize=bind("retro_serialize",C.c_bool,P,C.c_size_t)
        unserialize=bind("retro_unserialize",C.c_bool,P,C.c_size_t)
        if resume_data:
            # Companion state is fixed to the metadata stem, not a path from JSON.
            state_path=a.resume.with_suffix(".state")
            state=state_path.read_bytes()
            if digest(state_path)!=resume_data.get("state_sha256") or len(state)!=resume_data.get("size"):
                raise RuntimeError("checkpoint integrity mismatch")
            if len(state)!=serialize_size() or not unserialize(C.create_string_buffer(state),len(state)):
                raise RuntimeError("checkpoint rejected by core")
            # mGBA state serialization does not preserve cartridge battery RAM.
            if resume_data.get("save_size"):
                battery=a.resume.with_suffix(".sav")
                raw_save=battery.read_bytes()
                n=memsize(0); addr=memdata(0)
                if not addr or len(raw_save)!=n or n!=resume_data["save_size"] or digest(battery)!=resume_data["save_sha256"]:
                    raise RuntimeError("checkpoint battery integrity mismatch")
                C.memmove(addr,raw_save,n)
                if C.string_at(addr,n)!=raw_save: raise RuntimeError("checkpoint battery restore failed")
        run=bind("retro_run",None)
        def read_battery():
            n=memsize(0); addr=memdata(0)
            if not addr or not n: raise RuntimeError("battery RAM unavailable")
            return C.string_at(addr,n)
        guard_before=None
        guard_report=None
        if a.guard_native_save:
            guard_before=read_battery()
            inspect(guard_before)
        sequence=steps.split(",")
        for i,step in enumerate(sequence):
            number,buttons=step.split(":",1)
            frames=int(number)
            if not 1<=frames<=36000:raise ValueError("invalid frame count")
            mask=0
            for button in buttons.upper().split("+"):
                if button!="NONE":mask|=1<<BUTTONS[button]
            for _ in range(frames):run()
            if a.guard_native_save and i+1==len(sequence):
                after=read_battery()
                mask=0
                for _ in range(180):run()
                settled=read_battery()
                guard_report=verify(guard_before,after,settled)
                guard_report["settle_frames"]=180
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
            if a.inspect_memory:
                results[-1]["memory"]={}
                for ident,name in ((0,"save"),(2,"system"),(3,"video")):
                    n=memsize(ident); addr=memdata(ident)
                    if n and addr:
                        results[-1]["memory"][name]={"size":n,"sha256":hashlib.sha256(C.string_at(addr,n)).hexdigest()}
            if (a.checkpoint_every and (i+1)%a.checkpoint_every==0) or (a.guard_native_save and i+1==len(sequence)):
                n=serialize_size()
                if not n: raise RuntimeError("core does not support checkpoints")
                state=C.create_string_buffer(n)
                if not serialize(state,n): raise RuntimeError("checkpoint serialization failed")
                state_path=work/f"checkpoint-{i:03d}.state"
                state_path.write_bytes(state.raw)
                meta={"version":1,"core_sha256":core_hash,"rom_sha256":rom_hash,"size":n,"state_sha256":digest(state_path)}
                n=memsize(0); addr=memdata(0)
                if n and addr:
                    battery=state_path.with_suffix(".sav")
                    battery.write_bytes(C.string_at(addr,n))
                    meta.update(save_size=n,save_sha256=digest(battery))
                state_path.with_suffix(".json").write_text(json.dumps(meta,indent=2)+"\n")
                results[-1]["checkpoint"]=state_path.with_suffix(".json").name
        if a.require_changing_video and len({r["sha256"] for r in results})<2:
            raise RuntimeError("video never changed")
        if save_data is not None or resume_data:
            n=memsize(0)
            addr=memdata(0)
            if n and addr:(work/"post-run.sav").write_bytes(C.string_at(addr,n))
    finally:
        if loaded:bind("retro_unload_game",None)()
        bind("retro_deinit",None)()
        if save and digest(save)!=before:raise RuntimeError("input save changed")
        if digest(rom)!=rom_hash:raise RuntimeError("input ROM changed")
    report={"rom_sha256":rom_hash,"input_save_sha256":before,"save_copied_into_core":save_data is not None,"steps":results,"scope":"input-driven frame execution only; inspect screenshots for gameplay semantics"}
    if a.guard_native_save: report["native_save_guard"]=guard_report
    (work/"report.json").write_text(json.dumps(report,indent=2)+"\n")
    print(json.dumps(report,indent=2))

if __name__=="__main__":main()
