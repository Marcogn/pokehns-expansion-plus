#!/usr/bin/env python3
"""Redraws the HGSS Pokedex backgrounds in the style of ui_kit.

The source art in graphics/pokedex/hgss is read and left alone (it is
upstream's); what the game loads is written to graphics/pokedex/kit. The
windows' places, and so the text, do not move: the grid, the box shadows and
the box outlines' weight go, title bars lean like the kit's strips, and the
tab bar becomes the kit's header with the chosen tab on a slanted block.

The colors are indices of the palette GetDexKitPalette() builds in
src/pokedex_plus_hgss.c: the two must agree.

Run it again after changing it or the source art:  tools/gen_dex_ui.py
"""
import os
import struct
from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'graphics', 'pokedex')
SRC = os.path.join(ROOT, 'hgss')
OUT = os.path.join(ROOT, 'kit')

# Entries of the palette the game loads (see the module docstring).
WHITE = 1
ACCENT = 4
GLOW = 5
LINE = 9
BASE = 10
TAB = 11
PAGE = 12
LIT = 13
TEXT = 15

# The source art's indices (palette_default.pal) on a box or the page.
BODY = {0: 0, 1: PAGE, 2: PAGE, 3: PAGE, 4: PAGE, 5: PAGE, 6: TAB, 7: TAB,
        8: TAB, 9: TAB, 10: TAB, 11: TAB, 14: LINE, 15: LINE}

WIDTH = 240


def load_tiles(name):
    image = Image.open(os.path.join(SRC, name + '.png'))
    px = image.load()
    w, h = image.size
    return [[[px[x + i, y + j] & 15 for i in range(8)] for j in range(8)]
            for y in range(0, h, 8) for x in range(0, w, 8)]


