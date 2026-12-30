#!/usr/bin/env python3
"""Generate src/data/speaker_roles.h: the role shown in the name plate of a
passer-by, by the look (graphics_id) of the object the player talks to.

The map.json files of every map in an *_Hns group are read; each object with
a script and no Trainer (Trainers show their own name) has a look. Every such
look must be classified below, so a new NPC look cannot silently get no plate:

  ROLES     look -> role shown in the plate (hand-written, English)
  NO_PLATE  looks that must not show a role, and why

Run from the repository root:

    python3 tools/gen_speaker_roles.py          # rewrite the header
    python3 tools/gen_speaker_roles.py --check  # exit 1 if stale or incomplete (CI)

Also checks that every role fits in the plate: the window is
OW_NAME_BOX_DEFAULT_WIDTH tiles wide at most (include/config/name_box.h) and
the text is drawn with FONT_SMALL (glyph widths from src/fonts.c).
"""
import json
import os
import re
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
OUT = os.path.join(ROOT, "src", "data", "speaker_roles.h")

# Looks of people with no name of their own. Named characters are in NAMES
# (Johto) or get setspeaker (plan phases 3-4).
ROLES = {
    "ARTIST": "ARTIST",
    "ATTENDANT_F_HNS": "ATTENDANT",
    "ATTENDANT_M_HNS": "ATTENDANT",
    "BALDING_MAN_HNS": "MAN",
    "BATTLE_GIRL_HNS": "BATTLE GIRL",
    "BEAUTY_HNS": "BEAUTY",
    "BLACK_BELT_HNS": "BLACK BELT",
    "BOY_2_HNS": "BOY",
    "BUG_CATCHER_HNS": "BUG CATCHER",
    "CAMPER_HNS": "CAMPER",
    "CAPTAIN_HNS": "CAPTAIN",
    "CHANNELER_HNS": "CHANNELER",
    "COOK_HNS": "COOK",
    "COOLTRAINER_F_HNS": "COOLTRAINER",
    "COOLTRAINER_M_HNS": "COOLTRAINER",
    "ENGINEER_HNS": "ENGINEER",
    "FAT_MAN_HNS": "MAN",
    "FISHER": "FISHERMAN",
    "FISHERMAN_HNS": "FISHERMAN",
    "GAMEBOY_KID_HNS": "GAMER",
    "GENTLEMAN_HNS": "GENTLEMAN",
    "GIRL_1_HNS": "GIRL",
    "GYM_GUY_HNS": "GYM GUY",
    "HEX_MANIAC": "HEX MANIAC",
    "HIKER_HNS": "HIKER",
    "HOT_SPRINGS_OLD_WOMAN": "OLD WOMAN",
    "JUGGLER_HNS": "JUGGLER",
    "KIMONO_HNS": "KIMONO GIRL",  # the named ones call setspeaker
    "LASS_HNS": "LASS",
    "LINK_RECEPTIONIST_HNS": "RECEPTIONIST",
    "LITTLE_BOY_HNS": "LITTLE BOY",
    "LITTLE_GIRL_HNS": "LITTLE GIRL",
    "MAN_HNS": "MAN",
    "MART_EMPLOYEE_HNS": "CLERK",
    "MYSTERY_EVENT_DELIVERYMAN_HNS": "ATTENDANT",
    "NURSE_CHANSEY_HNS": "NURSE",
    "NURSE_HNS": "NURSE",
    "OFFICER_HNS": "OFFICER",
    "OLD_MAN_2_HNS": "OLD MAN",
    "OLD_MAN_HNS": "OLD MAN",
    "OLD_WOMAN_HNS": "OLD WOMAN",
    "PICNICKER_HNS": "PICNICKER",
    "PSYCHIC_M_HNS": "PSYCHIC",
    "ROCKER_HNS": "ROCKER",
    "ROCKET_F_HNS": "ROCKET",
    "ROCKET_M_HNS": "ROCKET",
    "SAGE_ELDER_HNS": "SAGE",
    "SAGE_HNS": "SAGE",
    "SAILOR": "SAILOR",
    "SAILOR_HNS": "SAILOR",
    "SCIENTIST_F_HNS": "SCIENTIST",
    "SCIENTIST_M_HNS": "SCIENTIST",
    "SKIER_F_HNS": "SKIER",
    "SKIER_M_HNS": "SKIER",
    "SUPER_NERD_HNS": "SUPER NERD",
    "SWIMMER_F_HNS": "SWIMMER",
    "SWIMMER_F_LAND_HNS": "SWIMMER",
    "TWIN_HNS": "TWIN",
    "WOMAN_1_HNS": "WOMAN",
    "WOMAN_2_HNS": "WOMAN",
    "WOMAN_3_HNS": "WOMAN",
    "WORKER_F_HNS": "WORKER",
    "WORKER_M_HNS": "WORKER",
    "YOUNGSTER_HNS": "YOUNGSTER",
}

