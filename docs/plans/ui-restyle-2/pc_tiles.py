#!/usr/bin/env python3
"""Tiles and tilemaps of the PC boxes (src/pokemon_storage_system.c) in the
look of the UI kit: the panel of the Pokemon, the party's menu, its two
buttons. One palette, the kit's (enum UiKitColor). Everything stands where it
stood: the cursor's path is the same. Run from the repository's root; writes
in graphics/pokemon_storage/kit/."""
import importlib.util
import os
import struct

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("kit", os.path.join(HERE, "..", "ui-restyle", "mockup.py"))
kit = importlib.util.module_from_spec(spec)
spec.loader.exec_module(kit)
OUT = "graphics/pokemon_storage/kit/"
PAGE, WHITE, GREY, SHADOW, ACCENT, GLOW, TEXT, DIM, BAND_DIM, LINE, BASE, TAB, BAND_LOW, BAND_LIT, RIM, TAB_LIGHT = range(16)
CLEAR = 0                       # transparent on BG1; the page has no opaque entry
FIRST_TILE = 0x100              # baseTile of BG1
MAX_TILES = 0x100 - 10 * 2 - 10 * 7  # windows WIN_HEADER and WIN_DISPLAY_INFO

# To open the files only: the game loads the kit's palette.
COLORS = [(248, 248, 248), (255, 255, 255), (136, 136, 136), (200, 200, 200), (216, 48, 64), (240, 120, 120), (56, 56, 56), (120, 120, 120),
          (240, 200, 200), (224, 224, 224), (40, 40, 40), (64, 64, 64), (176, 24, 48), (216, 48, 64), (160, 160, 160), (216, 216, 216)]


