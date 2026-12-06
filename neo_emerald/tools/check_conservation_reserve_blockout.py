#!/usr/bin/env python3
"""Isolated reserve phase 2 geometry checks; not emulator traversal."""
from pathlib import Path
import json, struct
R = Path(__file__).resolve().parents[2]
m = json.loads((R/'neo_emerald/design/conservation_reserve_phase2.json').read_text())
ls = json.loads((R/'data/layouts/layouts.json').read_text())['layouts']
def layout(z): return next(x for x in ls if x['id']=='LAYOUT_SAFARI_ZONE_'+z.upper())
def blocks(z):
    l=layout(z); w,h=l['width'],l['height']
    b=(R/l['blockdata_filepath']).read_bytes()
    assert len(b)==w*h*2 and (w+15)*(h+14)<=10240
    return struct.unpack('<'+'H'*(w*h),b)
def walk(v): return ((v>>10)&3)==0
def walk3(v): return walk(v) and v>>12==3
def flood(a,start):
    seen=set(); q=[start]
    while q:
        x,y=q.pop()
        if not (0<=x<120 and 0<=y<40) or (x,y) in seen or not walk3(a[y*120+x]): continue
        seen.add((x,y)); q.extend([(x-1,y),(x+1,y),(x,y-1),(x,y+1)])
    return seen
zones=['Northwest','North','Southwest','South','Northeast','Southeast']
assert sum(sum(map(walk,blocks(z))) for z in zones)==m['currentZeroCollision']
n,s=blocks('Northeast'),blocks('Southeast')
assert (layout('Northeast')['width'],layout('Southeast')['width'])==(120,120)
a,b=flood(n,(30,24)),flood(s,(70,20))
for x in (96,97):
    assert (x,39) in a and (x,0) in b
for z,other,direction,seen,arr in [('Northeast','SOUTHEAST','down',a,n),('Southeast','NORTHEAST','up',b,s)]:
    j=json.loads((R/f'data/maps/SafariZone_{z}/map.json').read_text())
    assert any(c['direction']==direction and c['map']=='MAP_SAFARI_ZONE_'+other and c['offset']==0 for c in j['connections'])
    for e in m['signs'][z]:
        x,y=e['x'],e['y']; assert arr[y*120+x]==0x3403
        assert any((x+dx,y+dy) in seen for dx,dy in [(0,1),(0,-1),(1,0),(-1,0)])
        assert any(k['x']==x and k['y']==y and k['script']==e['script'] for k in j['bg_events'])
assert sum(40<=x<80 for x,y in a)==m['reachableNewElevation3Cells'][0]['cells']
assert sum(x>=80 for x,y in a)==m['reachableNewElevation3Cells'][1]['cells']
assert sum(x>=80 for x,y in b)==m['reachableNewElevation3Cells'][2]['cells']
print('Conservation geometry PASS:',m['currentZeroCollision'],'zero-collision cells; both reciprocal crossings reachable')
