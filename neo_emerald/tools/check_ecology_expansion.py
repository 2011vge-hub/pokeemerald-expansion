#!/usr/bin/env python3
import json,re
from pathlib import Path
R=Path(__file__).resolve().parents[2]
def read(p):return (R/p).read_text()
manifest=json.loads(read("neo_emerald/design/ecology_expansion_phase1.json"))
group=json.loads(read("src/data/wild_encounters.json"))["wild_encounter_groups"][0]
wild=group["encounters"]
contract=json.loads(read("neo_emerald/design/ecology_build27_observed.json"))
overrides={(e["map"],e["kind"],e["slot"]):e for e in contract["overrides"]}
assert len(overrides)==len(contract["overrides"])
exceptions={(e["map"],e["kind"],e["slot"],e["species"]) for e in contract["regional_dex_exceptions"]}
used=set()
used_exceptions=set()
maps={e["map"]:e for e in wild if "map" in e}
dex=read("include/constants/pokedex.h").split("#define FOREACH_SPECIES_IN_HOENN_DEX_ORDER(F)",1)[1].split("// Hoenn Pokédex order",1)[0]
names=re.findall(r"\bF\((\w+)\)",dex)
assert len(names)==len(set(names))
for name in manifest["added_regional_species"]:
    assert name in names,name
for map,kind,slot,old,new,lo,hi in manifest["replacements"]:
    table=maps[map][kind]["mons"]
    assert len(table)=={"land_mons":12,"water_mons":5,"fishing_mons":10,"rock_smash_mons":5}[kind]
    historical={"species":new,"min_level":lo,"max_level":hi}
    key=(map,kind,slot)
    if key in overrides:
        delta=overrides[key]
        assert delta["phase1"]==historical,("historical contract changed",key)
        expected=delta["build27"]
        used.add(key)
    else:
        expected=historical
    assert table[slot]==expected,(map,kind,slot,table[slot],expected)
    assert new.removeprefix("SPECIES_") in names
    if expected["species"].removeprefix("SPECIES_") not in names:
        assert (map,kind,slot,expected["species"]) in exceptions,("missing regional dex entry",key)
        used_exceptions.add((map,kind,slot,expected["species"]))
assert used==set(overrides),("unused ecology override",set(overrides)-used)
assert used_exceptions==exceptions,("stale regional dex exception",exceptions-used_exceptions)
rates=next(f["encounter_rates"] for f in group["fields"] if f["type"]=="land_mons")
assert sum(rates)==100 and len(rates)==12
desert=maps["MAP_ROUTE111"]["land_mons"]["mons"]
gible=sum(rate for rate,mon in zip(rates,desert) if mon["species"]=="SPECIES_GIBLE")
assert gible>=contract["gible_minimum_percent"],("Gible rate",gible)
advanced={o["script"] for o in json.loads(read("data/maps/Route117/map.json"))["object_events"]
          if o["trainer_type"]=="TRAINER_TYPE_NORMAL" and o["flag"]=="FLAG_TEMP_4" and o["script"].startswith("Route117_Neo_")}
assert len(advanced)==contract["route117_advanced_battles"]
route_scripts=read("data/maps/Route117/scripts.inc")
assert all(s+"::" in route_scripts for s in advanced)
print(f"Build 27 ecology: {len(used)} explicitly versioned differences; Gible {gible}%; {len(advanced)} advanced Route117 battles; regional dex exceptions {len(used_exceptions)}")
sc=read("data/maps/RustboroCity_PokemonSchool/scripts.inc")
gift=sc.split("RustboroCity_PokemonSchool_EventScript_RioluResearcher::",1)[1]
assert gift.index("getpartysize")<gift.index("giveegg SPECIES_RIOLU")<gift.index("setflag FLAG_NEO_RECEIVED_RIOLU_EGG")
assert "goto_if_ne VAR_RESULT, MON_GIVEN_TO_PARTY" in gift
assert "goto_if_set FLAG_NEO_RECEIVED_RIOLU_EGG" in gift
assert any(o["script"]=="RustboroCity_PokemonSchool_EventScript_RioluResearcher" for o in json.loads(read("data/maps/RustboroCity_PokemonSchool/map.json"))["object_events"])
print("Ecology slots, regional dex and Riolu egg source checks passed")
