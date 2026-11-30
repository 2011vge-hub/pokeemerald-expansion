#!/usr/bin/env python3
"""Measure FireRed script bytes actually linked into the Emerald ROM.
No content removal. Markers are zero-width assembler labels.
"""
import argparse
import collections
import csv
import json
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PAT = re.compile(r'frlg|firered|leafgreen|seagallop|fame_checker|trainer_tower', re.I)
SYM_PAT = re.compile(r'frlg|firered|leafgreen|seagallop|fame.?checker|trainer.?tower|pallet.?town|viridian|pewter|cerulean|lavender.?town|vermilion|celadon|fuchsia|cinnabar|sevii|ssanne|mtmoon|silph|indigo.?plateau|(?:^|_)mus_rg_', re.I)
INC = re.compile(r'^\s*\.include\s+"([^"]+)"')
DEF = re.compile(r'^\s*([A-Za-z_][A-Za-z0-9_]*)::?\s*(?:@.*)?$', re.M)
TOKEN = re.compile(r'\b[A-Za-z_][A-Za-z0-9_]*\b')

def csvout(path, header, rows):
    with path.open('w',newline='',encoding='utf-8') as f:
        w=csv.writer(f); w.writerow(header); w.writerows(rows)

def prepare(out):
    src=ROOT/'data/event_scripts.s'
    lines=src.read_text().splitlines(keepends=True)
    rows=[]; new=[]; defs=collections.defaultdict(set)
    for line in lines:
        m=INC.match(line)
        if not m or not PAT.search(m.group(1)):
            new.append(line); continue
        path=m.group(1); n=len(rows)
        rows.append({'index':n,'path':path})
        new.extend([f'\t.global NeoFrlgAuditBegin{n:04d}\nNeoFrlgAuditBegin{n:04d}:\n',line,f'\t.global NeoFrlgAuditEnd{n:04d}\nNeoFrlgAuditEnd{n:04d}:\n'])
        p=ROOT/path
        if p.is_file():
            for label in DEF.findall(p.read_text(errors='replace')):
                defs[label].add(n)
    assert rows, 'no includes'
    (out/'includes.json').write_text(json.dumps(rows,indent=2))
    # Track direct textual references outside all candidate files. This is
    # conservative, not proof that references are active in the Emerald build.
    candidates={r['path'] for r in rows}
    refs=collections.defaultdict(set)
    files=subprocess.check_output(['git','ls-files','-z'],cwd=ROOT).decode().split('\0')
    inventory=collections.defaultdict(lambda:[0,0])
    for name in files:
        p=ROOT/name
        if not name or not p.is_file(): continue
        if PAT.search(name):
            k='/'.join(p.relative_to(ROOT).parts[:2 if name.startswith('data/') else 1])
            inventory[k][0]+=1; inventory[k][1]+=p.stat().st_size
        if name in candidates or not name.startswith(('src/','data/','include/','asm/')) or p.suffix not in ('.c','.h','.s','.inc','.json','.pory'):
            continue
        for no,line in enumerate(p.read_text(errors='replace').splitlines(),1):
            for label in set(TOKEN.findall(line)).intersection(defs):
                for idx in defs[label]:
                    refs[idx].add((label,name,no))
    csvout(out/'source_inventory.csv',['category','files','source_bytes'],((k,*v) for k,v in sorted(inventory.items())))
    csvout(out/'external_lexical_references.csv',['include_index','symbol','source_path','line'],((idx,*r) for idx,rs in sorted(refs.items()) for r in sorted(rs)))
    (out/'reference_counts.json').write_text(json.dumps({str(i):len(rs) for i,rs in refs.items()}))
    src.write_text(''.join(new))
    print(f'Instrumented {len(rows)} includes; no data bytes intentionally added.')

def measure(out):
    rows=json.loads((out/'includes.json').read_text())
    refs=json.loads((out/'reference_counts.json').read_text())
    nm=subprocess.check_output(['arm-none-eabi-nm','-n','--defined-only','pokeemerald.elf'],cwd=ROOT,text=True)
    markers={}
    for line in nm.splitlines():
        m=re.fullmatch(r'([0-9a-fA-F]+)\s+\w\s+(NeoFrlgAudit(?:Begin|End)\d+)',line.strip())
        if m: markers[m.group(2)]=int(m.group(1),16)
    results=[]; total=0; no_ref=0
    for r in rows:
        n=r['index']; b=markers.get(f'NeoFrlgAuditBegin{n:04d}'); e=markers.get(f'NeoFrlgAuditEnd{n:04d}')
        size=e-b if b is not None and e is not None else None
        count=refs.get(str(n),0)
        if size is not None:
            assert 0x08000000 <= b <= e <= 0x0A000000
            total+=size
            if not count: no_ref+=size
        results.append((n,r['path'],hex(b) if b is not None else '',hex(e) if e is not None else '',size,count,'REVIEW' if count else 'NO_EXTERNAL_LEXICAL_HITS_NOT_PROVEN_UNUSED'))
    csvout(out/'linked_script_spans.csv',['index','path','start','end','linked_bytes_including_internal_alignment','external_lexical_hits','status'],results)
    nm=subprocess.check_output(['arm-none-eabi-nm','-S','--size-sort','--radix=d','--defined-only','pokeemerald.elf'],cwd=ROOT,text=True)
    symbols=[]
    for line in nm.splitlines():
        m=re.fullmatch(r'\s*(\d+)\s+(\d+)\s+(\S)\s+(.+)',line)
        if not m: continue
        a,s,t,name=m.groups(); a=int(a);s=int(s)
        if s and SYM_PAT.search(name) and not name.startswith('NeoFrlgAudit'):
            region='ROM' if 0x08000000<=a<0x0A000000 else 'EWRAM' if 0x02000000<=a<0x02040000 else 'IWRAM' if 0x03000000<=a<0x03008000 else 'OTHER'
            symbols.append((region,a,s,t,name))
    csvout(out/'linked_named_candidates.csv',['region','address','symbol_bytes','type','symbol'],sorted(symbols,key=lambda x:-x[2]))
    summary={'candidate_includes':len(rows),'linked_includes':sum(r[4] is not None for r in results),'linked_script_span_bytes':total,'linked_span_bytes_without_external_lexical_hits':no_ref,'named_symbol_candidates':len(symbols),'note':'Spans are measured, not proven removable. Named symbols may overlap, alias or be shared; do not sum with spans.'}
    (out/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
    print(json.dumps(summary,indent=2))
    for r in sorted(results,key=lambda x:x[4] or 0,reverse=True)[:20]: print(r[4],r[5],r[1])
    for s in sorted(symbols,key=lambda x:-x[2])[:25]: print(*s)

if __name__=='__main__':
    p=argparse.ArgumentParser(); p.add_argument('mode',choices=['prepare','measure']);p.add_argument('--out',type=Path,required=True)
    a=p.parse_args();a.out.mkdir(parents=True,exist_ok=True)
    (prepare if a.mode=='prepare' else measure)(a.out)
