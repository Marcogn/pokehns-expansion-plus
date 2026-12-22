#!/usr/bin/env python3
"""Check the DexNav Census areas against the wild encounter tables.

src/data/census_areas.h lists the areas of the two censuses (side quest L) and
the maps of each; the species come from the encounter tables. This fails when
  - a map with grass or water encounters is in no area and not left out below;
  - a map is in two areas, or has no species to catch (it could never help);
  - a prize id is repeated, is out of 0..count-1, or one of the first census's
    18 routes lost its own (saves keep the prizes by id);
  - a name is too long for the quest book.

Usage: python3 tools/check_census_areas.py            (exit 1 on a problem)
       python3 tools/check_census_areas.py --table    (the areas, as markdown)
       python3 tools/check_census_areas.py --species "Union Cave"
"""
import collections
import json
import re
import sys

AREAS = 'src/data/census_areas.h'
WILD = 'src/data/wild_encounters.json'
NAME_MAX = 20

# Left out on purpose (docs/plans/dexnav-census.md, D1 and the answer of 22/12).
EXCLUDED = {
    # Alola
    'MAP_MELEMELE_ISLE_HNS', 'MAP_PONI_ISLE_HNS', 'MAP_PONI_CAVE_HNS', 'MAP_ALOLA_WATER_HNS',
    'MAP_ULAULA_ISLE_HNS', 'MAP_AKALA_ISLE_HNS', 'MAP_AKALA_FOREST_HNS', 'MAP_AKALA_CAVE_HNS',
    'MAP_ULA_ULA_CAVE_HNS', 'MAP_ULA_ULA_CAVE_2_HNS',
    # Sinjoh, reached through Mt. Silver
    'MAP_SNOWSWEPT_CAVERN_HNS', 'MAP_ROUTE49_HNS', 'MAP_ROUTE50_HNS', 'MAP_NEWSINJOH_HOTSPRINGS_HNS',
    'MAP_SINJOH_RUINS_HNS', 'MAP_SINJOH_RUINS_TEMPLE_HNS', 'MAP_SINJOH_RUINS_REGIROCK_ROOM_HNS',
    'MAP_SINJOH_RUINS_REGICE_ROOM_HNS',
    # Event islands and the Bug Contest
    'MAP_FARAWAY_ISLAND_ENTRANCE_HNS', 'MAP_NATIONAL_PARK_BUG_CONTEST_HNS',
}


def read_areas():
    with open(AREAS, encoding='utf-8') as f:
        text = f.read()
    areas = []
    for region, body in re.findall(r'#define CENSUS_(JOHTO|KANTO)_AREAS\(X\) \\\n((?:.*\\\n)*.*\n)', text):
        for name, candy, prize, maps in re.findall(r'X\("([^"]+)",\s*(\w+),\s*(\d+),\s*([^)]*)\)', body):
            areas.append((region, name, candy, int(prize), re.findall(r'MAP_\w+', maps)))
    if len(areas) != text.count('    X("'):
        sys.exit(f'{AREAS}: read {len(areas)} rows of {text.count("    X(" + chr(34))}')
    return areas


def read_wild():
    """map -> species in grass and water, over every time of day."""
    with open(WILD, encoding='utf-8') as f:
        data = json.load(f)
    wild = collections.defaultdict(set)
    for group in data['wild_encounter_groups']:
        if not group.get('for_maps'):
            continue
        for entry in group['encounters']:
            if not entry['map'].endswith('_HNS'):
                continue
            for table in ('land_mons', 'water_mons'):
                for mon in entry.get(table, {}).get('mons', []):
                    if mon['species'] != 'SPECIES_NONE':
                        wild[entry['map']].add(mon['species'])
    return wild


def main():
    areas, wild = read_areas(), read_wild()
    if sys.argv[1:2] == ['--species']:
        for region, name, _, _, maps in areas:
            if name == sys.argv[2]:
                species = sorted(set().union(*(wild[m] for m in maps)))
                print(f'{region} {name}: {len(species)}: ' + ', '.join(s[len('SPECIES_'):] for s in species))
        return 0
    if sys.argv[1:2] == ['--table']:
        print('| Regione | Area | Caramella | Id premio | Specie | Mappe |\n| --- | --- | --- | --- | --- | --- |')
        for region, name, candy, prize, maps in areas:
            species = set().union(*(wild[m] for m in maps))
            short = ', '.join(f'`{m[len("MAP_"):-len("_HNS")]}`' for m in maps)
            print(f'| {region.title()} | {name} | {candy} | {prize} | {len(species)} | {short} |')
        return 0

    errors = []
    seen = collections.Counter(m for area in areas for m in area[4])
    errors += [f'{m} is in {n} areas' for m, n in seen.items() if n > 1]
    errors += [f'{m} has no grass or water species' for m in seen if not wild.get(m)]
    errors += [f'{m} is both in an area and left out' for m in seen if m in EXCLUDED]
    errors += [f'{m} has wild encounters but is in no area: add it to {AREAS} or to EXCLUDED here'
               for m in sorted(wild) if m not in seen and m not in EXCLUDED]
    if sorted(area[3] for area in areas) != list(range(len(areas))):
        errors.append(f'the prize ids are not 0..{len(areas) - 1}, each once')
    ids = {area[4][0]: area[3] for area in areas}
    errors += [f'Route {29 + i} must keep prize id {i}' for i in range(18) if ids.get(f'MAP_ROUTE{29 + i}_HNS') != i]
    errors += [f'"{area[1]}" is over {NAME_MAX} characters' for area in areas if len(area[1]) > NAME_MAX]
    for error in errors:
        print(error, file=sys.stderr)
    if errors:
        return 1
    count = collections.Counter(area[0] for area in areas)
    print(f'Census areas: {count["JOHTO"]} in Johto, {count["KANTO"]} in Kanto, {len(seen)} maps.')
    return 0


if __name__ == '__main__':
    sys.exit(main())
