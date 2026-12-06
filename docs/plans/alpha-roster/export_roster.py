#!/usr/bin/env python3
"""Freeze the user's alpha rosters from the page's database into roster.json.

Input: the file written by `db_list` (collection "maps", as_file) of the
artifact in README.md, one JSON object per line. The rules come from
`db_get config/rules` and are passed as a JSON string, since they are one
small document:

    python3 docs/plans/alpha-roster/export_roster.py <maps dump> '<rules json>' [<water dump>]

The water dump (collection "water", same format) is optional until the user
has decided every water map: without it roster.json keeps its "water" key as
it is, so a land-only re-export does not drop the water rosters.

roster.json is what the code generator of phase 12 reads: the page can keep
changing, the build only sees what was exported and committed.
"""
import json, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
data = json.load(open(os.path.join(HERE, 'data.json')))


def read_dump(path, table):
    known = {m['id'] for m in table if not m['excl']}
    maps = {}
    for line in open(path):
        o = json.loads(line)
        r = o['data'].get('roster', [])
        assert o['id'] in known, o['id']
        assert len(r) <= 3 and all(s in data['species'] and not data['species'][s]['l'] for s in r), (o['id'], r)
        maps[o['id']] = r
    missing = sorted(known - set(maps))
    assert not missing, f'maps not decided yet: {missing}'
    return {m['id']: maps[m['id']] for m in table if m['id'] in maps}


def block(name, maps):
    # one map per line, so a roster change is a one-line diff
    lines = [f' {json.dumps(k)}: {json.dumps(v)}' for k, v in maps.items()]
    return f'"{name}": {{\n' + ',\n'.join(lines) + '\n}'


OUT = os.path.join(HERE, 'roster.json')
maps = read_dump(sys.argv[1], data['maps'])
rules = json.loads(sys.argv[2])
if len(sys.argv) > 3:
    water = read_dump(sys.argv[3], data['water'])
else:
    water = json.load(open(OUT)).get('water', {}) if os.path.exists(OUT) else {}
with open(OUT, 'w') as f:
    f.write('{\n"rules": ' + json.dumps(rules, sort_keys=True) + ',\n' + block('maps', maps) + ',\n' + block('water', water) + '\n}\n')
print(len(maps), 'land maps,', sum(1 for r in maps.values() if r), 'with an alpha;',
      len(water), 'water maps,', sum(1 for r in water.values() if r), 'with an alpha')
