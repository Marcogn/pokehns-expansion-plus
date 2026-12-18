#!/usr/bin/env python3
"""Paste a PurrfectDoodle platform layer (RGBA, 240x112) over a CDRX73 scene.

Usage: composite.py <scene.png> <platform.png> <out.png> [<ref.png> <ref_lit.png>]

With a reference pair, the platform is relit before pasting: <ref.png> and
<ref_lit.png> are the same picture in two lights (e.g. the day and night
version of a scene, which share their layout pixel for pixel). Each platform
color is matched to the nearest color of <ref.png>, moved to what that color
becomes in <ref_lit.png>, and keeps its offset from the match scaled by the
change in brightness, so the platform gets the scene's own night or sunset.
"""
import sys
import numpy as np
from PIL import Image

W = np.array([2.0, 4.0, 3.0])


def relight_affine(rgb, ref, lit):
    # Least-squares color transform lit = [ref, 1] @ M over the ground pixels:
    # smooth, so neighboring platform shades never jump to unrelated colors.
    a = ref.reshape(-1, 3); b = lit.reshape(-1, 3)
    X = np.hstack([a, np.ones((len(a), 1))])
    M, *_ = np.linalg.lstsq(X, b, rcond=None)
    flat = rgb.reshape(-1, 3)
    out = np.hstack([flat, np.ones((len(flat), 1))]) @ M
    return np.clip(out, 0, 255).reshape(rgb.shape)


def relight(rgb, ref, lit):
    a = ref.reshape(-1, 3); b = lit.reshape(-1, 3)
    cols, inv = np.unique(a, axis=0, return_inverse=True)
    inv = inv.ravel()
    tgt = np.zeros_like(cols, dtype=float)
    for i in range(len(cols)):
        tgt[i] = b[inv == i].mean(0)
    lum = lambda c: (c * [0.3, 0.59, 0.11]).sum(-1)
    flat = rgb.reshape(-1, 3)
    out = np.zeros_like(flat)
    uq, uinv = np.unique(flat, axis=0, return_inverse=True)
    uinv = uinv.ravel()
    for j, c in enumerate(uq):
        d = (((cols - c) ** 2) * W).sum(1)
        k = d.argmin()
        s = (lum(tgt[k]) + 1) / (lum(cols[k]) + 1)
        out[uinv == j] = tgt[k] + (c - cols[k]) * s
    return np.clip(out, 0, 255).reshape(rgb.shape)


def to_ycc(c):
    y = c @ [0.299, 0.587, 0.114]
    return y, (c[..., 2] - y) * 0.564, (c[..., 0] - y) * 0.713


def from_ycc(y, cb, cr):
    r = y + cr / 0.713; b = y + cb / 0.564
    g = (y - 0.299 * r - 0.114 * b) / 0.587
    return np.clip(np.stack([r, g, b], -1), 0, 255)


def dilate(m, n):
    out = m.copy()
    for _ in range(n):
        o = out.copy()
        o[1:] |= out[:-1]; o[:-1] |= out[1:]; o[:, 1:] |= out[:, :-1]; o[:, :-1] |= out[:, 1:]
        out = o
    return out


def harmonize(rgb, mask, scene, chroma, light):
    """Pull each platform toward the ground right around it.

    The platform keeps its own light and shade (luminance offsets from its
    mean) and its outline, but its mean brightness moves `light` of the way to
    the ground's, and its color (chroma) is replaced by `chroma` of the way by
    the ground's mean color plus a reduced copy of its own variation.
    """
    out = rgb.copy()
    H = mask.shape[0]
    for part in (np.arange(H) < 88, np.arange(H) >= 88):   # enemy, player
        pm = mask & part[:, None]
        if not pm.any():
            continue
        ring = dilate(pm, 6) & ~mask
        ring[:30] = False   # never learn from sky
        if ring.sum() < 20:
            continue
        gy, gcb, gcr = to_ycc(scene[ring])
        py, pcb, pcr = to_ycc(rgb[pm])
        # The darkest pixels are the outline: keep them dark, or on bright sand
        # they lighten into the ground and the outline breaks into dashes.
        lo, mid = np.percentile(py, 12), np.median(py)
        w = np.clip((py - lo) / max(mid - lo, 1), 0, 1)
        y = py + w * light * (np.median(gy) - py.mean())
        cb = (1 - chroma) * pcb + chroma * (np.median(gcb) + 0.35 * (pcb - pcb.mean()))
        cr = (1 - chroma) * pcr + chroma * (np.median(gcr) + 0.35 * (pcr - pcr.mean()))
        out[pm] = from_ycc(y, cb, cr)
    return out


MODE = 'affine' if '--affine' in sys.argv else 'lookup'
GRAY = '--gray' in sys.argv
HARM = None
for a in sys.argv:
    if a.startswith('--harmonize='):
        c, l = a.split('=')[1].split(',')
        HARM = (float(c), float(l))
sys.argv = [a for a in sys.argv if a not in ('--affine', '--gray') and not a.startswith('--harmonize=')]
scene = np.asarray(Image.open(sys.argv[1]).convert('RGB')).astype(float)
plat = np.asarray(Image.open(sys.argv[2]).convert('RGBA')).astype(float)
rgb = plat[..., :3]
if GRAY:
    # Drop the platform's own tint so only the target's hue is left.
    rgb = np.repeat((rgb * [0.3, 0.59, 0.11]).sum(-1, keepdims=True), 3, -1)
if len(sys.argv) > 5:
    ref = np.asarray(Image.open(sys.argv[4]).convert('RGB')).astype(float)
    lit = np.asarray(Image.open(sys.argv[5]).convert('RGB')).astype(float)
    # Learn the relighting from the ground the platforms stand on (rows 40-111),
    # not from sky or sea colors that a platform shade could happen to be near.
    rgb = (relight_affine if MODE == 'affine' else relight)(rgb, ref[40:], lit[40:])
out = scene.copy()
m = plat[..., 3] > 127
if HARM:
    rgb = harmonize(rgb, m, scene, *HARM)
out[m] = rgb[m]
Image.fromarray(out.round().astype(np.uint8)).save(sys.argv[3])
