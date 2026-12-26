#!/usr/bin/env python3
"""Generate docs/plus/OPTIONS.md from the options menu and the challenge menu.

Everything a player reads in-game comes from the code: tab and option names,
choices, the description shown for each choice, the value a new game starts
with and which challenge rows can still be changed from the PC mid-game.
Only the short notes (NOTES below) and the tab introductions are hand-written.

Run from the repository root after touching src/option_menu.c,
src/challenge_menu.c or the defaults in src/new_game.c:

    python3 tools/gen_options_doc.py          # rewrite the file
    python3 tools/gen_options_doc.py --check  # exit 1 if it is stale (CI)

Adding an option makes the script stop until its default can be worked out:
either the menu loads it straight from a save field (handled), or it needs an
entry in SPECIAL_DEFAULTS.
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'docs', 'plus', 'OPTIONS.md')
OPTION_MENU = os.path.join(ROOT, 'src', 'option_menu.c')
CHALLENGE_MENU = os.path.join(ROOT, 'src', 'challenge_menu.c')
NEW_GAME = os.path.join(ROOT, 'src', 'new_game.c')

# Option names in Heart & Soul's own menus (PokemonHnS-Development/pokehns-expansion,
# master, src/option_menu.c and src/challenge_menu.c, read on 2026-12-08).
# Plus writes them in sentence case, so they are compared in upper case.
# Anything not listed here is marked as new in Plus. Refresh with:
#   git show upstream/master:src/option_menu.c | grep -o '\.name *= *COMPOUND_STRING("[^"]*")'
HNS_OPTIONS = {
    'TEXT SPEED', 'BATTLE SCENE', 'BATTLE STYLE', 'BUTTON MODE', 'FOLLOWER',
    'BIG FOLLOWERS', 'AUTORUN', 'AUTORUN (SURF)', 'EASIER FISHING', 'FASTER JOY',
    'UNIT SYSTEM', 'MATCH CALLS', 'FRAME', 'FAST INTRO', 'FAST BATTLES',
    'BATTLE TERRAIN', 'BATTLE UI', 'BALL PROMPT', 'QUICK RUN', 'RUN PROMPT',
    'SOUND', 'MUSIC', 'BIKE MUSIC', 'SURF MUSIC',
}
HNS_CHALLENGES = {
    'GAMEMODE', '{PKMN} MOVEPOOL', 'SYNCHRONIZE', 'STURDY', 'SITRUS BERRY',
    'ADD FAIRY TYPE', 'LEGEN. ABILITIES', 'REUSABLE TMS', 'NATURE MINTS',
    'SURVIVE POISON', 'PHYS/SP SPLIT', 'RECHARGE MOVES', 'CLOCK TYPE',
    'SHINY CHANCE', 'ALT SHINY', 'ITEM DROP', 'FRONTIER BANS', 'RANDOMIZER',
    'STARTER {PKMN}', 'WILD {PKMN}', 'MAP SEEDED', 'TRAINER', 'STATIC {PKMN}',
    'BALANCING', 'LEGENDARIES', 'GEN SCOPE', 'TYPE', 'MOVES', 'ABILITIES',
    'EVOLUTIONS', 'EVO LINES', 'EFFECTIVENESS', 'ITEMS', 'CHAOS MODE', 'NUZLOCKE',
    'DUPES CLAUSE', 'SHINY CLAUSE', 'NICKNAMES', 'FAINTING', 'INF. RARE CANDY',
    'PARTY LIMIT', 'LEVEL CAP', 'EXP. MULTIPLIER', 'PLAYER ITEMS', 'TRAINER ITEMS',
    'PLAYER IVs', 'TRAINER IVs', 'PLAYER EVs', 'TRAINER EVs', 'LESS ESCAPES',
    'ESC. ROPE / DIG', '{PKMN}CENTER', 'ULTRA EXPENSIVE!', 'EVO LIMIT',
    'ONE TYPE ONLY', 'BST EQUALIZER', 'MIRROR MODE', 'MIRROR THIEF',
}

# Heart & Soul rows that Plus moved to the other menu: not new, so not marked.
# Matched by name per menu, not across both, because NICKNAMES exists in both
# menus with two meanings (Plus's prompt option, HnS's Nuzlocke rule).
MOVED_FROM_HNS = {'CLOCK TYPE', 'ALT SHINY'}

# Rows whose menu position is not a plain copy of one save field: the value
# shown on a new game, as worked out from the menu's load code (the comment
# says where). Keyed by item enum.
SPECIAL_DEFAULTS = {
    # Derived from whether the MODE fields match the RECOMMENDED preset, and
    # SetRecommendedGameMode() sets exactly that preset.
    'ITEM_MODE_GAMEMODE': 0,
    # On if any randomizer field is set; a new game sets none.
    'ITEM_RANDOM_OFF_ON': 0,
    # Built from three Nuzlocke bits, all zero on a new game: OFF.
    'ITEM_NUZLOCKE_NUZLOCKE': 0,
    # Type index 0 (TYPE_NONE) is shown as the last choice, OFF.
    'ITEM_CHALLENGES_ONE_TYPE': 19,
    # GetBattleMusicTheme() reads soundAndFieldOptions.battleMusicTheme, 0.
    'ITEM_SOUND_BATTLE_MUSIC': 0,
}

# Short hand-written notes, keyed by item enum. Keep them about what Plus does
# that the in-game text does not say; link the FAQ for the long story.
NOTES = {
    'ITEM_OVERWORLD_AUTORUN': 'On by default in Plus, so that holding B is the slow, quiet walk you use to sneak up on Pokémon.',
    'ITEM_OVERWORLD_CATCH': 'How it works: [FAQ, Catching on the map](FAQ.md#catching-on-the-map).',
    'ITEM_OVERWORLD_NO_ENCOUNTERS': 'OFF also removes the Pokémon walking on the map, alphas included.',
    'ITEM_OVERWORLD_FAST_HMS': 'For example Cut, Rock Smash, Headbutt, Strength, Surf, Waterfall, Dive and Flash.',
    'ITEM_BATTLE_ARCEUS_FORMULAS': 'The formulas: [FAQ, Formulas](FAQ.md#formulas). Switching it recalculates your party, PC and Day Care.',
    'ITEM_BATTLE_FAST_INTRO': 'Only the slide after the screen has turned into the battle, not the transition from the map (FAST TRANSITION): [FAQ, Battles](FAQ.md#battles).',
    'ITEM_GENERAL_RTC_TYPE': 'Moved here from the challenge menu in Plus.',
    'ITEM_GENERAL_SHINY_COLOR': 'Moved here from the challenge menu in Plus.',
    'ITEM_DIFFICULTY_EASY_CATCH': 'Moved here from the options menu in Plus. Balls thrown on the map catch without fail too.',
    'ITEM_DIFFICULTY_LEVEL_CAP': 'The levels per badge: [FAQ](FAQ.md#alpha-pokémon) (the alpha catch table uses them).',
}

TAB_INTROS = {
    ('options', 'GENERAL'): 'Text, menus and the look of the game.',
    ('options', 'OVERWORLD'): 'Walking around: followers, running, speed, wild Pokémon and the DexNav.',
    ('options', 'BATTLE'): 'How battles look and play.',
    ('options', 'SOUND'): 'Music and sound.',
    ('challenges', 'MODE'): 'Game mechanics. With GAMEMODE on RECOMMENDED the rows below it are fixed to the modern values shown as default; pick CUSTOM to change them one by one. SHINY CHANCE, ITEM DROP and FRONTIER BANS are free either way.',
    ('challenges', 'RANDOMIZER'): 'Everything here is OFF unless RANDOMIZER is ON; some rows only appear when the rows they depend on are on (MAP SEEDED needs WILD, BALANCING, LEGENDARIES and GEN SCOPE need at least one randomized Pokémon).',
    ('challenges', 'NUZLOCKE'): 'The rules only apply with NUZLOCKE on NORMAL or HARD. EASY fixes them and leaves only INF. RARE CANDY to choose.',
    ('challenges', 'DIFFICULTY'): 'Difficulty knobs. Most of them make the game harder; EASY CATCH and LEVEL SCALING are the exceptions.',
    ('challenges', 'CHALLENGES'): 'Extra rules for challenge runs.',
}

TOKEN_TEXT = [
    ('{PKMN}BALLS', 'Poké Balls'),
    ('{PKMN}BALL', 'Poké Ball'),
    ('{PKMN}CENTER', 'Pokémon Center'),
    ('{PKMN}Center', 'Pokémon Center'),
    ('{PKMN}centers', 'Pokémon Centers'),
    ('{PKMN} ', 'Pokémon '),
    ('{PKMN}', 'Pokémon'),
    ('{L_BUTTON}', 'L'),
    ('{R_BUTTON}', 'R'),
    ('{A_BUTTON}', 'A'),
    ('{B_BUTTON}', 'B'),
    ('{RIGHT_ARROW}', '→'),
]


def die(msg):
    sys.exit(f'gen_options_doc: {msg}')


def strip_comments(src):
    src = re.sub(r'/\*.*?\*/', '', src, flags=re.S)
    return re.sub(r'//[^\n]*', '', src)


def literals(expr):
    return ''.join(re.findall(r'"((?:[^"\\]|\\.)*)"', expr))


def game_text(s):
    s = s.replace('\\n', ' ')
    for tok, text in TOKEN_TEXT:
        s = s.replace(tok, text)
    if '{' in s:
        die(f'unknown text token in {s!r}')
    return re.sub(r'\s+', ' ', s).strip()


def split_top(body):
    """Split an initializer body on top-level commas."""
    out, depth, cur, in_str = [], 0, '', False
    i = 0
    while i < len(body):
        c = body[i]
        if in_str:
            cur += c
            if c == '\\':
                cur += body[i + 1]
                i += 1
            elif c == '"':
                in_str = False
        elif c == '"':
            in_str = True
            cur += c
        elif c in '({[':
            depth += 1
            cur += c
        elif c in ')}]':
            depth -= 1
            cur += c
        elif c == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
        else:
            cur += c
        i += 1
    if cur.strip():
        out.append(cur.strip())
    return out


def find_block(src, start):
    """Return the text between the brace at or after start and its match."""
    i = src.index('{', start)
    depth = 0
    for j in range(i, len(src)):
        if src[j] == '{':
            depth += 1
        elif src[j] == '}':
            depth -= 1
            if depth == 0:
                return src[i + 1:j]
    die('unbalanced braces')


class Menu:
    def __init__(self, path, tabs):
        raw = open(path, encoding='utf-8').read()
        self.src = strip_comments(raw)
        self.defines = dict(re.findall(r'#define\s+(\w+)\s+(\d+)\b', self.src))
        self.texts = {m.group(1): literals(m.group(2)) for m in re.finditer(
            r'static const u8 (\w+)\[\]\s*=\s*(?:_|COMPOUND_STRING)\((.*?)\);', self.src, re.S)}
        self.macros = {m.group(1): (m.group(2), m.group(3)) for m in re.finditer(
            r'#define\s+(\w+)\((\w+)\)\s*\\\s*\n\s*COMPOUND_STRING\((.*?)\)\n', self.src)}
        self.arrays = {}
        for m in re.finditer(r'static const u8 \*const (\w+)\[\]\s*=', self.src):
            self.arrays[m.group(1)] = [self.entry(e) for e in split_top(find_block(self.src, m.end()))]
        self.tabs = []
        tabs_m = re.search(r'const struct SettingsTab %s\[TAB_COUNT\]\s*=' % tabs, self.src)
        for e in split_top(find_block(self.src, tabs_m.end())):
            m = re.match(r'\[(\w+)\]\s*=\s*\{\s*COMPOUND_STRING\("([^"]*)"\),\s*(\w+),', e)
            self.tabs.append((m.group(1), m.group(2), self.items(m.group(3))))

    def entry(self, e):
        m = re.match(r'(\w+)\((.*)\)$', e, re.S)
        if m and m.group(1) in ('COMPOUND_STRING', '_'):
            return literals(m.group(2))
        if m and m.group(1) in self.macros:
            param, body = self.macros[m.group(1)]
            parts = re.split(r'("(?:[^"\\]|\\.)*")', body)
            parts = [x if x.startswith('"') else re.sub(r'\b%s\b' % param, '"' + literals(m.group(2)) + '"', x)
                     for x in parts]
            return literals(''.join(parts))
        if e in self.texts:
            return self.texts[e]
        die(f'cannot read array entry {e!r}')

    def items(self, table):
        m = re.search(r'static const struct SettingsItem %s\[\]\s*=' % table, self.src)
        out = []
        for e in split_top(find_block(self.src, m.end())):
            em = re.match(r'\[(\w+)\]\s*=\s*\{(.*)\}$', e, re.S)
            fields = dict(re.findall(r'\.(\w+)\s*=\s*([^,]+(?:\([^)]*\))?)', em.group(2)))
            name = literals(fields['name'])
            n = fields['numChoices'].strip()
            choices = fields['choiceNames'].strip()
            descs = self.arrays[fields['descriptions'].strip()]
            if choices == 'NULL' and em.group(1) == 'ITEM_CHALLENGES_ONE_TYPE':
                # DrawChoice: selections 0-17 are the types without Mystery,
                # 18 is RANDOM and 19 OFF.
                types = re.findall(r'^\s*TYPE_(\w+)\s*=\s*(\d+)', open(os.path.join(ROOT, 'include', 'constants', 'pokemon.h')).read(), re.M)
                names = [t for t, v in types if 1 <= int(v) <= 19 and t != 'MYSTERY'] + ['RANDOM', 'OFF']
                if len(names) != 20:
                    die('ONE TYPE ONLY: unexpected type list')
                out.append(dict(id=em.group(1), name=name, choices=names, descs=descs[:20]))
                continue
            if choices == 'NULL':
                out.append(dict(id=em.group(1), name=name, choices=None, descs=descs))
                continue
            names = self.arrays[choices]
            if n.isdigit():
                count = int(n)
            elif n in self.defines:
                count = int(self.defines[n])
            else:
                count = len(names)  # a count constant from a header
            # GetDisplayedChoices (both menus): an OFF-first row is drawn as
            # ON / OFF, the stored value staying the index (issue #159).
            order = [1, 0] if choices == 'sChoices_OffOn' else list(range(count))
            out.append(dict(id=em.group(1), name=name, choices=names[:count], descs=descs[:count], order=order))
        return out


def parse_defaults():
    """Field values a new game starts with: the functions that set them."""
    src = strip_comments(open(NEW_GAME, encoding='utf-8').read())
    consts = {}
    for d, dirs, files in os.walk(os.path.join(ROOT, 'include')):
        dirs.sort()  # same first definition on every machine
        for f in sorted(files):
            if f.endswith('.h'):
                for k, v in re.findall(r'#define\s+(\w+)\s+(\w+)\b', open(os.path.join(d, f), encoding='utf-8', errors='replace').read()):
                    consts.setdefault(k, v)

    def value(v):
        seen = set()
        while not re.fullmatch(r'\d+', v):
            if v in ('TRUE', 'FALSE'):
                return int(v == 'TRUE')
            if v in seen or v not in consts:
                die(f'cannot resolve default {v}')
            seen.add(v)
            v = consts[v]
        return int(v)

    out = {}
    for fn in ('SetDefaultOptions', 'SetRecommendedGameMode', 'SetDefaultChallengeSettings'):
        m = re.search(r'void %s\(void\)' % fn, src)
        body = find_block(src, m.end())
        for field, v in re.findall(r'(?:gSaveBlock2Ptr->|challengeSettings\.)(\w+)\s*=\s*(\w+);', body):
            out[field] = value(v)
    return out


def load_map(menu):
    """item enum -> (field, inverted) from the code that fills the menu."""
    out = {}
    for item, neg, field in re.findall(
            r'\*GetSelectionPtr\(TAB_\w+,\s*(ITEM_\w+)\)\s*=\s*(!?)\s*(?:cs->|sf->|gSaveBlock2Ptr->|gSaveBlock3Ptr->(?:\w+\.)?)(\w+)\s*;',
            menu.src):
        out.setdefault(item, (field, bool(neg)))
    return out


def lock_policy(menu):
    m = re.search(r'sMidGameLockPolicy\[[^\]]*\]\s*=', menu.src)
    out = {}
    for item, pol in re.findall(r'\+\s*(ITEM_\w+)\]\s*=\s*(LOCK_\w+)', find_block(menu.src, m.end())):
        out[item] = pol
    return out


def default_index(item, loads, defaults):
    if item['id'] in SPECIAL_DEFAULTS:
        return SPECIAL_DEFAULTS[item['id']]
    if item['id'] not in loads:
        die(f'no default for {item["id"]}: add it to SPECIAL_DEFAULTS')
    field, inverted = loads[item['id']]
    v = defaults.get(field, 0)  # ClearSav3()/ClearSav2() zero the rest
    return int(not v) if inverted else v


def md(s):
    return s.replace('|', '\\|')


def render_tab(kind, tab_name, items, loads, defaults, hns, locks=None):
    lines = [f'### {tab_name}', '', TAB_INTROS[(kind, tab_name.upper())], '']
    head = '| Option | Choices | What it does |'
    sep = '| --- | --- | --- |'
    if locks is not None:
        head = '| Option | Choices | What it does | From the PC |'
        sep = '| --- | --- | --- | --- |'
    lines += [head, sep]
    for it in items:
        if it['choices'] is None and it['id'] != 'ITEM_GENERAL_FRAMETYPE':
            continue  # NEXT / SAVE rows
        name = game_text(it['name'])
        if it['name'].upper() not in {n.upper() for n in hns | MOVED_FROM_HNS}:
            name += ' **(Plus)**'
        if it['choices'] is None:  # FRAME: a number cycled through
            frames = int(re.search(r'#define WINDOW_FRAMES_COUNT (\d+)', open(os.path.join(ROOT, 'include', 'text_window.h')).read()).group(1))
            choices = f'TYPE 1-{frames}; default **TYPE {defaults.get("optionsWindowFrameType", 0) + 1}**'
            what = game_text(it['descs'][0])
        else:
            d = default_index(it, loads, defaults)
            if d >= len(it['choices']):
                die(f'default {d} out of range for {it["id"]}')
            order = it.get('order', list(range(len(it['choices']))))
            choices = ' / '.join(('**%s**' if i == d else '%s') % md(game_text(it['choices'][i])) for i in order)
            texts = [game_text(t) for t in it['descs']]
            if len(set(texts)) == 1:
                what = texts[0]
            else:
                what = '<br>'.join(f'{game_text(it["choices"][i])}: {texts[i]}' for i in order)
        if it['id'] in NOTES:
            what += f'<br>*{NOTES[it["id"]]}*'
        row = f'| {name} | {choices} | {md(what)} |'
        if locks is not None:
            pol = locks.get(it['id'], 'LOCK_FREE')
            # The lock compares stored values; on a row drawn the other way
            # round "towards the lower value" is towards the right.
            if it.get('order') == [1, 0]:
                pol = {'LOCK_ONEWAY_DOWN': 'LOCK_ONEWAY_UP', 'LOCK_ONEWAY_UP': 'LOCK_ONEWAY_DOWN'}.get(pol, pol)
            row += ' ' + {'LOCK_FREE': 'any way', 'LOCK_ONEWAY_DOWN': 'only leftwards',
                          'LOCK_ONEWAY_UP': 'only rightwards', 'LOCK_FULL': 'locked'}[pol] + ' |'
        lines.append(row)
    return lines + ['']


def build():
    defaults = parse_defaults()
    opt = Menu(OPTION_MENU, 'gOptionMenuTabs')
    cha = Menu(CHALLENGE_MENU, 'gChallengeMenuTabs')
    for key in list(NOTES) + list(SPECIAL_DEFAULTS):
        if not any(it['id'] == key for m in (opt, cha) for _, _, its in m.tabs for it in its):
            die(f'{key} is in NOTES or SPECIAL_DEFAULTS but no menu has it')

    out = [
        '# Options and challenges',
        '',
        '<!-- Generated by tools/gen_options_doc.py from src/option_menu.c, src/challenge_menu.c',
        '     and src/new_game.c: do not edit by hand, rerun the script. -->',
        '',
        'Every setting of Heart and Soul **Plus**, with the text the game shows for each choice.',
        'The choice in **bold** is the value on a fresh save. A new game started over an',
        'existing save keeps the options you already had, while the challenges start again',
        'from the values in bold. **(Plus)** marks the settings Plus adds to Heart & Soul.',
        '',
        'There are two menus:',
        '',
        '- **Options**: OPTION on the title screen or in the START menu, any time.',
        '- **Challenges**: chosen when you start a new game, during Professor Oak\'s speech.',
        '  Later you can open them again from any PC (CHALLENGES), where some rows can',
        '  only move one way: the last column of each table says which.',
        '',
        'More on the Plus features: [README](../../README.md) and [FAQ](FAQ.md).',
        '',
        '## Options',
        '',
    ]
    loads = load_map(opt)
    for tab_id, tab_name, items in opt.tabs:
        out += render_tab('options', tab_name, items, loads, defaults, HNS_OPTIONS)
    out += [
        '## Challenges',
        '',
        '"Only leftwards" means that from the PC a row can only move to a choice further',
        'left in the list (usually off or the milder one), never back; "only rightwards"',
        'the same towards the right (on an ON / OFF row, from ON to OFF).',
        '',
    ]
    loads = load_map(cha)
    locks = lock_policy(cha)
    for tab_id, tab_name, items in cha.tabs:
        out += render_tab('challenges', tab_name, items, loads, defaults, HNS_CHALLENGES, locks)
    return '\n'.join(out).rstrip() + '\n'


def main():
    text = build()
    if '--check' in sys.argv:
        cur = open(OUT, encoding='utf-8').read() if os.path.exists(OUT) else ''
        if cur != text:
            sys.exit('docs/plus/OPTIONS.md is stale: run python3 tools/gen_options_doc.py')
        return
    open(OUT, 'w', encoding='utf-8').write(text)
    print(f'wrote {os.path.relpath(OUT, ROOT)}')


if __name__ == '__main__':
    main()
