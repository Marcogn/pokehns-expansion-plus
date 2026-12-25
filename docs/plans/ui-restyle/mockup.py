#!/usr/bin/env python3
"""Mockups of the UI restyle (docs/plans/ui-restyle.md), 240x160, from the
game's own fonts, icons, sprites and palettes.

    python3 docs/plans/ui-restyle/mockup.py OUTDIR [BW_DIR]

BW_DIR is graphics/summary_screen/bw of ravepossum/pokeemerald-expansion,
branch bw_summary_screen_expansion: without it the summary is skipped.
"""
import os
import re
import struct
import sys

from PIL import Image, ImageDraw

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..")
G = os.path.join(ROOT, "graphics")
W, H = 240, 160


# --- fonts -----------------------------------------------------------------
def charmap():
    table = {}
    for line in open(os.path.join(ROOT, "charmap.txt"), encoding="utf-8"):
        m = re.match(r"^'(\\?.)'\s*=\s*([0-9A-F]{2})\s*(@.*)?$", line.strip())
        if m:
            table.setdefault(m[1][-1], int(m[2], 16))
    return table


CHARS = charmap()
FONTS = {}
SOURCE = open(os.path.join(ROOT, "src/fonts.c")).read()
for key, png, array in (("small", "latin_small", "Small"), ("normal", "latin_normal", "Normal"),
                        ("narrow", "latin_narrow", "Narrow"), ("snarrow", "latin_small_narrower", "SmallNarrower"),
                        ("short", "latin_short", "Short")):
    widths = re.search(rf"gFont{array}LatinGlyphWidths\[\] = \{{(.*?)\}};", SOURCE, re.S)[1]
    FONTS[key] = (Image.open(f"{G}/fonts/{png}.png"), [int(n) for n in re.findall(r"\d+", widths)])


def width(text, font="small"):
    return sum(FONTS[font][1][CHARS[c]] for c in text)


