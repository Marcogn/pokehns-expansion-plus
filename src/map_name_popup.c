#include "global.h"
#include "overworld_catch.h"
#include "battle_pyramid.h"
#include "bg.h"
#include "event_data.h"
#include "field_weather.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "international_string_util.h"
#include "main.h"
#include "menu.h"
#include "map_name_popup.h"
#include "palette.h"
#include "region_map.h"
#include "regions.h"
#include "rtc.h"
#include "start_menu.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "ui_kit.h"
#include "window.h"
#include "constants/battle_frontier.h"
#include "constants/layouts.h"
#include "constants/region_map_sections.h"
#include "constants/weather.h"
#include "config/general.h"
#include "config/overworld.h"

// enums
enum MapPopUp_Themes
{
    MAPPOPUP_THEME_WOOD,
    MAPPOPUP_THEME_MARBLE,
    MAPPOPUP_THEME_STONE,
    MAPPOPUP_THEME_BRICK,
    MAPPOPUP_THEME_UNDERWATER,
    MAPPOPUP_THEME_STONE2,
#if IS_HNS
    MAPPOPUP_THEME_CAVE_BROWN_HNS,
    MAPPOPUP_THEME_CAVE_GREY_HNS,
    MAPPOPUP_THEME_FALL_HNS,
    MAPPOPUP_THEME_WOODS_HNS,
    MAPPOPUP_THEME_CHERRY_HNS,
    MAPPOPUP_THEME_CITY_HNS,
    MAPPOPUP_THEME_CLIFF_HNS,
    MAPPOPUP_THEME_JOHTO_ROUTE_HNS,
    MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    MAPPOPUP_THEME_HISTORIC_HNS,
    MAPPOPUP_THEME_TOWN_HNS,
    MAPPOPUP_THEME_OCEAN_HNS,
#endif
};

enum MapPopUp_Themes_BW
{
    MAPPOPUP_THEME_BW_DEFAULT,
};

// static functions
static void Task_MapNamePopUpWindow(u8 taskId);
static void UpdateSecondaryPopUpWindow(u8 secondaryPopUpWindowId);
static void ShowMapNamePopUpWindow(void);
static void DrawPopupBars(void);
static void DrawSignTab(u32 windowId, const u8 *name);
static void DrawSignPart(u32 frame);

// EWRAM
EWRAM_DATA u8 gPopupTaskId = 0;

// .rodata
static const u8 sMapPopUp_Table[][960] =
{
    [MAPPOPUP_THEME_WOOD]       = INCGFX_U8("graphics/map_popup/wood.png", ".4bpp"),
    [MAPPOPUP_THEME_MARBLE]     = INCGFX_U8("graphics/map_popup/marble.png", ".4bpp"),
    [MAPPOPUP_THEME_STONE]      = INCGFX_U8("graphics/map_popup/stone.png", ".4bpp"),
    [MAPPOPUP_THEME_BRICK]      = INCGFX_U8("graphics/map_popup/brick.png", ".4bpp"),
    [MAPPOPUP_THEME_UNDERWATER] = INCGFX_U8("graphics/map_popup/underwater.png", ".4bpp"),
    [MAPPOPUP_THEME_STONE2]     = INCGFX_U8("graphics/map_popup/stone2.png", ".4bpp"),
#if IS_HNS
    [MAPPOPUP_THEME_CAVE_BROWN_HNS]  = INCBIN_U8("graphics/map_popup/cave_brown_hns.4bpp"),
    [MAPPOPUP_THEME_CAVE_GREY_HNS]   = INCBIN_U8("graphics/map_popup/cave_grey_hns.4bpp"),
    [MAPPOPUP_THEME_FALL_HNS]        = INCBIN_U8("graphics/map_popup/fall_hns.4bpp"),
    [MAPPOPUP_THEME_WOODS_HNS]       = INCBIN_U8("graphics/map_popup/woods_hns.4bpp"),
    [MAPPOPUP_THEME_CHERRY_HNS]      = INCBIN_U8("graphics/map_popup/cherry_hns.4bpp"),
    [MAPPOPUP_THEME_CITY_HNS]        = INCBIN_U8("graphics/map_popup/city_hns.4bpp"),
    [MAPPOPUP_THEME_CLIFF_HNS]       = INCBIN_U8("graphics/map_popup/cliff_hns.4bpp"),
    [MAPPOPUP_THEME_JOHTO_ROUTE_HNS] = INCBIN_U8("graphics/map_popup/johto_hns.4bpp"),
    [MAPPOPUP_THEME_KANTO_ROUTE_HNS] = INCBIN_U8("graphics/map_popup/kanto_hns.4bpp"),
    [MAPPOPUP_THEME_HISTORIC_HNS]    = INCBIN_U8("graphics/map_popup/historic_hns.4bpp"),
    [MAPPOPUP_THEME_TOWN_HNS]        = INCBIN_U8("graphics/map_popup/town_hns.4bpp"),
    [MAPPOPUP_THEME_OCEAN_HNS]       = INCBIN_U8("graphics/map_popup/ocean_hns.4bpp"),
#endif
};

