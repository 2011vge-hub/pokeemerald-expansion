#!/usr/bin/env python3
from pathlib import Path
import subprocess, zipfile, hashlib, json
ROOT=Path(__file__).resolve().parents[2]
BASE="249cde2a953970cc8b387361ea874efca2cd700b"
def git(*args):
    return subprocess.check_output(["git",*args],cwd=ROOT)
changed=git("diff","--name-only","--diff-filter=DM","-z",BASE,"HEAD").decode().strip("\0").split("\0")
entries=[]
with zipfile.ZipFile(ROOT/"retired-assets.zip","w",zipfile.ZIP_DEFLATED) as z:
    for path in sorted(set(filter(None,changed))):
        data=git("show",BASE+":"+path)
        z.writestr("original/"+path,data)
        entries.append({"path":path,"bytes":len(data),"sha256":hashlib.sha256(data).hexdigest()})
    z.writestr("MANIFEST.json",json.dumps({"source_commit":BASE,"files":entries},indent=2))
print("ARCHIVED ORIGINALS",len(entries),"files",sum(x["bytes"] for x in entries),"uncompressed bytes")
print("ARCHIVE SHA256",hashlib.sha256((ROOT/"retired-assets.zip").read_bytes()).hexdigest())
