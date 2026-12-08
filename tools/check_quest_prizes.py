#!/usr/bin/env python3
"""Check that the quest book shows the prizes the quests really give.

The side quests keep their prizes in tables in src/side_quests.c (and the
TcloneR in src/tcloner.c); the quest book draws the same items, Balls and
types from its own tables in src/data/quests.h. The two are kept in step by
hand (.claude/rules/quest_book.md). This reads both and fails on the first
pair whose entries differ in content or order, so a prize changed in one
place only is caught by CI instead of by a player.

Only the order of the ITEM_* / SPECIES_* / TYPE_* tokens inside each table is
compared: the waiting step of a quest book table is an OBJ_EVENT_GFX_*
sprite, so it drops out by itself.

Usage: python3 tools/check_quest_prizes.py   (exit 1 on a mismatch)
"""
import re
import sys

SIDE = 'src/side_quests.c'
BOOK = 'src/data/quests.h'
TCLONER = 'src/tcloner.c'
ACE_ROUTES = 'src/data/ace_trainer_routes.h'

# (what, file, table, token pattern) on each side.
PAIRS = [
    ('Throw Master task prizes',
     (SIDE, 'sThrowMasterTasks', r'ITEM_\w+'), (BOOK, 'sThrowMasterSubquests', r'ITEM_\w+')),
    ('Johto Pokédex prizes',
     (SIDE, 'sJohtoDexSteps', r'ITEM_\w+'), (BOOK, 'sJohtoDexBookSteps', r'ITEM_\w+')),
    ('Kurt\'s Balls, subquest order',
     (SIDE, 'sKurtBalls', r'ITEM_\w+'), (BOOK, 'sKurtBallsSubquests', r'ITEM_\w+')),
    ('Kurt\'s Balls prizes',
     (SIDE, 'sKurtBallPrizes', r'ITEM_\w+'), (BOOK, 'sKurtBallsSteps', r'ITEM_\w+')),
    ('Unown Report prizes',
     (SIDE, 'sUnownReportPrizes', r'ITEM_\w+'), (BOOK, 'sUnownReportSteps', r'ITEM_\w+')),
    ('Egg Survey prizes',
     (SIDE, 'sEggSurveyPrizes', r'ITEM_\w+'), (BOOK, 'sEggSurveySteps', r'ITEM_\w+')),
    ('Alpha Hunter prizes',
     (SIDE, 'sAlphaHuntPrizes', r'ITEM_\w+'), (BOOK, 'sAlphaHuntSteps', r'ITEM_\w+')),
    ('Ace Trainers prizes',
     (SIDE, 'sAcePrizes', r'ITEM_\w+'), (BOOK, 'sAceSubquests', r'ITEM_\w+')),
    ('TcloneR prizes',
     (TCLONER, 'sRewards', r'(?:ITEM|SPECIES)_\w+'), (BOOK, 'sTcloneSubquests', r'(?:ITEM|SPECIES)_\w+')),
]


def strip_comments(text):
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    return re.sub(r'//[^\n]*', '', text)


_sources = {}


def source(path):
    if path not in _sources:
        with open(path, encoding='utf-8') as f:
            _sources[path] = strip_comments(f.read())
    return _sources[path]


def table_body(path, name):
    """The text between the braces of `name`'s initializer."""
    text = source(path)
    m = re.search(r'\b%s\s*\[[^\]]*\]\s*=\s*\{' % re.escape(name), text)
    if not m:
        sys.exit(f'{path}: table {name} not found')
    depth, i = 1, m.end()
    while depth:
        if i >= len(text):
            sys.exit(f'{path}: table {name} is not closed')
        depth += {'{': 1, '}': -1}.get(text[i], 0)
        i += 1
    return text[m.end():i - 1]


def tokens(path, name, pattern):
    return re.findall(pattern, table_body(path, name))


def compare(what, left, right, left_name, right_name):
    if left == right:
        return True
    print(f'{what}: {left_name} and {right_name} differ', file=sys.stderr)
    for i in range(max(len(left), len(right))):
        a = left[i] if i < len(left) else '(none)'
        b = right[i] if i < len(right) else '(none)'
        if a != b:
            print(f'  entry {i}: {a} vs {b}', file=sys.stderr)
    return False


def main():
    ok = True
    for what, (lpath, lname, lpat), (rpath, rname, rpat) in PAIRS:
        ok &= compare(what, tokens(lpath, lname, lpat), tokens(rpath, rname, rpat),
                      f'{lpath} {lname}', f'{rpath} {rname}')

    # Type Collector: TYPE_X in side_quests.c, TYPE_SUBQUEST(X, ...) in the book.
    types = [t[len('TYPE_'):] for t in tokens(SIDE, 'sTypeCollectorTypes', r'TYPE_\w+')]
    book_types = [t.upper() for t in re.findall(r'TYPE_SUBQUEST\(\s*(\w+)', table_body(BOOK, 'sTypeCollectorSubquests'))]
    ok &= compare('Type Collector, subquest order', types, book_types,
                  f'{SIDE} sTypeCollectorTypes', f'{BOOK} sTypeCollectorSubquests')

    # Ace Trainers: the book's ACE_ROUTE(n, ...) rows follow the generated routes.
    routes = re.findall(r'\d+', table_body(ACE_ROUTES, 'sAceRouteNumbers'))
    book_routes = re.findall(r'ACE_ROUTE\(\s*(\d+)', table_body(BOOK, 'sAceSubquests'))
    ok &= compare('Ace Trainers, route order', routes, book_routes,
                  f'{ACE_ROUTES} sAceRouteNumbers', f'{BOOK} sAceSubquests')

    if not ok:
        print('Fix the table that is wrong: the quest book must show what the quest gives.', file=sys.stderr)
        return 1
    print(f'Quest prizes: {len(PAIRS) + 2} tables in step.')
    return 0


if __name__ == '__main__':
    sys.exit(main())