# Looks that always mean one named character (Johto, plan phase 3): the plate
# shows that name by itself when the player talks to the object. A look that
# is also used for someone else (KURT_HNS and RED_NORMAL_HNS stand in for the
# Union Room attendants, KIMONO_HNS has several names, JANINE_HNS is also a
# ninja student) is NOT here: its scripts call setspeaker.
NAMES = {
    "ELM_HNS": "ELM",
    "PROF_OAK_HNS": "OAK",
    "SILVER_HNS": "RIVAL",
    "FALKNER_HNS": "FALKNER",
    "BUGSY_HNS": "BUGSY",
    "WHITNEY_HNS": "WHITNEY",
    "MORTY_HNS": "MORTY",
    "CHUCK_HNS": "CHUCK",
    "JASMINE_HNS": "JASMINE",
    "PRYCE_HNS": "PRYCE",
    "CLAIR_HNS": "CLAIR",
    "WILL_HNS": "WILL",
    "KOGA_HNS": "KOGA",
    "AGATHA": "AGATHA",
    "BRUNO_HNS": "BRUNO",
    "LORELEI": "LORELEI",
    "KAREN_HNS": "KAREN",
    "LANCE_HNS": "LANCE",
    "EUSINE_HNS": "EUSINE",
    "BILL_HNS": "BILL",
    "ARIANA_HNS": "ARIANA",
    "PROTON_HNS": "PROTON",
    "PETREL_HNS": "PETREL",
    "MOM_HNS": "MOM",
    # Kanto and post-game (phase 4)
    "BROCK_HNS": "BROCK",
    "MISTY_HNS": "MISTY",
    "SURGE_HNS": "SURGE",
    "ERIKA_HNS": "ERIKA",
    "SABRINA_HNS": "SABRINA",
    "BLAINE_HNS": "BLAINE",
    "BLUE_HNS": "BLUE",
    "GIOVANNI_HNS": "GIOVANNI",
    "STEVEN_HNS": "STEVEN",
    "SCOTT_HNS": "SCOTT",
    "ALOLA_OAK_HNS": "SAMSON",
    "KURT_LYING_DOWN_HNS": "KURT",
}

# Looks that get no plate. Anything not in ROLES and not here (and not a
# Pokemon or a runtime variable look, handled by prefix below) fails the run.
NO_PLATE = {
    # Named characters not mapped by look: the look is shared with other
    # people, so their scripts call setspeaker (see NAMES above).
    "ARCHER_HNS": "named (also the Whirlpool dummy)",
    "JANINE_HNS": "named (also a ninja student): setspeaker",
    "KURT_HNS": "named (also Union Room attendants): setspeaker",
    "RED_NORMAL_HNS": "named (also Union Room attendants): setspeaker",
    # Not people: items, scenery, props, a swimming Pokemon drawn as an object.
    "BERRY_TREE": "scenery", "BREAKABLE_ROCK_HNS": "scenery",
    "CUTTABLE_TREE_HNS": "scenery", "PUSHABLE_BOULDER_HNS": "scenery",
    "ITEM_BALL": "item", "ITEM_BALL_HNS": "item", "POKE_BALL": "item",
    "FOSSIL_HNS": "prop", "LOOT_HNS": "prop", "SLUGMA_EGG_HNS": "prop", "WHIRLPOOL_HNS": "scenery",
    "CLEFAIRY_DOLL": "prop", "CYNDAQUIL_DOLL": "prop", "DITTO_DOLL": "prop",
    # Pokemon drawn with their own sprite.
    "DEOXYS_TRIANGLE": "pokemon", "MEW": "pokemon",
    "NO_TAIL_SLOWPOKE_HNS": "pokemon", "SHINY_GYARADOS_HNS": "pokemon",
    "SLEEPING_SNORLAX_HNS": "pokemon", "SWIMMING_LAPRAS_HNS": "pokemon",
}
# Pokemon looks (MON_BASE+..., SPECIES(...)) and VAR_n looks (resolved at run
# time, e.g. the fake players of the Battle Frontier) never get a role here.
SKIPPED_PREFIXES = ("MON_BASE+", "SPECIES(", "OBJ_EVENT_MON+", "VAR_")


def hns_maps():
    with open(os.path.join(ROOT, "data/maps/map_groups.json")) as f:
        groups = json.load(f)
    return [m for g in groups["group_order"] if g.endswith("_Hns") for m in groups[g]]


