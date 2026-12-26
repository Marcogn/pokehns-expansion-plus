#!/usr/bin/env python3
"""Pictures that share the palette of the HP boxes (enum HealthboxColor,
include/battle_healthbox.h): the shadows under the opponents, upstream's with
their one color on BASE, and the bar the party's Balls slide in on. Run from
the repository's root; writes in graphics/battle_interface/kit/."""
import struct
import zlib

from PIL import Image

DIR = "graphics/battle_interface/"
BASE, LIT = 5, 6


def write(name, rows):
    height, width = len(rows), len(rows[0])
    raw = b"".join(b"\0" + bytes((r[x] << 4) | r[x + 1] for x in range(0, width, 2)) for r in rows)
    colors = {0: (255, 0, 255), 5: (40, 40, 40), 6: (216, 48, 64)}
    plte = b"".join(bytes(colors.get(i, (0, 0, 0))) for i in range(16))

    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))

    with open(DIR + "kit/" + name, "wb") as out:
        out.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 4, 3, 0, 0, 0))
                  + chunk(b"PLTE", plte) + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))


for name in ("enemy_mon_shadow.png", "enemy_mon_shadows_sized.png"):
    im = Image.open(DIR + name)
    write(name, [[BASE if im.getpixel((x, y)) else 0 for x in range(im.width)] for y in range(im.height)])

# The player's side: it begins oblique on the left and leaves the screen on the
# right (the opponent's is mirrored). The Balls stand on its first row.
bar = [[0] * 128 for _ in range(8)]
for y in range(4, 8):
    for x in range(12 - (y - 4) // 2, 128):
        bar[y][x] = LIT if y in (5, 6) and x > 13 - (y - 4) // 2 else BASE
write("ball_status_bar.png", bar)
