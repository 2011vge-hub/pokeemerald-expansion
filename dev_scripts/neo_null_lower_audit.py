import pathlib,base64,hashlib,subprocess
root=pathlib.Path(".")
for path in ["data/layouts/FortreeNullBase_B1F/map.bin","data/layouts/FortreeNullBase_B2F/map.bin","data/tilesets/secondary/bike_shop/metatiles.bin","data/tilesets/secondary/bike_shop/metatile_attributes.bin","data/tilesets/primary/general/metatile_attributes.bin","data/tilesets/secondary/facility/metatile_attributes.bin"]:
 b=(root/path).read_bytes()
 print("BLOB",path,len(b),hashlib.sha1(b"blob "+str(len(b)).encode()+b"\0"+b).hexdigest())
 print("BASE64",path,base64.b64encode(b).decode())
print("REFS_BEGIN")
p=subprocess.run(["git","grep","-n","-E",r"\b(TRAINER_(SAMANTHA|MAURA|SYLVIA|NATE|KATHLEEN|CLIFFORD|MACEY|NICHOLAS)|FLAG_(UNUSED_)?0x(27[C-F]|28[0-9A-F]))\b","--","data","src","include","test","asm"],capture_output=True,text=True)
print(p.stdout)
assert p.returncode in (0,1)
print("REFS_END")
