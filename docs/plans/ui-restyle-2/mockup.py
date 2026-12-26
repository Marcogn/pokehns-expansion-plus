#!/usr/bin/env python3
"""Mockups of docs/plans/ui-restyle-2.md, 240x160, drawn with the pieces of the
first plan's mockup.py on captures of the game.

    python3 docs/plans/ui-restyle-2/mockup.py OUTDIR
"""
import importlib.util
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("kit", os.path.join(HERE, "..", "ui-restyle", "mockup.py"))
kit = importlib.util.module_from_spec(spec)
spec.loader.exec_module(kit)
W, H, WHITE, GREY, Screen = kit.W, kit.H, kit.WHITE, kit.GREY, kit.Screen
BLUE = (80, 160, 248)


def capture(name):
    return Image.open(os.path.join(HERE, name + ".png")).convert("RGB")


def commands(s, x0=128):
    for i, name in enumerate(("BATTLE", "BAG", "POKéMON", "RUN")):
        x, y = x0 + (i % 2) * 58 - (i // 2) * 5, 117 + (i // 2) * 20
        (s.band if i == 0 else lambda *a: s.lean(*a, s.t["tab"]))(x, y, x + 54, y + 17)
        s.text(x + 3, y + 1, name, WHITE)


def bar(s, x, y, name, sex, level, hp, own, status=None, numbers=None, exp=None):
    """One HP bar. The enemy's lies on the left edge, the player's on the right."""
    t, h = s.t, 21 if numbers is None else 32
    if own:
        s.lean(x - 2, y - 1, W, y + h + 1, t["base"], right=False)
        s.lean(x, y, W, y + h, t["page"], right=False)
        s.d.rectangle((237, y, W, y + h), fill=t["lit"])
        a, b = x + 4, 234
    else:
        s.lean(0, y - 1, x + 2, y + h + 1, t["base"], left=False)
        s.lean(0, y, x, y + h, t["page"], left=False)
        s.d.rectangle((0, y, 2, y + h), fill=t["lit"])
        a, b = 7, x - 12
    end = s.text(a, y - 2, name)
    kit.gender(s, end + 1, y - 2, sex)
    s.text(b, y - 2, f"Lv{level}", right=True)
    left = a - (4 if own else 0)
    if status:
        s.d.rounded_rectangle((left, y + 12, left + 18, y + 18), 2, fill=status[1])
        s.text(left + 3, y + 7, status[0], WHITE, status[1], font="snarrow")
        left += 22
    s.hp(left, y + 14, b - left, hp)
    if numbers:
        s.text(b, y + 16, numbers, right=True)
    if exp is not None:
        s.d.rectangle((a - 12, y + 30, b, y + 31), fill=t["shadow"])
        s.d.rectangle((a - 12, y + 30, a - 12 + int((b - a + 12) * exp), y + 31), fill=BLUE)


def field(t, name):
    s = Screen(t)
    s.im.paste(capture(name))
    s.d.rectangle((0, 112, W, H), fill=t["base"])
    return s


def prompt(s, *lines):
    s.lean(9, 115, 116, 157, s.t["page"], slope=7)
    s.lean(0, 115, 6, 157, s.t["lit"], left=False, slope=7)
    for i, line in enumerate(lines):
        s.text(14, 118 + 16 * i, line, font="normal")


def battle_double(t):
    s = field(t, "field_double")
    bar(s, 114, 6, "SQUAWKABILLY", "♀", 100, .3, False, ("PAR", (200, 160, 32)))
    bar(s, 98, 32, "RATTATA", "♂", 9, 1, False)
    bar(s, 146, 62, "TYPHLOSION", "♂", 60, .8, True, ("BRN", (224, 88, 48)))
    bar(s, 152, 87, "PIDGEY", "♀", 9, .15, True)
    prompt(s, "What will", "TYPHLOSION do?")
    commands(s)
    return s.im


def battle_message(t):
    s = kit.battle_field(t)
    s.lean(9, 115, 238, 157, t["page"], slope=7)
    s.lean(0, 115, 6, 157, t["lit"], left=False, slope=7)
    s.text(16, 118, "TYPHLOSION used", font="normal")
    s.text(16, 134, "LAVA PLUME!", font="normal")
    # The ability pop-up, from the side of its Pokémon.
    s.lean(138, 40, W, 66, t["base"], right=False)
    s.lean(140, 41, W, 65, t["tab"], right=False)
    s.lean(140, 41, 143, 65, t["lit"])
    s.text(150, 40, "PIDGEY's", WHITE)
    s.text(146, 52, "Keen Eye", t["glow"])
    return s.im


def battle_level(t):
    s = kit.battle_field(t)
    s.lean(9, 115, 238, 157, t["page"], slope=7)
    s.lean(0, 115, 6, 157, t["lit"], left=False, slope=7)
    s.text(16, 118, "TYPHLOSION grew to", font="normal")
    s.text(16, 134, "Lv. 61!", font="normal")
    s.lean(166, 8, W, 110, t["base"], right=False, slope=6)
    s.lean(168, 9, W, 109, t["page"], right=False, slope=6)
    s.lean(168, 9, W, 23, t["lit"], right=False, slope=6)
    s.text(174, 9, "Lv 61", WHITE)
    for i, (name, value) in enumerate((("HP", 2), ("Attack", 2), ("Defense", 1), ("Sp. Atk", 3), ("Sp. Def", 1), ("Speed", 2))):
        s.text(172 - i * 2, 24 + i * 14, name)
        s.text(234, 24 + i * 14, f"+{value}", t["accent"], t["shadow"], right=True)
    return s.im


def pc(t):
    s = Screen(t)
    shot = capture("pc")
    s.header("Box 1", "30/30", "Move")
    s.d.rectangle((0, 16, 76, 147), fill=t["base"])
    s.ball(38, 54, 34)
    s.mon("raticate", 6, 22)
    s.lean(4, 92, 76, 105, t["lit"], left=False)
    s.text(6, 91, "RATICATE", WHITE)
    s.text(6, 106, "Lv9", WHITE)
    kit.gender(s, 26, 106, "♀")
    s.text(6, 119, "/RATICATE", t["rim"])
    s.d.rectangle((81, 17, 239, 147), fill=t["base"])
    s.im.paste(shot.crop((84, 38, 237, 158)), (84, 22))
    s.footer((("A", "Menu"), ("L", ""), ("R", "Box"), ("START", "Party"), ("B", "Exit")))
    return s.im


def gear(t):
    s = Screen(t)
    s.header("Pokégear", "Fri 21:47")
    for i, (name, on) in enumerate((("Map", True), ("Condition", False), ("Call", False), ("Radio", False),
                                    ("Ribbons", False), ("Switch off", False))):
        x, y = 128 - i * 2, 24 + i * 16
        if on:
            s.band(x - 8, y, W, y + 13, right=False)
        s.text(x + 4, y, name, WHITE if on else None)
    s.lean(0, 16, 104, 121, t["base"], left=False, slope=8)
    s.lean(106, 16, 109, 121, t["lit"], slope=8)
    s.ball(48, 68, 38)
    icon = capture("map").crop((58, 14, 206, 132)).resize((52, 42), Image.LANCZOS)
    s.im.paste(icon, (22, 47))
    s.d.rectangle((0, 122, W, 147), fill=t["base"])
    s.text(8, 126, "Check the map of the JOHTO region.", WHITE)
    s.footer((("A", "Open"), ("B", "Back")))
    return s.im


def call(t):
    s = Screen(t)
    s.header("Call", "7/21", "Violet City")
    people = ("Mom", "Prof. Elm", "Youngster Joey", "Bug Catcher Wade", "Fisher Ralph", "Picnicker Liz", "Hiker Anthony")
    for i, name in enumerate(people):
        y = 19 + i * 14
        if i == 2:
            s.band(0, y, 160, y + 13, left=False)
        s.text(8, y, name, WHITE if i == 2 else None)
        if i in (2, 5):
            s.text(136, y, "Rematch!", WHITE if i == 2 else t["accent"], GREY if i == 2 else t["shadow"], font="snarrow", right=True)
    s.lean(172, 16, W, 121, t["base"], right=False, slope=16)
    s.ball(205, 52, 28)
    s.art("trainers/front_pics/youngster_hns.png" if os.path.exists(os.path.join(kit.G, "trainers/front_pics/youngster_hns.png"))
          else "trainers/front_pics/youngster.png", 173, 20)
    s.text(174, 84, "Route 30", WHITE)
    s.text(174, 100, "Battles", t["rim"])
    s.text(235, 100, "3", WHITE, right=True)
    s.d.rectangle((0, 122, W, 147), fill=t["base"])
    s.text(8, 126, "Loves shorts. Never misses a battle.", WHITE)
    s.footer((("A", "Call"), ("B", "Back")))
    return s.im


def radio(t):
    s = Screen(t)
    s.header("Radio", "Fri 21:47")
    s.lean(12, 26, W, 72, t["base"], right=False, slope=4)
    for i in range(41):
        x = 30 + i * 5
        s.d.rectangle((x, 38, x, 48 if i % 5 == 0 else 43), fill=t["rim"])
    for i, n in enumerate(("0", "5", "10", "15", "20")):
        s.text(32 + i * 50, 50, n, WHITE, center=True)
    s.band(136, 32, 142, 56)
    s.lean(60, 82, 206, 97, t["tab"])
    s.text(128, 82, "Oak's Pokémon Talk", WHITE, center=True)
    s.d.rectangle((0, 110, W, 147), fill=t["base"])
    s.lean(9, 112, 238, 146, t["page"], slope=7)
    s.lean(0, 112, 6, 146, t["lit"], left=False, slope=7)
    s.text(16, 113, "MARY: PROF. OAK's", font="normal")
    s.text(16, 129, "POKéMON TALK!", font="normal")
    s.footer((("L", ""), ("R", "Tune"), ("B", "Back")))
    return s.im


def fly(t):
    s = Screen(t)
    s.im.paste(capture("map").crop((0, 0, 240, 132)), (0, 14))
    s.header("Fly to?", "Johto")
    s.d.rectangle((0, 132, W, H), fill=t["base"])
    s.lean(0, 116, 104, 131, t["lit"], left=False)
    s.text(8, 116, "VIOLET CITY", WHITE)
    s.footer((("A", "Fly"), ("R", "Kanto"), ("B", "Back")))
    return s.im


def card(t):
    s = Screen(t)
    s.header("Trainer Card", "IDNo.47973")
    s.lean(158, 16, W, 108, t["base"], right=False, slope=5)
    s.lean(154, 16, 157, 108, t["lit"], slope=5)
    s.ball(198, 62, 38)
    s.art("trainers/front_pics/gold_hns.png", 166, 30)
    for i, (name, value) in enumerate((("Name", "GOLD"), ("Money", "₽152,300"), ("Pokédex", "152"), ("Time", "12:34"), ("Stars", "2"))):
        s.lean(4, 21 + i * 17, 54, 34 + i * 17, kit.strip(t))
        s.text(7, 21 + i * 17, name, WHITE)
        s.text(132, 21 + i * 17, value.replace("₽", "$") if "₽" not in kit.CHARS else value, right=True)
    s.d.rectangle((0, 109, W, 147), fill=t["base"])
    for i in range(16):
        x, y = 14 + (i % 8) * 28, 111 + (i // 8) * 18
        s.lean(x, y, x + 23, y + 16, t["tab"] if i < 10 else kit.mix(t["base"], t["tab"], 3))
        if i < 10:
            s.art("trainer_card/hns/combined_badges.png", x + 1, y, ((i % 8) * 16, i // 8 * 16, (i % 8) * 16 + 16, i // 8 * 16 + 16))
    s.footer((("A", "Back side"), ("B", "Back")))
    return s.im


# Zone signs: today's picture, the part of it to show, a place and its region.
SIGNS = (("town", 0, "NEW BARK TOWN", "Johto"), ("city", 0, "GOLDENROD CITY", "Johto"), ("cherry", 0, "CHERRYGROVE CITY", "Johto"),
         ("historic", 0, "ECRUTEAK CITY", "Johto"), ("johto", 40, "ROUTE 29", "Johto"), ("kanto", 0, "ROUTE 1", "Kanto"),
         ("fall", 10, "ROUTE 38", "Johto"), ("cliff", 0, "LAKE OF RAGE", "Johto"), ("woods", 34, "VIRIDIAN FOREST", "Kanto"),
         ("cave_brown", 8, "MT. MOON", "Kanto"), ("cave_grey", 44, "UNION CAVE", "Johto"), ("ocean", 44, "SEAFOAM ISLANDS", "Kanto"))


def sign(t, art, left, name, region):
    """A tab on the top edge: the place in the picture, the region in the cuts
    (one for Johto, two for Kanto) and in the small word under the name."""
    s = Screen(t)
    field_ = Image.open(os.path.join(kit.ROOT, "docs/screenshots/overworld.png")).convert("RGB").resize((W, H), 0)
    s.im.paste(field_)
    picture = Image.open(os.path.join(kit.G, f"map_popup/{art}_hns.png")).convert("RGB")
    end = 40 + max(kit.width(name, "narrow" if "narrow" in kit.FONTS else "small"), 60) + 20
    s.lean(0, 0, end + 1, 25, t["base"], left=False)
    s.lean(0, 0, end - 1, 24, t["tab"], left=False)
    for y in range(24):
        for x in range(36 - y // 2 + 6):
            s.im.putpixel((x, y), picture.getpixel((min(left + x, 79), y)))
    s.lean(43, 0, 46, 24, t["lit"])
    if region == "Kanto":
        s.lean(48, 0, 50, 24, t["lit"])
    s.text(54, -1, name, WHITE)
    s.text(48, 11, region, t["rim"], font="snarrow")
    return s.im.crop((0, 0, 160, 40))


SCREENS = (("battle_menu", kit.battle_menu), ("battle_moves", kit.battle_moves), ("battle_message", battle_message),
           ("battle_double", battle_double), ("battle_level", battle_level), ("pc", pc),
           ("gear", gear), ("call", call), ("radio", radio), ("fly", fly), ("card", card))


def main():
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    kit.Screen.page = lambda self: None  # the page is plain since phase 8 of the first plan
    for index, name in enumerate(("DEFAULT", "GOLD", "SILVER", "CRYSTAL")):
        for dark in (False, True):
            theme = kit.make_theme(name, dark)
            theme["index"] = index
            mode = f"{name.lower()}_{'dark' if dark else 'light'}"
            sheet = Image.new("RGB", (W * 4, H * 3), (24, 24, 24))
            for i, (screen, draw) in enumerate(SCREENS):
                im = draw(theme)
                im.save(f"{out}/{screen}_{mode}.png")
                sheet.paste(im, (i % 4 * W, i // 4 * H))
            sheet.save(f"{out}/sheet_{mode}.png")
            signs = Image.new("RGB", (160 * 3, 40 * 4))
            for i, args in enumerate(SIGNS):
                signs.paste(sign(theme, *args), (i % 3 * 160, i // 3 * 40))
            signs.save(f"{out}/signs_{mode}.png")


if __name__ == "__main__":
    main()
