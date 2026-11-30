#!/usr/bin/env python3
"""Fail closed on unexpected references to the retired Kanto ferry."""
from pathlib import Path
import re, subprocess
root=Path(__file__).resolve().parents[2]
names=("DoSeagallopFerryScene","GetSeagallopNumber","IsPlayerLeftOfVermilionSailor")
# Confirm the map scripts are actually guarded in the assembler, not merely
# named FRLG. Any other reference needs a separate manual audit.
guarded=set()
active=False
for line in (root/"data/event_scripts.s").read_text().splitlines():
    if line.strip()==".if IS_FRLG": active=True
    elif line.strip()==".endif": active=False
    elif active:
        m=re.search(r'\.include\s+"([^"]+)"',line)
        if m: guarded.add(m[1])
assert "data/scripts/seagallop.inc" in guarded
cmd=["git","grep","-n","-w"]
for n in names: cmd+=["-e",n]
cmd+=["--","src","data","include","asm"]
p=subprocess.run(cmd,cwd=root,text=True,capture_output=True)
assert p.returncode in (0,1),p.stderr
unexpected=[]
for row in p.stdout.splitlines():
    path,lineno,content=row.split(":",2)
    if path in guarded or path=="src/seagallop.c": continue
    if path=="data/specials.inc" and re.match(r'\s*def_special\s+',content): continue
    if path.startswith("include/") and re.fullmatch(r'\s*(?:extern\s+)?(?:void|u8|bool8)\s+(?:'+ '|'.join(names)+r')\s*\(void\)\s*;\s*',content): continue
    # Kanto map metadata may refer to guarded scripts, not these C functions;
    # do not blanket-exempt metadata, C code, or unrelated FRLG-named files.
    unexpected.append(row)
print(p.stdout)
if unexpected:
    raise SystemExit("Unexpected reference(s); retirement rejected:\n"+"\n".join(unexpected))
print("Kanto ferry reference gate passed.")
