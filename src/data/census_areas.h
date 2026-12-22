#ifndef GUARD_DATA_CENSUS_AREAS_H
#define GUARD_DATA_CENSUS_AREAS_H

// The areas of the DexNav Census (side quest L, docs/plans/dexnav-census.md):
// one list per region, read by the quest (src/side_quests.c) and by the quest
// book (src/data/quests.h), so the two cannot disagree. Macros only.
//
// X(name, prize size, prize id, maps...)
//   name    as the quest book and Al's call show it (20 characters at most)
//   prize   Exp. Candy size: ITEM_EXP_CANDY_<size>
//   id      which saved bit holds "prize collected": NEVER renumber or reuse
//           one. 0-17 are the routes 29-46 of the first census (a var and two
//           flags), 18 and up gSaveBlock2Ptr->pokedex.censusPrizes. A new area
//           takes the next free id, wherever its row goes.
//   maps    every map of the area; it is complete with the species of all.
//
// Which region: Johto if the area can be reached before FLAG_IS_CHAMPION,
// Kanto otherwise. The species are never written here: they are read from
// gWildMonHeaders. tools/check_census_areas.py (CI) checks that every map with
// grass or water encounters is in one area, or left out on purpose.

#define CENSUS_JOHTO_AREAS(X) \
    X("Route 26",        XL, 18, MAP_ROUTE26_HNS) \
    X("Route 27",        XL, 19, MAP_ROUTE27_HNS) \
    X("Route 29",        XS,  0, MAP_ROUTE29_HNS) \
    X("Route 30",        XS,  1, MAP_ROUTE30_HNS) \
    X("Route 31",        XS,  2, MAP_ROUTE31_HNS) \
    X("Route 32",        XS,  3, MAP_ROUTE32_HNS) \
    X("Route 33",        S,   4, MAP_ROUTE33_HNS) \
    X("Route 34",        S,   5, MAP_ROUTE34_HNS) \
    X("Route 35",        S,   6, MAP_ROUTE35_HNS) \
    X("Route 36",        S,   7, MAP_ROUTE36_HNS) \
    X("Route 37",        M,   8, MAP_ROUTE37_HNS) \
    X("Route 38",        M,   9, MAP_ROUTE38_HNS) \
    X("Route 39",        M,  10, MAP_ROUTE39_HNS) \
    X("Route 40",        M,  11, MAP_ROUTE40_HNS) \
    X("Route 41",        L,  12, MAP_ROUTE41_HNS) \
    X("Route 42",        L,  13, MAP_ROUTE42_HNS) \
    X("Route 43",        L,  14, MAP_ROUTE43_HNS) \
    X("Route 44",        L,  15, MAP_ROUTE44_HNS) \
    X("Route 45",        XL, 16, MAP_ROUTE45_HNS) \
    X("Route 46",        XL, 17, MAP_ROUTE46_HNS) \
    X("Route 47",        L,  20, MAP_ROUTE47_HNS) \
    X("Route 48",        L,  21, MAP_ROUTE48_HNS) \
    X("New Bark Town",   M,  22, MAP_NEW_BARK_TOWN_HNS) \
    X("Cherrygrove City", M, 23, MAP_CHERRYGROVE_CITY_HNS) \
    X("Violet City",     M,  24, MAP_VIOLET_CITY_HNS) \
    X("Ecruteak City",   M,  25, MAP_ECRUTEAK_CITY_HNS) \
    X("Olivine City",    M,  26, MAP_OLIVINE_CITY_HNS, MAP_OLIVINE_CITY_PORT_OUTSIDE_HNS) \
    X("Cianwood City",   M,  27, MAP_CIANWOOD_CITY_HNS) \
    X("Blackthorn City", M,  28, MAP_BLACKTHORN_CITY_HNS) \
    X("Sprout Tower",    XS, 29, MAP_SPROUT_TOWER_2F_HNS, MAP_SPROUT_TOWER_3F_HNS) \
    X("Ruins of Alph",   XS, 30, MAP_RUINS_OF_ALPH_OUTSIDE_HNS, MAP_RUINS_OF_ALPH_B1F_HNS) \
    X("Union Cave",      S,  31, MAP_UNION_CAVE_1F_HNS, MAP_UNION_CAVE_B1F_HNS, MAP_UNION_CAVE_B2F_HNS) \
    X("Slowpoke Well",   S,  32, MAP_SLOWPOKE_WELL_B1F_HNS, MAP_SLOWPOKE_WELL_B2F_HNS) \
    X("Ilex Forest",     S,  33, MAP_ILEX_FOREST_HNS) \
    X("National Park",   S,  34, MAP_NATIONAL_PARK_NORMAL_HNS) \
    X("Burned Tower",    S,  35, MAP_BURNED_TOWER_1F_HNS, MAP_BURNED_TOWER_B1F_HNS) \
    X("Dark Cave",       M,  36, MAP_DARK_CAVE_SOUTH_SIDE_HNS, MAP_DARK_CAVE_NORTH_SIDE_HNS) \
    X("Lake of Rage",    M,  37, MAP_LAKE_OF_RAGE_HNS) \
    X("Rocket Hideout",  M,  38, MAP_ROCKET_HIDEOUT_B1F_HNS) \
    X("Mt. Mortar",      L,  39, MAP_MT_MORTAR_1F_SOUTH_HNS, MAP_MT_MORTAR_1F_NORTH_HNS, MAP_MT_MORTAR_B1F_HNS, MAP_MT_MORTAR_2F_HNS) \
    X("Whirl Islands",   L,  40, MAP_WHIRL_ISLANDS_1F_HNS, MAP_WHIRL_ISLANDS_B1F_HNS, MAP_WHIRL_ISLANDS_B1F_INNER_HNS, MAP_WHIRL_ISLANDS_B2F_HNS, MAP_WHIRL_ISLANDS_B3F_HNS, MAP_WHIRL_ISLANDS_DESCENT_HNS) \
    X("Cliff Cave",      L,  41, MAP_CLIFF_EDGE_GATE_HNS, MAP_CLIFF_EDGE_CAVE_HNS) \
    X("Safari Zone",     L,  42, MAP_SAFARI_ZONE_TOP_LEFT_HNS, MAP_SAFARI_ZONE_TOP_MID_HNS, MAP_SAFARI_ZONE_TOP_RIGHT_HNS, MAP_SAFARI_ZONE_LOW_LEFT_HNS, MAP_SAFARI_ZONE_LOW_MID_HNS, MAP_SAFARI_ZONE_LOW_RIGHT_HNS) \
    X("Ice Path",        L,  43, MAP_ICE_PATH_1F_HNS, MAP_ICE_PATH_B1F_HNS, MAP_ICE_PATH_B2F_HNS, MAP_ICE_PATH_B3F_HNS, MAP_ICE_PATH_B4F_HNS) \
    X("Dragon's Den",    L,  44, MAP_DRAGONS_DEN_CAVERN_HNS) \
    X("Tohjo Falls",     L,  45, MAP_TOHJO_FALLS_CAVERN_HNS) \
    X("Tin Tower",       XL, 46, MAP_TIN_TOWER_3F_HNS, MAP_TIN_TOWER_4F_HNS, MAP_TIN_TOWER_5F_HNS, MAP_TIN_TOWER_6F_HNS, MAP_TIN_TOWER_7F_HNS, MAP_TIN_TOWER_8F_HNS, MAP_TIN_TOWER_9F_HNS) \
    X("Victory Road",    XL, 47, MAP_VICTORY_ROAD_KANTO_1F_HNS, MAP_VICTORY_ROAD_KANTO_B1F_HNS, MAP_VICTORY_ROAD_KANTO_B2F_HNS)

