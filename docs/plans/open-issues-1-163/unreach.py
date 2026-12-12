# Issue #163, offline: for every map with a land alpha roster, the encounter
# tiles that cannot be walked to from the map's warps and connection edges
# (collision, elevation, one-way ledges). Usage: python3 -I unreach.py <repo>
# Map coordinates: the game adds MAP_OFFSET (7). Rough in caves (elevation).
# DUMP=<map dir> OUT=<file> also writes that map's unreachable tiles.
import json,re,struct,sys,os
from collections import deque
R=sys.argv[1]; os.chdir(R)
# behaviour enum
enum=[]; 
for l in open('include/constants/metatile_behaviors.h'):
    m=re.match(r'\s*(MB_\w+)\s*(=\s*(\w+))?,',l)
    if m:
        if m.group(3): enum.append((m.group(1),int(m.group(3),0)))
        else: enum.append((m.group(1),(enum[-1][1]+1) if enum else 0))
B={k:v for k,v in enum}; NAME={v:k for k,v in enum}
src=open('src/metatile_behavior.c').read()
enc=set(); surf=set()
for m in re.finditer(r'\[(MB_\w+)\]\s*=\s*([^,\n]+)',src):
    if 'HAS_ENCOUNTERS' in m.group(2): enc.add(B[m.group(1)])
    if 'SURFABLE' in m.group(2): surf.add(B[m.group(1)])
jump={B['MB_JUMP_SOUTH']:(0,1),B['MB_JUMP_NORTH']:(0,-1),B['MB_JUMP_WEST']:(-1,0),B['MB_JUMP_EAST']:(1,0)}
# tileset attr paths
hdr=open('src/data/tilesets/headers.h').read(); mt=open('src/data/tilesets/metatiles.h').read()
def attrs(ts):
    m=re.search(r'const struct Tileset '+ts+r' =\s*\{(.*?)\};',hdr,re.S); a=re.search(r'\.metatileAttributes = (\w+)',m.group(1)).group(1)
    p=re.search(a+r'\[\] = INCBIN_U16\("([^"]+)"\)',mt).group(1)
    d=open(p,'rb').read(); return [x[0] for x in struct.iter_unpack('<H',d)]
L={x['name']:x for x in json.load(open('data/layouts/layouts.json'))['layouts'] if 'name' in x}
LID={x['id']:x for x in L.values()}
roster=open('src/data/pokemon/owe_alpha_roster.h').read()
land=roster.split('sOWEAlphaRosterWater')[0]
maps=set(re.findall(r'\{ (MAP_\w+),',land))
res=[]
for d in sorted(os.listdir('data/maps')):
    try: mj=json.load(open(f'data/maps/{d}/map.json'))
    except: continue
    if mj.get('id') not in maps: continue
    lay=LID[mj['layout']]; w,h=lay['width'],lay['height']
    blk=[x[0] for x in struct.iter_unpack('<H',open(lay['blockdata_filepath'],'rb').read())]
    a1=attrs(lay['primary_tileset']); a2=attrs(lay['secondary_tileset'])
    def beh(i):
        m=blk[i]&0x3FF; return (a1[m] if m<640 else a2[m-640])&0xFF
    col=lambda i:(blk[i]>>10)&3; el=lambda i:blk[i]>>12
    def ok(x,y): return 0<=x<w and 0<=y<h
    # entrances: warps and connection edges (all edge tiles of connected sides)
    starts=set()
    for wp in mj.get('warp_events',[]): starts.add((wp['x'],wp['y']))
    for c in (mj.get('connections') or []):
        dr=c['direction']
        for t in range(w if dr in('up','down') else h):
            starts.add({'up':(t,0),'down':(t,h-1),'left':(0,t),'right':(w-1,t)}[dr])
    seen={}
    q=deque()
    for s in starts:
        i=s[1]*w+s[0]
        if col(i)==0 and beh(i) not in surf: seen[s]=el(i); q.append(s)
    while q:
        x,y=q.popleft(); e=seen[(x,y)]
        for dx,dy in((0,1),(0,-1),(-1,0),(1,0)):
            nx,ny=x+dx,y+dy
            if not ok(nx,ny): continue
            i=ny*w+nx
            if jump.get(beh(i))==(dx,dy):
                nx,ny=nx+dx,ny+dy
                if not ok(nx,ny): continue
                i=ny*w+nx
            if (nx,ny) in seen or col(i) or beh(i) in surf: continue
            te=el(i)
            if e not in(0,) and te not in(0,15) and te!=e: continue
            seen[(nx,ny)]= e if te==15 else te
            q.append((nx,ny))
    un=[(x,y) for y in range(h) for x in range(w) if beh(y*w+x) in enc and beh(y*w+x) not in surf and col(y*w+x)==0 and (x,y) not in seen and el(y*w+x) not in (0,15)]
    allg=sum(1 for i in range(w*h) if beh(i) in enc and beh(i) not in surf)
    if un: res.append((len(un),allg,d,un[:6]))
    if d==os.environ.get("DUMP"): open(os.environ["OUT"],"w").write("\n".join(f"{x} {y}" for x,y in un))
for r in sorted(res,reverse=True): print(r)