# --- themes ----------------------------------------------------------------
def rgb5(r, g, b):
    return tuple(v * 255 // 31 for v in (r, g, b))


def mix(a, b, n):
    return tuple(x + (y - x) * n // 8 for x, y in zip(a, b))


def color_table():
    """sUiThemeColors, read from src/ui_theme.c."""
    src = open(os.path.join(ROOT, "src/ui_theme.c")).read()
    table = {}
    for name, body in re.findall(r"\[UI_THEME_(\w+)\] = \{\n(.*?)\n    \},", src, re.S):
        for dark, rows in re.findall(r"\[(FALSE|TRUE)\] = \{\n(.*?)\n        \}", body, re.S):
            table[name, dark == "TRUE"] = {
                role: rgb5(int(r), int(g), int(b))
                for role, r, g, b in re.findall(r"\[UI_COLOR_(\w+)\]\s*= RGB\((\d+), (\d+), (\d+)\)", rows)}
    return table


def make_theme(name, dark):
    if name == "DEFAULT":  # bg.pal / bg_dark.pal of the strip, sPanelPal of the ball
        if dark:
            return dict(base=(16, 16, 20), tab=(36, 36, 44), low=(108, 24, 38), lit=(140, 30, 46), rim=(84, 84, 96),
                        tab2=(56, 56, 68), page=(30, 30, 38), line=(44, 44, 54), text=(248, 248, 248),
                        shadow=(82, 82, 92), accent=(255, 150, 140), glow=(214, 90, 98), dark=True)
        return dict(base=(40, 40, 40), tab=(56, 56, 56), low=(184, 40, 56), lit=(216, 48, 64), rim=(192, 192, 192),
                    tab2=(216, 216, 216), page=(240, 240, 240), line=(222, 222, 222), text=(56, 56, 56),
                    shadow=(208, 208, 208), accent=(200, 40, 56), glow=(255, 165, 165), dark=False)
    c = color_table()[name, dark]
    return dict(base=c["FRAME_DARK"], tab=mix(c["FRAME_DARK"], c["FRAME"], 2), low=mix(c["FRAME"], c["FRAME_DARK"], 4),
                lit=mix(c["FRAME"], c["FRAME_DARK"], 2), rim=c["FRAME"], tab2=c["SELECT"], page=c["BG"],
                line=mix(c["BG"], c["SHADOW"], 4), text=c["TEXT"], shadow=c["SHADOW"], accent=c["ACCENT"],
                glow=c["FRAME_LIGHT"], dark=dark)


WHITE, GREY = (255, 255, 255), (98, 98, 98)


class Screen:
    def __init__(self, theme):
        self.t = theme
        self.im = Image.new("RGB", (W, H), theme["page"])
        self.d = ImageDraw.Draw(self.im)

    def text(self, x, y, text, color=None, shadow=None, font="small", right=False, center=False):
        sheet, widths = FONTS[font]
        color = color or self.t["text"]
        shadow = shadow or (self.t["shadow"] if color == self.t["text"] else GREY)
        if right:
            x -= width(text, font)
        if center:
            x -= width(text, font) // 2
        for c in text:
            g = CHARS[c]
            cell = sheet.crop(((g % 16) * 16, (g // 16) * 16, (g % 16) * 16 + widths[g], (g // 16) * 16 + 16))
            for j in range(16):
                for i in range(cell.width):
                    v = cell.getpixel((i, j))
                    if v in (1, 2) and 0 <= x + i < W and 0 <= y + j < H:
                        self.im.putpixel((x + i, y + j), color if v == 1 else shadow)
            x += widths[g]
        return x

    def lean(self, x0, y0, x1, y1, fill, left=True, right=True, slope=2):
        """A band with "/" ends, like the strip's name tab: one pixel every
        `slope` rows. x0/x1 are the ends at the top row."""
        n = y1 - y0
        for y in range(n + 1):
            k = y // slope if slope > 0 else 0
            a = x0 - (k if left else 0)
            b = x1 - (k if right else 0)
            self.d.line([(a, y0 + y), (b, y0 + y)], fill=fill)

    def page(self):
        """Faint diagonals behind everything, the direction of the tabs."""
        for x in range(-80, W + 90, 48):
            self.lean(x + 80, 0, x + 94, H - 1, self.t["line"])

    def header(self, title, right=None, middle=None):
        t = self.t
        self.d.rectangle((0, 0, W, 15), fill=t["base"])
        w = width(title) + 16
        self.lean(0, 0, w + 8, 15, t["tab"], left=False)
        self.lean(w + 10, 0, w + 13, 15, t["lit"])
        self.text(8, 1, title, WHITE)
        if right:
            w = width(right) + 14
            self.lean(W - w - 2, 0, W, 15, t["rim"], right=False)
            self.lean(W - w, 0, W, 15, t["tab2"], right=False)
            self.text(W - 6, 1, right, WHITE if t["dark"] else (56, 56, 56),
                      GREY if t["dark"] else (180, 180, 180), right=True)
        if middle:
            self.text(150, 1, middle, WHITE, center=True)

    def footer(self, hints):
        self.d.rectangle((0, 148, W, H), fill=self.t["base"])
        x = W - 4
        for key, label in reversed(hints):
            x -= width(label, "snarrow")
            self.text(x, 147, label, WHITE, font="snarrow")
            w = width(key, "snarrow") + 5
            x -= w + 3
            self.d.rounded_rectangle((x, 150, x + w - 1, 157), 2, fill=WHITE)
            self.text(x + 3, 147, key, GREY, WHITE, font="snarrow")
            x -= 6

    def band(self, x0, y0, x1, y1, left=True, right=True):
        """The selected row: the strip's red band, lit on the left."""
        cut = x0 + (x1 - x0) * 5 // 8
        self.lean(x0, y0, x1, y1, self.t["low"], left, right)
        self.lean(x0, y0, cut, y1, self.t["lit"], left, True)

    def ball(self, cx, cy, r, on=True, fill=None):
        t = self.t
        inside = fill or ((250, 250, 250) if not t["dark"] else t["base"])
        ring = (t["lit"], t["glow"]) if on else ((112, 112, 112), (160, 160, 160)) if not t["dark"] \
            else ((66, 66, 74), (98, 98, 107))
        for rad, color in ((r, t["base"]), (r - 1, ring[0]), (r - 2, ring[1]), (r - 3, inside)):
            for y in range(-rad, rad + 1):
                for x in range(-rad, rad + 1):
                    if x * x + y * y <= rad * rad + rad // 2 and 0 <= cx + x < W and 0 <= cy + y < H:
                        self.im.putpixel((cx + x, cy + y), color)

    def art(self, path, x, y, box=None, pal=None, grey=False):
        im = Image.open(os.path.join(G, path))
        if im.mode != "P":
            im = im.convert("P")
        colors = im.getpalette()
        if pal:
            rows = open(os.path.join(G, pal)).read().split("\n")[3:19]
            colors = [int(v) for r in rows for v in r.split()]
        if box:
            im = im.crop(box)
        for j in range(im.height):
            for i in range(im.width):
                v = im.getpixel((i, j))
                if v % 16 and 0 <= x + i < W and 0 <= y + j < H:
                    c = tuple(colors[v * 3:v * 3 + 3])
                    if grey:
                        c = mix(self.t["page"], self.t["shadow"], 6)
                    self.im.putpixel((x + i, y + j), c)

    def mon_icon(self, species, x, y, **kw):
        self.art(f"pokemon/{species}/icon.png", x, y, (0, 0, 32, 32), **kw)

    def mon(self, species, x, y):
        self.art(f"pokemon/{species}/anim_front.png", x, y, (0, 0, 64, 64), pal=f"pokemon/{species}/normal.pal")

    def hp(self, x, y, w, part):
        color = (88, 208, 128) if part > .5 else (248, 200, 40) if part > .2 else (240, 80, 56)
        self.d.rectangle((x - 1, y - 1, x + w, y + 2), fill=self.t["base"])
        self.d.rectangle((x, y, x + int(w * part) - 1, y + 1), fill=color)

    def label(self, x, y, text, on=False, w=None):
        """A small oblique tab for a section or a field."""
        w = w or width(text) + 10
        self.lean(x + 6, y, x + w + 6, y + 11, self.t["lit"] if on else self.t["tab"])
        self.text(x + 7, y - 2, text, WHITE)


# --- screens ---------------------------------------------------------------
TEAM = (("typhlosion", "TYPHLOSION", 60, 170, 170, "♂"), ("ampharos", "AMPHAROS", 34, 61, 107, "♂"),
        ("gyarados", "GYARADOS", 35, 114, 114, "♀"), ("espeon", "ESPEON", 33, 90, 90, "♂"),
        ("scizor", "SCIZOR", 34, 15, 97, "♀"), ("heracross", "HERACROSS", 33, 98, 98, "♂"))


def gender(s, x, y, g):
    s.text(x, y, g, (90, 170, 255) if g == "♂" else (255, 130, 130))


def party(t):
    s = Screen(t)
    s.page()
    # The portrait's side: a big ring behind the sprite, cut by the edge.
    s.ball(196, 72, 42)
    s.mon("typhlosion", 164, 40)
    for i, (species, name, level, hp, full, g) in enumerate(TEAM):
        y = 17 + i * 22
        if i == 0:
            s.band(6, y, 146, y + 19)
        else:
            s.lean(6, y, 140, y + 19, t["tab"])
        s.text(36, y - 2, name, WHITE)
        gender(s, 100, y - 2, g)
        s.text(136, y - 2, f"Lv{level}", WHITE, right=True)
        s.hp(37, y + 13, 48, hp / full)
        s.text(136, y + 7, f"{hp}/{full}", WHITE, right=True)
        s.mon_icon(species, 0, y - 9)
    s.header("Party", "6/6")
    s.lean(158, 118, W, 131, t["tab"], right=False)
    s.text(162, 118, "TYPHLOSION", WHITE)
    s.lean(151, 132, W, 146, t["tab2"], right=False)
    s.text(156, 132, "No item", WHITE if t["dark"] else (56, 56, 56), GREY if t["dark"] else (180, 180, 180))
    s.footer((("A", "Menu"), ("SELECT", "Move"), ("B", "Back")))
    return s.im


def quests(t):
    s = Screen(t)
    s.page()
    rows = (("The Journey", "Active"), ("Falkner's Lost Feather", "New"), ("Catch 'em all: Route 31", "4/8"),
            ("Letters for the Lighthouse", "Active"), ("Forest Creatures", "Done"))
    for i, (name, state) in enumerate(rows):
        y = 18 + i * 16
        if i == 0:
            s.band(6, y, 238, y + 13)
        elif i % 2 == 0:
            s.lean(6, y, 238, y + 13, t["line"])
        color = WHITE if i == 0 else None
        s.text(12, y - 1, name, color)
        states = {"New": t["accent"], "Done": (56, 160, 72) if not t["dark"] else (120, 220, 130)}
        s.text(226, y - 1, state, color or states.get(state), None if i == 0 else t["shadow"], right=True)
    s.header("All Quests", "2/52")
    s.d.rectangle((0, 99, W, 148), fill=t["base"])
    s.lean(0, 99, 60, 147, t["tab"], left=False)
    s.ball(26, 123, 21)
    s.mon_icon("noctowl", 10, 104)
    s.text(60, 100, "Route 30", t["glow"])
    s.text(60, 114, "Run Prof. Elm's errand: visit", WHITE)
    s.text(60, 128, "Mr. Pokémon north of Cherrygrove.", WHITE)
    s.footer((("A", "Steps"), ("R", "Type"), ("SELECT", "Favorite"), ("B", "Back")))
    return s.im


def dexnav(t):
    s = Screen(t)
    s.page()

    def cells(label, y, names, count, slots, row0=0):
        s.lean(8, y, 156, y + 1, t["tab"])
        s.label(0, y, label)
        s.text(146, y - 2, count, right=True)

        for i in range(slots):
            cx, cy = 15 + (i % 6) * 25, y + 23 + (i // 6) * 24
            if label == "Grass" and i == 2:  # the selected one stands on a tab
                s.band(cx - 7, cy - 10, cx + 17, cy + 11)
            if i < len(names):
                s.mon_icon(names[i], cx - 16, cy - 20)
            else:
                s.text(cx, cy - 7, "?", mix(t["text"], t["page"], 4), t["shadow"], center=True)

    cells("Water", 17, ("poliwag", "poliwhirl"), "2/2", 2)
    cells("Grass", 52, ("ledyba", "caterpie", "hoppip", "ampharos", "bellsprout", "pichu"), "6/9", 9)
    s.lean(166, 16, W, 148, t["tab"], right=False, slope=16)
    for i, (k, v) in enumerate((("Species", "HOPPIP"), ("Level", "Lv4-6"), ("Search", "12"), ("Chain", "3"))):
        y = 18 + i * 24
        s.label(160 - i, y, k, on=i == 0, w=48)
        s.text(234, y + 10, v, WHITE, right=True)
    s.label(156, 114, "Hidden Ability", w=80)
    s.text(234, 124, "Capture first!", WHITE, right=True)
    cells("Hidden", 112, (), "0/3", 3)
    s.header("DexNav", "Route 31")
    s.footer((("A", "Search"), ("R", "Register"), ("B", "Back")))
    return s.im


def options(t):
    s = Screen(t)
    s.page()
    rows = (("Text speed", ("MID", "FAST", "FASTER"), 1), ("Button mode", ("NORMAL", "LR", "L=A"), 0),
            ("Faster joy", ("ON", "OFF"), 1), ("Dark UI", ("OFF", "ON"), int(t["dark"])),
            ("Color", ("DEF", "GOLD", "SILV", "CRYS"), t.get("index", 0)), ("Match calls", ("ON", "OFF"), 0))
    for i, (name, values, chosen) in enumerate(rows):
        y = 18 + i * 16
        if i == 0:
            s.band(6, y, 238, y + 13)
        elif i % 2 == 0:
            s.lean(6, y, 238, y + 13, t["line"])
        s.text(12, y - 1, name, WHITE if i == 0 else None)
        x = 230
        for k in range(len(values) - 1, -1, -1):
            w = width(values[k])
            x -= w
            if k == chosen:
                s.lean(x - 3, y + 1, x + w + 7, y + 12, WHITE if i == 0 else t["lit"])
                s.text(x, y - 1, values[k], t["low"] if i == 0 else WHITE, (222, 200, 200) if i == 0 else t["low"])
            else:
                s.text(x, y - 1, values[k], (238, 200, 204) if i == 0 and not t["dark"] else (190, 170, 174) if i == 0
                       else mix(t["text"], t["page"], 4), t["low"] if i == 0 else t["shadow"])
            x -= 12
    s.header("General", "1/7")
    for k in range(7):
        s.lean(110 + k * 9, 5, 115 + k * 9, 10, t["glow"] if k == 0 else t["rim"] if t["dark"] else (112, 112, 112))
    s.d.rectangle((0, 116, W, 148), fill=t["base"])
    s.lean(0, 116, 6, 147, t["lit"], left=False)
    s.text(14, 117, "Choose one of the four text-display", WHITE)
    s.text(14, 131, "speeds.", WHITE)
    s.footer((("L", ""), ("R", "Page"), ("A", "Save"), ("B", "Back")))
    return s.im


def bag(t):
    s = Screen(t)
    s.page()
    rows = (("Potion", 5, "potion"), ("Super Potion", 12, 0), ("Antidote", 3, 0), ("Escape Rope", 2, 0),
            ("Repel", 8, 0), ("Rare Candy", 99, 0))
    for i, (name, n, _) in enumerate(rows):
        y = 17 + i * 16
        if i == 0:
            s.band(98, y, 238, y + 13)
        elif i % 2 == 0:
            s.lean(98, y, 238, y + 13, t["line"])
        s.text(104, y - 1, name, WHITE if i == 0 else None)
        s.text(228, y - 1, f"×{n}", WHITE if i == 0 else None, right=True)
    s.lean(0, 16, 96, 114, t["tab"], left=False, slope=12)
    s.art("bag/hns/bag_male.png", 12, 32, (0, 0, 64, 64), pal="bag/hns/bag.pal")
    s.header("Items", "6/30")
    for k in range(6):
        s.lean(110 + k * 9, 5, 115 + k * 9, 10, t["glow"] if k == 0 else t["rim"] if t["dark"] else (112, 112, 112))
    s.d.rectangle((0, 114, W, 148), fill=t["base"])
    s.ball(18, 131, 15)
    s.art("items/icons/potion.png", 6, 119, pal="items/icon_palettes/potion.pal")
    s.text(42, 116, "Restores the HP of a Pokémon by", WHITE)
    s.text(42, 130, "20 points.", WHITE)
    s.footer((("A", "Use"), ("L", ""), ("R", "Pocket"), ("SELECT", "Wheel"), ("B", "Back")))
    return s.im


def pokedex(t):
    s = Screen(t)
    s.page()
    s.ball(196, 62, 38)
    s.mon("typhlosion", 164, 30)
    rows = (("155", "CYNDAQUIL", 1), ("156", "QUILAVA", 1), ("157", "TYPHLOSION", 1), ("158", "TOTODILE", 0),
            ("159", "----------", 0), ("160", "----------", 0), ("161", "SENTRET", 1), ("162", "FURRET", 1))
    for i, (n, name, own) in enumerate(rows):
        y = 17 + i * 16
        if i == 2:
            s.band(6, y, 150, y + 13)
        elif i % 2 == 0:
            s.lean(6, y, 146, y + 13, t["line"])
        c = WHITE if i == 2 else None
        if own:
            s.ball(14, y + 7, 5, True)
        s.text(26, y - 1, n, c)
        s.text(50, y - 1, name, c)
    s.header("Pokédex", "Seen 88  Own 61")
    s.lean(158, 108, W, 121, t["tab"], right=False)
    s.text(164, 108, "Volcano", WHITE)
    s.art("types/fire.png", 154, 126)
    s.text(234, 126, "1.7 m", right=True)
    s.footer((("A", "Info"), ("START", "Menu"), ("SELECT", "Search"), ("B", "Back")))
    return s.im


# --- summary: RavePossum's own tiles and tilemaps, colours by role ----------
BW = None


def bw_layer(s, name):
    t = s.t
    tiles = Image.open(f"{BW}/tiles.png")
    light = not t["dark"]
    paper = t["page"] if light else mix(t["page"], t["tab2"], 4)
    # Entries counted on tiles.png: 1 paper, 2-4 its lines, 5 bright line,
    # 9 dim line, 7/8 label pills, 10/11 edges, 12 panel, 13 grid fill, 14 grid.
    roles = {1: paper, 2: mix(paper, t["shadow"], 5), 3: t["shadow"], 4: mix(t["shadow"], t["tab"], 3), 5: t["lit"] if light else t["glow"],
             6: (88, 208, 128), 7: mix(t["tab"], WHITE, 3), 8: mix(t["tab"], WHITE, 2), 9: t["low"],
             10: mix(t["tab"], WHITE, 1), 11: mix(t["tab"], WHITE, 1), 12: t["tab"],
             13: mix(t["page"], t["shadow"], 4) if light else t["base"], 14: t["shadow"] if light else t["tab"],
             15: t["base"]}
    data = open(f"{BW}/{name}.bin", "rb").read()
    for i in range(1024):
        cell = struct.unpack_from("<H", data, i * 2)[0]
        cx, cy, tile = i % 32 * 8, i // 32 * 8, cell & 1023
        if cx >= W or cy >= H:
            continue
        # Entry 1 is the paper and also the labels' text and the page dots: in
        # dark they need two colours, so those cells take another palette.
        cell_roles = roles
        if cy < 16:
            off = mix(t["base"], WHITE, 3)
            cell_roles = {**roles, 1: WHITE, 2: off, 3: off, 4: off, 7: off, 8: off, 13: t["base"], 14: t["base"]}
        elif not light and ((name in ("page_info", "page_skills") and cx < 64 and cy < 104)
                            or (name == "page_skills" and cy == 120 and 136 <= cx < 224)
                            or (name == "effect_battle" and cx < 184 and cy < 104)):
            cell_roles = {**roles, 1: WHITE, 2: mix(t["tab"], WHITE, 4)}
        for y in range(8):
            for x in range(8):
                v = tiles.getpixel((tile % 16 * 8 + (7 - x if cell & 0x400 else x),
                                    tile // 16 * 8 + (7 - y if cell & 0x800 else y)))
                if v % 16:
                    s.im.putpixel((cx + x, cy + y), cell_roles[v % 16])


def summary_base(t, tilemap, title):
    s = Screen(t)
    bw_layer(s, "scroll_bg")
    bw_layer(s, tilemap)
    s.text(6, 0, title, WHITE)
    s.mon("typhlosion", 174, 46)
    s.text(164, 15, "TYPHLOSION")
    s.text(164, 27, "Lv60")
    gender(s, 226, 15, "♂")
    return s


def summary_info(t):
    s = summary_base(t, "page_info", "INFO")
    s.text(234, 0, "A POKéDEX", WHITE, right=True)
    for i, v in enumerate(("157", "TYPHLOSION", None, "GOLD", "14979", "Charcoal")):
        if v:
            s.text(70, 23 + i * 12, v)
    s.art("types/fire.png", 70, 46, (0, 1, 32, 14))
    s.text(20, 106, "Rash nature, met at Lv5,")
    s.text(20, 118, "New Bark Town.")
    s.text(20, 131, "Blaze: ups Fire moves in a pinch.")
    return s.im


def summary_skills(t):
    s = summary_base(t, "page_skills", "SKILLS")
    s.text(234, 0, "START EVs", WHITE, right=True)
    s.text(70, 15, "170/170")
    s.d.rectangle((73, 31, 125, 32), fill=(88, 208, 128))
    for i, (v, c) in enumerate(((121, None), (105, None), (167, (216, 56, 56)), (100, (64, 128, 232)), (125, None))):
        s.text(70, 35 + i * 12, str(v), c, t["shadow"])
    s.text(10, 106, "211060")
    s.text(180, 106, "Next 11462", right=True)
    s.d.rectangle((161, 124, 200, 125), fill=(90, 170, 255))
    s.text(32, 121, "BLAZE")
    s.text(32, 135, "Ups Fire moves in a pinch.")
    return s.im


MOVES = (("Lava Plume", "fire", "15/15"), ("Flamethrower", "fire", "15/15"), ("Inferno", "fire", "5/5"),
         ("Double-Edge", "normal", "15/15"))


def summary_moves(t, chosen=None):
    s = summary_base(t, "page_battle_moves", "BATTLE MOVES")
    s.text(234, 0, "START Relearn" if chosen is None else "A Switch", WHITE, right=True)
    for i, (name, kind, pp) in enumerate(MOVES):
        y = 18 + i * 28
        if i == chosen:  # the plate, filled: its slanted ends are 7 px wide
            for k in range(26):
                e = abs(k - 13) // 2
                s.d.line([(1 + e, y + 2 + k), (118 - e, y + 2 + k)], fill=t["lit"] if k < 13 else t["low"])
        s.art(f"types/{kind}.png", 36, y + 13, (0, 1, 32, 13))
        s.text(16, y, name, WHITE)
        s.text(110, y + 11, pp, WHITE, right=True)
    return s if chosen is not None else s.im


def summary_detail(t):
    """A on the moves page: the port's own window, over the sprite's feet."""
    s = summary_moves(t, 1)
    bw_layer(s, "effect_battle")
    s.text(190, 83, "90")
    s.text(190, 95, "100")
    s.art("interface/category_icons.png", 215, 88, (0, 16, 16, 32))
    s.text(124, 110, "A powerful fire attack")
    s.text(124, 122, "that may inflict a burn.")
    return s.im


def relearn(t):
    s = Screen(t)
    s.page()
    rows = ("Eruption", "Gyro Ball", "Tackle", "Leer", "Smokescreen", "Ember")
    for i, name in enumerate(rows):
        y = 18 + i * 16
        if i == 0:
            s.band(124, y, 238, y + 13)
        elif i % 2 == 0:
            s.lean(124, y, 238, y + 13, t["line"])
        s.text(130, y - 1, name, WHITE if i == 0 else None)
    s.lean(0, 16, 118, 114, t["tab"], left=False, slope=12)
    s.mon_icon("typhlosion", 2, 12)
    s.text(38, 22, "TYPHLOSION", WHITE)
    s.art("types/fire.png", 8, 46, (0, 1, 32, 13))
    s.art("interface/category_icons.png", 48, 44, (0, 16, 16, 32))
    for i, (k, v) in enumerate((("Power", "150"), ("Accuracy", "100"), ("PP", "5"))):
        s.text(8, 60 + i * 16, k, WHITE)
        s.text(98, 60 + i * 16, v, WHITE, right=True)
    s.header("Level-Up Moves", "1/14")
    for k in range(4):
        s.lean(128 + k * 9, 5, 133 + k * 9, 10, t["glow"] if k == 0 else t["rim"] if t["dark"] else (112, 112, 112))
    s.d.rectangle((0, 114, W, 148), fill=t["base"])
    s.lean(0, 114, 6, 147, t["lit"], left=False)
    s.text(14, 116, "The higher the user's HP,", WHITE)
    s.text(14, 130, "the more damage caused.", WHITE)
    s.footer((("A", "Teach"), ("L", ""), ("R", "List"), ("SELECT", "Contest"), ("B", "Back")))
    return s.im


def dialogue(t):
    """The proposed FRAME TYPE 22, on a picture of the map; the text stays
    where the game prints it (two lines of the normal font)."""
    s = Screen(t)
    field = Image.open(os.path.join(ROOT, "docs/screenshots/overworld.png")).convert("RGB").resize((W, H), 0)
    s.im.paste(field)
    s.d.rectangle((0, 113, W, H), fill=t["base"])
    s.lean(9, 116, 238, 157, t["page"], slope=7)
    s.lean(0, 116, 6, 157, t["lit"], left=False, slope=7)
    s.lean(0, 101, 78, 115, t["tab"], left=False)
    s.lean(80, 101, 83, 115, t["lit"])
    s.text(8, 100, "Prof. Elm", WHITE)
    s.text(16, 118, "Would you take this Egg", font="normal")
    s.text(16, 134, "with you?", font="normal")
    # The answers: strips on the map, no box around them. The one-pixel dark
    # edge keeps the white one visible on snow and sand.
    for y in (76, 94):
        s.lean(187, y - 1, 241, y + 15, t["base"])
    s.band(187, 76, 239, 90)
    s.lean(187, 94, 239, 108, t["page"])
    s.text(194, 75, "Yes", WHITE, font="normal")
    s.text(194, 93, "No", font="normal")
    return s.im


def strip(t):
    """A strip lying on the page: in the dark `tab` alone melts into it."""
    return mix(t["tab"], t["rim"], 2) if t["dark"] else t["tab"]


def main_menu(t):
    s = Screen(t)
    s.page()
    s.header("Main menu")
    s.lean(33, 21, 238, 77, t["base"], slope=4)
    s.lean(32, 22, 236, 76, t["low"], slope=4)
    s.lean(32, 22, 150, 76, t["lit"], slope=4)
    s.text(40, 22, "CONTINUE", WHITE, font="normal")
    for x, y, key, value in ((36, 40, "PLAYER", "GOLD"), (130, 40, "TIME", "12:34"),
                             (32, 56, "POKéDEX", "152"), (126, 56, "BADGES", "08")):
        s.text(x, y, key, mix(t["glow"], WHITE, 5))
        s.text(x + 84, y, value, WHITE, right=True)
    for y, name in ((84, "NEW GAME"), (106, "OPTION")):
        s.lean(32, y, 236, y + 17, strip(t), slope=4)
        s.text(38, y + 1, name, WHITE, font="normal")
    s.footer((("A", "Select"), ("B", "Title screen")))
    return s.im


def naming(t):
    s = Screen(t)
    s.page()
    s.header("Nickname")
    s.lean(20, 20, 236, 47, strip(t), slope=4)
    s.mon_icon("pikachu", 22, 14)
    s.text(62, 18, "PIKACHU's nickname?", WHITE)
    for i in range(12):
        x = 62 + i * 12
        if i < 5:
            s.text(x + 4, 31, "SPARK"[i], WHITE, center=True)
        s.d.rectangle((x, 45, x + 8, 46), fill=t["glow"] if i == 5 else t["rim"])
    s.d.rectangle((0, 53, W, 54), fill=t["base"])
    rows = ("ABCDEF .", "GHIJKL ,", "MNOPQRS", "TUVWXYZ")
    for j, row in enumerate(rows):
        for i, c in enumerate(row):
            x, y = 22 + i * 20, 60 + j * 21
            if (i, j) == (4, 0):
                s.band(x - 5, y, x + 13, y + 15)
            if c != " ":
                s.text(x + 3, y, c, WHITE if (i, j) == (4, 0) else None, font="normal", center=True)
    for y, name, on in ((60, "UPPER", True), (81, "lower", False), (102, "Others", False), (126, "OK", False)):
        s.lean(188, y, W, y + 15, t["lit"] if on else strip(t), right=False)
        s.text(194, y, name, WHITE)
    s.footer((("SELECT", "Letters"), ("B", "Delete"), ("START", "OK")))
    return s.im


def search(t):
    """The DexNav search box, on the map: three rows of tiles at the bottom, as
    today (AddSearchWindow). No ring around the icon (user)."""
    s = Screen(t)
    field = Image.open(os.path.join(ROOT, "docs/screenshots/overworld.png")).convert("RGB").resize((W, H), 0)
    s.im.paste(field)
    s.d.rectangle((0, 125, W, 156), fill=t["base"])
    s.lean(48, 127, 238, 154, t["page"], slope=4)
    s.lean(0, 127, 44, 154, t["lit"], left=False, slope=4)
    s.mon_icon("hoppip", 6, 119)
    s.text(52, 126, "HOPPIP")
    s.text(108, 126, "Lv6")
    s.text(132, 126, "Encore", t["accent"], t["shadow"])
    s.text(48, 140, "Miracle Seed")
    s.text(132, 140, "Leaf Guard")
    s.text(230, 140, "3", right=True)
    s.lean(198, 141, 220, 152, t["tab"])
    s.text(196, 139, "Chain", WHITE, font="snarrow")
    for k in range(5):  # where to go
        s.d.line([(222 + k, 129 + k), (222 + k, 137 - k)], fill=t["accent"])
    return s.im


def battle_field(t):
    """Everything of a battle but the bottom panel, on a clean capture."""
    s = Screen(t)
    s.im.paste(Image.open(os.path.join(ROOT, "docs/plans/ui-restyle/battle_field.png")).convert("RGB"))
    # The enemy: from the left edge, the player's from the right one.
    s.lean(0, 16, 104, 38, t["base"], left=False)
    s.lean(0, 17, 102, 37, t["page"], left=False)
    s.lean(0, 17, 3, 37, t["lit"], left=False, right=False)
    s.text(8, 16, "PIDGEY")
    gender(s, 46, 16, "♀")
    s.text(92, 16, "Lv8", right=True)
    s.hp(9, 32, 78, .62)
    s.lean(146, 74, W, 108, t["base"], right=False)
    s.lean(148, 75, W, 107, t["page"], right=False)
    s.d.rectangle((237, 75, W, 107), fill=t["lit"])
    s.text(152, 74, "TYPHLOSION")
    gender(s, 206, 74, "♂")
    s.text(235, 74, "Lv60", right=True)
    s.hp(150, 90, 80, 1)
    s.text(232, 92, "170/170", right=True)
    s.d.rectangle((146, 105, 232, 106), fill=t["shadow"])
    s.d.rectangle((146, 105, 190, 106), fill=(80, 160, 248))
    s.d.rectangle((0, 112, W, H), fill=t["base"])
    return s


def battle_menu(t):
    s = battle_field(t)
    s.lean(9, 115, 116, 157, t["page"], slope=7)
    s.lean(0, 115, 6, 157, t["lit"], left=False, slope=7)
    s.text(14, 118, "What will", font="normal")
    s.text(14, 134, "TYPHLOSION do?", font="normal")
    for i, name in enumerate(("BATTLE", "BAG", "POKéMON", "RUN")):
        x, y = 128 + (i % 2) * 58 - (i // 2) * 5, 117 + (i // 2) * 20
        if i == 0:
            s.band(x, y, x + 54, y + 17)
        else:
            s.lean(x, y, x + 54, y + 17, t["tab"])
        s.text(x + 3, y + 1, name, WHITE)
    # The Ball of the catch panel, as on the map.
    s.ball(16, 66, 14)
    s.art("items/icons/poke_ball.png", 4, 54)
    s.d.rounded_rectangle((11, 47, 21, 55), 2, fill=WHITE, outline=t["base"])
    s.text(14, 45, "R", GREY, WHITE, font="snarrow")
    return s.im


def battle_moves(t):
    s = battle_field(t)
    moves = (("LAVA PLUME", "fire"), ("FLAMETHROWER", "fire"), ("INFERNO", "fire"), ("DOUBLE-EDGE", "normal"))
    for i, (name, kind) in enumerate(moves):
        x, y = 10 + (i % 2) * 84 - (i // 2) * 5, 117 + (i // 2) * 20
        if i == 0:
            s.band(x, y, x + 80, y + 17)
        else:
            s.lean(x, y, x + 80, y + 17, t["tab"])
        s.text(x + 3, y + 1, name, WHITE)
    s.lean(184, 115, W, 157, t["page"], right=False, slope=7)
    s.text(188, 116, "PP")
    s.text(234, 116, "15/15", right=True)
    s.art("types/fire.png", 194, 137, pal=None)
    return s.im


SCREENS = (("party", party), ("quests", quests), ("dexnav", dexnav), ("options", options), ("bag", bag),
           ("pokedex", pokedex), ("relearn", relearn),
           ("dialogue", dialogue), ("main_menu", main_menu), ("naming", naming), ("search", search),
           ("battle_menu", battle_menu), ("battle_moves", battle_moves))
SUMMARY = (("summary_info", summary_info), ("summary_skills", summary_skills), ("summary_moves", summary_moves),
           ("summary_detail", summary_detail))


def main():
    global BW
    out = sys.argv[1]
    BW = sys.argv[2] if len(sys.argv) > 2 else None
    os.makedirs(out, exist_ok=True)
    screens = SCREENS + (SUMMARY if BW else ())
    for index, name in enumerate(("DEFAULT", "GOLD", "SILVER", "CRYSTAL")):
        for dark in (False, True):
            theme = make_theme(name, dark)
            theme["index"] = index
            for screen, draw in screens:
                draw(theme).save(f"{out}/{screen}_{name.lower()}_{'dark' if dark else 'light'}.png")


if __name__ == "__main__":
    main()