static const u8 sMapPopUp_OutlineTable[][960] =
{
    [MAPPOPUP_THEME_WOOD]       = INCGFX_U8("graphics/map_popup/wood_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_MARBLE]     = INCGFX_U8("graphics/map_popup/marble_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_STONE]      = INCGFX_U8("graphics/map_popup/stone_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_BRICK]      = INCGFX_U8("graphics/map_popup/brick_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_UNDERWATER] = INCGFX_U8("graphics/map_popup/underwater_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_STONE2]     = INCGFX_U8("graphics/map_popup/stone2_outline.png", ".4bpp"),
#if IS_HNS
    [MAPPOPUP_THEME_CAVE_BROWN_HNS]  = INCBIN_U8("graphics/map_popup/cave_brown_outline_hns.4bpp"),
    [MAPPOPUP_THEME_CAVE_GREY_HNS]   = INCBIN_U8("graphics/map_popup/cave_grey_outline_hns.4bpp"),
    [MAPPOPUP_THEME_FALL_HNS]        = INCBIN_U8("graphics/map_popup/fall_outline_hns.4bpp"),
    [MAPPOPUP_THEME_WOODS_HNS]       = INCBIN_U8("graphics/map_popup/woods_outline_hns.4bpp"),
    [MAPPOPUP_THEME_CHERRY_HNS]      = INCBIN_U8("graphics/map_popup/cherry_outline_hns.4bpp"),
    [MAPPOPUP_THEME_CITY_HNS]        = INCBIN_U8("graphics/map_popup/city_outline_hns.4bpp"),
    [MAPPOPUP_THEME_CLIFF_HNS]       = INCBIN_U8("graphics/map_popup/cliff_outline_hns.4bpp"),
    [MAPPOPUP_THEME_JOHTO_ROUTE_HNS] = INCBIN_U8("graphics/map_popup/johto_outline_hns.4bpp"),
    [MAPPOPUP_THEME_KANTO_ROUTE_HNS] = INCBIN_U8("graphics/map_popup/kanto_outline_hns.4bpp"),
    [MAPPOPUP_THEME_HISTORIC_HNS]    = INCBIN_U8("graphics/map_popup/historic_outline_hns.4bpp"),
    [MAPPOPUP_THEME_TOWN_HNS]        = INCBIN_U8("graphics/map_popup/town_outline_hns.4bpp"),
    [MAPPOPUP_THEME_OCEAN_HNS]       = INCBIN_U8("graphics/map_popup/ocean_outline_hns.4bpp"),
#endif
};

static const u16 sMapPopUp_PaletteTable[][16] =
{
    [MAPPOPUP_THEME_WOOD]       = INCGFX_U16("graphics/map_popup/wood.png", ".gbapal"),
    [MAPPOPUP_THEME_MARBLE]     = INCGFX_U16("graphics/map_popup/marble_outline.png", ".gbapal"),
    [MAPPOPUP_THEME_STONE]      = INCGFX_U16("graphics/map_popup/stone_outline.png", ".gbapal"),
    [MAPPOPUP_THEME_BRICK]      = INCGFX_U16("graphics/map_popup/brick_outline.png", ".gbapal"),
    [MAPPOPUP_THEME_UNDERWATER] = INCGFX_U16("graphics/map_popup/underwater_outline.png", ".gbapal"),
    [MAPPOPUP_THEME_STONE2]     = INCGFX_U16("graphics/map_popup/stone2_outline.png", ".gbapal"),
#if IS_HNS
    [MAPPOPUP_THEME_CAVE_BROWN_HNS]  = INCBIN_U16("graphics/map_popup/cave_brown_outline_hns.gbapal"),
    [MAPPOPUP_THEME_CAVE_GREY_HNS]   = INCBIN_U16("graphics/map_popup/cave_grey_outline_hns.gbapal"),
    [MAPPOPUP_THEME_FALL_HNS]        = INCBIN_U16("graphics/map_popup/fall_outline_hns.gbapal"),
    [MAPPOPUP_THEME_WOODS_HNS]       = INCBIN_U16("graphics/map_popup/woods_hns.gbapal"),
    [MAPPOPUP_THEME_CHERRY_HNS]      = INCBIN_U16("graphics/map_popup/cherry_outline_hns.gbapal"),
    [MAPPOPUP_THEME_CITY_HNS]        = INCBIN_U16("graphics/map_popup/city_outline_hns.gbapal"),
    [MAPPOPUP_THEME_CLIFF_HNS]       = INCBIN_U16("graphics/map_popup/cliff_outline_hns.gbapal"),
    [MAPPOPUP_THEME_JOHTO_ROUTE_HNS] = INCBIN_U16("graphics/map_popup/johto_outline_hns.gbapal"),
    [MAPPOPUP_THEME_KANTO_ROUTE_HNS] = INCBIN_U16("graphics/map_popup/kanto_outline_hns.gbapal"),
    [MAPPOPUP_THEME_HISTORIC_HNS]    = INCBIN_U16("graphics/map_popup/historic_outline_hns.gbapal"),
    [MAPPOPUP_THEME_TOWN_HNS]        = INCBIN_U16("graphics/map_popup/town_outline_hns.gbapal"),
    [MAPPOPUP_THEME_OCEAN_HNS]       = INCBIN_U16("graphics/map_popup/ocean_outline_hns.gbapal"),
#endif
};

static const u16 sMapPopUp_Palette_Underwater[16] = INCGFX_U16("graphics/map_popup/underwater.pal", ".gbapal");

// -1 in the size excludes MAPSEC_NONE.
// The MAPSEC values for Kanto (between MAPSEC_DYNAMIC and MAPSEC_AQUA_HIDEOUT) are also excluded,
// and this is then handled by subtracting KANTO_MAPSEC_COUNT here and in LoadMapNamePopUpWindowBg.
#if IS_HNS
static const u8 sMapSectionToThemeId[MAPSEC_COUNT - 1] =
{
    // Shared / non-regional
    [MAPSEC_ABANDONED_SHIP] = MAPPOPUP_THEME_WOODS_HNS,
    [MAPSEC_BATTLE_FRONTIER] = MAPPOPUP_THEME_CITY_HNS,
    [MAPSEC_BIRTH_ISLAND] = MAPPOPUP_THEME_OCEAN_HNS,
    [MAPSEC_FARAWAY_ISLAND] = MAPPOPUP_THEME_OCEAN_HNS,
    [MAPSEC_LILYCOVE_CITY] = MAPPOPUP_THEME_CHERRY_HNS,
    [MAPSEC_SAFARI_ZONE] = MAPPOPUP_THEME_JOHTO_ROUTE_HNS,
    [MAPSEC_SOUTHERN_ISLAND] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_TRAINER_HILL] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_VICTORY_ROAD_HNS] = MAPPOPUP_THEME_CAVE_BROWN_HNS,
    // Kanto
    [MAPSEC_PALLET_TOWN] = MAPPOPUP_THEME_TOWN_HNS,
    [MAPSEC_VIRIDIAN_CITY] = MAPPOPUP_THEME_CITY_HNS,
    [MAPSEC_PEWTER_CITY] = MAPPOPUP_THEME_CITY_HNS,
    [MAPSEC_CERULEAN_CITY] = MAPPOPUP_THEME_CITY_HNS,
    [MAPSEC_LAVENDER_TOWN] = MAPPOPUP_THEME_HISTORIC_HNS,
    [MAPSEC_VERMILION_CITY] = MAPPOPUP_THEME_CITY_HNS,
    [MAPSEC_CELADON_CITY] = MAPPOPUP_THEME_CITY_HNS,
    [MAPSEC_FUCHSIA_CITY] = MAPPOPUP_THEME_CITY_HNS,
    [MAPSEC_CINNABAR_ISLAND] = MAPPOPUP_THEME_OCEAN_HNS,
    [MAPSEC_INDIGO_PLATEAU] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_SAFFRON_CITY] = MAPPOPUP_THEME_CITY_HNS,
    [MAPSEC_ROUTE_1] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_2] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_3] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_4] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_5] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_6] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_7] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_8] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_9] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_10] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_11] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_12] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_13] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_14] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_15] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_16] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_17] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_18] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_19] = MAPPOPUP_THEME_OCEAN_HNS,
    [MAPSEC_ROUTE_20] = MAPPOPUP_THEME_OCEAN_HNS,
    [MAPSEC_ROUTE_21] = MAPPOPUP_THEME_OCEAN_HNS,
    [MAPSEC_ROUTE_22] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_24] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_25] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_VIRIDIAN_FOREST] = MAPPOPUP_THEME_WOODS_HNS,
    [MAPSEC_MT_MOON] = MAPPOPUP_THEME_CAVE_BROWN_HNS,
    [MAPSEC_DIGLETTS_CAVE] = MAPPOPUP_THEME_CAVE_BROWN_HNS,
    [MAPSEC_ROCKET_HIDEOUT_HNS] = MAPPOPUP_THEME_CAVE_BROWN_HNS,
    [MAPSEC_ROCK_TUNNEL] = MAPPOPUP_THEME_CAVE_BROWN_HNS,
    [MAPSEC_SEAFOAM_ISLANDS] = MAPPOPUP_THEME_OCEAN_HNS,
    [MAPSEC_CERULEAN_CAVE] = MAPPOPUP_THEME_CAVE_BROWN_HNS,
    [MAPSEC_POWER_PLANT] = MAPPOPUP_THEME_CITY_HNS,
    // Johto
    [MAPSEC_NEW_BARK_TOWN] = MAPPOPUP_THEME_TOWN_HNS,
    [MAPSEC_CHERRYGROVE_CITY] = MAPPOPUP_THEME_CHERRY_HNS,
    [MAPSEC_VIOLET_CITY] = MAPPOPUP_THEME_HISTORIC_HNS,
    [MAPSEC_AZALEA_TOWN] = MAPPOPUP_THEME_TOWN_HNS,
    [MAPSEC_GOLDENROD_CITY] = MAPPOPUP_THEME_CITY_HNS,
    [MAPSEC_ECRUTEAK_CITY] = MAPPOPUP_THEME_HISTORIC_HNS,
    [MAPSEC_OLIVINE_CITY] = MAPPOPUP_THEME_CITY_HNS,
    [MAPSEC_CIANWOOD_CITY] = MAPPOPUP_THEME_TOWN_HNS,
    [MAPSEC_MAHOGANY_TOWN] = MAPPOPUP_THEME_TOWN_HNS,
    [MAPSEC_BLACKTHORN_CITY] = MAPPOPUP_THEME_HISTORIC_HNS,
    [MAPSEC_ROUTE_26] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_27] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_28] = MAPPOPUP_THEME_KANTO_ROUTE_HNS,
    [MAPSEC_ROUTE_29] = MAPPOPUP_THEME_JOHTO_ROUTE_HNS,
    [MAPSEC_ROUTE_30] = MAPPOPUP_THEME_CHERRY_HNS,
    [MAPSEC_ROUTE_31] = MAPPOPUP_THEME_CHERRY_HNS,
    [MAPSEC_ROUTE_32] = MAPPOPUP_THEME_CLIFF_HNS,
    [MAPSEC_ROUTE_33] = MAPPOPUP_THEME_CLIFF_HNS,
    [MAPSEC_ROUTE_34] = MAPPOPUP_THEME_JOHTO_ROUTE_HNS,
    [MAPSEC_ROUTE_35] = MAPPOPUP_THEME_JOHTO_ROUTE_HNS,
    [MAPSEC_ROUTE_36] = MAPPOPUP_THEME_JOHTO_ROUTE_HNS,
    [MAPSEC_ROUTE_37] = MAPPOPUP_THEME_FALL_HNS,
    [MAPSEC_ROUTE_38] = MAPPOPUP_THEME_FALL_HNS,
    [MAPSEC_ROUTE_39] = MAPPOPUP_THEME_FALL_HNS,
    [MAPSEC_ROUTE_40] = MAPPOPUP_THEME_OCEAN_HNS,
    [MAPSEC_ROUTE_41] = MAPPOPUP_THEME_OCEAN_HNS,
    [MAPSEC_ROUTE_42] = MAPPOPUP_THEME_JOHTO_ROUTE_HNS,
    [MAPSEC_ROUTE_43] = MAPPOPUP_THEME_CLIFF_HNS,
    [MAPSEC_ROUTE_44] = MAPPOPUP_THEME_JOHTO_ROUTE_HNS,
    [MAPSEC_ROUTE_45] = MAPPOPUP_THEME_CLIFF_HNS,
    [MAPSEC_ROUTE_46] = MAPPOPUP_THEME_JOHTO_ROUTE_HNS,
    [MAPSEC_ROUTE_47] = MAPPOPUP_THEME_CLIFF_HNS,
    [MAPSEC_ROUTE_48] = MAPPOPUP_THEME_CLIFF_HNS,
    [MAPSEC_BURNED_TOWER] = MAPPOPUP_THEME_HISTORIC_HNS,
    [MAPSEC_CLIFF_CAVE] = MAPPOPUP_THEME_CAVE_BROWN_HNS,
    [MAPSEC_DARK_CAVE] = MAPPOPUP_THEME_CAVE_GREY_HNS,
    [MAPSEC_DRAGONS_DEN] = MAPPOPUP_THEME_HISTORIC_HNS,
    [MAPSEC_EMBEDDED_TOWER] = MAPPOPUP_THEME_HISTORIC_HNS,
    [MAPSEC_ICE_PATH] = MAPPOPUP_THEME_CAVE_GREY_HNS,
    [MAPSEC_ILEX_FOREST] = MAPPOPUP_THEME_WOODS_HNS,
    [MAPSEC_LAKE_OF_RAGE] = MAPPOPUP_THEME_CLIFF_HNS,
    [MAPSEC_MT_MORTAR] = MAPPOPUP_THEME_CAVE_GREY_HNS,
    [MAPSEC_MT_SILVER] = MAPPOPUP_THEME_CAVE_BROWN_HNS,
    [MAPSEC_NATIONAL_PARK] = MAPPOPUP_THEME_JOHTO_ROUTE_HNS,
    [MAPSEC_OLIVINE_LIGHTHOUSE] = MAPPOPUP_THEME_CITY_HNS,
    [MAPSEC_RUINS_OF_ALPH] = MAPPOPUP_THEME_CLIFF_HNS,
    [MAPSEC_SAFARI_ZONE_GATE] = MAPPOPUP_THEME_CLIFF_HNS,
    [MAPSEC_SLOWPOKE_WELL] = MAPPOPUP_THEME_CAVE_GREY_HNS,
    [MAPSEC_SPROUT_TOWER] = MAPPOPUP_THEME_HISTORIC_HNS,
    [MAPSEC_SS_AQUA] = MAPPOPUP_THEME_OCEAN_HNS,
    [MAPSEC_TIN_TOWER] = MAPPOPUP_THEME_HISTORIC_HNS,
    [MAPSEC_TOHJO_FALLS] = MAPPOPUP_THEME_CAVE_BROWN_HNS,
    [MAPSEC_UNION_CAVE] = MAPPOPUP_THEME_CAVE_GREY_HNS,
    [MAPSEC_WHIRL_ISLANDS] = MAPPOPUP_THEME_CAVE_GREY_HNS,
    // Alola
    [MAPSEC_MELEMELE_ISLAND] = MAPPOPUP_THEME_OCEAN_HNS,
    [MAPSEC_AKALA_ISLAND] = MAPPOPUP_THEME_CLIFF_HNS,
    [MAPSEC_ULAULA_ISLAND] = MAPPOPUP_THEME_CLIFF_HNS,
    [MAPSEC_PONI_ISLAND] = MAPPOPUP_THEME_OCEAN_HNS,
    [MAPSEC_ALOLA_OCEAN] = MAPPOPUP_THEME_OCEAN_HNS,
    [MAPSEC_AKALA_CAVE] = MAPPOPUP_THEME_CAVE_BROWN_HNS,
    [MAPSEC_AKALA_FOREST] = MAPPOPUP_THEME_WOODS_HNS,
    [MAPSEC_PONI_CAVE] = MAPPOPUP_THEME_CAVE_GREY_HNS,
    [MAPSEC_ULAULA_CAVE] = MAPPOPUP_THEME_CAVE_GREY_HNS,
    [MAPSEC_ULAULA_CAVE_2] = MAPPOPUP_THEME_CAVE_BROWN_HNS,
    // Sinjoh
    [MAPSEC_SNOWSWEPT_CAVERN] = MAPPOPUP_THEME_CAVE_GREY_HNS,
    [MAPSEC_ROUTE_49] = MAPPOPUP_THEME_WOODS_HNS,
    [MAPSEC_ROUTE_50] = MAPPOPUP_THEME_WOODS_HNS,
    [MAPSEC_NEW_SINJOH] = MAPPOPUP_THEME_HISTORIC_HNS,
    [MAPSEC_SINJOH_RUINS] = MAPPOPUP_THEME_HISTORIC_HNS,
};
#else
static const u8 sMapSectionToThemeId[MAPSEC_COUNT - KANTO_MAPSEC_COUNT - 1] =
{
    [MAPSEC_LITTLEROOT_TOWN] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_OLDALE_TOWN] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_DEWFORD_TOWN] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_LAVARIDGE_TOWN] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_FALLARBOR_TOWN] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_VERDANTURF_TOWN] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_PACIFIDLOG_TOWN] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_PETALBURG_CITY] = MAPPOPUP_THEME_BRICK,
    [MAPSEC_SLATEPORT_CITY] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_MAUVILLE_CITY] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_RUSTBORO_CITY] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_FORTREE_CITY] = MAPPOPUP_THEME_BRICK,
    [MAPSEC_LILYCOVE_CITY] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_MOSSDEEP_CITY] = MAPPOPUP_THEME_BRICK,
    [MAPSEC_SOOTOPOLIS_CITY] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_EVER_GRANDE_CITY] = MAPPOPUP_THEME_BRICK,
    [MAPSEC_ROUTE_101] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_102] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_103] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_104] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_105] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_106] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_107] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_108] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_109] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_110] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_111] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_112] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_113] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_114] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_115] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_116] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_117] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_118] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_119] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_120] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_121] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_122] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_123] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_124] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_125] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_126] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_127] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_128] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_129] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_130] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_131] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_132] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_133] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_134] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_UNDERWATER_124] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_UNDERWATER_126] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_UNDERWATER_127] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_UNDERWATER_128] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_UNDERWATER_SOOTOPOLIS] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_GRANITE_CAVE] = MAPPOPUP_THEME_STONE,
    [MAPSEC_MT_CHIMNEY] = MAPPOPUP_THEME_STONE,
    [MAPSEC_SAFARI_ZONE] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_BATTLE_FRONTIER] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_PETALBURG_WOODS] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_RUSTURF_TUNNEL] = MAPPOPUP_THEME_STONE,
    [MAPSEC_ABANDONED_SHIP] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_NEW_MAUVILLE] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_METEOR_FALLS] = MAPPOPUP_THEME_STONE,
    [MAPSEC_METEOR_FALLS2] = MAPPOPUP_THEME_STONE,
    [MAPSEC_MT_PYRE] = MAPPOPUP_THEME_STONE,
    [MAPSEC_AQUA_HIDEOUT_OLD] = MAPPOPUP_THEME_STONE,
    [MAPSEC_SHOAL_CAVE] = MAPPOPUP_THEME_STONE,
    [MAPSEC_SEAFLOOR_CAVERN] = MAPPOPUP_THEME_STONE,
    [MAPSEC_UNDERWATER_SEAFLOOR_CAVERN] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_VICTORY_ROAD] = MAPPOPUP_THEME_STONE,
    [MAPSEC_MIRAGE_ISLAND] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_CAVE_OF_ORIGIN] = MAPPOPUP_THEME_STONE,
    [MAPSEC_SOUTHERN_ISLAND] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_FIERY_PATH] = MAPPOPUP_THEME_STONE,
    [MAPSEC_FIERY_PATH2] = MAPPOPUP_THEME_STONE,
    [MAPSEC_JAGGED_PASS] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_JAGGED_PASS2] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_SEALED_CHAMBER] = MAPPOPUP_THEME_STONE,
    [MAPSEC_UNDERWATER_SEALED_CHAMBER] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_SCORCHED_SLAB] = MAPPOPUP_THEME_STONE,
    [MAPSEC_ISLAND_CAVE] = MAPPOPUP_THEME_STONE,
    [MAPSEC_DESERT_RUINS] = MAPPOPUP_THEME_STONE,
    [MAPSEC_ANCIENT_TOMB] = MAPPOPUP_THEME_STONE,
    [MAPSEC_INSIDE_OF_TRUCK] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_SKY_PILLAR] = MAPPOPUP_THEME_STONE,
    [MAPSEC_SECRET_BASE] = MAPPOPUP_THEME_STONE,
    [MAPSEC_DYNAMIC] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_AQUA_HIDEOUT - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_MAGMA_HIDEOUT - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_MIRAGE_TOWER - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_BIRTH_ISLAND - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_FARAWAY_ISLAND - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ARTISAN_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_MARINE_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_UNDERWATER_MARINE_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_TERRA_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_UNDERWATER_105 - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_UNDERWATER_125 - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_UNDERWATER_129 - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_DESERT_UNDERPASS - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_ALTERING_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_NAVEL_ROCK - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_TRAINER_HILL - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_MARBLE,
};
#endif // !IS_HNS

