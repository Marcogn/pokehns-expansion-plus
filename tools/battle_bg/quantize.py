#!/usr/bin/env python3
"""Tile-aware quantizer for GBA battle backgrounds.

240x112 RGB image -> NPAL palettes of 15 colors (index 0 = transparent/backdrop),
each 8x8 tile uses exactly one palette. Outputs a preview PNG and stats; with
--out writes tiles.png (indexed, 4bpp-ready), map.bin (32x32 tilemap) and
palette.pal (JASC, 16*NPAL colors).
"""
import sys, argparse
import numpy as np
from PIL import Image

W = np.array([2.0, 4.0, 3.0])  # rough perceptual weights for RGB distance


def to555(a):
    return np.round(a.astype(np.float64) * 31 / 255).astype(np.int64)


def from555(a):
    return (a * 255 + 15) // 31


def dist2(px, pal):
    d = (px[:, None, :] - pal[None, :, :]).astype(np.float64)
    return (d * d * W).sum(-1)


def kmeans(colors, weights, k, iters=30, rng=None):
    """Weighted k-means over unique RGB555 colors; returns k RGB555 colors."""
    if len(colors) <= k:
        return colors.copy()
    rng = rng or np.random.default_rng(0)
    # k-means++ init
    cent = [colors[np.argmax(weights)]]
    for _ in range(1, k):
        d = dist2(colors, np.array(cent)).min(1) * weights
        cent.append(colors[rng.choice(len(colors), p=d / d.sum())] if d.sum() > 0 else colors[0])
    cent = np.array(cent, dtype=np.float64)
    for _ in range(iters):
        lab = dist2(colors, cent).argmin(1)
        new = cent.copy()
        for j in range(k):
            m = lab == j
            if m.any():
                new[j] = (colors[m] * weights[m, None]).sum(0) / weights[m].sum()
        if np.allclose(new, cent):
            break
        cent = new
    # snap each centroid to the nearest real color (keeps crisp pixel-art colors)
    lab = dist2(colors, cent).argmin(1)
    out = []
    for j in range(k):
        m = lab == j
        if m.any():
            c = colors[m]; w = weights[m]
            out.append(c[dist2(c, cent[j:j + 1])[:, 0].argmin()])
    return np.unique(np.array(out), axis=0)


def quantize(img, npal=3, ncol=15, rounds=12):
    a = to555(np.asarray(img.convert('RGB')))
    H, Wd, _ = a.shape
    ty, tx = H // 8, Wd // 8
    tiles = a.reshape(ty, 8, tx, 8, 3).transpose(0, 2, 1, 3, 4).reshape(ty * tx, 64, 3)
    # init groups: k-means on tile mean color
    means = tiles.mean(1)
    rng = np.random.default_rng(1)
    cent = means[rng.choice(len(means), npal, replace=False)]
    for _ in range(20):
        grp = dist2(means, cent).argmin(1)
        for g in range(npal):
            if (grp == g).any():
                cent[g] = means[grp == g].mean(0)
    best = None
    for r in range(rounds):
        pals = []
        for g in range(npal):
            px = tiles[grp == g].reshape(-1, 3)
            if len(px) == 0:
                px = tiles.reshape(-1, 3)
            u, cnt = np.unique(px, axis=0, return_counts=True)
            pals.append(kmeans(u, cnt.astype(np.float64), ncol))
        errs = np.stack([dist2(tiles.reshape(-1, 3), p).min(1).reshape(len(tiles), 64).sum(1) for p in pals], 1)
        grp = errs.argmin(1)
        tot = errs.min(1).sum()
        if best is None or tot < best[0]:
            best = (tot, [p.copy() for p in pals], grp.copy())
    tot, pals, grp = best
    idx = np.zeros((len(tiles), 64), dtype=np.int64)
    out = np.zeros_like(tiles)
    for t in range(len(tiles)):
        p = pals[grp[t]]
        i = dist2(tiles[t], p).argmin(1)
        idx[t] = i + 1  # index 0 reserved
        out[t] = p[i]
    rec = out.reshape(ty, tx, 8, 8, 3).transpose(0, 2, 1, 3, 4).reshape(H, Wd, 3)
    return dict(pals=pals, grp=grp, idx=idx, rec=rec, src=a, ty=ty, tx=tx, err=tot / (H * Wd))


