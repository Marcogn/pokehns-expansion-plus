#!/usr/bin/env python3
"""Draws the three pictures of FRAME TYPE 22 (phase 3 of ui-restyle).

    python3 docs/plans/ui-restyle/frame22.py

- graphics/text_window/22.png: the frame, 3x3 tiles, in the entries of
  UiKit's palette (include/ui_kit.h) but 14, the inside of every frame, and 8,
  a second BAND_LOW (shadow of the chosen strip, src/menu.c).
- graphics/text_window/hns/message_box_22.png: 14 tiles, the room every caller
  keeps for a message box. 0-5 left column, top to bottom; 6 top edge (the
  bottom one flipped); 9 inside; 7, 8, 10-13 right column. Entries: 11 stripe,
  12 inside, 13 bar, 14 wedge on the right (the bar's color but on a sign).
- graphics/text_window/hns/name_box_22.png: 1 and 4 body, 0 and 2, 3 and 5 the
  two columns of its oblique end. Entries: 15 body, 11 stripe.
"""
import os

from PIL import Image

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../../graphics/text_window")


def rgb5(r, g, b):
    return r * 8, g * 8, b * 8


# sDefaultPalettes[FALSE] of src/ui_kit.c; test/text_window.c compares them.
KIT = [(112, 200, 160), rgb5(31, 31, 31), rgb5(12, 12, 12), rgb5(26, 26, 26), rgb5(25, 5, 7), rgb5(31, 20, 20),
       rgb5(7, 7, 7), rgb5(15, 15, 15), rgb5(23, 5, 7), rgb5(27, 27, 27), rgb5(5, 5, 5), rgb5(7, 7, 7),
       rgb5(23, 5, 7), rgb5(27, 6, 8), rgb5(31, 31, 31), rgb5(27, 27, 27)]
# The message box palette is loaded over these two: only for who opens the file.
BOX = list(KIT)
BOX[11], BOX[12], BOX[13], BOX[14], BOX[15] = KIT[13], KIT[14], KIT[10], KIT[2], KIT[11]


def save(path, size, palette, pixels):
    im = Image.new("P", size, 0)
    im.putpalette([v for c in palette for v in c])
    for (x, y), v in pixels.items():
        im.putpixel((x, y), v)
    im.save(os.path.join(OUT, path), bits=4)


def frame():
    BASE, LIT, INSIDE = 10, 13, 14
    px = {}
    for y in range(24):
        for x in range(24):
            # Outline 2..21; two corners cut with the slant of the strips,
            # inside their own tile: the middle ones are repeated.
            left = 2 + max(0, 9 - y) // 2
            right = 21 - max(0, y - 14) // 2
            if y < 2 or y > 21 or x < left or x > right:
                continue
            if y in (2, 3, 20, 21) or x in (left, left + 3) or x >= right - 1:
                px[x, y] = BASE
            elif x < left + 3:
                px[x, y] = LIT
            else:
                px[x, y] = INSIDE
    save("22.png", (24, 24), KIT, px)


def message_box():
    STRIPE, INSIDE, BAR, WEDGE = 11, 12, 13, 14
    screen = {}  # columns 0, 1 and 29 of the 48 rows, laid at x 0, 8, 16
    for y in range(48):
        bar = y < 3 or y > 44
        shift = (y - 3) // 7
        for x in range(8):
            screen[x, y] = BAR if bar else STRIPE if x <= 5 - shift else INSIDE if x >= 8 - shift else BAR
            screen[8 + x, y] = BAR if bar else INSIDE
            screen[16 + x, y] = BAR if bar else INSIDE if x <= 6 - shift else WEDGE if x >= 9 - shift else BAR
    tiles = [(0, r) for r in range(6)] + [(1, 0), (2, 0), (2, 1), (1, 2)] + [(2, r) for r in range(2, 6)]
    px = {}
    for i, (column, row) in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                px[i % 7 * 8 + x, i // 7 * 8 + y] = screen[column * 8 + x, row * 8 + y]
    save("hns/message_box_22.png", (56, 16), BOX, px)


def name_box():
    STRIPE, BODY = 11, 15
    px = {}
    for y in range(2, 16):
        end = 7 - (y - 2) // 2
        for x in range(8):
            px[8 + x, y] = BODY
        for x in range(16):
            v = BODY if x <= end else STRIPE if end + 3 <= x <= end + 6 else 0
            px[x if x < 8 else x + 8, y] = v
    save("hns/name_box_22.png", (24, 16), BOX, px)


frame()
message_box()
name_box()