#if OW_POPUP_GENERATION == GEN_5
// Gen5 assets
static const u8 sMapPopUpTilesPrimary_BW[] = INCGFX_U8("graphics/map_popup/bw/bw_primary.png", ".4bpp");
static const u8 sMapPopUpTilesSecondary_BW[] = INCGFX_U8("graphics/map_popup/bw/bw_secondary.png", ".4bpp");
static const u16 sMapPopUpTilesPalette_BW_Black[16] = INCGFX_U16("graphics/map_popup/bw/black.pal", ".gbapal");
static const u16 sMapPopUpTilesPalette_BW_White[16] = INCGFX_U16("graphics/map_popup/bw/white.pal", ".gbapal");
#else
static const u8 sMapPopUpTilesPrimary_BW[] = {0};
static const u8 sMapPopUpTilesSecondary_BW[] = {0};
static const u16 sMapPopUpTilesPalette_BW_Black[] = {0};
static const u16 sMapPopUpTilesPalette_BW_White[] = {0};
#endif

static const u8 sRegionMapSectionId_To_PopUpThemeIdMapping_BW[] =
{
#if IS_HNS
    [0] = MAPPOPUP_THEME_BW_DEFAULT,
#else
    [MAPSEC_LITTLEROOT_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_OLDALE_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_DEWFORD_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_LAVARIDGE_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_FALLARBOR_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_VERDANTURF_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_PACIFIDLOG_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_PETALBURG_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SLATEPORT_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MAUVILLE_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_RUSTBORO_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_FORTREE_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_LILYCOVE_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MOSSDEEP_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SOOTOPOLIS_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_EVER_GRANDE_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_101] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_102] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_103] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_104] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_105] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_106] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_107] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_108] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_109] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_110] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_111] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_112] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_113] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_114] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_115] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_116] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_117] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_118] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_119] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_120] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_121] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_122] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_123] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_124] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_125] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_126] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_127] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_128] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_129] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_130] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_131] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_132] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_133] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_134] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_124] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_126] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_127] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_128] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_SOOTOPOLIS] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_GRANITE_CAVE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MT_CHIMNEY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SAFARI_ZONE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_BATTLE_FRONTIER] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_PETALBURG_WOODS] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_RUSTURF_TUNNEL] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ABANDONED_SHIP] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_NEW_MAUVILLE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_METEOR_FALLS] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_METEOR_FALLS2] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MT_PYRE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_AQUA_HIDEOUT_OLD] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SHOAL_CAVE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SEAFLOOR_CAVERN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_SEAFLOOR_CAVERN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_VICTORY_ROAD] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MIRAGE_ISLAND] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_CAVE_OF_ORIGIN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SOUTHERN_ISLAND] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_FIERY_PATH] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_FIERY_PATH2] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_JAGGED_PASS] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_JAGGED_PASS2] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SEALED_CHAMBER] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_SEALED_CHAMBER] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SCORCHED_SLAB] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ISLAND_CAVE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_DESERT_RUINS] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ANCIENT_TOMB] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_INSIDE_OF_TRUCK] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SKY_PILLAR] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SECRET_BASE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_DYNAMIC] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_AQUA_HIDEOUT - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MAGMA_HIDEOUT - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MIRAGE_TOWER - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_BIRTH_ISLAND - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_FARAWAY_ISLAND - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ARTISAN_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MARINE_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_MARINE_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_TERRA_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_105 - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_125 - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_129 - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_DESERT_UNDERPASS - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ALTERING_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_NAVEL_ROCK - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_TRAINER_HILL - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_BW_DEFAULT,
