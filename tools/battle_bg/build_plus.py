#!/usr/bin/env python3
"""Convert CDRX73's battle backgrounds into graphics/battle_environment/plus/.

Usage: python3 -I tools/battle_bg/build_plus.py <folder with the pack's PNGs> graphics/battle_environment/plus
The pack (BATTLE_BACK.rar) is not in the repo: the converted files are."""
import os, subprocess, sys
import numpy as np
from PIL import Image

SRC = sys.argv[1]   # folder with the original PNGs
DST = sys.argv[2]   # graphics/battle_environment/plus
Q = os.path.join(os.path.dirname(__file__), 'quantize.py')

JOBS = {
    'grass_day': 'TALL GRASS', 'grass_night': 'TALL GRASS NIGHT',
    'beach_day': 'BEACH', 'beach_twilight': 'BEACH 2', 'beach_night': 'BEACH NIGHT',
    'ocean_day': 'OCEAN', 'ocean_night': 'OCEAN NIGHT',
    'lake_day': 'LAKE', 'lake_night': 'LAKE NIGHT',
    'mountain_day': 'MOUNTAIN', 'mountain_night': 'MOUNTAIN NIGHT',
    'path_day': 'PATH', 'path_twilight': 'PATH 2', 'path_night': 'PATH NIGHT',
    'snow_day': 'SNOW', 'snow_night': 'SNOW NIGHT',
    'underwater': 'UNDERWATER',
    'cave': 'CAVE', 'cave_stream': 'CAVE 2',
}

for name, src in (JOBS.items() if '--skip' not in sys.argv else []):
    out = os.path.join(DST, name)
    subprocess.run([sys.executable, '-I', Q, os.path.join(SRC, src + '.png'), '--out', out], check=True)

# Gray cave: CAVE NIGHT is CAVE with every color swapped one-for-one (8 colors,
# checked pixel by pixel), so it reuses the cave tiles with its own palette.
day = np.asarray(Image.open(os.path.join(SRC, 'CAVE.png')).convert('RGB')).reshape(-1, 3).astype(int)
night = np.asarray(Image.open(os.path.join(SRC, 'CAVE NIGHT.png')).convert('RGB')).reshape(-1, 3).astype(int)
to555 = lambda c: tuple(int(round(v * 31 / 255)) for v in c)
from555 = lambda c: tuple((v * 255 + 15) // 31 for v in c)
swap = {}
for a, b in zip(day, night):
    swap.setdefault(to555(a), set()).add(to555(b))
assert all(len(v) == 1 for v in swap.values()), 'CAVE NIGHT is not a pure palette swap'
swap = {k: next(iter(v)) for k, v in swap.items()}
lines = open(os.path.join(DST, 'cave', 'palette.pal')).read().split('\n')
outl = lines[:3]
for i, l in enumerate(lines[3:3 + 48]):
    c = tuple(int(x) for x in l.split())
    if i % 16 == 0 or c == (0, 0, 0):
        outl.append(l); continue
    outl.append('%d %d %d' % from555(swap[to555(c)]))
with open(os.path.join(DST, 'cave', 'palette_gray.pal'), 'w', newline='\r\n') as f:
    f.write('\n'.join(l.rstrip('\r') for l in outl) + '\n')

# Blank entry: the new scenes have no separate platforms to slide in.
blank = os.path.join(DST, 'blank_entry')
os.makedirs(blank, exist_ok=True)
im = Image.new('P', (8, 8), 0)
im.putpalette([0, 0, 0] * 16)
im.save(os.path.join(blank, 'anim_tiles.png'))
np.zeros(1024, '<u2').tofile(os.path.join(blank, 'anim_map.bin'))
