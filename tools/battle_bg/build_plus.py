#!/usr/bin/env python3
"""Build graphics/battle_environment/plus/ from two third-party packs.

Usage:
  python3 -I tools/battle_bg/build_plus.py <CDRX73 folder> <PurrfectDoodle folder> graphics/battle_environment/plus <CFRU folder>

- <CDRX73 folder>: the PNGs of BATTLE_BACK.rar ("Usable Battle background",
  r/PokemonROMhacks, free to use): full 240x112 scenes without platforms.
- <PurrfectDoodle folder>: "Battle Backgrounds/PurrfectDoodle" of Team Aqua's
  Asset Repo (tiles.png, map.bin, palette.pal per environment). Only their
  platforms are used: each is cut out of its flat striped backdrop and pasted
  over a scene, relit to the scene's sunset or night when there is one.

- <CFRU folder>: "Battle Backgrounds/CFRU" of the same repo (credit: the
  Complete-Fire-Red-Upgrade team). BG_Gym.png is a whole 64x32 background
  with its own platforms: its visible 240x112 is used as is.

None of the packs is in the repo: the converted files are.
"""
import os, subprocess, sys, tempfile
from collections import deque
import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
CDRX, PD, DST, CFRU = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4]
PY = [sys.executable, '-I']


DERIVED = {}


def cdrx(name):
    return DERIVED.get(name, os.path.join(CDRX, name + '.png'))


# Scenes the pack does not have, recolored from its caves (recolor.py). The
# volcano and ice caves take their colors from the HnS backgrounds they
# replace (CFRU's Cave_Scalding and Cave_TormaDepths), rendered from this repo.
RECOLOR = {
    'CAVE 2 BROWN':  ('CAVE 2', 'CAVE', ['--keep-water']),
    'CAVE VOLCANO':  ('CAVE', 'volcano_modern', []),
    'CAVE ICE':      ('CAVE NIGHT', 'snow_cave_modern', []),
}


def extract_platform(env, out):
    """Platform layer of a PurrfectDoodle background as RGBA (240x112)."""
    full = os.path.join(out + '.full.png')
    subprocess.run(PY + [os.path.join(HERE, 'render.py'), os.path.join(PD, env), full], check=True)
    im = np.asarray(Image.open(full).convert('RGB'))[::2, ::2][:112].astype(int)
    H, W, _ = im.shape
    # The backdrop is a few flat stripes: the colors of the top-left corner,
    # where no platform reaches. Flood from the top edge through them; what
    # the flood cannot reach is platform (including backdrop-colored pixels
    # enclosed by its outline).
    bg = set(map(tuple, im[0:40, 0:110].reshape(-1, 3)))
    isbg = np.array([[tuple(im[y, x]) in bg for x in range(W)] for y in range(H)])
    seen = np.zeros((H, W), bool)
    q = deque((0, x) for x in range(W) if isbg[0, x])
    for _, x in q:
        seen[0, x] = True
    while q:
        y, x = q.popleft()
        for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            ny, nx = y + dy, x + dx
            if 0 <= ny < H and 0 <= nx < W and not seen[ny, nx] and isbg[ny, nx]:
                seen[ny, nx] = True
                q.append((ny, nx))
    rgba = np.zeros((H, W, 4), np.uint8)
    rgba[..., :3] = im
    rgba[..., 3] = (~seen) * 255
    Image.fromarray(rgba).save(out)
    os.remove(full)