def load_map(name):
    with open(os.path.join(SRC, name + '.bin'), 'rb') as f:
        data = f.read()
    return list(struct.unpack('<%dH' % (len(data) // 2), data))


def cell_pixels(tiles, entry):
    number = entry & 1023
    tile = tiles[number] if number < len(tiles) else [[0] * 8 for _ in range(8)]
    rows = [list(r) for r in tile]
    if entry & 0x400:
        rows = [r[::-1] for r in rows]
    if entry & 0x800:
        rows = rows[::-1]
    return rows


def compose(tiles, entries):
    """The map as rows of pixels, 32 cells wide."""
    rows = len(entries) // 32
    image = [[0] * 256 for _ in range(rows * 8)]
    for i, entry in enumerate(entries):
        cell = cell_pixels(tiles, entry)
        for y in range(8):
            image[(i // 32) * 8 + y][(i % 32) * 8:(i % 32) * 8 + 8] = cell[y]
    return image


def components(image, color, top):
    """Bounding box and pixels of each connected area of one color."""
    seen = set()
    for y in range(top, len(image)):
        for x in range(WIDTH):
            if image[y][x] != color or (x, y) in seen:
                continue
            stack, found = [(x, y)], []
            seen.add((x, y))
            while stack:
                cx, cy = stack.pop()
                found.append((cx, cy))
                for nx, ny in ((cx + 1, cy), (cx - 1, cy), (cx, cy + 1), (cx, cy - 1)):
                    if 0 <= nx < WIDTH and top <= ny < len(image) and (nx, ny) not in seen and image[ny][nx] == color:
                        seen.add((nx, ny))
                        stack.append((nx, ny))
            xs, ys = [p[0] for p in found], [p[1] for p in found]
            yield min(xs), min(ys), max(xs), max(ys), found


def lean_title_bars(image, top):
    """The right end of every wide filled bar leans "/", one pixel every two rows."""
    for x0, y0, x1, y1, found in list(components(image, TAB, top)):
        width, height = x1 - x0 + 1, y1 - y0 + 1
        if width < 48 or height < 8 or height > 20 or len(found) < width * height * 3 // 4:
            continue
        for x, y in found:
            if x > x1 - (y - y0) // 2 - 1:
                image[y][x] = PAGE


def lean_block(image, x0, y0, x1, y1, color, over):
    """A parallelogram like UiKit_FillLean's; x are those of the top row."""
    for y in range(y0, y1 + 1):
        shift = (y - y0) // 2
        for x in range(max(x0 - shift, 0), min(x1 - shift + 1, WIDTH)):
            if image[y][x] in over:
                image[y][x] = color


def header(source, image):
    """Rows 0-15 of the sub pages: the tab bar."""
    chosen = []
    for y in range(16):
        for x in range(256):
            v = source[y][x]
            if y >= 14:
                image[y][x] = LINE if y == 14 else PAGE
            elif v == 1 and x < WIDTH:
                image[y][x] = WHITE
                if 16 <= x < 224 and 2 <= y <= 11:
                    chosen.append(x)
            elif v == 6 and 2 <= y <= 11:
                image[y][x] = GLOW
            else:
                image[y][x] = BASE
    if chosen:
        lean_block(image, min(chosen) - 2, 0, max(chosen) + 8, 13, LIT, (BASE,))


def page(source, kind):
    mapping = WORDS if kind == 'menu' else BODY
    image = [[mapping.get(v, v) for v in row] for row in source]
    tabs = kind in ('tabs', 'cry')
    if tabs:
        header(source, image)
    if kind != 'menu':
        lean_title_bars(image, 16 if tabs else 0)
    if kind == 'list':
        list_page(source, image)
    elif kind == 'cry':
        remap(image, source, *CRY_BUTTON)
        remap(image, source, *CRY_ARROW)
        x0, y0, x1, y1 = CRY_BUTTON[0]
        for x, y in [(x, y) for x in (x0, x1) for y in (y0, y1)]:
            image[y][x] = PAGE  # the box is rounded: its corners are not part of it
    return image


# The list's art writes its own words: black (14, 15) letters on white.
WORDS = {**BODY, 14: TEXT, 15: TEXT}
# Its badges: white letters, closed in by the fill.
BADGES = [(117, 3, 174, 21), (116, 138, 139, 148), (152, 138, 175, 148)]
WORD_RECT = (114, 149, 180, 159)
# The list's chosen row, the only gray (3) block of its size.
LIST_ROW = (11, 72, 103, 87)
# The CRY page's play button: the disc and the arrow's box light up (13).
CRY_BUTTON = ((88, 72, 135, 87), {**BODY, 1: WHITE, 2: WHITE, 3: WHITE, 4: BASE, 5: BASE, 6: LIT,
                                  7: LIT, 8: LIT, 9: LIT, 14: WHITE, 15: BASE})

# The arrow in it: outline, face and shadow, all one white.
CRY_ARROW = ((117, 75, 126, 84), {**CRY_BUTTON[1], 4: WHITE, 5: WHITE})


def remap(image, source, rect, mapping):
    x0, y0, x1, y1 = rect
    for y in range(y0, min(y1 + 1, len(image))):
        for x in range(x0, x1 + 1):
            image[y][x] = mapping.get(source[y][x], source[y][x])


def badge(source, image, rect):
    """White pixels the rect's edge cannot reach are letters and stay white."""
    x0, y0, x1, y1 = rect
    edge = [(x, y) for x in range(x0, x1 + 1) for y in (y0, y1)]
    edge += [(x, y) for y in range(y0, y1 + 1) for x in (x0, x1)]
    stack = [p for p in edge if source[p[1]][p[0]] == 1]
    outside = set(stack)
    while stack:
        x, y = stack.pop()
        for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if x0 <= nx <= x1 and y0 <= ny <= y1 and (nx, ny) not in outside and source[ny][nx] == 1:
                outside.add((nx, ny))
                stack.append((nx, ny))
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            if source[y][x] == 1 and (x, y) not in outside:
                image[y][x] = WHITE


def list_page(source, image):
    # Only the upper map draws these; the one under it is the frame.
    if source[BADGES[0][1] + 8][BADGES[0][0] + 4] in (7, 8, 9, 1):
        remap(image, source, WORD_RECT, WORDS)
        for rect in BADGES:
            badge(source, image, rect)
    x0, y0, x1, y1 = LIST_ROW
    if source[y0 + 8][x0 + 40] == 3:
        lean_block(image, x0 + 7, y0, x1, y1, LINE, (PAGE,))


class Tileset:
    """Tiles shared by the maps of one group; tile 0 stays empty."""

    def __init__(self):
        self.tiles = [((0,) * 8,) * 8]
        self.index = {self.tiles[0]: 0}

    def add(self, cell):
        cell = tuple(tuple(r) for r in cell)
        for flags, variant in ((0, cell), (0x400, tuple(r[::-1] for r in cell)),
                               (0x800, cell[::-1]), (0xC00, tuple(r[::-1] for r in cell[::-1]))):
            if variant in self.index:
                return self.index[variant] | flags
        self.index[cell] = len(self.tiles)
        self.tiles.append(cell)
        return len(self.tiles) - 1

    def save(self, name, limit):
        assert len(self.tiles) <= limit, '%s: %d tiles, %d fit' % (name, len(self.tiles), limit)
        columns = 16
        rows = (len(self.tiles) + columns - 1) // columns
        image = Image.new('P', (columns * 8, rows * 8), 0)
        palette = []
        for i in range(16):
            palette += [i * 17] * 3
        image.putpalette(palette)
        px = image.load()
        for n, tile in enumerate(self.tiles):
            for y in range(8):
                for x in range(8):
                    px[(n % columns) * 8 + x, (n // columns) * 8 + y] = tile[y][x]
        image.save(os.path.join(OUT, name + '.png'), bits=4)


def write_map(name, entries):
    with open(os.path.join(OUT, name + '.bin'), 'wb') as f:
        f.write(struct.pack('<%dH' % len(entries), *entries))


def cut(image, entries, tileset):
    """Cuts a composed page back into cells, keeping each cell's palette."""
    result = []
    for i, entry in enumerate(entries):
        x, y = (i % 32) * 8, (i // 32) * 8
        cell = [image[y + j][x:x + 8] for j in range(8)]
        result.append(tileset.add(cell) | (entry & 0xF000))
    return result


# tileset, tiles that fit where the game loads it, maps: (name, kind). The
# area page borrows menu1's tiles for its tab bar (SelectBar).
GROUPS = [
    ('tileset_menu_list', 256, [('tilemap_list_screen_underlay', 'list'), ('tilemap_list_screen', 'list'),
                                ('tilemap_start_menu', 'menu'), ('tilemap_start_menu_search_results', 'menu')]),
    ('tileset_menu1', 256, [('tilemap_info_screen', 'tabs'), ('tilemap_stats_screen', 'tabs'),
                            ('SelectBar', 'tabs')]),
    ('tileset_menu2', 256, [('tilemap_evo_screen_PE', 'tabs'), ('tilemap_forms_screen', 'tabs')]),
    ('tileset_menu3', 256, [('tilemap_cry_screen', 'cry'), ('tilemap_size_screen', 'tabs')]),
]


# The search menu: its code writes some tile numbers itself, so the tiles keep
# their places and only their pixels change. The words on the orange labels and
# green buttons are drawn with the page's index (3) and 11: they move to 1 and
# 2 (white and gray), so the palettes can light the buttons.
SEARCH_BUTTONS = [(3, 0, 36, 15), (51, 0, 85, 15), (99, 0, 133, 15), (3, 96, 37, 111)] \
               + [(3, y, 37, y + 15) for y in range(16, 96, 16)]
SEARCH_MAPS = ['tilemap_search_screen_national', 'tilemap_search_screen_hoenn']
SEARCH_GRID, SEARCH_PAGE, SEARCH_LETTER_EDGE = 2, 3, 11


def search():
    source = load_tiles('tileset_menu_search')
    tiles = [[[SEARCH_PAGE if v == SEARCH_GRID else v for v in row] for row in t] for t in source]
    letters = {}
    for name in SEARCH_MAPS:
        entries = load_map(name)
        image = compose(tiles, entries)
        for x0, y0, x1, y1 in SEARCH_BUTTONS:
            edge = [(x, y) for x in range(x0, x1 + 1) for y in (y0, y1)]
            edge += [(x, y) for y in range(y0, y1 + 1) for x in (x0, x1)]
            stack = [p for p in edge if image[p[1]][p[0]] == SEARCH_PAGE]
            outside = set(stack)
            while stack:
                x, y = stack.pop()
                for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if x0 <= nx <= x1 and y0 <= ny <= y1 and (nx, ny) not in outside and image[ny][nx] == SEARCH_PAGE:
                        outside.add((nx, ny))
                        stack.append((nx, ny))
            for y in range(y0, y1 + 1):
                for x in range(x0, x1 + 1):
                    v = image[y][x]
                    if v == SEARCH_LETTER_EDGE:
                        new = 2
                    elif v == SEARCH_PAGE and (x, y) not in outside:
                        new = 1
                    else:
                        continue
                    entry = entries[(y // 8) * 32 + x // 8]
                    px = 7 - x % 8 if entry & 0x400 else x % 8
                    py = 7 - y % 8 if entry & 0x800 else y % 8
                    letters[(entry & 1023, px, py)] = new
    for (tile, x, y), value in letters.items():
        tiles[tile][y][x] = value
    result = Tileset()
    result.tiles = tiles
    result.save('tileset_menu_search', 256)
    print('tileset_menu_search: %d tiles' % len(tiles))


def caught_ball():
    """The mark of a caught Pokemon: its red moves from 11, a tab here, to 14."""
    with Image.open(os.path.join(SRC, '..', 'caught_ball.png')) as image:
        ball = image.copy()
    ball.putdata([14 if v == 11 else v for v in ball.tobytes()])
    ball.save(os.path.join(OUT, 'caught_ball.png'), bits=4)


def main():
    os.makedirs(OUT, exist_ok=True)
    caught_ball()
    for tileset_name, limit, maps in GROUPS:
        source = load_tiles(tileset_name)
        tileset = Tileset()
        for name, kind in maps:
            entries = load_map(name)
            image = page(compose(source, entries), kind)
            write_map(name, cut(image, entries, tileset))
        tileset.save(tileset_name, limit)
        print('%s: %d tiles' % (tileset_name, len(tileset.tiles)))
    search()


if __name__ == '__main__':
    main()
