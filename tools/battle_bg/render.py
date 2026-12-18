#!/usr/bin/env python3
"""Render a battle environment (tiles.png + map.bin + JASC .pal loaded at BG pal 2) to PNG.
Usage: render_env.py <dir> <out.png> [palette file name]"""
import sys, os
import numpy as np
from PIL import Image

d, out = sys.argv[1], sys.argv[2]
palname = sys.argv[3] if len(sys.argv) > 3 else 'palette.pal'
tiles = np.array(Image.open(os.path.join(d, 'tiles.png')))
th, tw = tiles.shape[0] // 8, tiles.shape[1] // 8
tl = tiles.reshape(th, 8, tw, 8).transpose(0, 2, 1, 3).reshape(-1, 8, 8) & 0xF
lines = open(os.path.join(d, palname)).read().split()
n = int(lines[2]); pal = np.array([int(x) for x in lines[3:3 + 3 * n]]).reshape(-1, 3)
full = np.zeros((256, 3), int); full[32:32 + min(len(pal), 224)] = pal[:224]
m = np.fromfile(os.path.join(d, 'map.bin'), dtype='<u2')
mw = 32
img = np.zeros((160, 240, 3), np.uint8)
for y in range(20):
    for x in range(30):
        e = int(m[y * mw + x]); t = e & 0x3FF; p = e >> 12
        tile = tl[t] if t < len(tl) else np.zeros((8, 8), int)
        if e & 0x400: tile = tile[:, ::-1]
        if e & 0x800: tile = tile[::-1, :]
        img[y * 8:y * 8 + 8, x * 8:x * 8 + 8] = full[p * 16 + tile]
Image.fromarray(img).resize((480, 320), Image.NEAREST).save(out)