#endif
};

// The sign: the place's picture on the left, behind the slanted cut, and its
// name on a tab (docs/plans/ui-restyle-2.md, phase 9). The picture is a piece
// of the old sign, 96x40 pixels with its frame; the user placed each one by
// hand, so these are where its top left corner goes, off the screen or not.
#define SIGN_ART_WIDTH      96
#define SIGN_ART_HEIGHT     40
#define SIGN_PICTURE_WIDTH  42  // of the top row; one less every two rows
#define SIGN_HEIGHT         24
#define SIGN_NAME_X         54
#define SIGN_NAME_MIN_WIDTH 60
#define SIGN_TAB_PADDING    60  // the tab is longer than its name by this much

// The sign takes more than a frame to draw, and the player is walking: it is
// drawn a part at a time in the last frames of the wait before it slides in.
#define SIGN_SHOW_FRAME     30
#define SIGN_PICTURE_FRAMES 4
#define SIGN_PICTURE_FRAME  (SIGN_SHOW_FRAME - SIGN_PICTURE_FRAMES)
#define SIGN_PALETTE_FRAME  (SIGN_PICTURE_FRAME - 1)
#define SIGN_BOTTOM_FRAME   (SIGN_PALETTE_FRAME - 1)
#define SIGN_TAB_FRAME      (SIGN_BOTTOM_FRAME - 1)
#define SIGN_CLEAR_FRAME    (SIGN_TAB_FRAME - 1)

static EWRAM_DATA u16 sSignPalette[UI_KIT_COLOR_COUNT] = {0};
static EWRAM_DATA u8 sSignEntries[16] = {0};
static EWRAM_DATA u8 sSignEnd = 0;

static const struct MapSignArt sThemeSignArt[] =
{
    [MAPPOPUP_THEME_WOOD] = {-3, -6, FALSE},
    [MAPPOPUP_THEME_MARBLE] = {-3, -6, FALSE},
    [MAPPOPUP_THEME_STONE] = {-3, -6, FALSE},
    [MAPPOPUP_THEME_BRICK] = {-3, -6, FALSE},
    [MAPPOPUP_THEME_UNDERWATER] = {-3, -6, FALSE},
    [MAPPOPUP_THEME_STONE2] = {-3, -6, FALSE},
#if IS_HNS
    [MAPPOPUP_THEME_CAVE_BROWN_HNS] = {-44, -8, FALSE},
    [MAPPOPUP_THEME_CAVE_GREY_HNS] = {-44, -5, FALSE},
    [MAPPOPUP_THEME_FALL_HNS] = {-14, -6, FALSE},
    [MAPPOPUP_THEME_WOODS_HNS] = {-3, -3, TRUE},
    [MAPPOPUP_THEME_CHERRY_HNS] = {-3, -6, FALSE},
    [MAPPOPUP_THEME_CITY_HNS] = {-3, -8, FALSE},
    [MAPPOPUP_THEME_CLIFF_HNS] = {-3, -7, FALSE},
    [MAPPOPUP_THEME_JOHTO_ROUTE_HNS] = {-26, -8, FALSE},
    [MAPPOPUP_THEME_KANTO_ROUTE_HNS] = {-45, -8, FALSE},
    [MAPPOPUP_THEME_HISTORIC_HNS] = {-3, -8, FALSE},
    [MAPPOPUP_THEME_TOWN_HNS] = {-4, -3, FALSE},
    [MAPPOPUP_THEME_OCEAN_HNS] = {-3, -6, TRUE},
#endif
};

#if IS_HNS
static const struct
{
    mapsec_u16_t mapSec;
    struct MapSignArt art;
} sPlaceSignArt[] =
{
    {MAPSEC_NEW_BARK_TOWN, {-2, -3, FALSE}},
    {MAPSEC_CHERRYGROVE_CITY, {-3, -9, TRUE}},
    {MAPSEC_VIOLET_CITY, {-2, -9, FALSE}},
    {MAPSEC_GOLDENROD_CITY, {-2, -9, FALSE}},
    {MAPSEC_ROUTE_29, {-26, -9, FALSE}},
    {MAPSEC_ROUTE_32, {-2, -9, FALSE}},
    {MAPSEC_ROUTE_33, {-2, -8, FALSE}},
    {MAPSEC_ROUTE_37, {-14, -9, FALSE}},
    {MAPSEC_DARK_CAVE, {-11, -10, FALSE}},
    {MAPSEC_ICE_PATH, {-12, -9, FALSE}},
    {MAPSEC_MT_MORTAR, {-12, -9, FALSE}},
    {MAPSEC_SLOWPOKE_WELL, {-12, -9, FALSE}},
    {MAPSEC_UNION_CAVE, {-12, -9, FALSE}},
    {MAPSEC_WHIRL_ISLANDS, {-12, -9, FALSE}},
};

// The places with a picture of their own (#318): the 48x24 pixels the sign can
// show, already where the user put them. From kanto_art.py --game, in
// docs/plans/ui-restyle-2/sign_editor.
#define PLACE_PICTURE_TILES_WIDE 6

