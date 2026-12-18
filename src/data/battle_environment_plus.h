// Plus battle backgrounds: full-scene 240x112 art by CDRX73, shared as
// "Usable Battle background" on r/PokemonROMhacks, free to use for everyone.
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
static const u32 sPlusBgTiles_CaveStream[] = INCBIN_U32("graphics/battle_environment/plus/cave_stream/tiles.4bpp.smol");
static const u32 sPlusBgTilemap_CaveStream[] = INCBIN_U32("graphics/battle_environment/plus/cave_stream/map.bin.smolTM");
static const u16 sPlusBgPalette_CaveStream[] = INCBIN_U16("graphics/battle_environment/plus/cave_stream/palette.gbapal");
// CAVE NIGHT in the pack is CAVE with its 8 colors swapped one for one: same tiles.
static const u16 sPlusBgPalette_CaveGray[] = INCBIN_U16("graphics/battle_environment/plus/cave/palette_gray.gbapal");

// The scenes have no platforms of their own, so nothing slides in over them.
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
#define PLUS_SCENE_PAL(Name, Pal) { sPlusBgTiles_##Name, sPlusBgTilemap_##Name, sPlusBgPalette_##Pal }

// Only consulted when "New backgrounds" is on; environments missing here keep
// the HnS modern art (buildings, stadiums, Elite Four, volcano, sky...).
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
    [BATTLE_ENVIRONMENT_GRAY_CAVE]       = {{ PLUS_SCENE_PAL(Cave, CaveGray) }},
    [BATTLE_ENVIRONMENT_GRAY_CAVE_WATER] = {{ PLUS_SCENE(CaveStream) }},
    [BATTLE_ENVIRONMENT_ROCK_SNOW]       = {{ PLUS_SCENE(SnowDay), {0}, PLUS_SCENE(SnowNight) }},
    [BATTLE_ENVIRONMENT_MOUNTAIN_SNOW]   = {{ PLUS_SCENE(SnowDay), {0}, PLUS_SCENE(SnowNight) }},
};

#undef PLUS_SCENE
#undef PLUS_SCENE_PAL
