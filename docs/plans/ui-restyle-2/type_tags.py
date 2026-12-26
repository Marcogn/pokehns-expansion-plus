#!/usr/bin/env python3
"""The opponents' types in battle: tags that go on along the oblique edge of
the HP box, two for every type (the upper one, and the lower one, which starts
eleven rows down that edge). Symbol and plate are those of graphics/types/*.png,
the icons of the panel. Run from the repository's root."""
import os

from PIL import Image

TYPES = ("none normal fight flying poison ground rock bug ghost steel mystery fire water grass electric "
         "psychic ice dragon dark fairy stellar").split()    # enum Type
OUT = "graphics/battle_interface/kit/type_tags.png"
WHITE, BASE = 1, 15             # BASE is written by GetTypeTagPalette()
UNDER = 2                       # columns that stay under the box
FIRST = 7                       # column after the box's edge on the page's first row
WIDTH, ROWS = 14, 11            # of the plate
LETTERS = (74, 82, 82)          # plate of the panel's letters, for "?"
colors = [(255, 0, 255), (255, 255, 255)]


def index(color):
    if color not in colors:
        colors.append(color)
    return colors.index(color)


def read(name):
    """The two colors of the plate and the symbol's pixels."""
    im = Image.open(f"graphics/types/{name}.png").convert("RGB")
    first, last = im.getpixel((0, 3)), im.getpixel((14, 3))
    if name in ("none", "mystery", "stellar"):
        im = Image.open("graphics/types/mystery.png").convert("RGB")
        plate = im.getpixel((0, 3))
        return LETTERS, LETTERS, [(x, y - 3) for y in range(3, 14) for x in range(9) if im.getpixel((x, y)) != plate]
    symbol = [(x, y - 3) for y in range(3, 14) for x in range(12) if min(im.getpixel((x, y))) > 240]
    return first, last, symbol


def tag(name, lower):
    first, last, symbol = read(name)
    out = [[0] * 32 for _ in range(16)]
    top = ROWS if lower else 0

    def left(row):              # row of the page
        return FIRST - (max(row, 0) // 2 - top // 2)

    for r in range(ROWS + 2):
        x0, plate = left(top + r - 1), 0 < r <= ROWS
        for x in range(max(x0 - UNDER, 0), x0 + WIDTH + 2):
            out[r][x] = BASE
            if plate and x < x0 + WIDTH:
                out[r][x] = index(first if x < x0 + WIDTH // 2 else last)
    xs = [x for x, _ in symbol]
    ys = [y for _, y in symbol]
    dx = left(top + ROWS // 2) + (WIDTH - (max(xs) + min(xs) + 1)) // 2
    dy = 1 + (ROWS - 1 - (max(ys) + min(ys) + 1)) // 2
    for x, y in symbol:
        out[y + dy][x + dx] = WHITE
    return out


rows = [row for name in TYPES for lower in (False, True) for row in tag(name, lower)]
assert len(colors) <= BASE, len(colors)
im = Image.new("P", (32, len(rows)))
im.putdata([c for row in rows for c in row])
colors += [(0, 0, 0)] * (BASE - len(colors)) + [(40, 40, 40)]
im.putpalette([v for c in colors for v in c])
im.save(OUT, bits=4)
print(os.path.getsize(OUT), len(set(colors)))
