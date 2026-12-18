// Plus battle backgrounds: full-scene 240x112 art by CDRX73, shared as
// "Usable Battle background" on r/PokemonROMhacks, free to use for everyone,
// with the platforms of PurrfectDoodle's backgrounds (Team Aqua's Asset Repo)
// pasted in and relit to each scene's sunset or night (tools/battle_bg).
// Gyms, Elite Four, Champion and Battle Tower: the gym of the CFRU folder of
// the same repo (Complete-Fire-Red-Upgrade team), retinted per room.
// Converted with a tile-aware quantizer to 3 palettes of 15 colors (BG pal
// 2-4, the slots the environment palette always used) and a 64x32 tilemap
// whose off-screen part mirrors the image, for animations that scroll BG3.
// Most night versions redraw pixels (stars, aurora, fireflies), so each time
// of day carries its own tiles and tilemap, not only a palette.

static const u32 sPlusBgTiles_GrassDay[] = INCBIN_U32("graphics/battle_environment/plus/grass_day/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_GrassDay[] = INCBIN_U32("graphics/battle_environment/plus/grass_day/map.bin.smolTM");
static const u16 sPlusBgPalette_GrassDay[] = INCBIN_U16("graphics/battle_environment/plus/grass_day/palette.gbapal");
static const u32 sPlusBgTiles_GrassNight[] = INCBIN_U32("graphics/battle_environment/plus/grass_night/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_GrassNight[] = INCBIN_U32("graphics/battle_environment/plus/grass_night/map.bin.smolTM");
static const u16 sPlusBgPalette_GrassNight[] = INCBIN_U16("graphics/battle_environment/plus/grass_night/palette.gbapal");
static const u32 sPlusBgTiles_BeachDay[] = INCBIN_U32("graphics/battle_environment/plus/beach_day/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_BeachDay[] = INCBIN_U32("graphics/battle_environment/plus/beach_day/map.bin.smolTM");
static const u16 sPlusBgPalette_BeachDay[] = INCBIN_U16("graphics/battle_environment/plus/beach_day/palette.gbapal");
static const u32 sPlusBgTiles_BeachTwilight[] = INCBIN_U32("graphics/battle_environment/plus/beach_twilight/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_BeachTwilight[] = INCBIN_U32("graphics/battle_environment/plus/beach_twilight/map.bin.smolTM");
static const u16 sPlusBgPalette_BeachTwilight[] = INCBIN_U16("graphics/battle_environment/plus/beach_twilight/palette.gbapal");
static const u32 sPlusBgTiles_BeachNight[] = INCBIN_U32("graphics/battle_environment/plus/beach_night/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_BeachNight[] = INCBIN_U32("graphics/battle_environment/plus/beach_night/map.bin.smolTM");
static const u16 sPlusBgPalette_BeachNight[] = INCBIN_U16("graphics/battle_environment/plus/beach_night/palette.gbapal");
static const u32 sPlusBgTiles_OceanDay[] = INCBIN_U32("graphics/battle_environment/plus/ocean_day/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_OceanDay[] = INCBIN_U32("graphics/battle_environment/plus/ocean_day/map.bin.smolTM");
static const u16 sPlusBgPalette_OceanDay[] = INCBIN_U16("graphics/battle_environment/plus/ocean_day/palette.gbapal");
static const u32 sPlusBgTiles_OceanNight[] = INCBIN_U32("graphics/battle_environment/plus/ocean_night/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_OceanNight[] = INCBIN_U32("graphics/battle_environment/plus/ocean_night/map.bin.smolTM");
static const u16 sPlusBgPalette_OceanNight[] = INCBIN_U16("graphics/battle_environment/plus/ocean_night/palette.gbapal");
static const u32 sPlusBgTiles_LakeDay[] = INCBIN_U32("graphics/battle_environment/plus/lake_day/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_LakeDay[] = INCBIN_U32("graphics/battle_environment/plus/lake_day/map.bin.smolTM");
static const u16 sPlusBgPalette_LakeDay[] = INCBIN_U16("graphics/battle_environment/plus/lake_day/palette.gbapal");
static const u32 sPlusBgTiles_LakeNight[] = INCBIN_U32("graphics/battle_environment/plus/lake_night/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_LakeNight[] = INCBIN_U32("graphics/battle_environment/plus/lake_night/map.bin.smolTM");
static const u16 sPlusBgPalette_LakeNight[] = INCBIN_U16("graphics/battle_environment/plus/lake_night/palette.gbapal");
static const u32 sPlusBgTiles_MountainDay[] = INCBIN_U32("graphics/battle_environment/plus/mountain_day/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_MountainDay[] = INCBIN_U32("graphics/battle_environment/plus/mountain_day/map.bin.smolTM");
static const u16 sPlusBgPalette_MountainDay[] = INCBIN_U16("graphics/battle_environment/plus/mountain_day/palette.gbapal");
static const u32 sPlusBgTiles_MountainGray[] = INCBIN_U32("graphics/battle_environment/plus/mountain_gray/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_MountainGray[] = INCBIN_U32("graphics/battle_environment/plus/mountain_gray/map.bin.smolTM");
static const u16 sPlusBgPalette_MountainGray[] = INCBIN_U16("graphics/battle_environment/plus/mountain_gray/palette.gbapal");
static const u32 sPlusBgTiles_MountainNight[] = INCBIN_U32("graphics/battle_environment/plus/mountain_night/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_MountainNight[] = INCBIN_U32("graphics/battle_environment/plus/mountain_night/map.bin.smolTM");
static const u16 sPlusBgPalette_MountainNight[] = INCBIN_U16("graphics/battle_environment/plus/mountain_night/palette.gbapal");
static const u32 sPlusBgTiles_PathDay[] = INCBIN_U32("graphics/battle_environment/plus/path_day/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_PathDay[] = INCBIN_U32("graphics/battle_environment/plus/path_day/map.bin.smolTM");
static const u16 sPlusBgPalette_PathDay[] = INCBIN_U16("graphics/battle_environment/plus/path_day/palette.gbapal");
static const u32 sPlusBgTiles_PathTwilight[] = INCBIN_U32("graphics/battle_environment/plus/path_twilight/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_PathTwilight[] = INCBIN_U32("graphics/battle_environment/plus/path_twilight/map.bin.smolTM");
static const u16 sPlusBgPalette_PathTwilight[] = INCBIN_U16("graphics/battle_environment/plus/path_twilight/palette.gbapal");
static const u32 sPlusBgTiles_PathNight[] = INCBIN_U32("graphics/battle_environment/plus/path_night/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_PathNight[] = INCBIN_U32("graphics/battle_environment/plus/path_night/map.bin.smolTM");
static const u16 sPlusBgPalette_PathNight[] = INCBIN_U16("graphics/battle_environment/plus/path_night/palette.gbapal");
static const u32 sPlusBgTiles_SnowDay[] = INCBIN_U32("graphics/battle_environment/plus/snow_day/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_SnowDay[] = INCBIN_U32("graphics/battle_environment/plus/snow_day/map.bin.smolTM");
static const u16 sPlusBgPalette_SnowDay[] = INCBIN_U16("graphics/battle_environment/plus/snow_day/palette.gbapal");
static const u32 sPlusBgTiles_SnowNight[] = INCBIN_U32("graphics/battle_environment/plus/snow_night/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_SnowNight[] = INCBIN_U32("graphics/battle_environment/plus/snow_night/map.bin.smolTM");
static const u16 sPlusBgPalette_SnowNight[] = INCBIN_U16("graphics/battle_environment/plus/snow_night/palette.gbapal");
static const u32 sPlusBgTiles_Underwater[] = INCBIN_U32("graphics/battle_environment/plus/underwater/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_Underwater[] = INCBIN_U32("graphics/battle_environment/plus/underwater/map.bin.smolTM");
static const u16 sPlusBgPalette_Underwater[] = INCBIN_U16("graphics/battle_environment/plus/underwater/palette.gbapal");
static const u32 sPlusBgTiles_Cave[] = INCBIN_U32("graphics/battle_environment/plus/cave/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_Cave[] = INCBIN_U32("graphics/battle_environment/plus/cave/map.bin.smolTM");
static const u16 sPlusBgPalette_Cave[] = INCBIN_U16("graphics/battle_environment/plus/cave/palette.gbapal");
static const u32 sPlusBgTiles_CaveGray[] = INCBIN_U32("graphics/battle_environment/plus/cave_gray/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_CaveGray[] = INCBIN_U32("graphics/battle_environment/plus/cave_gray/map.bin.smolTM");
static const u16 sPlusBgPalette_CaveGray[] = INCBIN_U16("graphics/battle_environment/plus/cave_gray/palette.gbapal");
static const u32 sPlusBgTiles_CaveStream[] = INCBIN_U32("graphics/battle_environment/plus/cave_stream/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_CaveStream[] = INCBIN_U32("graphics/battle_environment/plus/cave_stream/map.bin.smolTM");
static const u16 sPlusBgPalette_CaveStream[] = INCBIN_U16("graphics/battle_environment/plus/cave_stream/palette.gbapal");
// Not in the pack: recolored from its caves (tools/battle_bg/recolor.py), the
// volcano and ice ones toward the HnS backgrounds they replace.
static const u32 sPlusBgTiles_CaveStreamBrown[] = INCBIN_U32("graphics/battle_environment/plus/cave_stream_brown/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_CaveStreamBrown[] = INCBIN_U32("graphics/battle_environment/plus/cave_stream_brown/map.bin.smolTM");
static const u16 sPlusBgPalette_CaveStreamBrown[] = INCBIN_U16("graphics/battle_environment/plus/cave_stream_brown/palette.gbapal");
static const u32 sPlusBgTiles_CaveVolcano[] = INCBIN_U32("graphics/battle_environment/plus/cave_volcano/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_CaveVolcano[] = INCBIN_U32("graphics/battle_environment/plus/cave_volcano/map.bin.smolTM");
static const u16 sPlusBgPalette_CaveVolcano[] = INCBIN_U16("graphics/battle_environment/plus/cave_volcano/palette.gbapal");
static const u32 sPlusBgTiles_CaveIce[] = INCBIN_U32("graphics/battle_environment/plus/cave_ice/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_CaveIce[] = INCBIN_U32("graphics/battle_environment/plus/cave_ice/map.bin.smolTM");
static const u16 sPlusBgPalette_CaveIce[] = INCBIN_U16("graphics/battle_environment/plus/cave_ice/palette.gbapal");
// CFRU's gym (Team Aqua's Asset Repo, "Battle Backgrounds/CFRU"), with its own platforms.
static const u32 sPlusBgTiles_Gym[] = INCBIN_U32("graphics/battle_environment/plus/gym/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_Gym[] = INCBIN_U32("graphics/battle_environment/plus/gym/map.bin.smolTM");
static const u16 sPlusBgPalette_Gym[] = INCBIN_U16("graphics/battle_environment/plus/gym/palette.gbapal");
// The gym retinted to each HnS Elite Four, Champion and Battle Tower accent (retint.py).
static const u32 sPlusBgTiles_GymWill[] = INCBIN_U32("graphics/battle_environment/plus/gym_will/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_GymWill[] = INCBIN_U32("graphics/battle_environment/plus/gym_will/map.bin.smolTM");
static const u16 sPlusBgPalette_GymWill[] = INCBIN_U16("graphics/battle_environment/plus/gym_will/palette.gbapal");
static const u32 sPlusBgTiles_GymKoga[] = INCBIN_U32("graphics/battle_environment/plus/gym_koga/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_GymKoga[] = INCBIN_U32("graphics/battle_environment/plus/gym_koga/map.bin.smolTM");
static const u16 sPlusBgPalette_GymKoga[] = INCBIN_U16("graphics/battle_environment/plus/gym_koga/palette.gbapal");
static const u32 sPlusBgTiles_GymBruno[] = INCBIN_U32("graphics/battle_environment/plus/gym_bruno/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_GymBruno[] = INCBIN_U32("graphics/battle_environment/plus/gym_bruno/map.bin.smolTM");
static const u16 sPlusBgPalette_GymBruno[] = INCBIN_U16("graphics/battle_environment/plus/gym_bruno/palette.gbapal");
static const u32 sPlusBgTiles_GymKaren[] = INCBIN_U32("graphics/battle_environment/plus/gym_karen/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_GymKaren[] = INCBIN_U32("graphics/battle_environment/plus/gym_karen/map.bin.smolTM");
static const u16 sPlusBgPalette_GymKaren[] = INCBIN_U16("graphics/battle_environment/plus/gym_karen/palette.gbapal");
static const u32 sPlusBgTiles_GymLance[] = INCBIN_U32("graphics/battle_environment/plus/gym_lance/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_GymLance[] = INCBIN_U32("graphics/battle_environment/plus/gym_lance/map.bin.smolTM");
static const u16 sPlusBgPalette_GymLance[] = INCBIN_U16("graphics/battle_environment/plus/gym_lance/palette.gbapal");
static const u32 sPlusBgTiles_GymFrontier[] = INCBIN_U32("graphics/battle_environment/plus/gym_frontier/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_GymFrontier[] = INCBIN_U32("graphics/battle_environment/plus/gym_frontier/map.bin.smolTM");
static const u16 sPlusBgPalette_GymFrontier[] = INCBIN_U16("graphics/battle_environment/plus/gym_frontier/palette.gbapal");

// The platforms are part of the scene in BG3, so nothing slides in over them.
static const u32 sPlusBgEntryTiles_Blank[] = INCBIN_U32("graphics/battle_environment/plus/blank_entry/anim_tiles.4bpp.smol");
static const u32 sPlusBgEntryTilemap_Blank[] = INCBIN_U32("graphics/battle_environment/plus/blank_entry/anim_map.bin.smolTM");

struct PlusBattleScene
{
    const u32 *tileset;
    const u32 *tilemap;
    const u16 *palette;
};

// Indexed by BATTLE_TERRAIN_TIME_*; an empty twilight or night slot falls back to day.
struct PlusBattleGfx
{
    struct PlusBattleScene scene[3];
};

#define PLUS_SCENE(Name) { sPlusBgTiles_##Name, sPlusBgTilemap_##Name, sPlusBgPalette_##Name }

// Only consulted when "New backgrounds" is on; environments missing here keep
// the HnS modern art (buildings, sky...).
static const struct PlusBattleGfx sPlusBattleGfx[BATTLE_ENVIRONMENT_COUNT] =
{
    [BATTLE_ENVIRONMENT_GRASS]           = {{ PLUS_SCENE(GrassDay), {0}, PLUS_SCENE(GrassNight) }},
    [BATTLE_ENVIRONMENT_LONG_GRASS]      = {{ PLUS_SCENE(GrassDay), {0}, PLUS_SCENE(GrassNight) }},
    [BATTLE_ENVIRONMENT_SAND]            = {{ PLUS_SCENE(BeachDay), PLUS_SCENE(BeachTwilight), PLUS_SCENE(BeachNight) }},
    [BATTLE_ENVIRONMENT_UNDERWATER]      = {{ PLUS_SCENE(Underwater) }},
    [BATTLE_ENVIRONMENT_WATER]           = {{ PLUS_SCENE(OceanDay), {0}, PLUS_SCENE(OceanNight) }},
    [BATTLE_ENVIRONMENT_POND]            = {{ PLUS_SCENE(LakeDay), {0}, PLUS_SCENE(LakeNight) }},
    [BATTLE_ENVIRONMENT_MOUNTAIN]        = {{ PLUS_SCENE(MountainDay), {0}, PLUS_SCENE(MountainNight) }},
    [BATTLE_ENVIRONMENT_PLAIN]           = {{ PLUS_SCENE(PathDay), PLUS_SCENE(PathTwilight), PLUS_SCENE(PathNight) }},
    [BATTLE_ENVIRONMENT_CAVE]            = {{ PLUS_SCENE(Cave) }},
    [BATTLE_ENVIRONMENT_GRAY_CAVE]       = {{ PLUS_SCENE(CaveGray) }},
    [BATTLE_ENVIRONMENT_GRAY_CAVE_WATER] = {{ PLUS_SCENE(CaveStream) }},
    [BATTLE_ENVIRONMENT_CAVE_WATER]      = {{ PLUS_SCENE(CaveStreamBrown) }},
    [BATTLE_ENVIRONMENT_VOLCANO_CAVE]    = {{ PLUS_SCENE(CaveVolcano) }},
    [BATTLE_ENVIRONMENT_SNOW_CAVE]       = {{ PLUS_SCENE(CaveIce) }},
    [BATTLE_ENVIRONMENT_GYM]             = {{ PLUS_SCENE(Gym) }},
    [BATTLE_ENVIRONMENT_LEADER]          = {{ PLUS_SCENE(Gym) }},
    [BATTLE_ENVIRONMENT_WILL_HNS]        = {{ PLUS_SCENE(GymWill) }},
    [BATTLE_ENVIRONMENT_KOGA_HNS]        = {{ PLUS_SCENE(GymKoga) }},
    [BATTLE_ENVIRONMENT_BRUNO_HNS]       = {{ PLUS_SCENE(GymBruno) }},
    [BATTLE_ENVIRONMENT_KAREN_HNS]       = {{ PLUS_SCENE(GymKaren) }},
    [BATTLE_ENVIRONMENT_CHAMPION]        = {{ PLUS_SCENE(GymLance) }},
    [BATTLE_ENVIRONMENT_FRONTIER]        = {{ PLUS_SCENE(GymFrontier) }},
    [BATTLE_ENVIRONMENT_ROCK_SNOW]       = {{ PLUS_SCENE(SnowDay), {0}, PLUS_SCENE(SnowNight) }},
    [BATTLE_ENVIRONMENT_MOUNTAIN_SNOW]   = {{ PLUS_SCENE(SnowDay), {0}, PLUS_SCENE(SnowNight) }},
};

// Kanto's mountain routes have mauve-gray rock, not Johto's brown:
// sampled RGB(189,148,139) on Route 9 against RGB(192,168,120) on Route 45.
static const struct PlusBattleGfx sPlusBattleGfxGrayMountain =
    {{ PLUS_SCENE(MountainGray), {0}, PLUS_SCENE(MountainNight) }};

static const u16 sPlusGrayMountainMaps[] =
{
    MAP_ROUTE3_HNS,
    MAP_ROUTE4_HNS,
    MAP_ROUTE9_HNS,
    MAP_ROUTE10_HNS,
};

// HnS gyms whose trainers would otherwise fight in a plain building. Blackthorn
// and the Seafoam Islands gym are VOLCANO_CAVE on purpose and stay so.
static const u16 sPlusGymMaps[] =
{
    MAP_AZALEA_TOWN_GYM_HNS,
    MAP_CELADON_CITY_GYM_HNS,
    MAP_CERULEAN_CITY_GYM_HNS,
    MAP_CIANWOOD_GYM_HNS,
    MAP_ECRUTEAK_CITY_GYM_HNS,
    MAP_FUCHSIA_CITY_GYM_HNS,
    MAP_GOLDENROD_CITY_GYM_HNS,
    MAP_MAHOGANY_TOWN_GYM_HNS,
    MAP_OLIVINE_CITY_GYM_HNS,
    MAP_PEWTER_CITY_GYM_HNS,
    MAP_SAFFRON_CITY_GYM_HNS,
    MAP_VERMILION_CITY_GYM_HNS,
    MAP_VIOLET_CITY_GYM_HNS,
    MAP_VIRIDIAN_CITY_GYM_HNS,
};

#undef PLUS_SCENE