struct PlacePicture
{
    mapsec_u16_t mapSec;
    u16 palette[16];
    u32 tiles[PLACE_PICTURE_TILES_WIDE * SIGN_HEIGHT];
};

static const struct PlacePicture sPlacePictures[] =
{
    {MAPSEC_PALLET_TOWN, INCBIN_U16("graphics/map_popup/places/pallet_town.gbapal"), INCBIN_U32("graphics/map_popup/places/pallet_town.4bpp")},
    {MAPSEC_VIRIDIAN_CITY, INCBIN_U16("graphics/map_popup/places/viridian_city.gbapal"), INCBIN_U32("graphics/map_popup/places/viridian_city.4bpp")},
    {MAPSEC_PEWTER_CITY, INCBIN_U16("graphics/map_popup/places/pewter_city.gbapal"), INCBIN_U32("graphics/map_popup/places/pewter_city.4bpp")},
    {MAPSEC_CERULEAN_CITY, INCBIN_U16("graphics/map_popup/places/cerulean_city.gbapal"), INCBIN_U32("graphics/map_popup/places/cerulean_city.4bpp")},
    {MAPSEC_LAVENDER_TOWN, INCBIN_U16("graphics/map_popup/places/lavender_town.gbapal"), INCBIN_U32("graphics/map_popup/places/lavender_town.4bpp")},
    {MAPSEC_VERMILION_CITY, INCBIN_U16("graphics/map_popup/places/vermilion_city.gbapal"), INCBIN_U32("graphics/map_popup/places/vermilion_city.4bpp")},
    {MAPSEC_CELADON_CITY, INCBIN_U16("graphics/map_popup/places/celadon_city.gbapal"), INCBIN_U32("graphics/map_popup/places/celadon_city.4bpp")},
    {MAPSEC_FUCHSIA_CITY, INCBIN_U16("graphics/map_popup/places/fuchsia_city.gbapal"), INCBIN_U32("graphics/map_popup/places/fuchsia_city.4bpp")},
    {MAPSEC_CINNABAR_ISLAND, INCBIN_U16("graphics/map_popup/places/cinnabar_island.gbapal"), INCBIN_U32("graphics/map_popup/places/cinnabar_island.4bpp")},
    {MAPSEC_INDIGO_PLATEAU, INCBIN_U16("graphics/map_popup/places/indigo_plateau.gbapal"), INCBIN_U32("graphics/map_popup/places/indigo_plateau.4bpp")},
    {MAPSEC_SAFFRON_CITY, INCBIN_U16("graphics/map_popup/places/saffron_city.gbapal"), INCBIN_U32("graphics/map_popup/places/saffron_city.4bpp")},
    {MAPSEC_ROUTE_1, INCBIN_U16("graphics/map_popup/places/route_1.gbapal"), INCBIN_U32("graphics/map_popup/places/route_1.4bpp")},
    {MAPSEC_ROUTE_2, INCBIN_U16("graphics/map_popup/places/route_2.gbapal"), INCBIN_U32("graphics/map_popup/places/route_2.4bpp")},
    {MAPSEC_ROUTE_3, INCBIN_U16("graphics/map_popup/places/route_3.gbapal"), INCBIN_U32("graphics/map_popup/places/route_3.4bpp")},
    {MAPSEC_ROUTE_4, INCBIN_U16("graphics/map_popup/places/route_4.gbapal"), INCBIN_U32("graphics/map_popup/places/route_4.4bpp")},
    {MAPSEC_ROUTE_5, INCBIN_U16("graphics/map_popup/places/route_5.gbapal"), INCBIN_U32("graphics/map_popup/places/route_5.4bpp")},
    {MAPSEC_ROUTE_6, INCBIN_U16("graphics/map_popup/places/route_6.gbapal"), INCBIN_U32("graphics/map_popup/places/route_6.4bpp")},
    {MAPSEC_ROUTE_7, INCBIN_U16("graphics/map_popup/places/route_7.gbapal"), INCBIN_U32("graphics/map_popup/places/route_7.4bpp")},
    {MAPSEC_ROUTE_8, INCBIN_U16("graphics/map_popup/places/route_8.gbapal"), INCBIN_U32("graphics/map_popup/places/route_8.4bpp")},
    {MAPSEC_ROUTE_9, INCBIN_U16("graphics/map_popup/places/route_9.gbapal"), INCBIN_U32("graphics/map_popup/places/route_9.4bpp")},
    {MAPSEC_ROUTE_10, INCBIN_U16("graphics/map_popup/places/route_10.gbapal"), INCBIN_U32("graphics/map_popup/places/route_10.4bpp")},
    {MAPSEC_ROUTE_11, INCBIN_U16("graphics/map_popup/places/route_11.gbapal"), INCBIN_U32("graphics/map_popup/places/route_11.4bpp")},
    {MAPSEC_ROUTE_12, INCBIN_U16("graphics/map_popup/places/route_12.gbapal"), INCBIN_U32("graphics/map_popup/places/route_12.4bpp")},
    {MAPSEC_ROUTE_13, INCBIN_U16("graphics/map_popup/places/route_13.gbapal"), INCBIN_U32("graphics/map_popup/places/route_13.4bpp")},
    {MAPSEC_ROUTE_14, INCBIN_U16("graphics/map_popup/places/route_14.gbapal"), INCBIN_U32("graphics/map_popup/places/route_14.4bpp")},
    {MAPSEC_ROUTE_15, INCBIN_U16("graphics/map_popup/places/route_15.gbapal"), INCBIN_U32("graphics/map_popup/places/route_15.4bpp")},
    {MAPSEC_ROUTE_16, INCBIN_U16("graphics/map_popup/places/route_16.gbapal"), INCBIN_U32("graphics/map_popup/places/route_16.4bpp")},
    {MAPSEC_ROUTE_17, INCBIN_U16("graphics/map_popup/places/route_17.gbapal"), INCBIN_U32("graphics/map_popup/places/route_17.4bpp")},
    {MAPSEC_ROUTE_18, INCBIN_U16("graphics/map_popup/places/route_18.gbapal"), INCBIN_U32("graphics/map_popup/places/route_18.4bpp")},
    {MAPSEC_ROUTE_19, INCBIN_U16("graphics/map_popup/places/route_19.gbapal"), INCBIN_U32("graphics/map_popup/places/route_19.4bpp")},
    {MAPSEC_ROUTE_20, INCBIN_U16("graphics/map_popup/places/route_20.gbapal"), INCBIN_U32("graphics/map_popup/places/route_20.4bpp")},
    {MAPSEC_ROUTE_21, INCBIN_U16("graphics/map_popup/places/route_21.gbapal"), INCBIN_U32("graphics/map_popup/places/route_21.4bpp")},
    {MAPSEC_ROUTE_22, INCBIN_U16("graphics/map_popup/places/route_22.gbapal"), INCBIN_U32("graphics/map_popup/places/route_22.4bpp")},
    {MAPSEC_ROUTE_24, INCBIN_U16("graphics/map_popup/places/route_24.gbapal"), INCBIN_U32("graphics/map_popup/places/route_24.4bpp")},
    {MAPSEC_ROUTE_25, INCBIN_U16("graphics/map_popup/places/route_25.gbapal"), INCBIN_U32("graphics/map_popup/places/route_25.4bpp")},
    {MAPSEC_VIRIDIAN_FOREST, INCBIN_U16("graphics/map_popup/places/viridian_forest.gbapal"), INCBIN_U32("graphics/map_popup/places/viridian_forest.4bpp")},
    {MAPSEC_MT_MOON, INCBIN_U16("graphics/map_popup/places/mt_moon.gbapal"), INCBIN_U32("graphics/map_popup/places/mt_moon.4bpp")},
    {MAPSEC_DIGLETTS_CAVE, INCBIN_U16("graphics/map_popup/places/digletts_cave.gbapal"), INCBIN_U32("graphics/map_popup/places/digletts_cave.4bpp")},
    {MAPSEC_ROCK_TUNNEL, INCBIN_U16("graphics/map_popup/places/rock_tunnel.gbapal"), INCBIN_U32("graphics/map_popup/places/rock_tunnel.4bpp")},
    {MAPSEC_SEAFOAM_ISLANDS, INCBIN_U16("graphics/map_popup/places/seafoam_islands.gbapal"), INCBIN_U32("graphics/map_popup/places/seafoam_islands.4bpp")},
    {MAPSEC_CERULEAN_CAVE, INCBIN_U16("graphics/map_popup/places/cerulean_cave.gbapal"), INCBIN_U32("graphics/map_popup/places/cerulean_cave.4bpp")},
    {MAPSEC_ROUTE_26, INCBIN_U16("graphics/map_popup/places/route_26.gbapal"), INCBIN_U32("graphics/map_popup/places/route_26.4bpp")},
    {MAPSEC_ROUTE_27, INCBIN_U16("graphics/map_popup/places/route_27.gbapal"), INCBIN_U32("graphics/map_popup/places/route_27.4bpp")},
    {MAPSEC_ROUTE_28, INCBIN_U16("graphics/map_popup/places/route_28.gbapal"), INCBIN_U32("graphics/map_popup/places/route_28.4bpp")},
    {MAPSEC_VICTORY_ROAD_HNS, INCBIN_U16("graphics/map_popup/places/victory_road.gbapal"), INCBIN_U32("graphics/map_popup/places/victory_road.4bpp")},
};
#endif

