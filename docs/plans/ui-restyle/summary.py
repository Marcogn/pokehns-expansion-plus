#!/usr/bin/env python3
"""Builds the pictures of the summary (phases 7 and 8 of ui-restyle).

    python3 docs/plans/ui-restyle/summary.py <pokeemerald-expansion of RavePossum>

Reads tiles.png and the tilemaps of graphics/summary_screen/bw/ on the branch
bw_summary_screen_expansion (commit 83ab2da0; tiles by Againsts, see
CREDITS.md) and writes them in graphics/summary_screen/bw/ with one meaning per
palette entry. In the original, entry 1 is the paper, the text of the labels
and the page dots: with a dark paper the labels would be gone.

Entries (sSummaryPageColors in src/pokemon_summary_screen.c gives the colors):
 1 paper  2-4 its lines, light to dark  5 bright edge  6 white (labels, dots)
 7, 8 pill of a label  9 dim edge  10 border of panels  11 fill of a bar or heart
 12 panel  13, 14 squares behind everything and their lines  15 header
"""
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "../../../graphics/summary_screen/bw")
W, H = 240, 160
PAPER, WHITE, PILL, DIM, BORDER, FILL, PANEL, HEADER = 1, 6, 7, 9, 10, 11, 12, 15

# Colors only for who opens tiles.png: DEFAULT, light, of the game's table.
SHOWN = [(255, 0, 255), (240, 240, 240), (224, 224, 224), (208, 208, 208), (152, 152, 152), (216, 48, 64), (248, 248, 248),
         (128, 128, 128), (104, 104, 104), (184, 40, 56), (80, 80, 80), (88, 208, 128), (56, 56, 56), (224, 224, 224),
         (208, 208, 208), (40, 40, 40)]


