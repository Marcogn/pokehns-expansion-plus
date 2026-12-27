#!/usr/bin/env python3
"""Pictures that share the palette of the HP boxes (enum HealthboxColor,
include/battle_healthbox.h): the shadows under the opponents, upstream's with
their one color on BASE, the bar the party's Balls slide in on, the Balls and
the tabs on the left edge. Run from the repository's root; writes in graphics/battle_interface/kit/."""
import struct
import zlib

from PIL import Image

DIR = "graphics/battle_interface/"
BASE, LIT = 5, 6


def write(name, rows):
    height, width = len(rows), len(rows[0])
    raw = b"".join(b"\0" + bytes((r[x] << 4) | r[x + 1] for x in range(0, width, 2)) for r in rows)
    colors = {0: (255, 0, 255), 1: (255, 255, 255), 2: (248, 248, 248), 3: (200, 200, 200), 4: (56, 56, 56),
              5: (40, 40, 40), 6: (216, 48, 64), 7: (240, 80, 56), 9: (248, 200, 40)}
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

# The party's Balls: ready, empty place, with a status, fainted.
WHITE, PAGE, SHADOW, TEXT, RED, YELLOW = 1, 2, 3, 4, 7, 9
BALL = """
..#####.
.#ttttt#
.#ttttt#
.###w###
.#bb#bb#
.#bbbbb#
..#####.
........"""


def ball(top, bottom, button):
    key = {".": 0, "#": BASE, "t": top, "b": bottom, "w": button}
    return [[key[c] for c in line] for line in BALL.strip("\n").split("\n")]


empty = [[BASE if c == "#" and 0 < y < 6 and x in (1, 7) or c == "#" and y in (0, 6) else 0 for x, c in enumerate(line)]
         for y, line in enumerate(BALL.strip("\n").split("\n"))]
balls = [ball(RED, WHITE, WHITE), empty, ball(YELLOW, WHITE, WHITE), ball(SHADOW, SHADOW, SHADOW)]
write("ball_display.png", [sum((b[y] for b in balls), []) for y in range(8)])


# The two tabs on the left edge: the Ball R throws and MOVE INFO. The letters
# are those of the old tabs.
def letters(path, box, color):
    im = Image.open(DIR + path)
    return [(x, y) for y in range(box[1], box[3]) for x in range(box[0], box[2]) if im.getpixel((x, y)) == color]


def tab(height, top, rows, edge):
    """A page from the left edge; the right one is oblique, a pixel every seven rows."""
    out = [[0] * 32 for _ in range(height)]
    for y in range(top - 1, top + rows + 1):
        right = edge - (y - top) // 7
        for x in range(right + 3):
            if x < 32:
                out[y][x] = BASE
        if top <= y < top + rows:
            for x in range(right + 1):
                out[y][x] = LIT if x < 4 else PAGE
    return out


def plate(out, y0, y1, left, right):
    for y in range(y0, y1):
        for x in range(left - (y - y0) // 3, right + 1 - (y - y0) // 3):
            out[y][x] = BASE


frames = []
for arrows in (False, True):
    # The Ball, 18 pixels each way, stands in the middle of what is under the
    # plate (LAST_USED_BALL_X_F, _Y); the arrows at its feet, one on each side.
    out = tab(64, 17, 35, 28)
    plate(out, 18, 27, 10, 22)
    for x, y in letters("gen4/last_used_ball_r_cycle.png", (9, 19, 15, 24), 5):
        out[y][x + 4] = WHITE
    if arrows:
        for y in range(5):
            for d in range(3 - abs(y - 2)):
                out[46 + y][8 - d] = TEXT
                out[46 + y][21 + d] = TEXT
    frames.append(out)
write("last_ball_tab.png", frames[0] + frames[1])

out = tab(32, 1, 27, 28)
plate(out, 3, 12, 6, 27)
for x, y in letters("move_info_window_start.png", (5, 5, 28, 10), 2):
    if 5 < x < 27:
        out[y][x] = WHITE
for x, y in letters("move_info_window_start.png", (4, 13, 28, 24), 5):
    out[y][x] = TEXT
write("move_info_tab.png", out)
