import pathlib,base64,hashlib,subprocess
for path in ["data/layouts/FortreeNullBase_B1F/map.bin","data/layouts/FortreeNullBase_B2F/map.bin","data/layouts/FortreeNullBase_B3F/map.bin","data/layouts/MossdeepCity_RangerBase_2F/map.bin","data/tilesets/secondary/neo_null_facility/metatiles.bin","data/tilesets/secondary/neo_null_facility/metatile_attributes.bin","data/tilesets/secondary/facility/metatile_attributes.bin","data/layouts/FortreeCity_Gym/map.bin"]:
 b=pathlib.Path(path).read_bytes()
 print("BLOB",path,len(b),hashlib.sha1(b"blob "+str(len(b)).encode()+b"\0"+b).hexdigest())
 print("BASE64",path,base64.b64encode(b).decode())
p=subprocess.run(["git","grep","-n","-E",r"\b(TRAINER_(MACEY|NICHOLAS)|FLAG_(UNUSED_)?0x28[3-9A-D]|FLAG_NEO_(ARCHIVE_REPORTED|FORTREE_REPORT))\b","--","data","src","include","test","asm"],capture_output=True,text=True)
print("REFS_BEGIN");print(p.stdout);print("REFS_END")
assert p.returncode in (0,1)
p=subprocess.run(["git","grep","-n","-i","-E","gender|moves:|minimize","--","tools/trainerproc"],capture_output=True,text=True)
print("PARSER_BEGIN");print(p.stdout[:16000]);print("PARSER_END")