static const u8 sText_PyramidFloor1[] = _("PYRAMID FLOOR 1");
static const u8 sText_PyramidFloor2[] = _("PYRAMID FLOOR 2");
static const u8 sText_PyramidFloor3[] = _("PYRAMID FLOOR 3");
static const u8 sText_PyramidFloor4[] = _("PYRAMID FLOOR 4");
static const u8 sText_PyramidFloor5[] = _("PYRAMID FLOOR 5");
static const u8 sText_PyramidFloor6[] = _("PYRAMID FLOOR 6");
static const u8 sText_PyramidFloor7[] = _("PYRAMID FLOOR 7");
static const u8 sText_Pyramid[] = _("PYRAMID");

static const u8 *const sBattlePyramid_MapHeaderStrings[FRONTIER_STAGES_PER_CHALLENGE + 1] =
{
    sText_PyramidFloor1,
    sText_PyramidFloor2,
    sText_PyramidFloor3,
    sText_PyramidFloor4,
    sText_PyramidFloor5,
    sText_PyramidFloor6,
    sText_PyramidFloor7,
    sText_Pyramid,
};

static bool8 UNUSED StartMenu_ShowMapNamePopup(void)
{
    HideStartMenu();
    ShowMapNamePopup();
    return TRUE;
}

// States and data defines for Task_MapNamePopUpWindow
enum {
    STATE_SLIDE_IN,
    STATE_WAIT,
    STATE_SLIDE_OUT,
    STATE_UNUSED,
    STATE_ERASE,
    STATE_END,
    STATE_PRINT, // For some reason the first state is numerically last.
};

#define POPUP_OFFSCREEN_Y  ((OW_POPUP_GENERATION == GEN_5) ? 24 : SIGN_HEIGHT + 2)
#define POPUP_SLIDE_SPEED  2

#define tState         data[0]
#define tOnscreenTimer data[1]
#define tYOffset       data[2]
#define tIncomingPopUp data[3]
#define tPrintTimer    data[4]

void ShowMapNamePopup(void)
{
    if (FlagGet(FLAG_HIDE_MAP_NAME_POPUP) != TRUE)
    {
        // Hasep: the pop-up shares BG0 tiles with the overworld catch
        // banners and scrolls all of BG0 while it slides.
        OverworldCatch_DismissBanners();
        if (!FuncIsActiveTask(Task_MapNamePopUpWindow))
        {
            // New pop up window
            if (OW_POPUP_GENERATION == GEN_5)
            {
                gPopupTaskId = CreateTask(Task_MapNamePopUpWindow, 100);

                if (OW_POPUP_BW_ALPHA_BLEND && !IsWeatherAlphaBlend())
                    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_TGT2_ALL | BLDCNT_EFFECT_BLEND);
            }
            else
            {
                gPopupTaskId = CreateTask(Task_MapNamePopUpWindow, 90);
                SetGpuReg(REG_OFFSET_BG0VOFS, POPUP_OFFSCREEN_Y);
            }

            gTasks[gPopupTaskId].tState = STATE_PRINT;
            gTasks[gPopupTaskId].tYOffset = POPUP_OFFSCREEN_Y;
        }
        else
        {
            // There's already a pop up window running.
            // Hurry the old pop up offscreen so the new one can appear.
            if (gTasks[gPopupTaskId].tState != STATE_SLIDE_OUT)
                gTasks[gPopupTaskId].tState = STATE_SLIDE_OUT;
            gTasks[gPopupTaskId].tIncomingPopUp = TRUE;
        }
    }
}

static void ErasePopupWindow(void)
{
    u32 windowId = GetMapNamePopUpWindowId();

    if (OW_POPUP_GENERATION == GEN_5)
    {
        ClearStdWindowAndFrame(windowId, TRUE);
        return;
    }
    // No frame, and at the corner of the screen there is no room to clear one.
    FillWindowPixelBuffer(windowId, PIXEL_FILL(0));
    ClearWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void Task_MapNamePopUpWindow(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    switch (task->tState)
    {
    case STATE_PRINT:
        // Wait, then create and print the pop up window
        if (OW_POPUP_GENERATION != GEN_5)
        {
            DrawSignPart(++task->tPrintTimer);
            if (task->tPrintTimer <= SIGN_SHOW_FRAME)
                break;
        }
        else if (++task->tPrintTimer <= 30)
        {
            break;
        }
        task->tState = STATE_SLIDE_IN;
        task->tPrintTimer = 0;
        if (OW_POPUP_GENERATION == GEN_5)
        {
            ShowMapNamePopUpWindow();
            EnableInterrupts(INTR_FLAG_HBLANK);
            SetHBlankCallback(HBlankCB_DoublePopupWindow);
        }
        break;
    case STATE_SLIDE_IN:
        // Slide the window onscreen.
        task->tYOffset -= POPUP_SLIDE_SPEED;
        if (task->tYOffset <= 0 )
        {
            task->tYOffset = 0;
            task->tState = STATE_WAIT;
            gTasks[gPopupTaskId].tOnscreenTimer = 0;
        }
        break;
    case STATE_WAIT:
        // Wait while the window is fully onscreen.
        if (++task->tOnscreenTimer > 120)
        {
            task->tOnscreenTimer = 0;
            task->tState = STATE_SLIDE_OUT;
        }
        break;
    case STATE_SLIDE_OUT:
        // Slide the window offscreen.
        task->tYOffset += POPUP_SLIDE_SPEED;
        if (task->tYOffset >= POPUP_OFFSCREEN_Y)
        {
            task->tYOffset = POPUP_OFFSCREEN_Y;
            if (task->tIncomingPopUp)
            {
                // A new pop up window is incoming,
                // return to the first state to show it.
                task->tState = STATE_PRINT;
                task->tPrintTimer = 0;
                task->tIncomingPopUp = FALSE;
            }
            else
            {
                task->tState = STATE_ERASE;
                return;
            }
        }
        break;
    case STATE_ERASE:
        ErasePopupWindow();
        if (OW_POPUP_GENERATION == GEN_5)
            ClearStdWindowAndFrame(GetSecondaryPopUpWindowId(), TRUE);
        task->tState = STATE_END;
        break;
    case STATE_END:
        HideMapNamePopUpWindow();
        return;
    }
    if (OW_POPUP_GENERATION != GEN_5)
        SetGpuReg(REG_OFFSET_BG0VOFS, task->tYOffset);
}

// Hasep: the overworld catch panel shares BG0 palette 14 with the pop-up.
bool32 IsMapNamePopupShown(void)
{
    return FuncIsActiveTask(Task_MapNamePopUpWindow);
}

void HideMapNamePopUpWindow(void)
{
    if (FuncIsActiveTask(Task_MapNamePopUpWindow))
    {
    #ifdef UBFIX
        if (GetMapNamePopUpWindowId() != WINDOW_NONE)
    #endif // UBFIX
        {
            ErasePopupWindow();
            RemoveMapNamePopUpWindow();
        }

        if (OW_POPUP_GENERATION == GEN_5)
        {
            if (GetSecondaryPopUpWindowId() != WINDOW_NONE)
            {
                ClearStdWindowAndFrame(GetSecondaryPopUpWindowId(), TRUE);
                RemoveSecondaryPopUpWindow();
            }

            DisableInterrupts(INTR_FLAG_HBLANK);
            SetHBlankCallback(NULL);

            if (OW_POPUP_BW_ALPHA_BLEND && !IsWeatherAlphaBlend())
            {
                SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN1_BG_ALL | WININ_WIN1_OBJ);
                SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_OBJ | BLDCNT_EFFECT_BLEND);
                SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(8, 10));
            }
        }

        SetGpuReg_ForcedBlank(REG_OFFSET_BG0VOFS, 0);
        DestroyTask(gPopupTaskId);
    }
}

static void UpdateSecondaryPopUpWindow(u8 secondaryPopUpWindowId)
{
    u8 mapDisplayHeader[24];
    u8 *withoutPrefixPtr = &(mapDisplayHeader[0]);

    if (OW_POPUP_BW_TIME_MODE != OW_POPUP_BW_TIME_NONE)
    {
        RtcCalcLocalTime();
        FormatDecimalTimeWithoutSeconds(withoutPrefixPtr, gLocalTime.hours, gLocalTime.minutes, OW_POPUP_BW_TIME_MODE == OW_POPUP_BW_TIME_24_HR);
        AddTextPrinterParameterized(secondaryPopUpWindowId, FONT_SMALL, mapDisplayHeader, GetStringRightAlignXOffset(FONT_SMALL, mapDisplayHeader, DISPLAY_WIDTH) - 5, 8, TEXT_SKIP_DRAW, NULL);
    }
    CopyWindowToVram(secondaryPopUpWindowId, COPYWIN_FULL);
}

