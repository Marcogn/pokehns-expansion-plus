#!/usr/bin/env python3
"""Small pictures of the HP bars: caught Ball, shiny star, Nuzlocke's first
encounter and the six statuses. Indexes are enum HealthboxColor's
(include/battle_healthbox.h); the letters of the statuses are upstream's
status.png. Run from the repository's root; writes kit/healthbox_icons.png,
one row of 21 tiles: 3 marks, then 3 tiles for each status."""
import struct
import zlib

OUT = "graphics/battle_interface/kit/healthbox_icons.png"
WHITE, BASE, RED, GOLD, STATUS = 1, 5, 7, 9, 12

BALL = """
..#####.
.#rrrrr#
.#rrrrr#
.###w###
.#ww#ww#
.#wwwww#
..#####.
........"""
STAR = """
....#...
...#y#..
.###y###
#yyyyyyy
.#yyyyy#
..#yyy#.
.#yy#yy#
.##...##"""
FIRST = """
...#....
..#r#...
.#rrr#..
..#r#...
..#r#...
.#rrr#..
..###...
........"""
KEY = {".": 0, "#": BASE, "r": RED, "w": WHITE, "y": GOLD}

# Upstream's order: PSN PRZ SLP FRZ BRN FRB, 24x8 each; there c is the plate,
# 2 the letters and the box behind, 3 its corners.


def tiles_of(path):
    data = open(path, "rb").read()
    return [[[(data[t * 32 + y * 4 + x // 2] >> (4 * (x & 1))) & 15 for x in range(8)] for y in range(8)] for t in range(len(data) // 32)]


def status(tiles, i):
    rows = [sum((tiles[i * 3 + t][y] for t in range(3)), []) for y in range(8)]
    out = []
    for y, row in enumerate(rows):
        plate = [x for x, v in enumerate(row) if v == 12]
        first, last = plate[0], plate[-1]
        out.append([0 if x < first or x > last else STATUS if v == 12 else WHITE for x, v in enumerate(row)])
    return out


def main():
    import sys
    tiles = tiles_of(sys.argv[1] if len(sys.argv) > 1 else "graphics/battle_interface/status.4bpp")
    rows = [[] for _ in range(8)]
    for art in (BALL, STAR, FIRST):
        for y, line in enumerate(art.strip("\n").split("\n")):
            rows[y] += [KEY[c] for c in line]
    for i in range(6):
        for y, line in enumerate(status(tiles, i)):
            rows[y] += line
    width = len(rows[0])
    raw = b"".join(b"\0" + bytes((r[x] << 4) | r[x + 1] for x in range(0, width, 2)) for r in rows)
    colors = {0: (255, 0, 255), 1: (255, 255, 255), 5: (40, 40, 40), 7: (240, 80, 56), 9: (248, 200, 40), 12: (128, 72, 152)}
    plte = b"".join(bytes(colors.get(i, (0, 0, 0))) for i in range(16))

    def chunk(name, data):
        return struct.pack(">I", len(data)) + name + data + struct.pack(">I", zlib.crc32(name + data))

    open(OUT, "wb").write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, 8, 4, 3, 0, 0, 0))
                          + chunk(b"PLTE", plte) + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))


main()