class Source:
    def __init__(self, folder):
        self.folder = os.path.join(folder, "graphics/summary_screen/bw")
        self.tiles = Image.open(os.path.join(self.folder, "tiles.png"))

    def tile(self, number):
        """8 rows of 8 entries of the original."""
        left, top = number % 16 * 8, number // 16 * 8
        return [[self.tiles.getpixel((left + x, top + y)) % 16 for x in range(8)] for y in range(8)]

    def page(self, name):
        """The visible part of a tilemap, as rows of entries of the original."""
        data = open(os.path.join(self.folder, name + ".bin"), "rb").read()
        rows = [[0] * W for _ in range(H)]
        for i in range(32 * H // 8):
            cell = struct.unpack_from("<H", data, i * 2)[0]
            left, top = i % 32 * 8, i // 32 * 8
            if left >= W:
                continue
            tile = self.tile(cell & 1023)
            for y in range(8):
                for x in range(8):
                    rows[top + y][left + x] = tile[7 - y if cell & 0x800 else y][7 - x if cell & 0x400 else x]
        return rows


def is_label(name, x, y):
    """Where entry 1 of the original is text on the panel, not paper."""
    if name == "page_info":
        return x < 64 and y < 100
    if name == "page_skills":
        return (x < 64 and y < 108) or (y >= 120 and y < 128 and 136 <= x < 159)
    if name in ("effect_battle", "effect_contest"):
        return x < (184 if name == "effect_battle" else 175) and y < 108
    return False


def convert(name, rows):
    out = [[0] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            v = rows[y][x]
            if y < 16 and name.startswith("page"):
                v = HEADER  # the dots are written by the game, one tile each
            elif v == 11:
                v = BORDER
            elif is_label(name, x, y):
                v = {1: WHITE, 2: 8, 3: PILL}.get(v, v)
            elif name == "page_skills" and 64 <= x < 144 and 24 <= y < 40 and v == 13:
                v = HEADER  # the outline of the HP bar has to show on the paper
            out[y][x] = v
    return out


class Tiles:
    """The sheet: tiles the game asks by number first, then the pages'."""

    def __init__(self):
        self.list = []
        self.index = {}

    def add(self, tile):
        self.index.setdefault(tuple(map(tuple, tile)), len(self.list))
        self.list.append(tuple(map(tuple, tile)))
        return len(self.list) - 1

    def cell(self, tile):
        tile = tuple(map(tuple, tile))
        for flip in range(4):
            t = tuple(tuple(reversed(r)) for r in tile) if flip & 1 else tile
            t = tuple(reversed(t)) if flip & 2 else t
            if t in self.index:
                return self.index[t] | flip << 10
        return self.add(tile)


def block(rows, cx, cy):
    return [rows[cy * 8 + y][cx * 8:cx * 8 + 8] for y in range(8)]


def main():
    src = Source(sys.argv[1])
    pages = {n: convert(n, src.page(n)) for n in ("page_info", "page_skills", "page_battle_moves", "page_contest_moves",
                                                  "effect_battle", "effect_contest", "scroll_bg")}
    sheet = Tiles()
    # 0-3: nothing, header, dot of the page on screen, dot of another one.
    # A dot is four tiles in the original; the game draws it with flips.
    sheet.add([[0] * 8] * 8)
    sheet.add([[HEADER] * 8] * 8)
    for number, remap in ((1, {1: WHITE}), (2, {1: PILL})):
        sheet.add([[remap.get(v, PILL if v in (2, 3, 4, 7, 8, 10, 11) else HEADER) for v in r] for r in src.tile(number)])
    # 4-12: EXP bar, 0 to 8 pixels. Track in the colors of a pill: on the dark
    # panel the original's paper would hide a light fill.
    for n in range(9):
        sheet.add([[{2: 8, 1: PILL, 9: BORDER, 5: FILL}.get(v, v) for v in r] for r in src.tile(0x100 + n)])
    # 13-21 and 22-30: the two rows of the HP bar.
    for base in (0x110, 0x120):
        for n in range(9):
            sheet.add([[{4: BORDER, 3: FILL, 13: HEADER}.get(v, v) for v in r] for r in src.tile(base + n)])
    # 31-36: hearts of the contest page, appeal (one row), jam (two); full, then empty.
    hearts = {6: FILL, 5: DIM, 11: BORDER}
    for number in (0xBD, 0xBB, 0xBC, 0xF3, 0xF9, 0xFF):
        sheet.add([[hearts.get(v, v) for v in r] for r in src.tile(number)])

    # The fifth move (the one to learn, or CANCEL) has no plate in the
    # original: the third one, 56 pixels down. rows 16-19 of the moves pages.
    plates = pages["page_battle_moves"]
    fifth = [row[:] for row in plates]
    for y in range(130, H):
        fifth[y][:24] = [13] * 24  # not the corner cut under it
    for y in range(74, 102):
        for x in range(120):
            if 16 <= x < 34 and 86 <= y < 98:
                fifth[y + 56][x] = PANEL  # not one of the four directions
            elif plates[y][x] in (5, 9, PANEL, BORDER):
                fifth[y + 56][x] = plates[y][x]

    def cells(rows, x0, y0, w, h):
        return b"".join(struct.pack("<H", sheet.cell(block(rows, x, y)) if x < W // 8 and y < H // 8 else 0)
                        for y in range(y0, y0 + h) for x in range(x0, x0 + w))

    os.makedirs(OUT, exist_ok=True)
    for name, rows in pages.items():
        name = "background" if name == "scroll_bg" else name
        open(os.path.join(OUT, name + ".bin"), "wb").write(cells(rows, 0, 0, 32, 20))
    open(os.path.join(OUT, "fifth_move.bin"), "wb").write(cells(fifth, 0, 16, 16, 4))

    height = (len(sheet.list) + 15) // 16
    im = Image.new("P", (128, height * 8), 0)
    im.putpalette([v for c in SHOWN for v in c])
    for i, tile in enumerate(sheet.list):
        for y in range(8):
            for x in range(8):
                im.putpixel((i % 16 * 8 + x, i // 16 * 8 + y), tile[y][x])
    im.save(os.path.join(OUT, "tiles.png"), bits=4)

    # The chosen move: left half of a filled plate; the right one is flipped.
    # 1 and 2 the band's two colors; second picture, 3 and 4, the move to swap.
    im = Image.new("P", (64, 64), 0)
    im.putpalette([v for c in [(255, 0, 255), (216, 48, 64), (184, 40, 56), (128, 128, 128), (104, 104, 104)] + [(0, 0, 0)] * 11
                   for v in c])
    for frame in range(2):
        for y in range(28):
            row = plates[74 + y][:64]
            for x in range(64):
                if row[x] in (PANEL, 2, 3, 4, 5, 9) and row[x] != 0 and any(v == PANEL for v in row[:x + 1]):
                    im.putpixel((x, frame * 32 + 2 + y), frame * 2 + (1 if y < 14 else 2))
    im.save(os.path.join(OUT, "move_select.png"), bits=4)

    # The smile of a cured Pokerus, in the entries of heart.png.
    smile = Image.open(os.path.join(src.folder, "pokerus_cured_icon.png"))
    heart = Image.open(os.path.join(OUT, "../heart.png"))
    im = Image.new("P", (8, 8), 0)
    im.putpalette(heart.getpalette())
    for y in range(8):
        for x in range(8):
            im.putpixel((x, y), {0: 0, 6: 3, 7: 5, 8: 4}[smile.getpixel((x, y)) % 16])
    im.save(os.path.join(OUT, "pokerus_cured_icon.png"), bits=4)
    print(len(sheet.list), "tiles")


main()
