"""Read-only audit of native map bytes and retired trainer/flag references."""
import base64
import hashlib
import pathlib
import re
import struct
import subprocess

ROOT = pathlib.Path(__file__).resolve().parents[1]
def blob(path):
    p = ROOT / path
    data = p.read_bytes()
    sha = hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest()
    print(f"BLOB {path} {len(data)} {sha}")
    print(f"BASE64 {path} {base64.b64encode(data).decode()}")
    return data

native = blob("data/layouts/NewMauville_Inside/map.bin")
current = blob("data/layouts/FortreeNullBase_B1F/map.bin")
assert len(native) == len(current) == 41 * 41 * 2
blob("data/layouts/NewMauville_Inside/border.bin")
blob("data/layouts/NewMauville_Entrance/map.bin")
blob("data/layouts/NewMauville_Entrance/border.bin")
for path in ("data/tilesets/secondary/bike_shop/metatile_attributes.bin",
             "data/tilesets/primary/general/metatile_attributes.bin",
             "data/tilesets/secondary/facility/metatile_attributes.bin"):
    if (ROOT / path).is_file():
        blob(path)
blocks = struct.unpack("<1681H", current)
for y in range(41):
    print("GRID", y, " ".join(f"{b:04x}" for b in blocks[y*41:(y+1)*41]))
names = "JARED HUMBERTO EDWARDO FLINT ASHLEY DARIUS".split()
pattern = r"\b(TRAINER_(" + "|".join(names) + r")|FLAG_UNUSED_0x27[3-9A-Fa-f]|FLAG_0x27[3-9A-Fa-f])\b"
result = subprocess.run(["git", "grep", "-n", "-E", pattern, "--", "data", "src", "include", "test", "asm"], cwd=ROOT, text=True, capture_output=True)
print("REFERENCES_BEGIN")
print(result.stdout)
print("REFERENCES_END")
assert result.returncode in (0, 1), result.stderr