class Canvas:
    def __init__(self, columns, rows, fill=CLEAR):
        self.w, self.h = columns * 8, rows * 8
        self.px = [[fill] * self.w for _ in range(self.h)]

    def dot(self, x, y, color):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = color

    def lean(self, x0, y0, x1, y1, color, left=True, right=True, slope=2):
        for y in range(y0, y1 + 1):
            k = (y - y0) // slope
            for x in range(x0 - k * left, x1 - k * right + 1):
                self.dot(x, y, color)

    def text(self, x, y, text, color, shadow, font="small"):
        sheet, widths = kit.FONTS[font]
        for c in text:
            g = kit.CHARS[c]
            for j in range(16):
                for i in range(widths[g]):
                    v = sheet.getpixel((g % 16 * 16 + i, g // 16 * 16 + j))
                    if v in (1, 2):
                        self.dot(x + i, y + j, color if v == 1 else shadow)
            x += widths[g]


tiles = [bytes(64)]


def tile_entry(px, column, row):
    cell = [px[row * 8 + y][column * 8 + x] for y in range(8) for x in range(8)]
    flips = {}
    for flip in range(4):
        flipped = bytes(cell[(7 - y if flip & 2 else y) * 8 + (7 - x if flip & 1 else x)] for y in range(8) for x in range(8))
        if flipped in tiles:
            return FIRST_TILE + tiles.index(flipped) | flip << 10
    tiles.append(bytes(cell))
    return FIRST_TILE + len(tiles) - 1


def write_map(name, canvas):
    entries = [tile_entry(canvas.px, c, r) for r in range(canvas.h // 8) for c in range(canvas.w // 8)]
    with open(OUT + name, "wb") as out:
        out.write(struct.pack(f"<{len(entries)}H", *entries))


# The panel on the left: header (its text is a window), ball, words (another
# window) and, under them, the marks.
panel = Canvas(32, 20)
for y in range(160):
    for x in range(80):
        panel.px[y][x] = BASE if x < 78 else BAND_LIT
for y in range(16, 88):
    for x in range(80):
        d = (x - 39.5) ** 2 + (y - 50.5) ** 2
        if d < 33 ** 2:
            panel.px[y][x] = TAB_LIGHT if d < 31 ** 2 else BAND_LIT if x + y < 82 else BAND_LOW
write_map("display_menu.bin", panel)


def button(columns, text, x1, lit):
    c = Canvas(columns, 2)
    c.lean(8, 1, x1 + 2, 15, BASE)
    c.lean(9, 2, x1, 14, BAND_LIT if lit else TAB)
    width = kit.width(text, "small")
    c.text((x1 - 3 + 9 - width) // 2, 0, text, WHITE, BAND_LOW if lit else BASE)
    return c


close = Canvas(9, 4)
for state in (False, True):
    close.px[16 * state:16 * state + 16] = button(9, "CLOSE BOX", 68, state).px
write_map("close_box_button.bin", close)


# A place of the party: 4x3 tiles; the icon stands in the middle.
def slot(canvas, x, y, filled):
    canvas.lean(x + 3, y + 1, x + 31, y + 22, BASE if filled else TAB, slope=8)
    canvas.lean(x + 4, y + 2, x + 30, y + 21, LINE if filled else BASE, slope=8)
    if filled:
        canvas.lean(x + 4, y + 2, x + 5, y + 21, BAND_LIT, slope=8)


for name, filled in (("party_slot_filled.bin", True), ("party_slot_empty.bin", False)):
    c = Canvas(4, 3, BASE)
    slot(c, 0, 0, filled)
    write_map(name, c)

# The party's menu comes down from the top with its button under it.
party = Canvas(12, 22)
for y in range(159):
    for x in range(96):
        party.px[y][x] = BASE if x > 1 else BAND_LIT
for i in range(5):
    slot(party, 56, 8 + 24 * i, False)
slot(party, 8, 56, True)
party.lean(58, 137, 92, 151, TAB)
party.text(57, 136, "CANCEL", WHITE, BASE)
party.px[160:176] = button(12, "PARTY POKéMON", 84, False).px
write_map("party_menu.bin", party)


def save(name, pixels):
    im = Image.new("P", (len(pixels[0]), len(pixels)))
    for y, row in enumerate(pixels):
        for x, c in enumerate(row):
            im.putpixel((x, y), c)
    im.putpalette([v for c in COLORS for v in c])
    im.save(OUT + name, bits=4)


# "Which box?": 10x6 tiles, two of them written by ChooseBoxMenu_PrintInfo.
popup = Canvas(10, 6)
for y in range(48):
    left, right = max(0, 11 - y) // 2, 79 - max(0, y - 36) // 2
    for x in range(left, right + 1):
        edge = y in (0, 1, 46, 47) or x < left + 2 or x > right - 2
        popup.px[y][x] = BASE if edge else BAND_LIT if x < left + 5 else TAB if y < 24 else LINE
save("box_selection_center.png", [row[8:72] for row in popup.px] + [[0] * 64] * 16)
save("box_selection_sides.png", [row[:8] for row in popup.px] + [row[72:] for row in popup.px])

# Around the item's description, which slides in: top (the bottom one flipped),
# right, corner. Entry 14 is the inside.
frame = Canvas(4, 1)
for y in range(8):
    for x in range(8):
        frame.dot(x, y, BASE if y == 4 else BAND_LIT if y in (5, 6) else BASE if y == 7 else 0)
        frame.dot(8 + x, y, BASE if x in (3, 6) else BAND_LIT if 3 < x < 6 else 14 if x < 3 else 0)
        # Cut like the frame's.
        ring = max(x, 10 - y)
        color = BASE if ring in (3, 6) else BAND_LIT if ring in (4, 5) else 14 if ring < 3 else 0
        frame.dot(16 + x, y, color if x + (7 - y) <= 7 else 0)
        frame.dot(24 + x, 7 - y, color if x + (7 - y) <= 7 else 0)
save("item_info_frame.png", frame.px)

assert len(tiles) <= MAX_TILES, (len(tiles), MAX_TILES)
sheet = Image.new("P", (128, (len(tiles) + 15) // 16 * 8))
for n, t in enumerate(tiles):
    for i, c in enumerate(t):
        sheet.putpixel((n % 16 * 8 + i % 8, n // 16 * 8 + i // 8), c)
sheet.putpalette([v for c in COLORS for v in c])
sheet.save(OUT + "menu.png", bits=4)
print(len(tiles), "tiles of", MAX_TILES)