def build_tiles(q):
    """Dedupe tiles (with H/V flips); returns tile list and 32x32 tilemap."""
    uniq = {}
    tlist = [np.zeros((8, 8), dtype=np.int64)]  # tile 0 blank
    uniq[tlist[0].tobytes()] = (0, 0, 0)
    tmap = np.zeros((32, 64), dtype=np.uint16)
    for t in range(q['ty'] * q['tx']):
        tile = q['idx'][t].reshape(8, 8)
        found = None
        for hf in (0, 1):
            for vf in (0, 1):
                v = tile
                if hf: v = v[:, ::-1]
                if vf: v = v[::-1, :]
                k = v.tobytes()
                if k in uniq and uniq[k][1] == 0 and uniq[k][2] == 0:
                    found = (uniq[k][0], hf, vf)
                    break
            if found: break
        if not found:
            n = len(tlist); tlist.append(tile); uniq[tile.tobytes()] = (n, 0, 0)
            found = (n, 0, 0)
        n, hf, vf = found
        y, x = divmod(t, q['tx'])
        tmap[y, x] = n | (hf << 10) | (vf << 11) | ((q['grp'][t] + PAL_BASE) << 12)
    pad_map(tmap, q['tx'], q['ty'])
    return tlist, tmap


def pad_map(tmap, tx, ty):
    # Columns past the 240px image and rows under the text box are only seen
    # when an animation scrolls BG3: mirror the image so no seam or garbage shows.
    for k in range(64 - tx):
        src = tx - 1 - k if k < tx else 0
        tmap[:ty, tx + k] = tmap[:ty, src] ^ 0x400
    for k in range(32 - ty):
        src = max(ty - 1 - k, 0)
        tmap[ty + k, :] = tmap[src, :] ^ 0x800


def write_screen(tmap, path):
    # 64x32 BG = two 32x32 screenblocks, left one first.
    np.concatenate([tmap[:, :32].ravel(), tmap[:, 32:].ravel()]).astype('<u2').tofile(path)


PAL_BASE = 2


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('src'); ap.add_argument('--preview'); ap.add_argument('--out')
    ap.add_argument('--npal', type=int, default=3)
    args = ap.parse_args()
    img = Image.open(args.src)
    q = quantize(img, npal=args.npal)
    tlist, tmap = build_tiles(q)
    print(f"{args.src}: avg err {q['err']:.2f}, tiles {len(tlist)}, groups {np.bincount(q['grp'], minlength=args.npal).tolist()}")
    if args.preview:
        side = np.concatenate([from555(q['src']), from555(q['rec'])], 1).astype(np.uint8)
        Image.fromarray(side).resize((side.shape[1] * 2, side.shape[0] * 2), Image.NEAREST).save(args.preview)
    if args.out:
        import os
        os.makedirs(args.out, exist_ok=True)
        n = len(tlist); cols = 16; rows = (n + cols - 1) // cols
        sheet = np.zeros((rows * 8, cols * 8), dtype=np.uint8)
        for i, t in enumerate(tlist):
            r, c = divmod(i, cols); sheet[r * 8:r * 8 + 8, c * 8:c * 8 + 8] = t
        im = Image.fromarray(sheet, 'P')
        flat = []
        for g in range(16):
            p = q['pals'][g] if g < len(q['pals']) else np.zeros((0, 3), int)
            row = [[0, 0, 0]] + [list(from555(c)) for c in p]
            row += [[0, 0, 0]] * (16 - len(row))
            flat += row
        im.putpalette([v for c in flat for v in c][:768])
        im.save(os.path.join(args.out, 'tiles.png'))
        write_screen(tmap, os.path.join(args.out, 'map.bin'))
        with open(os.path.join(args.out, 'palette.pal'), 'w', newline='\r\n') as f:
            f.write('JASC-PAL\n0100\n%d\n' % (16 * args.npal))
            for g in range(args.npal):
                row = [[0, 0, 0]] + [list(from555(c)) for c in q['pals'][g]]
                row += [[0, 0, 0]] * (16 - len(row))
                for c in row:
                    f.write('%d %d %d\n' % tuple(c))


if __name__ == '__main__':
    main()
