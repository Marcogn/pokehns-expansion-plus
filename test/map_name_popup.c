#include "global.h"
#include "malloc.h"
#include "map_name_popup.h"
#include "overworld.h"
#include "region_map.h"
#include "string_util.h"
#include "text.h"
#include "ui_kit.h"
#include "ui_theme.h"
#include "constants/region_map_sections.h"
#include "test/test.h"
#include "contrast.h"

static bool32 IsBetween(u32 mapSec, u32 first, u32 last)
{
    return mapSec >= first && mapSec <= last;
}

TEST("Place sign: Johto and Kanto are named by the place, the others are not")
{
    u32 i;

    for (i = 0; i < MAPSEC_NONE; i++)
    {
        const u8 *region = MapSign_GetRegionName(i);

        if (IsBetween(i, KANTO_MAPSEC_START, KANTO_MAPSEC_END))
            EXPECT_EQ(StringCompare(region, COMPOUND_STRING("Kanto")), 0);
        else if (IsBetween(i, JOHTO_MAPSEC_START, JOHTO_MAPSEC_END) && !IsBetween(i, HISUI_MAPSEC_START, HISUI_MAPSEC_END))
            EXPECT_EQ(StringCompare(region, COMPOUND_STRING("Johto")), 0);
        else
            EXPECT(region == NULL);
    }
    // The same picture, two regions.
    EXPECT_NE(StringCompare(MapSign_GetRegionName(MAPSEC_GOLDENROD_CITY), MapSign_GetRegionName(MAPSEC_CELADON_CITY)), 0);
    EXPECT(MapSign_GetRegionName(MAPSEC_BATTLE_FRONTIER) == NULL);
    EXPECT(MapSign_GetRegionName(MAPSEC_SINJOH_RUINS) == NULL);
}

TEST("Place sign: every name stays on the tab")
{
    u8 name[32];
    u32 i;

    for (i = 0; i < MAPSEC_NONE; i++)
    {
        GetMapName(name, i, 0);
        // Last column of the last letter (its width counts the gap after it)
        // and of the tab, 6 pixels in at the letters' last row.
        EXPECT_LE(54 + GetStringWidth(MapSign_GetNameFont(name), name, 0) - 2, MapSign_GetEnd(name) - 1 - 6);
        EXPECT_LE(MapSign_GetEnd(name) + 1, MAP_SIGN_TILES_WIDE * 8 - 1);
    }
}

TEST("Place sign: the pictures keep their colors beside the kit's")
{
    static const u8 sKitEntries[] = {UI_KIT_WHITE, UI_KIT_GREY, UI_KIT_BASE, UI_KIT_TAB, UI_KIT_BAND_LIT};
    u16 kit[UI_KIT_COLOR_COUNT], palette[UI_KIT_COLOR_COUNT];
    u8 entries[16];
    u32 i, j;

    UiKit_GetPalette(kit);
    for (i = 0; i < MAPSEC_NONE; i++)
    {
        // The old town's Bellsprout has two colors too many, 11 pixels of 870.
        EXPECT_LE(MapSign_BuildPalette(i, palette, entries), 11);
        for (j = 0; j < ARRAY_COUNT(sKitEntries); j++)
            EXPECT_EQ(palette[sKitEntries[j]], kit[sKitEntries[j]]);
    }
    EXPECT_EQ(MapSign_BuildPalette(MAPSEC_NEW_BARK_TOWN, palette, entries), 0);
    EXPECT_EQ(MapSign_BuildPalette(MAPSEC_ROUTE_26, palette, entries), 0);
}

TEST("Place sign: a place has its own picture, or that of its kind")
{
    const struct MapSignArt *art = MapSign_GetArt(MAPSEC_CHERRYGROVE_CITY);

    EXPECT_EQ(art->x, -3);
    EXPECT_EQ(art->y, -9);
    EXPECT(art->flip);
    art = MapSign_GetArt(MAPSEC_ROUTE_30);
    EXPECT_EQ(art->y, -6);
    EXPECT(!art->flip);
    EXPECT(MapSign_GetArt(MAPSEC_ROUTE_30) == MapSign_GetArt(MAPSEC_ROUTE_31));
}

TEST("Place sign: no two places of Kanto share a picture")
{
    u16 *colors = AllocZeroed(MAPSEC_NONE * UI_KIT_COLOR_COUNT * sizeof(u16));
    u8 entries[16];
    u32 i, j, count = 0;

    for (i = 0; i < MAPSEC_NONE; i++)
    {
        u16 *palette = &colors[count * UI_KIT_COLOR_COUNT];

        if (!MapSign_HasOwnPicture(i))
            continue;
        // Every color kept, and different from those of all the others.
        EXPECT_EQ(MapSign_BuildPalette(i, palette, entries), 0);
        for (j = 0; j < count; j++)
            EXPECT_NE(memcmp(palette, &colors[j * UI_KIT_COLOR_COUNT], UI_KIT_COLOR_COUNT * sizeof(u16)), 0);
        count++;
    }
    // 41 of Kanto, Routes 26 to 28 and Victory Road.
    EXPECT_EQ(count, 45);
    for (i = MAPSEC_ROUTE_1; i <= MAPSEC_ROUTE_22; i++)
        EXPECT(MapSign_HasOwnPicture(i));
    EXPECT(MapSign_HasOwnPicture(MAPSEC_VICTORY_ROAD_HNS));
    EXPECT(!MapSign_HasOwnPicture(MAPSEC_ROUTE_29));
    Free(colors);
}

TEST("Place sign: name and region can be read in every color and mode")
{
    u32 theme = 0, dark = 0;
    u16 palette[UI_KIT_COLOR_COUNT];
    u8 entries[16];

    for (u32 i = 0; i < UI_THEME_COUNT * 2; i++)
        PARAMETRIZE { theme = i / 2; dark = i % 2; }

    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
    MapSign_BuildPalette(MAPSEC_NEW_BARK_TOWN, palette, entries);
    EXPECT_GE(Contrast(palette[UI_KIT_WHITE], palette[UI_KIT_TAB]), 45);
    EXPECT_GE(Contrast(palette[UI_KIT_RIM], palette[UI_KIT_TAB]), 30);
}
