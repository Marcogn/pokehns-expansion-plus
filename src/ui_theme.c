#include "global.h"
#include "constants/rgb.h"
#include "option_menu.h"
#include "palette.h"
#include "ui_theme.h"

// Starting colors drawn for this game in the plan's mockup (the "Palette"
// board of the canvas linked in docs/plans/ui-theme.md), inspired by the
// three versions, not copied from them. The hex in each comment is the
// mockup value; every channel but one is a multiple of 8, so RGB() is exact
// (Silver dark BG is the exception, noted on its line).
// Indexed [theme][dark]; DEFAULT has no row, it is today's look.
static const u16 sUiThemeColors[UI_THEME_COUNT][2][UI_COLOR_COUNT] =
{
    [UI_THEME_GOLD] = {
        [FALSE] = {
            [UI_COLOR_FRAME_DARK]  = RGB(11, 7, 2),   // #583810
            [UI_COLOR_FRAME]       = RGB(27, 20, 5),  // #D8A028
            [UI_COLOR_FRAME_LIGHT] = RGB(31, 28, 17), // #F8E088
            [UI_COLOR_BG]          = RGB(31, 31, 30), // #F8F8F0
            [UI_COLOR_TEXT]        = RGB(9, 8, 8),    // #484040
            [UI_COLOR_SHADOW]      = RGB(27, 26, 23), // #D8D0B8
            [UI_COLOR_ACCENT]      = RGB(24, 8, 4),   // #C04020
            [UI_COLOR_SELECT]      = RGB(31, 29, 21), // #F8E8A8
        },
        [TRUE] = {
            [UI_COLOR_FRAME_DARK]  = RGB(3, 2, 1),    // #181008
            [UI_COLOR_FRAME]       = RGB(25, 18, 5),  // #C89028
            [UI_COLOR_FRAME_LIGHT] = RGB(30, 25, 11), // #F0C858
            [UI_COLOR_BG]          = RGB(6, 5, 3),    // #302818
            [UI_COLOR_TEXT]        = RGB(31, 30, 27), // #F8F0D8
            [UI_COLOR_SHADOW]      = RGB(13, 10, 5),  // #685028
            [UI_COLOR_ACCENT]      = RGB(31, 20, 8),  // #F8A040
            [UI_COLOR_SELECT]      = RGB(10, 8, 4),   // #504020
        },
    },
    [UI_THEME_SILVER] = {
        [FALSE] = {
            [UI_COLOR_FRAME_DARK]  = RGB(7, 8, 10),   // #384050
            [UI_COLOR_FRAME]       = RGB(19, 20, 23), // #98A0B8
            [UI_COLOR_FRAME_LIGHT] = RGB(28, 29, 30), // #E0E8F0
            [UI_COLOR_BG]          = RGB(31, 31, 31), // #F8F8F8
            [UI_COLOR_TEXT]        = RGB(8, 9, 10),   // #404850
            [UI_COLOR_SHADOW]      = RGB(25, 26, 27), // #C8D0D8
            [UI_COLOR_ACCENT]      = RGB(7, 11, 20),  // #3858A0
            [UI_COLOR_SELECT]      = RGB(27, 28, 30), // #D8E0F0
        },
        [TRUE] = {
            [UI_COLOR_FRAME_DARK]  = RGB(2, 2, 3),    // #101018
            [UI_COLOR_FRAME]       = RGB(17, 18, 21), // #8890A8
            [UI_COLOR_FRAME_LIGHT] = RGB(25, 26, 28), // #C8D0E0
            [UI_COLOR_BG]          = RGB(5, 5, 7),    // #282838 (mockup #282C38: G 0x2C is not a multiple of 8)
            [UI_COLOR_TEXT]        = RGB(30, 30, 31), // #F0F0F8
            [UI_COLOR_SHADOW]      = RGB(10, 11, 13), // #505868
            [UI_COLOR_ACCENT]      = RGB(18, 22, 30), // #90B0F0
            [UI_COLOR_SELECT]      = RGB(8, 9, 11),   // #404858
        },
    },
    [UI_THEME_CRYSTAL] = {
        [FALSE] = {
            [UI_COLOR_FRAME_DARK]  = RGB(3, 9, 11),   // #184858
            [UI_COLOR_FRAME]       = RGB(9, 20, 24),  // #48A0C0
            [UI_COLOR_FRAME_LIGHT] = RGB(22, 29, 30), // #B0E8F0
            [UI_COLOR_BG]          = RGB(30, 31, 31), // #F0F8F8
            [UI_COLOR_TEXT]        = RGB(6, 8, 9),    // #304048
            [UI_COLOR_SHADOW]      = RGB(23, 27, 28), // #B8D8E0
            [UI_COLOR_ACCENT]      = RGB(12, 10, 24), // #6050C0
            [UI_COLOR_SELECT]      = RGB(25, 30, 31), // #C8F0F8
        },
        [TRUE] = {
            [UI_COLOR_FRAME_DARK]  = RGB(1, 3, 4),    // #081820
            [UI_COLOR_FRAME]       = RGB(7, 19, 23),  // #3898B8
            [UI_COLOR_FRAME_LIGHT] = RGB(17, 27, 29), // #88D8E8
            [UI_COLOR_BG]          = RGB(2, 5, 6),    // #102830
            [UI_COLOR_TEXT]        = RGB(28, 31, 31), // #E0F8F8
            [UI_COLOR_SHADOW]      = RGB(5, 10, 12),  // #285060
            [UI_COLOR_ACCENT]      = RGB(21, 20, 31), // #A8A0F8
            [UI_COLOR_SELECT]      = RGB(4, 9, 11),   // #204858
        },
    },
};

