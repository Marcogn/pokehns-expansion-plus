#include "global.h"
#include "palette.h"
#include "ui_theme.h"
#include "test/test.h"
#include "constants/rgb.h"

TEST("COLOR option: a palette of its own for each theme, light and dark, none with DEFAULT")
{
    const u16 *themes[UI_THEME_COUNT * 2];

    gSaveBlock3Ptr->extraOptions.uiTheme = UI_THEME_DEFAULT;
    EXPECT(GetUiThemeColors() == NULL);
    for (u32 i = 0; i < (UI_THEME_COUNT - 1) * 2; i++)
    {
        gSaveBlock3Ptr->extraOptions.uiTheme = UI_THEME_GOLD + i / 2;
        gSaveBlock3Ptr->challengeSettings.darkUi = i % 2;
        themes[i] = GetUiThemeColors();
        EXPECT(themes[i] != NULL);
        EXPECT_NE(themes[i][UI_COLOR_BG], themes[i][UI_COLOR_TEXT]);
        for (u32 j = 0; j < i; j++)
            EXPECT(themes[i] != themes[j]);
    }
    gSaveBlock3Ptr->challengeSettings.darkUi = FALSE;
}

TEST("COLOR option: the mix of two colors, channel by channel")
{
    EXPECT_EQ(MixUiThemeColor(RGB(0, 31, 8), RGB(16, 0, 8), 0), RGB(0, 31, 8));
    EXPECT_EQ(MixUiThemeColor(RGB(0, 31, 8), RGB(16, 0, 8), 8), RGB(16, 0, 8));
    EXPECT_EQ(MixUiThemeColor(RGB(0, 24, 8), RGB(16, 0, 8), 4), RGB(8, 12, 8));
}

TEST("COLOR option: only the listed entries of a loaded palette change, never the first")
{
    static const struct UiThemeEntry sEntries[] = { UI_THEME_ENTRY(0, BG), UI_THEME_ENTRY(2, TEXT), UI_THEME_MIX(5, TEXT, BG, 4) };
    u16 colors[UI_COLOR_COUNT] = { [UI_COLOR_BG] = RGB(30, 30, 30), [UI_COLOR_TEXT] = RGB(2, 4, 6) };
    u16 palette[16];

    for (u32 i = 0; i < ARRAY_COUNT(palette); i++)
        palette[i] = RGB(i, 0, 31);
    LoadPalette(palette, BG_PLTT_ID(3), sizeof(palette));
    ApplyUiThemeToLoadedBgPalette(3, colors, sEntries, ARRAY_COUNT(sEntries));
    for (u32 i = 0; i < ARRAY_COUNT(palette); i++)
    {
        u16 expected = i == 2 ? RGB(2, 4, 6) : i == 5 ? RGB(16, 17, 18) : RGB(i, 0, 31);
        EXPECT_EQ(gPlttBufferUnfaded[BG_PLTT_ID(3) + i], expected);
    }
}
