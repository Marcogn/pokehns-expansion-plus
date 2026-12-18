#!/usr/bin/env python3
"""Retint the red of CFRU's gym (walls and platforms) toward an HnS palette.

  retint.py <gym.png> <hns palette.pal> <out.png>

The target is the most saturated color of the HnS palette that is not too
dark (value > 0.25): the accent HnS gives that Elite Four room, the Champion or
the Battle Tower. Red pixels take its hue, and their saturation is scaled so
that their mean matches it; brightness, and so the shading, stays the gym's.
The beige floor, the white and the window are not red and are left as drawn.
"""
import colorsys
import sys
import numpy as np
from PIL import Image


def read_pal(path):
    lines = open(path).read().split('\n')[3:]
    return [tuple(int(x) for x in l.split()) for l in lines if l.strip()]


def hsv(a):
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    mx, mn = a.max(-1), a.min(-1)
    d = mx - mn + 1e-9
    h = np.where(mx == r, ((g - b) / d) % 6, np.where(mx == g, (b - r) / d + 2, (r - g) / d + 4)) / 6
    s = np.where(mx > 0, (mx - mn) / (mx + 1e-9), 0)
    return h, s, mx


def rgb(h, s, v):
    i = np.floor(h * 6) % 6
    f = h * 6 - np.floor(h * 6)
    p, q, t = v * (1 - s), v * (1 - f * s), v * (1 - (1 - f) * s)
    out = np.zeros(h.shape + (3,))
    for k, (a, b, c) in enumerate([(v, t, p), (q, v, p), (p, v, t), (p, q, v), (t, p, v), (v, p, q)]):
        m = i == k
        out[m] = np.stack([a[m], b[m], c[m]], -1)
    return out


src = np.asarray(Image.open(sys.argv[1]).convert('RGB')).astype(float) / 255
cands = [colorsys.rgb_to_hsv(*(x / 255 for x in c)) for c in read_pal(sys.argv[2])[1:16]]
th, ts, _ = max((c for c in cands if c[2] > 0.25), key=lambda c: c[1])

h, s, v = hsv(src)
red = ((h < 0.04) | (h > 0.93)) & (s > 0.35)
h2, s2 = h.copy(), s.copy()
h2[red] = th
s2[red] = np.clip(s[red] * ts / s[red].mean(), 0, 1)
Image.fromarray((rgb(h2, s2, v) * 255).round().astype(np.uint8)).save(sys.argv[3])