# name: (scene, platform, relight) ; relight = None or (ref, lit, flags)
JOBS = {
    'grass_day':      ('TALL GRASS', 'long_grass', None),
    'grass_night':    ('TALL GRASS NIGHT', 'long_grass', ('TALL GRASS', 'TALL GRASS NIGHT', [])),
    'beach_day':      ('BEACH', 'sand', None),
    'beach_twilight': ('BEACH 2', 'sand', ('BEACH', 'BEACH 2', ['--affine'])),
    'beach_night':    ('BEACH NIGHT', 'sand', ('BEACH', 'BEACH NIGHT', ['--affine'])),
    'ocean_day':      ('OCEAN', 'water', None),
    'ocean_night':    ('OCEAN NIGHT', 'water', ('OCEAN', 'OCEAN NIGHT', [])),
    'lake_day':       ('LAKE', 'pond_water', None),
    'lake_night':     ('LAKE NIGHT', 'pond_water', ('LAKE', 'LAKE NIGHT', [])),
    'mountain_day':   ('MOUNTAIN', 'sand', None),
    'mountain_gray':  ('MOUNTAIN 2', 'cave', None),
    'mountain_night': ('MOUNTAIN NIGHT', 'sand', ('MOUNTAIN', 'MOUNTAIN NIGHT', ['--affine'])),
    'path_day':       ('PATH', 'grassy_plains', None),
    'path_twilight':  ('PATH 2', 'grassy_plains', ('PATH', 'PATH 2', [])),
    'path_night':     ('PATH NIGHT', 'grassy_plains', ('PATH', 'PATH NIGHT', [])),
    'snow_day':       ('SNOW', 'snow', None),
    'snow_night':     ('SNOW NIGHT', 'snow', ('SNOW', 'SNOW NIGHT', [])),
    'underwater':     ('UNDERWATER', 'underwater', None),
    # The cave platform is gray: on the brown cave it is desaturated and taken
    # through CAVE NIGHT -> CAVE, the pack's own gray-to-brown pair.
    'cave':           ('CAVE', 'cave', ('CAVE NIGHT', 'CAVE', ['--affine', '--gray'])),
    'cave_gray':      ('CAVE NIGHT', 'cave', None),
    'cave_stream':    ('CAVE 2', 'cave', None),
    'cave_stream_brown': ('CAVE 2 BROWN', 'cave', ('CAVE NIGHT', 'CAVE', ['--affine', '--gray'])),
    'cave_volcano':   ('CAVE VOLCANO', 'cave', None),
    'cave_ice':       ('CAVE ICE', 'snow', None),
}

with tempfile.TemporaryDirectory() as tmp:
    for name, (scene, ref, flags) in RECOLOR.items():
        if not ref.isupper():
            hns = os.path.join(tmp, ref + '.png')
            subprocess.run(PY + [os.path.join(HERE, 'render.py'),
                                 os.path.join(DST, '..', ref), hns], check=True)
            ref = hns
        else:
            ref = cdrx(ref)
        DERIVED[name] = os.path.join(tmp, name + '.png')
        subprocess.run(PY + [os.path.join(HERE, 'recolor.py'), cdrx(scene), ref, DERIVED[name]] + flags, check=True)
    # CFRU's gym: platforms already drawn at Emerald's positions.
    gym = os.path.join(tmp, 'gym.png')
    Image.open(os.path.join(CFRU, 'BG_Gym.png')).convert('RGB').crop((0, 0, 240, 112)).save(gym)
    subprocess.run(PY + [os.path.join(HERE, 'quantize.py'), gym, '--out', os.path.join(DST, 'gym')], check=True)
    # The same gym for the Elite Four, the Champion and the Battle Tower, its
    # red retinted to the accent of the HnS palette of each (retint.py).
    for name, pal in (('gym_will', 'stadium_modern/will.pal'),
                      ('gym_koga', 'stadium_modern/koga.pal'),
                      ('gym_bruno', 'stadium_modern/bruno.pal'),
                      ('gym_karen', 'stadium_modern/karen.pal'),
                      ('gym_lance', 'stadium_modern/lance.pal'),
                      ('gym_frontier', 'building_modern/battle_frontier.pal')):
        tinted = os.path.join(tmp, name + '.png')
        subprocess.run(PY + [os.path.join(HERE, 'retint.py'), gym, os.path.join(DST, '..', pal), tinted], check=True)
        subprocess.run(PY + [os.path.join(HERE, 'quantize.py'), tinted, '--out', os.path.join(DST, name)], check=True)
    plats = {}
    for env in sorted({j[1] for j in JOBS.values()}):
        plats[env] = os.path.join(tmp, 'plat_' + env + '.png')
        extract_platform(env, plats[env])
    for name, (scene, plat, rel) in JOBS.items():
        comp = os.path.join(tmp, name + '.png')
        # Pull each platform 75% toward the color and 50% toward the brightness
        # of the ground around it: PurrfectDoodle's palettes were made for
        # flat Emerald backdrops and stood out on the painted scenes.
        cmd = PY + [os.path.join(HERE, 'composite.py'), '--harmonize=0.75,0.5', cdrx(scene), plats[plat], comp]
        if rel:
            cmd += [cdrx(rel[0]), cdrx(rel[1])] + rel[2]
        subprocess.run(cmd, check=True)
        subprocess.run(PY + [os.path.join(HERE, 'quantize.py'), comp, '--out', os.path.join(DST, name)], check=True)

# The scenes keep their platforms in BG3, so nothing slides in over them.
blank = os.path.join(DST, 'blank_entry')
os.makedirs(blank, exist_ok=True)
im = Image.new('P', (8, 8), 0)
im.putpalette([0, 0, 0] * 16)
im.save(os.path.join(blank, 'anim_tiles.png'))
np.zeros(1024, '<u2').tofile(os.path.join(blank, 'anim_map.bin'))
