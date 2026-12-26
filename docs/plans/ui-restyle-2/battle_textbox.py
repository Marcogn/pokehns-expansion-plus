#!/usr/bin/env python3
"""Draws the ground of the battle's bottom panel (phase 1 of ui-restyle-2).

    python3 docs/plans/ui-restyle-2/battle_textbox.py

graphics/battle_interface/kit/textbox.png and textbox_map.bin: the oblique
message box, behind B_WIN_MSG, and a dark ground for the two other views of
BG0 (commands and moves), which src/battle_panel.c draws on windows. Entries
are the kit's (include/ui_kit.h) with the page on 9: see battle_panel.h.
"""
import os
import struct

from PIL import Image

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../../graphics/battle_interface/kit")
PAGE, BASE, LIT = 9, 10, 13
# 0x12-0x2A are the player's window frame, twice; from 0x30 the Arena's
# message box; from 0x40 the windows of the egg and the trade.
FREE = list(range(1, 0x12)) + list(range(0x2B, 0x30))
MSG_ROW, OTHER_ROWS = 14, (34, 54)

# sDefaultPalettes[FALSE] of src/ui_kit.c, only for who opens the picture.
KIT = [(0, 0, 0), (31, 31, 31), (12, 12, 12), (26, 26, 26), (25, 5, 7), (31, 20, 20), (7, 7, 7), (15, 15, 15),
       (29, 25, 25), (30, 30, 30), (5, 5, 5), (7, 7, 7), (23, 5, 7), (27, 6, 8), (24, 24, 24), (27, 27, 27)]


def message_box():
    px = [[BASE] * 240 for _ in range(48)]
    for y in range(3, 46):
        shift = (y - 3) // 7
        for x in range(240):
            if x <= 6 - shift:
                px[y][x] = LIT
            elif 9 - shift <= x <= 238 - shift:
                px[y][x] = PAGE
    return px


def main():
    px = message_box()
    tiles, order = {}, []

    def index(tile):
        """The tile's number, with the flips."""
        for flip in range(4):
            t = tile
            if flip & 1:
                t = tuple(row[::-1] for row in t)
            if flip & 2:
                t = t[::-1]
            if t in tiles:
                return tiles[t] | flip << 10
        tiles[tile] = FREE[len(order)]
        order.append(tile)
        return tiles[tile]

    solid = index(((BASE,) * 8,) * 8)
    tilemap = [0] * (32 * 64)
    for row in range(6):
        for column in range(32):
            if column < 30:
                tile = tuple(tuple(px[row * 8 + y][column * 8:column * 8 + 8]) for y in range(8))
                tilemap[(MSG_ROW + row) * 32 + column] = index(tile)
            for top in OTHER_ROWS + ((MSG_ROW,) if column >= 30 else ()):
                tilemap[(top + row) * 32 + column] = solid

    im = Image.new("P", (128, 24), 0)
    im.putpalette([v * 255 // 31 for color in KIT for v in color])
    for tile, number in tiles.items():
        for y in range(8):
            for x in range(8):
                im.putpixel((number % 16 * 8 + x, number // 16 * 8 + y), tile[y][x])
    os.makedirs(OUT, exist_ok=True)
    im.save(os.path.join(OUT, "textbox.png"), bits=4)
    with open(os.path.join(OUT, "textbox_map.bin"), "wb") as f:
        f.write(struct.pack("<2048H", *tilemap))
    print(len(tiles), "tiles")


main()