// Single accessor for the COLOR option, the counterpart of IsDarkUiEnabled()
// (src/item_menu.c): no screen reads the save bits itself.
enum UiTheme GetUiTheme(void)
{
    return gSaveBlock3Ptr->extraOptions.uiTheme;
}

const u16 *GetUiThemeColors(void)
{
    enum UiTheme theme = GetUiTheme();

    if (theme == UI_THEME_DEFAULT)
        return NULL;
    return sUiThemeColors[theme][IsDarkUiEnabled() ? TRUE : FALSE];
}

u16 MixUiThemeColor(u16 a, u16 b, u32 num)
{
    s32 ra = a & 31, ga = (a >> 5) & 31, ba = (a >> 10) & 31;
    s32 rb = b & 31, gb = (b >> 5) & 31, bb = (b >> 10) & 31;

    return RGB(ra + (rb - ra) * (s32)num / 8,
               ga + (gb - ga) * (s32)num / 8,
               ba + (bb - ba) * (s32)num / 8);
}

void ApplyUiThemeEntries(u16 *palette, const u16 *theme, const struct UiThemeEntry *entries, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++)
        palette[entries[i].index] = MixUiThemeColor(theme[entries[i].role], theme[entries[i].mixRole], entries[i].mix);
}

void ApplyUiThemeToLoadedBgPalette(u32 palNum, const u16 *theme, const struct UiThemeEntry *entries, u32 count)
{
    u16 pal[PLTT_SIZE_4BPP / sizeof(u16)];

    CpuCopy16(&gPlttBufferUnfaded[BG_PLTT_ID(palNum)], pal, sizeof(pal));
    ApplyUiThemeEntries(pal, theme, entries, count);
    // Entry 0 is left alone: no table themes it, and in pal 0 it is the
    // backdrop. The HGSS Pokedex loads its palettes from entry 1 on, so the
    // unfaded buffer still holds the file's magenta there; writing it back
    // showed through the "VU" letters of the CRY page.
    LoadPalette(pal + 1, BG_PLTT_ID(palNum) + 1, sizeof(pal) - PLTT_SIZEOF(1));
}
