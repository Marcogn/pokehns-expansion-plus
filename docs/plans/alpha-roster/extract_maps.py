#!/usr/bin/env python3
"""Build data.json for the "Roster degli alfa" page.

For every *_HNS map with land encounters it lists the land species with
their slot share by time of day and table levels, plus a proposed roster:
the three strongest families by base stat total, legendaries left out. The
proposal is mechanical, not a judgement: the page says so.

Water (user, 06/12: alphas on water too, with a roster of their own that may
also hold the species caught by fishing): every *_HNS map with a surf table
(a water OWE only spawns from it), with the surf and rod species, their slot
share per method and the surf levels (the alpha's level comes from the surf
spawn, +10).

Run from the repo root:
    python3 docs/plans/alpha-roster/extract_maps.py
then republish index.html and data.json (README.md).
"""
import collections, glob, json, os, re

HERE = os.path.dirname(os.path.abspath(__file__))
RATES = None
EXCLUDE = {  # P9: no alphas in Safari, Contest, Battle facilities
    'SAFARI_ZONE': 'Zona Safari (P9)',
    'NATIONAL_PARK_BUG_CONTEST': 'Gara Pigliamosche (P9)',
}

# --- species: stats, family, legendary flags, evolutions --------------------
# A stat may be a macro (#define CHARIZARD_SP_ATK (P_UPDATED_STATS >= GEN_2 ?
# 109 : 85)); the first #define of a name is the latest-gen branch.
DEFS = {}
for path in sorted(glob.glob('src/data/pokemon/species_info/*.h')):
    for line in open(path):
        m = re.match(r'\s*#define (\w+)\s+\(?(.+?)\)?\s*$', line)
        if m:
            DEFS.setdefault(m.group(1), m.group(2))
info, fam = {}, {}
for path in sorted(glob.glob('src/data/pokemon/species_info/gen_*_families.h')):
    cur_fam, cur, in_evo = None, None, False
    for line in open(path):
        m = re.match(r'#if P_FAMILY_(\w+)', line)
        if m:
            cur_fam = m.group(1)
        m = re.match(r'\s*\[(SPECIES_\w+)\]\s*=', line)
        if m and 'UNOWN_MISC_INFO' in line:  # every Unown: 48/72/48/48/72/48, Psychic
            u = m.group(1)[8:]
            info[u] = {'stats': dict(zip('HP Attack Defense Speed SpAttack SpDefense'.split(), [48, 72, 48, 48, 72, 48])),
                       'types': ['Psychic'], 'legend': False, 'evo': []}
            fam[u] = cur_fam
            cur = None
            continue
        if m:
            cur = m.group(1)[8:]
            info[cur] = {'stats': {}, 'types': [], 'legend': False, 'evo': []}
            fam[cur] = cur_fam
            continue
        if not cur:
            continue
        m = re.match(r'\s*\.base(HP|Attack|Defense|Speed|SpAttack|SpDefense)\s*=\s*(.+?),?\s*$', line)
        if m:
            v = DEFS.get(m.group(2).strip(), m.group(2))
            if '?' in v:  # P_UPDATED_STATS >= GEN_x ? new : old -> latest gen
                v = v.split('?')[1].split(':')[0]
            n = re.search(r'\d+', v)
            if n:  # a macro (AEGISLASH_MAIN_STAT) leaves the species out
                info[cur]['stats'][m.group(1)] = int(n.group())
        m = re.search(r'\.types\s*=\s*MON_TYPES\(([^)]*)\)', line)
        if m:
            info[cur]['types'] = list(dict.fromkeys(t.strip()[5:].capitalize() for t in m.group(1).split(',')))
        if re.search(r'\.is(Legendary|Mythical|UltraBeast|RestrictedLegendary|SubLegendary)\s*=\s*TRUE', line):
            info[cur]['legend'] = True
        if '.evolutions' in line:
            in_evo = True
        elif re.match(r'\s*\.\w+\s*=', line) or line.strip() in ('}', '},'):
            in_evo = False
        if in_evo:
            info[cur]['evo'] += re.findall(r'SPECIES_(\w+)', line)

