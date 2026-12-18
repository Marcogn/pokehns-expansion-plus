#!/usr/bin/env python3
"""Recolor a scene with the colors of a reference picture.

  recolor.py <scene.png> <ref.png> <out.png> [--keep=0.3] [--keep-water]

Luminance-quantile transfer in YCbCr: each pixel of the scene takes the
brightness the reference has at the same brightness rank, and the median
chroma of the reference pixels around that rank. The drawing (shapes, shading
order) stays the scene's; only the mood of the colors comes from the
reference. --keep keeps part of the scene's own chroma contrast;
--keep-water leaves blue/green water pixels as drawn (CAVE 2's stream).
"""
import sys
import numpy as np
from PIL import Image


def to_ycc(c):
    r, g, b = c[..., 0], c[..., 1], c[..., 2]
    return np.stack([0.299 * r + 0.587 * g + 0.114 * b,
                     -0.168736 * r - 0.331264 * g + 0.5 * b,
                     0.5 * r - 0.418688 * g - 0.081312 * b], -1)


def from_ycc(c):
    y, cb, cr = c[..., 0], c[..., 1], c[..., 2]
    return np.clip(np.stack([y + 1.402 * cr, y - 0.344136 * cb - 0.714136 * cr, y + 1.772 * cb], -1), 0, 255)


def load(p):
    im = Image.open(p).convert('RGB')
    if im.size[0] >= 480:
        im = im.resize((im.size[0] // 2, im.size[1] // 2), Image.NEAREST)
    return np.asarray(im).astype(float)[:112, :240]


opts = {a.split('=')[0]: (a.split('=') + [''])[1] for a in sys.argv if a.startswith('--')}
args = [a for a in sys.argv[1:] if not a.startswith('--')]
scene, ref = load(args[0]), load(args[1])
keep = float(opts.get('--keep', 0.3))

s = to_ycc(scene)
r = to_ycc(ref).reshape(-1, 3)
r = r[np.argsort(r[:, 0])]
n = len(r)
sy = s[..., 0].ravel()
rank = np.argsort(np.argsort(sy, kind='stable')) / max(len(sy) - 1, 1)
# Equal colors must get one rank, or a flat area turns into raster-order stripes.
_, inv = np.unique(scene.reshape(-1, 3), axis=0, return_inverse=True)
inv = inv.ravel()
rank = (np.bincount(inv, rank) / np.bincount(inv))[inv]
idx = (rank * (n - 1)).astype(int)
win = max(n // 40, 1)
# median chroma of the reference in a window of ranks
cs = np.empty((n, 2))
for i in range(0, n, max(win // 4, 1)):
    lo, hi = max(0, i - win), min(n, i + win)
    cs[i:i + max(win // 4, 1)] = np.median(r[lo:hi, 1:], 0)
out = np.empty_like(s.reshape(-1, 3))
out[:, 0] = r[idx, 0]
sc = s.reshape(-1, 3)[:, 1:]
out[:, 1:] = cs[idx] + keep * (sc - sc.mean(0))
res = from_ycc(out.reshape(s.shape))
if '--keep-water' in opts:
    water = (scene[..., 2] - scene[..., 0] > 60) | (scene[..., 1] - scene[..., 0] > 25)
    res[water] = scene[water]
Image.fromarray(res.round().astype(np.uint8)).save(args[2])