def talked_to_looks():
    looks = {}
    for m in hns_maps():
        with open(os.path.join(ROOT, f"data/maps/{m}/map.json")) as f:
            d = json.load(f)
        for o in d.get("object_events", []):
            if o.get("script") in (None, "0x0", "NULL", "", "0"):
                continue
            if o.get("trainer_type", "TRAINER_TYPE_NONE") != "TRAINER_TYPE_NONE":
                continue
            look = o["graphics_id"].replace("OBJ_EVENT_GFX_", "")
            looks.setdefault(look, m)
    return looks


def small_font_width(text):
    """Pixel width of text in FONT_SMALL (letter spacing 0)."""
    with open(os.path.join(ROOT, "src/fonts.c")) as f:
        src = f.read()
    body = src.split("gFontSmallLatinGlyphWidths[] = {", 1)[1].split("};", 1)[0]
    widths = [int(x) for x in re.findall(r"\d+", body)]
    code = {}
    with open(os.path.join(ROOT, "charmap.txt")) as f:
        for line in f:
            m = re.match(r"^'(.)'\s*=\s*([0-9A-F]{2})\s*$", line)
            if m:
                code[m.group(1)] = int(m.group(2), 16)
    return sum(widths[code[c]] for c in text)


def render():
    lines = [
        "// GENERATED by tools/gen_speaker_roles.py (speaker-names phase 2): do not edit.",
        "// The role shown in the name box of a passer-by, by the look (graphicsId)",
        "// of the object the player talked to. A look that is not here (Poke Balls,",
        "// trees, Pokemon, characters with their own setspeaker) gets no box.",
        "struct SpeakerRole",
        "{",
        "    u16 graphicsId;",
        "    const u8 *role;",
        "};",
        "",
        "static const struct SpeakerRole sSpeakerRoles[] =",
        "{",
    ]
    for look, role in sorted(ROLES.items()):
        lines.append(f'    {{ OBJ_EVENT_GFX_{look + ",":<32} COMPOUND_STRING("{role}") }},')
    lines.append("};")
    lines += [
        "",
        "// Looks that always mean one named character: an entry of gSpeakerNamesTable.",
        "static const struct SpeakerNamedLook",
        "{",
        "    u16 graphicsId;",
        "    u8 name;",
        "} sSpeakerNamedLooks[] =",
        "{",
    ]
    for look, name in sorted(NAMES.items()):
        lines.append(f"    {{ OBJ_EVENT_GFX_{look + ',':<28} SP_NAME_{name} }},")
    lines.append("};")
    return "\n".join(lines) + "\n"


def main():
    check = "--check" in sys.argv
    looks = talked_to_looks()
    ok = True
    for look, m in sorted(looks.items()):
        if look in ROLES or look in NO_PLATE or look in NAMES or look.startswith(SKIPPED_PREFIXES):
            continue
        print(f"error: look {look} (e.g. {m}) has neither a role nor a NO_PLATE entry")
        ok = False
    for look in sorted(set(ROLES) | set(NO_PLATE) | set(NAMES)):
        if (look in ROLES) + (look in NO_PLATE) + (look in NAMES) > 1:
            print(f"error: {look} is in more than one of ROLES, NO_PLATE, NAMES")
            ok = False
    for role in sorted(set(ROLES.values())):
        px = small_font_width(role)
        if px > 64:
            print(f"error: role {role} is {px}px, the plate holds 64")
            ok = False
    with open(os.path.join(ROOT, "src/data/speaker_names.h")) as f:
        for name in re.findall(r'COMPOUND_STRING\("([^"{}]+)"\)', f.read()):
            px = small_font_width(name)
            if px > 64:
                print(f"error: speaker name {name} is {px}px, the plate holds 64")
                ok = False
    # {PLAYER} and {RIVAL} are chosen by the player: measure 7 of the widest letters.
    px = small_font_width("W" * 7)
    if px > 64:
        print(f"error: a 7-letter {{RIVAL}}/{{PLAYER}} name can be {px}px, the plate holds 64")
        ok = False
    widest = max(set(ROLES.values()), key=small_font_width)
    text = render()
    if check:
        with open(OUT) as f:
            if f.read() != text:
                print("error: src/data/speaker_roles.h is stale, run tools/gen_speaker_roles.py")
                ok = False
    else:
        with open(OUT, "w") as f:
            f.write(text)
    print(f"{len(ROLES)} looks with a role, {len(set(ROLES.values()))} roles; "
          f"widest {widest} = {small_font_width(widest)}px of 64")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
