#!/usr/bin/env python3
"""Read-only encounter census and conservative species reference inventory."""
import argparse
import collections
import csv
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SPECIES = re.compile(r'\bSPECIES_[A-Z0-9_]+\b')
FAMILY = re.compile(r'^\s*#if\s+P_FAMILY_([A-Z0-9_]+)\s*$')
DEFINE = re.compile(r'^#define\s+P_FAMILY_([A-Z0-9_]+)\s+(\S+)', re.M)
FORM = re.compile(r'\bP_(?:GIGANTAMAX_FORMS|FUSION_FORMS|PIKACHU_EXTRA_FORMS|COSPLAY_PIKACHU_FORMS|CAP_PIKACHU_FORMS)\b')
def write_csv(path, header, rows):
    with path.open('w', newline='', encoding='utf-8') as f:
        w = csv.writer(f)
        w.writerow(header)
        w.writerows(rows)

def main():
    p = argparse.ArgumentParser()
    p.add_argument('--out', type=Path, required=True)
    args = p.parse_args()
    out = args.out
    out.mkdir(parents=True, exist_ok=True)
    groups = json.loads((ROOT/'src/data/wild_encounters.json').read_text())['wild_encounter_groups']
    slots, totals, usage, form_refs = [], collections.defaultdict(int), collections.defaultdict(set), []
    for group in groups:
        for entry in group['encounters']:
            for field in group.get('fields', groups[0]['fields']):
                kind = field['type']
                if kind not in entry:
                    continue
                table = entry[kind]
                rates = field['encounter_rates']
                mons = table['mons']
                if len(rates) != len(mons):
                    raise ValueError((group['label'], entry['base_label'], kind, len(rates), len(mons)))
                subgroups = field.get('groups') or {'all': list(range(len(mons)))}
                for subgroup, indices in subgroups.items():
                    if sum(rates[i] for i in indices) != 100:
                        raise ValueError((group['label'], kind, subgroup, 'weights not 100'))
                    for i in indices:
                        m = mons[i]
                        sp = m['species']
                        loc = entry.get('map', entry['base_label'])
                        label = entry['base_label']
                        slots.append((group['label'],loc,label,kind,subgroup,i+1,table['encounter_rate'],rates[i],sp,m['min_level'],m['max_level']))
                        totals[(group['label'],loc,label,kind,subgroup,sp)] += rates[i]
                        usage[sp].add(('wild_or_frontier',loc,label))
    write_csv(out/'encounter_slots.csv', ['group','map','variant_label','method','rod_group','slot','encounter_rate_raw','conditional_slot_percent','species','min_level','max_level'], slots)
    write_csv(out/'encounter_species_percent.csv', ['group','map','variant_label','method','rod_group','species','conditional_percent'], ((*k,v) for k,v in sorted(totals.items())))
    config = (ROOT/'include/config/species_enabled.h').read_text()
    families = dict(DEFINE.findall(config))
    members = collections.defaultdict(set)
    definitions = ROOT/'src/data/pokemon/species_info'
    for path in sorted(definitions.glob('*families.h')):
        active, depth = None, 0
        for line in path.read_text(errors='replace').splitlines():
            m = FAMILY.match(line)
            if m and active is None:
                active, depth = m.group(1), 1
                continue
            if active is None:
                continue
            stripped = line.lstrip()
            if re.match(r'#if(?:def|ndef)?\b', stripped):
                depth += 1
            if re.match(r'#endif\b', stripped):
                depth -= 1
                if depth == 0:
                    active = None
                    continue
            m = re.search(r'\[(SPECIES_[A-Z0-9_]+)\]\s*=',line)
            if m:
                members[active].add(m.group(1))
    # Trainerproc's Showdown-style party sources use plain species names.
    # Keep unresolved names visible; never interpret absence as permission to retire.
    known = set(SPECIES.findall((ROOT/'include/constants/species.h').read_text()))
    trainer_rows = []
    unresolved = []
    for path in sorted((ROOT/'src/data').rglob('*.party')):
        rel = path.relative_to(ROOT).as_posix()
        content = re.sub(r'/\*.*?\*/', '', path.read_text(errors='replace'), flags=re.S)
        for section in re.split(r'(?m)^===\s*', content)[1:]:
            lines = section.splitlines()
            trainer = lines[0].split('===')[0].strip()
            for block in re.split(r'\n\s*\n', '\n'.join(lines[1:]).strip()):
                if not block.strip(): continue
                first = block.splitlines()[0].strip()
                if ':' in first or first.startswith(('#','//','- ')): continue
                name = first.split(' @ ')[0].strip()
                name = re.sub(r'\s+\([MF]\)$','',name)
                m = re.search(r'\(([^()]*)\)$',name)
                if m: name=m.group(1)
                key = name.upper() if name.startswith('SPECIES_') else 'SPECIES_'+re.sub(r'[^A-Z0-9]+','_',name.upper()).strip('_')
                level = re.search(r'(?m)^Level:\s*(\d+)',block)
                record = (rel,trainer,first,key,level.group(1) if level else '', 'MATCH' if key in known else 'UNRESOLVED')
                trainer_rows.append(record)
                if key in known: usage[key].add(('trainer_party',rel,trainer))
                else: unresolved.append(record)
    write_csv(out/'trainer_parties.csv',['path','trainer','raw_species','normalized_species','level','status'],trainer_rows)
    write_csv(out/'unresolved_trainer_species.csv',['path','trainer','raw_species','normalized_species','level','status'],unresolved)
    for dirname in ('src','data','include','neo_emerald/design'):
        for path in sorted((ROOT/dirname).rglob('*')):
            if not path.is_file() or path.suffix not in ('.c','.h','.inc','.s','.json','.txt','.md','.pory'):
                continue
            rel = path.relative_to(ROOT).as_posix()
            if rel in ('src/data/wild_encounters.json','include/constants/species.h','include/config/species_enabled.h'):
                continue
            if rel.startswith('src/data/pokemon/species_info/'):
                category = 'species_definition_or_evolution_dependency'
            elif any(k in rel.lower() for k in ('trainer','frontier','battle_tower','battle_pyramid','battle_pike')):
                category = 'trainer_or_facility'
            elif rel.startswith('neo_emerald/design/'):
                category = 'design_or_planned'
            elif rel.startswith('data/maps/') or rel.startswith('data/scripts/'):
                category = 'map_script_gift_static_or_event'
            elif 'fossil' in rel or 'trade' in rel or 'starter' in rel:
                category = 'gift_trade_fossil_or_starter'
            else:
                category = 'other_engine_or_data'
            for lineno,line in enumerate(path.read_text(errors='replace').splitlines(),1):
                for sp in set(SPECIES.findall(line)):
                    usage[sp].add((category,rel,str(lineno)))
                if FORM.search(line):
                    form_refs.append((rel,lineno,line.strip()))
    write_csv(out/'species_references.csv',['species','category','location','line_or_variant'], ((sp,*r) for sp,refs in sorted(usage.items()) for r in sorted(refs)))
    write_csv(out/'form_switch_references.csv',['path','line','source'],form_refs)
    rows=[]
    for family, setting in sorted(families.items()):
        species=members.get(family,set())
        refs=set().union(*(usage[s] for s in species)) if species else set()
        cats=collections.Counter(r[0] for r in refs)
        rows.append((family,setting,len(species),' '.join(sorted(species)),json.dumps(dict(sorted(cats.items()))), 'REVIEW_NOT_AUTO_REMOVE'))
    write_csv(out/'family_review.csv',['family','setting','mapped_species_forms','species','reference_counts','status'],rows)
    summary={'encounter_groups':len(groups),'encounter_records':sum(len(g['encounters']) for g in groups),'encounter_slots':len(slots),'distinct_encounter_species':len({r[8] for r in slots}),'trainer_party_records':len(trainer_rows),'unresolved_trainer_species':len(unresolved),'configured_families':len(families),'families_with_mapped_members':sum(bool(members.get(f)) for f in families),'unmapped_families':sorted(set(families)-set(members))}
    (out/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
    print(json.dumps(summary,indent=2))
    print('Lexical audit only: generated, numeric, indirect, shared assets and save ownership require separate verification. No family is automatically cleared.')
if __name__ == '__main__':
    main()
,'',name)
                m = re.search(r'\(([^()]*)\)
        for path in sorted((ROOT/dirname).rglob('*')):
            if not path.is_file() or path.suffix not in ('.c','.h','.inc','.s','.json','.txt','.md','.pory'):
                continue
            rel = path.relative_to(ROOT).as_posix()
            if rel in ('src/data/wild_encounters.json','include/constants/species.h','include/config/species_enabled.h'):
                continue
            if rel.startswith('src/data/pokemon/species_info/'):
                category = 'species_definition_or_evolution_dependency'
            elif any(k in rel.lower() for k in ('trainer','frontier','battle_tower','battle_pyramid','battle_pike')):
                category = 'trainer_or_facility'
            elif rel.startswith('neo_emerald/design/'):
                category = 'design_or_planned'
            elif rel.startswith('data/maps/') or rel.startswith('data/scripts/'):
                category = 'map_script_gift_static_or_event'
            elif 'fossil' in rel or 'trade' in rel or 'starter' in rel:
                category = 'gift_trade_fossil_or_starter'
            else:
                category = 'other_engine_or_data'
            for lineno,line in enumerate(path.read_text(errors='replace').splitlines(),1):
                for sp in set(SPECIES.findall(line)):
                    usage[sp].add((category,rel,str(lineno)))
                if FORM.search(line):
                    form_refs.append((rel,lineno,line.strip()))
    write_csv(out/'species_references.csv',['species','category','location','line_or_variant'], ((sp,*r) for sp,refs in sorted(usage.items()) for r in sorted(refs)))
    write_csv(out/'form_switch_references.csv',['path','line','source'],form_refs)
    rows=[]
    for family, setting in sorted(families.items()):
        species=members.get(family,set())
        refs=set().union(*(usage[s] for s in species)) if species else set()
        cats=collections.Counter(r[0] for r in refs)
        rows.append((family,setting,len(species),' '.join(sorted(species)),json.dumps(dict(sorted(cats.items()))), 'REVIEW_NOT_AUTO_REMOVE'))
    write_csv(out/'family_review.csv',['family','setting','mapped_species_forms','species','reference_counts','status'],rows)
    summary={'encounter_groups':len(groups),'encounter_records':sum(len(g['encounters']) for g in groups),'encounter_slots':len(slots),'distinct_encounter_species':len({r[8] for r in slots}),'configured_families':len(families),'families_with_mapped_members':sum(bool(members.get(f)) for f in families),'unmapped_families':sorted(set(families)-set(members))}
    (out/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
    print(json.dumps(summary,indent=2))
    print('Lexical audit only: generated, numeric, indirect, shared assets and save ownership require separate verification. No family is automatically cleared.')
if __name__ == '__main__':
    main()
,name)
                if m: name=m.group(1)
                key = name.upper() if name.startswith('SPECIES_') else 'SPECIES_'+re.sub(r'[^A-Z0-9]+','_',name.upper()).strip('_')
                level = re.search(r'(?m)^Level:\s*(\d+)',block)
                record = (rel,trainer,first,key,level.group(1) if level else '', 'MATCH' if key in known else 'UNRESOLVED')
                trainer_rows.append(record)
                if key in known: usage[key].add(('trainer_party',rel,trainer))
                else: unresolved.append(record)
    write_csv(out/'trainer_parties.csv',['path','trainer','raw_species','normalized_species','level','status'],trainer_rows)
    write_csv(out/'unresolved_trainer_species.csv',['path','trainer','raw_species','normalized_species','level','status'],unresolved)
    for dirname in ('src','data','include','neo_emerald/design'):
        for path in sorted((ROOT/dirname).rglob('*')):
            if not path.is_file() or path.suffix not in ('.c','.h','.inc','.s','.json','.txt','.md','.pory'):
                continue
            rel = path.relative_to(ROOT).as_posix()
            if rel in ('src/data/wild_encounters.json','include/constants/species.h','include/config/species_enabled.h'):
                continue
            if rel.startswith('src/data/pokemon/species_info/'):
                category = 'species_definition_or_evolution_dependency'
            elif any(k in rel.lower() for k in ('trainer','frontier','battle_tower','battle_pyramid','battle_pike')):
                category = 'trainer_or_facility'
            elif rel.startswith('neo_emerald/design/'):
                category = 'design_or_planned'
            elif rel.startswith('data/maps/') or rel.startswith('data/scripts/'):
                category = 'map_script_gift_static_or_event'
            elif 'fossil' in rel or 'trade' in rel or 'starter' in rel:
                category = 'gift_trade_fossil_or_starter'
            else:
                category = 'other_engine_or_data'
            for lineno,line in enumerate(path.read_text(errors='replace').splitlines(),1):
                for sp in set(SPECIES.findall(line)):
                    usage[sp].add((category,rel,str(lineno)))
                if FORM.search(line):
                    form_refs.append((rel,lineno,line.strip()))
    write_csv(out/'species_references.csv',['species','category','location','line_or_variant'], ((sp,*r) for sp,refs in sorted(usage.items()) for r in sorted(refs)))
    write_csv(out/'form_switch_references.csv',['path','line','source'],form_refs)
    rows=[]
    for family, setting in sorted(families.items()):
        species=members.get(family,set())
        refs=set().union(*(usage[s] for s in species)) if species else set()
        cats=collections.Counter(r[0] for r in refs)
        rows.append((family,setting,len(species),' '.join(sorted(species)),json.dumps(dict(sorted(cats.items()))), 'REVIEW_NOT_AUTO_REMOVE'))
    write_csv(out/'family_review.csv',['family','setting','mapped_species_forms','species','reference_counts','status'],rows)
    summary={'encounter_groups':len(groups),'encounter_records':sum(len(g['encounters']) for g in groups),'encounter_slots':len(slots),'distinct_encounter_species':len({r[8] for r in slots}),'configured_families':len(families),'families_with_mapped_members':sum(bool(members.get(f)) for f in families),'unmapped_families':sorted(set(families)-set(members))}
    (out/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
    print(json.dumps(summary,indent=2))
    print('Lexical audit only: generated, numeric, indirect, shared assets and save ownership require separate verification. No family is automatically cleared.')
if __name__ == '__main__':
    main()