#define CENSUS_KANTO_AREAS(X) \
    X("Route 1",         XS, 48, MAP_ROUTE1_HNS) \
    X("Route 2",         XS, 49, MAP_ROUTE2_HNS) \
    X("Route 3",         XS, 50, MAP_ROUTE3_HNS) \
    X("Route 4",         XS, 51, MAP_ROUTE4_HNS) \
    X("Route 5",         XS, 52, MAP_ROUTE5_HNS) \
    X("Route 6",         XS, 53, MAP_ROUTE6_HNS) \
    X("Route 7",         XS, 54, MAP_ROUTE7_HNS) \
    X("Route 8",         XS, 55, MAP_ROUTE8_HNS) \
    X("Route 9",         S,  56, MAP_ROUTE9_HNS) \
    X("Route 10",        S,  57, MAP_ROUTE10_HNS) \
    X("Route 11",        S,  58, MAP_ROUTE11_HNS) \
    X("Route 12",        S,  59, MAP_ROUTE12_HNS) \
    X("Route 13",        S,  60, MAP_ROUTE13_HNS) \
    X("Route 14",        S,  61, MAP_ROUTE14_HNS) \
    X("Route 15",        S,  62, MAP_ROUTE15_HNS) \
    X("Route 16",        S,  63, MAP_ROUTE16_HNS) \
    X("Route 17",        M,  64, MAP_ROUTE17_HNS) \
    X("Route 18",        M,  65, MAP_ROUTE18_HNS) \
    X("Route 19",        M,  66, MAP_ROUTE19_HNS) \
    X("Route 20",        M,  67, MAP_ROUTE20_HNS) \
    X("Route 21",        M,  68, MAP_ROUTE21_HNS) \
    X("Route 22",        M,  69, MAP_ROUTE22_HNS) \
    X("Route 24",        M,  70, MAP_ROUTE24_HNS) \
    X("Route 25",        M,  71, MAP_ROUTE25_HNS) \
    X("Route 28",        L,  72, MAP_ROUTE28_HNS) \
    X("Viridian City",   L,  73, MAP_VIRIDIAN_CITY_HNS) \
    X("Cerulean City",   L,  74, MAP_CERULEAN_CITY_HNS) \
    X("Vermilion City",  L,  75, MAP_VERMILION_CITY_HNS, MAP_VERMILION_CITY_PORT_OUTSIDE_HNS) \
    X("Celadon City",    L,  76, MAP_CELADON_CITY_HNS) \
    X("Fuchsia City",    L,  77, MAP_FUCHSIA_CITY_HNS) \
    X("Cinnabar Island", L,  78, MAP_CINNABAR_ISLAND_HNS) \
    X("Viridian Forest", L,  79, MAP_VIRIDIAN_FOREST_HNS) \
    X("Mt. Moon",        XL, 80, MAP_MT_MOON_CAVE_HNS) \
    X("Rock Tunnel",     XL, 81, MAP_ROCK_TUNNEL_1F_HNS, MAP_ROCK_TUNNEL_B1F_HNS) \
    X("Diglett's Cave",  XL, 82, MAP_DIGLETTS_CAVE_TUNNEL_HNS) \
    X("Seafoam Islands", XL, 83, MAP_SEAFOAM_ISLANDS_1F_HNS, MAP_SEAFOAM_ISLANDS_B1F_HNS) \
    X("Safari Zone",     XL, 84, MAP_FUCHSIA_CITY_SAFARI_ZONE_BEACH_HNS, MAP_FUCHSIA_CITY_SAFARI_ZONE_BRUSH_HNS, MAP_FUCHSIA_CITY_SAFARI_ZONE_CAVE_HNS, MAP_FUCHSIA_CITY_SAFARI_ZONE_MOUNTAIN_HNS) \
    X("Cerulean Cave",   XL, 85, MAP_CERULEAN_CAVE_1F_HNS, MAP_CERULEAN_CAVE_B1F_HNS, MAP_CERULEAN_CAVE_B2F_HNS) \
    X("Mt. Silver",      XL, 86, MAP_MT_SILVER_OUTSIDE_HNS, MAP_MT_SILVER_1F_WATERFALL_ROOM_HNS, MAP_MT_SILVER_1F_ITEM_ROOM_HNS, MAP_MT_SILVER_1F_MOLTRES_ROOM_HNS, MAP_MT_SILVER_MOUNTAIN_SIDE_HNS, MAP_MT_SILVER_2F_HNS, MAP_MT_SILVER_SNOW_HNS, MAP_MT_SILVER_3F_HNS)

#define CENSUS_COUNT_AREA(...) + 1
#define CENSUS_JOHTO_COUNT (0 CENSUS_JOHTO_AREAS(CENSUS_COUNT_AREA))
#define CENSUS_KANTO_COUNT (0 CENSUS_KANTO_AREAS(CENSUS_COUNT_AREA))
#define CENSUS_AREA_COUNT  (CENSUS_JOHTO_COUNT + CENSUS_KANTO_COUNT)

#endif // GUARD_DATA_CENSUS_AREAS_H