def pretty(s):
    return ' '.join(w.capitalize() for w in s.split('_'))

def pretty_map(m):
    m = re.sub(r'ROUTE(\d+)', r'ROUTE \1', m[4:-4])
    return ' '.join(w.capitalize() for w in m.split('_'))

def area(m):
    n = m[4:-4]
    r = re.match(r'ROUTE(\d+)$', n)
    if r:
        k = int(r.group(1))
        return 'Percorsi di Johto' if 29 <= k <= 48 else ('Sinjoh' if k >= 49 else 'Percorsi di Kanto')
    if re.search(r'(CITY|TOWN|ISLAND)($|_PORT)', n) and 'FARAWAY' not in n and 'SOUTHERN' not in n:
        return 'Città'
    if re.search(r'MELEMELE|PONI|ULAULA|ULA_ULA|AKALA', n):
        return 'Alola'
    if re.search(r'SINJOH|SNOWSWEPT', n):
        return 'Sinjoh'
    if re.search(r'FARAWAY|SOUTHERN', n):
        return 'Isole leggendarie'
    return 'Grotte, torri e foreste'

# --- maps --------------------------------------------------------------------
grp = [g for g in json.load(open('src/data/wild_encounters.json'))['wild_encounter_groups'] if g.get('for_maps')][0]
RATES = [f for f in grp['fields'] if f['type'] == 'land_mons'][0]['encounter_rates']
maps = collections.OrderedDict()
for e in grp['encounters']:
    m = e.get('map', '')
    if not m.endswith('_HNS') or 'land_mons' not in e:
        continue
    t = e['base_label'].rsplit('_', 1)[-1]
    t = {'Day': 'giorno', 'Night': 'notte'}.get(t, 'sempre')
    mp = maps.setdefault(m, {'tables': collections.OrderedDict()})
    tab = mp['tables'].setdefault(t, collections.defaultdict(lambda: [0, 999, 0]))
    seen = mp.setdefault('_seen', collections.Counter())
    seen[t] += 1
    if seen[t] > 1:  # MT_SILVER_SNOW repeats the day table: keep the first
        continue
    for slot, mon in zip(RATES, e['land_mons']['mons']):
        s = mon['species'][8:]
        if s == 'NONE':
            continue
        r = tab[s]
        r[0] += slot; r[1] = min(r[1], mon['min_level']); r[2] = max(r[2], mon['max_level'])

out, used = [], set()
for m, mp in maps.items():
    rows = collections.OrderedDict()
    for t, tab in mp['tables'].items():
        for s, (rate, lo, hi) in sorted(tab.items(), key=lambda kv: -kv[1][0]):
            row = rows.setdefault(s, {'id': s, 'rate': {}, 'lv': [lo, hi]})
            row['rate'][t] = rate
            row['lv'] = [min(row['lv'][0], lo), max(row['lv'][1], hi)]
    excl = next((why for k, why in EXCLUDE.items() if k in m), None)
    cands = [r for r in rows.values() if r['id'] in info and not info[r['id']]['legend']]
    if not excl and not cands:
        excl = 'solo leggendari in tabella'
    prop, fams = [], set()
    for r in sorted(cands, key=lambda r: -sum(info[r['id']]['stats'].values())):
        if fam[r['id']] in fams:
            continue
        fams.add(fam[r['id']]); prop.append(r['id'])
        if len(prop) == 3:
            break
    used.update(rows)
    out.append({'id': m[4:-4], 'name': pretty_map(m), 'area': area(m), 'times': list(mp['tables']),
                'excl': excl, 'mons': list(rows.values()), 'prop': [] if excl else prop})

# every non-legendary species is offered as an extra (evolved forms in the
# spirit of Legends Arceus); the page puts the map's own species first
species = {}
for s, v in info.items():
    if len(v['stats']) < 6 or s.endswith(('_GMAX', '_MEGA', '_MEGA_X', '_MEGA_Y')) or '_TOTEM' in s:
        continue
    species[s] = {'n': pretty(s), 'bst': sum(v['stats'].values()), 't': v['types'],
                  'l': v['legend'], 'f': fam[s], 'e': list(dict.fromkeys(x for x in v['evo'] if x in info))}
