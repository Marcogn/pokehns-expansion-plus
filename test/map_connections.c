#include "global.h"
#include "bg.h"
#include "decompress.h"
#include "dma3.h"
#include "fieldmap.h"
#include "malloc.h"
#include "overworld.h"
#include "palette.h"
#include "task.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "test/test.h"

static const struct BgTemplate sMapBg[] = {{.bg = 2, .charBaseIndex = 0, .mapBaseIndex = 29}};

static const struct MapLayout *LayoutOf(u16 map)
{
    return Overworld_GetMapHeaderByGroupAndId(map >> 8, map & 0xFF)->mapLayout;
}

static bool32 IsPrimaryPaletteShown(const struct MapLayout *layout)
{
    // Color 0 is always black (LoadTilesetPalette).
    return memcmp(&gPlttBufferUnfaded[1], &((const u16 *)layout->primaryTileset->palettes)[1],
                  GetNumPalsInPrimary(layout) * PLTT_SIZE_4BPP - 2) == 0;
}

static bool32 ArePrimaryTilesShown(const struct MapLayout *layout)
{
    const struct Tileset *tileset = layout->primaryTileset;
    void *tiles;
    bool32 same;

    if (!tileset->isCompressed)
        return memcmp((void *)BG_VRAM, tileset->tiles, 0x1000) == 0;
    tiles = Alloc(GetDecompressedDataSize(tileset->tiles));
    DecompressDataWithHeaderWram(tileset->tiles, tiles);
    same = memcmp((void *)BG_VRAM, tiles, 0x1000) == 0;
    Free(tiles);
    return same;
}

static bool32 Cross(u16 from, u16 to)
{
    bool32 changed;
    u32 i;

    ResetTasks();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sMapBg, ARRAY_COUNT(sMapBg));
    CpuFill16(0, (void *)BG_VRAM, 0x1000);
    CpuFill16(RGB_RED, gPlttBufferUnfaded, PLTT_SIZE_4BPP * NUM_PALS_TOTAL);
    changed = LoadConnectedMapTilesets(LayoutOf(from)->primaryTileset, LayoutOf(to));
    for (i = 0; i < 4; i++)
    {
        // As in the game, at the start of the v-blank: past line 224 it does
        // nothing, and the buffer still to be copied counted as a leak.
        while (REG_VCOUNT != 160)
            ;
        ProcessDma3Requests();
    }
    for (i = 0; i < 4; i++)
        RunTasks();
    ResetTasks();
    return changed;
}

// The next test may show a screen: no palettes left over from the maps.
static void ClearPalettes(void)
{
    CpuFill16(RGB_BLACK, gPlttBufferUnfaded, PLTT_SIZE);
    CpuFill16(RGB_BLACK, gPlttBufferFaded, PLTT_SIZE);
}

TEST("Map connections: a map with another primary tileset brings its tiles and palettes")
{
    u16 from = 0, to = 0;
    bool32 changed, palettes, tiles;

    PARAMETRIZE { from = MAP_ECRUTEAK_CITY_HNS; to = MAP_ROUTE37_HNS; }
    PARAMETRIZE { from = MAP_ROUTE37_HNS; to = MAP_ECRUTEAK_CITY_HNS; }
    PARAMETRIZE { from = MAP_ROUTE32_HNS; to = MAP_ROUTE33_HNS; }

    EXPECT(LayoutOf(from)->primaryTileset != LayoutOf(to)->primaryTileset);
    changed = Cross(from, to);
    palettes = IsPrimaryPaletteShown(LayoutOf(to));
    tiles = ArePrimaryTilesShown(LayoutOf(to));
    ClearPalettes();
    EXPECT(changed);
    EXPECT(palettes);
    EXPECT(tiles);
}

TEST("Map connections: a map with the same primary tileset loads only the secondary one")
{
    const struct MapLayout *route31 = LayoutOf(MAP_ROUTE31_HNS);
    bool32 changed;
    u32 primary, secondary;

    EXPECT(LayoutOf(MAP_ROUTE30_HNS)->primaryTileset == route31->primaryTileset);
    changed = Cross(MAP_ROUTE30_HNS, MAP_ROUTE31_HNS);
    primary = gPlttBufferUnfaded[1];
    secondary = memcmp(&gPlttBufferUnfaded[BG_PLTT_ID(GetNumPalsInPrimary(route31))], gPlttBufferUnfaded, PLTT_SIZE_4BPP);
    ClearPalettes();
    EXPECT(!changed);
    EXPECT_EQ(primary, RGB_RED);
    EXPECT_NE(secondary, 0);
}
