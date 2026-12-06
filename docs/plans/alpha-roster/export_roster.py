#!/usr/bin/env python3
"""Freeze the user's alpha rosters from the page's database into roster.json.

Input: the file written by `db_list` (collection "maps", as_file) of the
artifact in README.md, one JSON object per line. The rules come from
`db_get config/rules` and are passed as a JSON string, since they are one
small document:

    python3 docs/plans/alpha-roster/export_roster.py <maps dump> '<rules json>'

roster.json is what the code generator of phase 12 reads: the page can keep
changing, the build only sees what was exported and committed.
"""
import json, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
data = json.load(open(os.path.join(HERE, 'data.json')))
known = {m['id'] for m in data['maps'] if not m['excl']}
maps = {}
for line in open(sys.argv[1]):
    o = json.loads(line)
    r = o['data'].get('roster', [])
    assert o['id'] in known, o['id']
    assert len(r) <= 3 and all(s in data['species'] and not data['species'][s]['l'] for s in r), (o['id'], r)
    maps[o['id']] = r
missing = sorted(known - set(maps))
assert not missing, f'maps not decided yet: {missing}'
rules = json.loads(sys.argv[2])
order = [m['id'] for m in data['maps'] if m['id'] in maps]
out = {'rules': rules, 'maps': {k: maps[k] for k in order}}
# one map per line, so a roster change is a one-line diff
lines = [f' {json.dumps(k)}: {json.dumps(v)}' for k, v in out['maps'].items()]
with open(os.path.join(HERE, 'roster.json'), 'w') as f:
    f.write('{\n"rules": ' + json.dumps(rules, sort_keys=True) + ',\n"maps": {\n' + ',\n'.join(lines) + '\n}\n}\n')
print(len(maps), 'maps,', sum(1 for r in maps.values() if r), 'with an alpha')