static void ShowMapNamePopUpWindow(void)
{
    u8 mapDisplayHeader[27];
    u8 *withoutPrefixPtr;
    const u8 *mapDisplayHeaderSource;
    u8 mapNamePopUpWindowId, secondaryPopUpWindowId;

    if (CurrentBattlePyramidLocation() != PYRAMID_LOCATION_NONE)
    {
        if ((gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_TOP || gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_TOP_HNS))
        {
            withoutPrefixPtr = &(mapDisplayHeader[6]);
            mapDisplayHeaderSource = sBattlePyramid_MapHeaderStrings[FRONTIER_STAGES_PER_CHALLENGE];
        }
        else
        {
            withoutPrefixPtr = &(mapDisplayHeader[6]);
            mapDisplayHeaderSource = sBattlePyramid_MapHeaderStrings[gSaveBlock2Ptr->frontier.curChallengeBattleNum];
        }
        StringCopy(withoutPrefixPtr, mapDisplayHeaderSource);
    }
    else
    {
        withoutPrefixPtr = &(mapDisplayHeader[6]);
        GetMapName(withoutPrefixPtr, gMapHeader.regionMapSectionId, 0);
    }

    if (OW_POPUP_GENERATION == GEN_5)
    {
        if (OW_POPUP_BW_ALPHA_BLEND && !IsWeatherAlphaBlend())
            SetGpuRegBits(REG_OFFSET_WININ, WININ_WIN0_CLR);

        mapNamePopUpWindowId = AddMapNamePopUpWindow();
        secondaryPopUpWindowId = AddSecondaryPopUpWindow();
    }
    else
    {
        AddMapNamePopUpWindow();
    }

    if (OW_POPUP_GENERATION != GEN_5)
    {
        DrawSignTab(GetMapNamePopUpWindowId(), withoutPrefixPtr);
        return;
    }

    DrawPopupBars();

    mapDisplayHeader[0] = EXT_CTRL_CODE_BEGIN;
    mapDisplayHeader[1] = EXT_CTRL_CODE_BACKGROUND;
    mapDisplayHeader[2] = TEXT_COLOR_TRANSPARENT;
    mapDisplayHeader[3] = EXT_CTRL_CODE_BEGIN;
    mapDisplayHeader[4] = EXT_CTRL_CODE_ACCENT;
    mapDisplayHeader[5] = TEXT_COLOR_TRANSPARENT;

    AddTextPrinterParameterized(mapNamePopUpWindowId, FONT_SHORT, mapDisplayHeader, 8, 2, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(mapNamePopUpWindowId, COPYWIN_FULL);
    UpdateSecondaryPopUpWindow(secondaryPopUpWindowId);
}

static u32 GetThemeIndex(u32 mapSec)
{
#if !IS_HNS
    if (mapSec >= KANTO_MAPSEC_START)
    {
        if (mapSec > KANTO_MAPSEC_END)
            mapSec -= KANTO_MAPSEC_COUNT;
        else
            mapSec = 0; // Discard kanto region sections;
    }
#endif
    return mapSec;
}

static void DrawPopupBars(void)
{
    u32 popupWindowId = GetMapNamePopUpWindowId();
    u32 secondaryPopUpWindowId = GetSecondaryPopUpWindowId();

    switch (sRegionMapSectionId_To_PopUpThemeIdMapping_BW[GetThemeIndex(gMapHeader.regionMapSectionId)])
    {
    // add additional gen 5-style pop-up themes as cases here
    default: // MAPPOPUP_THEME_BW_DEFAULT
        if (OW_POPUP_BW_COLOR == OW_POPUP_BW_COLOR_WHITE)
            LoadPalette(sMapPopUpTilesPalette_BW_White, BG_PLTT_ID(14), sizeof(sMapPopUpTilesPalette_BW_White));
        else
            LoadPalette(sMapPopUpTilesPalette_BW_Black, BG_PLTT_ID(14), sizeof(sMapPopUpTilesPalette_BW_Black));

        CopyToWindowPixelBuffer(popupWindowId, sMapPopUpTilesPrimary_BW, sizeof(sMapPopUpTilesPrimary_BW), 0);
        CopyToWindowPixelBuffer(secondaryPopUpWindowId, sMapPopUpTilesSecondary_BW, sizeof(sMapPopUpTilesSecondary_BW), 0);
        break;
    }

    PutWindowTilemap(popupWindowId);
    PutWindowTilemap(secondaryPopUpWindowId);
}

static u32 GetSignTheme(u32 mapSec)
{
    mapSec = GetThemeIndex(mapSec);
    return mapSec < ARRAY_COUNT(sMapSectionToThemeId) ? sMapSectionToThemeId[mapSec] : MAPPOPUP_THEME_WOOD;
}

const struct MapSignArt *MapSign_GetArt(u32 mapSec)
{
#if IS_HNS
    for (u32 i = 0; i < ARRAY_COUNT(sPlaceSignArt); i++)
    {
        if (sPlaceSignArt[i].mapSec == mapSec)
            return &sPlaceSignArt[i].art;
    }
#endif
    return &sThemeSignArt[GetSignTheme(mapSec)];
}

#if IS_HNS
static const u8 sText_Johto[] = _("Johto");
static const u8 sText_Kanto[] = _("Kanto");
#endif

// The place's, never the picture's: Johto and Kanto share most of them. The
// others have no name on the sign.
const u8 *MapSign_GetRegionName(u32 mapSec)
{
#if IS_HNS
    switch (GetRegionForSectionId(mapSec))
    {
    case REGION_JOHTO:
        return sText_Johto;
    case REGION_KANTO:
        return sText_Kanto;
    default:
        break;
    }
#endif
    return NULL;
}

// Where the tab ends at the top. The widest it can be is the window's width.
u32 MapSign_GetEnd(const u8 *name)
{
    u32 width = GetStringWidth(FONT_NARROW, name, 0);

    width = max(width, SIGN_NAME_MIN_WIDTH);
    return min(SIGN_TAB_PADDING + width, MAP_SIGN_TILES_WIDE * 8 - 2);
}

// A narrower one for a name that would run off the longest tab.
u32 MapSign_GetNameFont(const u8 *name)
{
    return GetFontIdToFit(name, FONT_SMALL, 0, MapSign_GetEnd(name) - SIGN_NAME_X - 5);
}

#if IS_HNS
static const struct PlacePicture *GetPlacePicture(u32 mapSec)
{
    for (u32 i = 0; i < ARRAY_COUNT(sPlacePictures); i++)
    {
        if (sPlacePictures[i].mapSec == mapSec)
            return &sPlacePictures[i];
    }
    return NULL;
}
#endif

bool32 MapSign_HasOwnPicture(u32 mapSec)
{
#if IS_HNS
    return GetPlacePicture(mapSec) != NULL;
#else
    return FALSE;
#endif
}

static const u16 *GetSignArtPalette(u32 mapSec, u32 theme)
{
#if IS_HNS
    const struct PlacePicture *picture = GetPlacePicture(mapSec);

    if (picture != NULL)
        return picture->palette;
#endif
    if (gMapHeader.weather == WEATHER_UNDERWATER_BUBBLES)
        return sMapPopUp_Palette_Underwater;
    return sMapPopUp_PaletteTable[theme];
}

// The row of a tile of the old sign: 10x3 tiles inside with a frame one tile
// thick around them, whose 30 tiles go top row, left and right by row, bottom.
static u32 GetSignArtTileRow(u32 theme, u32 column, u32 y)
{
    const u8 *tiles = sMapPopUp_OutlineTable[theme];
    u32 row = y / 8, tile;

    if (row == 0)
    {
        tile = column;
    }
    else if (row == 4)
    {
        tile = 18 + column;
    }
    else if (column == 0 || column == 11)
    {
        tile = 12 + (row - 1) * 2 + (column == 11);
    }
    else
    {
        tiles = sMapPopUp_Table[theme];
        tile = (row - 1) * 10 + column - 1;
    }
    tiles += tile * TILE_SIZE_4BPP + (y % 8) * 4;
    return tiles[0] | tiles[1] << 8 | tiles[2] << 16 | tiles[3] << 24;
}

// A whole row at a time, a tile's eight pixels from one read: the sign is
// drawn in one go while the player walks, and pixel by pixel it took 4 frames.
static void ReadPictureRow(u32 mapSec, s32 y, u32 width, u8 *pixels)
{
    u32 theme = GetSignTheme(mapSec);
    const struct MapSignArt *art = MapSign_GetArt(mapSec);
    s32 column = -1;
    u32 tileRow = 0;

#if IS_HNS
    const struct PlacePicture *picture = GetPlacePicture(mapSec);

    if (picture != NULL)
    {
        for (u32 x = 0; x < width; x++)
        {
            if (x % 8 == 0)
                tileRow = picture->tiles[(y / 8 * PLACE_PICTURE_TILES_WIDE + x / 8) * 8 + y % 8];
            pixels[x] = (tileRow >> (x % 8 * 4)) & 0xF;
        }
        return;
    }
#endif
    y -= art->y;
    for (s32 x = 0; x < (s32)width; x++)
    {
        s32 artX = art->flip ? SIGN_ART_WIDTH - 1 - (x - art->x) : x - art->x;

        if ((u32)artX >= SIGN_ART_WIDTH || (u32)y >= SIGN_ART_HEIGHT)
        {
            pixels[x] = 0;
            continue;
        }
        if (artX / 8 != column)
        {
            column = artX / 8;
            tileRow = GetSignArtTileRow(theme, column, y);
        }
        pixels[x] = (tileRow >> (artX % 8 * 4)) & 0xF;
    }
}

static u32 GetColorDistance(u32 a, u32 b)
{
    s32 red = (s32)(a & 31) - (s32)(b & 31), green = (s32)(a >> 5 & 31) - (s32)(b >> 5 & 31), blue = (s32)(a >> 10 & 31) - (s32)(b >> 10 & 31);

    return red * red + green * green + blue * blue;
}

// The picture and the kit's colors share one palette: the sign draws with six
// of the kit's, so the picture takes the entries of the others. The colors it
// uses most go first; one that is left out becomes the nearest there is.
// Returns how many pixels changed color that way.
u32 MapSign_BuildPalette(u32 mapSec, u16 *palette, u8 *entries)
{
    static const u8 sFreeEntries[] =
    {
        UI_KIT_SHADOW, UI_KIT_ACCENT, UI_KIT_GLOW, UI_KIT_TEXT, UI_KIT_DIM, UI_KIT_BAND_DIM, UI_KIT_LINE,
        UI_KIT_BAND_LOW, UI_KIT_TAB_LIGHT,
    };
    const u16 *colors = GetSignArtPalette(mapSec, GetSignTheme(mapSec));
    u16 counts[16] = {0};
    u32 used = 0, changed = 0;
    u8 row[SIGN_PICTURE_WIDTH];

    for (u32 y = 0; y < SIGN_HEIGHT; y++)
    {
        ReadPictureRow(mapSec, y, SIGN_PICTURE_WIDTH - y / 2, row);
        for (u32 x = 0; x < SIGN_PICTURE_WIDTH - y / 2; x++)
            counts[row[x]]++;
    }
    UiKit_GetPalette(palette);
    // The region's name. The rim of a dark or colored kit is too close to its
    // own tab to be read, so it is the grey of DEFAULT in all of them.
    palette[UI_KIT_RIM] = UiKit_GetDefaultPalette(FALSE)[UI_KIT_RIM];
    entries[0] = UI_KIT_TAB;
    counts[0] = 0;
    while (TRUE)
    {
        u32 most = 0, nearest = UI_KIT_WHITE;

        for (u32 i = 1; i < 16; i++)
        {
            if (counts[i] > counts[most])
                most = i;
        }
        if (counts[most] == 0)
            return changed;
        // White and grey are the same in every COLOR; the rest is not.
        if (GetColorDistance(colors[most], palette[UI_KIT_GREY]) < GetColorDistance(colors[most], palette[UI_KIT_WHITE]))
            nearest = UI_KIT_GREY;
        for (u32 i = 0; i < used; i++)
        {
            if (GetColorDistance(colors[most], palette[sFreeEntries[i]]) < GetColorDistance(colors[most], palette[nearest]))
                nearest = sFreeEntries[i];
        }
        if (GetColorDistance(colors[most], palette[nearest]) != 0)
        {
            if (used < ARRAY_COUNT(sFreeEntries))
            {
                nearest = sFreeEntries[used++];
                palette[nearest] = colors[most];
            }
            else
            {
                changed += counts[most];
            }
        }
        entries[most] = nearest;
        counts[most] = 0;
    }
}

static void DrawSignTab(u32 windowId, const u8 *name)
{
    s32 end = MapSign_GetEnd(name);

    // The name sits one pixel above the window, where a printer can't go: it
    // is printed 8 pixels down and moved up by a row of tiles.
    UiKit_FillLean(windowId, 0, 8, end + 1, 23, UI_KIT_BASE, UI_KIT_LEAN_RIGHT);
    UiKit_FillLean(windowId, 0, 8, end - 1, 23, UI_KIT_TAB, UI_KIT_LEAN_RIGHT);
    UiKit_Print(windowId, MapSign_GetNameFont(name), SIGN_NAME_X, 7, UI_KIT_WHITE, UI_KIT_GREY, name);
    sSignEnd = end;
}

static void DrawSignTabBottom(u32 windowId)
{
    u8 *tiles = gWindows[windowId].tileData;
    u32 rowSize = MAP_SIGN_TILES_WIDE * TILE_SIZE_4BPP;

    for (u32 i = 0; i < 2; i++)
        CpuCopy32(tiles + (i + 1) * rowSize, tiles + i * rowSize, rowSize);
    UiKit_FillRect(windowId, 0, 16, MAP_SIGN_TILES_WIDE * 8 - 1, 31, 0);
    UiKit_FillLean(windowId, 0, 16, sSignEnd + 1 - 8, SIGN_HEIGHT + 1, UI_KIT_BASE, UI_KIT_LEAN_RIGHT);
    UiKit_FillLean(windowId, 0, 16, sSignEnd - 1 - 8, SIGN_HEIGHT, UI_KIT_TAB, UI_KIT_LEAN_RIGHT);
}

static void DrawSignPicture(u32 windowId, u32 firstRow)
{
    u32 mapSec = gMapHeader.regionMapSectionId;
    u8 *tiles = gWindows[windowId].tileData;
    u32 rowSize = MAP_SIGN_TILES_WIDE * TILE_SIZE_4BPP;
    u8 row[SIGN_PICTURE_WIDTH];

    for (u32 y = firstRow; y < firstRow + SIGN_HEIGHT / SIGN_PICTURE_FRAMES; y++)
    {
        ReadPictureRow(mapSec, y, SIGN_PICTURE_WIDTH - y / 2, row);
        for (u32 x = 0; x < SIGN_PICTURE_WIDTH - y / 2; x++)
        {
            u8 *pair = &tiles[(y / 8) * rowSize + (x / 8) * TILE_SIZE_4BPP + (y % 8) * 4 + (x % 8) / 2];
            u32 color = sSignEntries[row[x]];

            *pair = x % 2 ? (*pair & 0x0F) | (color << 4) : (*pair & 0xF0) | color;
        }
    }
}

static void ShowSign(u32 windowId)
{
    u32 mapSec = gMapHeader.regionMapSectionId;
    const u8 *region = MapSign_GetRegionName(mapSec);

    UiKit_FillLean(windowId, 43, 0, 46, SIGN_HEIGHT, UI_KIT_BAND_LIT, UI_KIT_LEAN_BOTH);
    if (region != NULL)
    {
        if (GetRegionForSectionId(mapSec) == REGION_KANTO)
            UiKit_FillLean(windowId, 48, 0, 50, SIGN_HEIGHT, UI_KIT_BAND_LIT, UI_KIT_LEAN_BOTH);
        UiKit_Print(windowId, FONT_SMALL_NARROWER, 48, 11, UI_KIT_RIM, UI_KIT_GREY, region);
    }
    LoadPalette(sSignPalette, BG_PLTT_ID(14), sizeof(sSignPalette));
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void DrawSignPart(u32 frame)
{
    u32 windowId = GetMapNamePopUpWindowId();

    if (frame == SIGN_CLEAR_FRAME)
        FillWindowPixelBuffer(AddMapNamePopUpWindow(), PIXEL_FILL(0));
    else if (frame == SIGN_TAB_FRAME)
        ShowMapNamePopUpWindow();
    else if (frame == SIGN_BOTTOM_FRAME)
        DrawSignTabBottom(windowId);
    else if (frame == SIGN_PALETTE_FRAME)
        MapSign_BuildPalette(gMapHeader.regionMapSectionId, sSignPalette, sSignEntries);
    else if (frame >= SIGN_PICTURE_FRAME && frame < SIGN_SHOW_FRAME)
        DrawSignPicture(windowId, (frame - SIGN_PICTURE_FRAME) * (SIGN_HEIGHT / SIGN_PICTURE_FRAMES));
    else if (frame == SIGN_SHOW_FRAME)
        ShowSign(windowId);
}