# --- water: surf table plus the three rods ----------------------------------
FIELDS = {f['type']: f for f in grp['fields']}
METHODS = [('surf', 'water_mons', None)] + [
    (name, 'fishing_mons', FIELDS['fishing_mons']['groups'][key])
    for name, key in (('amo vecchio', 'old_rod'), ('amo buono', 'good_rod'), ('super amo', 'super_rod'))]
wmaps = collections.OrderedDict()
for e in grp['encounters']:
    m = e.get('map', '')
    if not m.endswith('_HNS') or 'water_mons' not in e:
        continue
    t = e['base_label'].rsplit('_', 1)[-1]
    t = {'Day': 'giorno', 'Night': 'notte'}.get(t, 'sempre')
    mp = wmaps.setdefault(m, {'rows': collections.OrderedDict(), 'times': [], 'surfLv': [999, 0]})
    if t in mp['times']:  # MT_SILVER_SNOW: repeated table, keep the first
        continue
    mp['times'].append(t)
    for method, field, slots in METHODS:
        if field not in e:
            continue
        rates = FIELDS[field]['encounter_rates']
        mons = e[field]['mons']
        idx = [i for i in (slots if slots is not None else range(len(rates))) if i < len(mons)]
        # rods: the share inside the rod's own group of slots
        total = sum(rates[i] for i in idx)
        for i in idx:
            mon = mons[i]
            s = mon['species'][8:]
            if s == 'NONE':
                continue
            row = mp['rows'].setdefault(s, {'id': s, 'rate': {}, 'lv': [999, 0], 'times': []})
            share = round(rates[i] * 100 / total)
            # one table: the slots of a species add up; two times of day:
            # the larger of the two
            if t == mp['times'][0]:
                row['rate'][method] = row['rate'].get(method, 0) + share
            else:
                row.setdefault('_r2', {})[method] = row.get('_r2', {}).get(method, 0) + share
            if t not in row['times']:
                row['times'].append(t)
            row['lv'] = [min(row['lv'][0], mon['min_level']), max(row['lv'][1], mon['max_level'])]
            if method == 'surf':
                mp['surfLv'] = [min(mp['surfLv'][0], mon['min_level']), max(mp['surfLv'][1], mon['max_level'])]

wout = []
for m, mp in wmaps.items():
    rows = list(mp['rows'].values())
    if not any('surf' in r['rate'] for r in rows):  # surf table of NONE only: no water OWE
        continue
    for r in rows:
        for k, v in r.pop('_r2', {}).items():
            r['rate'][k] = max(r['rate'].get(k, 0), v)  # "solo di giorno" only matters when the map has both tables
        r['only'] = r['times'][0] if len(mp['times']) > 1 and len(r['times']) == 1 else ''
        del r['times']
    excl = next((why for k, why in EXCLUDE.items() if k in m), None)
    cands = [r for r in rows if r['id'] in info and not info[r['id']]['legend']]
    if not excl and not cands:
        excl = 'solo leggendari in tabella'
    prop, fams = [], set()
    for r in sorted(cands, key=lambda r: -sum(info[r['id']]['stats'].values())):
        if fam[r['id']] in fams:
            continue
        fams.add(fam[r['id']]); prop.append(r['id'])
        if len(prop) == 3:
            break
    cols = [name for name, _, _ in METHODS if any(name in r['rate'] for r in rows)]
    wout.append({'id': m[4:-4], 'name': pretty_map(m), 'area': area(m), 'times': mp['times'], 'cols': cols,
                 'alv': mp['surfLv'], 'excl': excl, 'mons': rows, 'prop': [] if excl else prop})

json.dump({'maps': out, 'water': wout, 'species': species}, open(os.path.join(HERE, 'data.json'), 'w'),
          separators=(',', ':'), ensure_ascii=False)
print(len(out), 'land maps,', sum(1 for m in out if not m['excl']), 'eligible;', len(wout), 'water maps,', sum(1 for m in wout if not m['excl']), 'eligible;', len(species), 'species')
