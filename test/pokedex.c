#include "global.h"
#include "main.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "pokedex_plus_hgss.h"
#include "task.h"
#include "ui_kit.h"
#include "ui_theme.h"
#include "window.h"
#include "test/test.h"
#include "constants/rgb.h"

static void RunUntil(u32 key, u32 frames)
{
    gMain.newKeys = key;
    for (u32 i = 0; i < frames && gMain.callback2 != CB2_ReturnToFieldWithOpenMenu; i++)
    {
        gMain.callback2();
        gMain.newKeys = 0;
        VBlankIntrWait(); // a fade waits for the palettes to be copied
        if (gMain.vblankCallback)
            gMain.vblankCallback();
    }
}

TEST("Pokedex: the list and the search wear the kit's COLOR and DARK UI")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    u32 theme = 0, dark = 0;
    u16 kit[UI_KIT_COLOR_COUNT], list[16], search[16];
    u16 entry0;
    bool32 left;

    PARAMETRIZE { theme = UI_THEME_DEFAULT; dark = 1; }
    PARAMETRIZE { theme = UI_THEME_SILVER; dark = 0; }

    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
    ResetPaletteFade();
    ResetTasks();
    gPlttBufferUnfaded[0] = 0x1234;
    gMain.state = 0;
    SetMainCallback2(CB2_OpenPokedexPlusHGSS);
    RunUntil(0, 120);
    UiKit_GetPalette(kit);
    memcpy(list, &gPlttBufferUnfaded[BG_PLTT_ID(0)], sizeof(list));
    entry0 = list[0];
    RunUntil(SELECT_BUTTON, 120); // the search menu
    memcpy(search, &gPlttBufferUnfaded[BG_PLTT_ID(1)], sizeof(search));
    RunUntil(B_BUTTON, 120);      // back to the list
    RunUntil(B_BUTTON, 240);      // and out
    left = gMain.callback2 == CB2_ReturnToFieldWithOpenMenu;

    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.newKeys = 0;
    ResetTasks();

    EXPECT(left);
    EXPECT_EQ(entry0, 0x1234); // not the theme's to write
    EXPECT_EQ(list[1], kit[UI_KIT_WHITE]);
    EXPECT_EQ(list[9], kit[UI_KIT_LINE]);
    EXPECT_EQ(list[11], kit[UI_KIT_TAB]);
    EXPECT_EQ(list[12], kit[UI_KIT_PAGE]);
    EXPECT_EQ(list[14], RGB(24, 4, 5)); // the caught ball stays red
    EXPECT_EQ(list[15], kit[UI_KIT_TEXT]);
    EXPECT_EQ(search[10], kit[UI_KIT_TAB]);
    EXPECT_EQ(search[15], kit[UI_KIT_TEXT]);
}

TEST("Pokedex: the footprint is the page's text color")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    u32 palette, text = 0, other = 0;
    const u8 *tiles;
    bool32 left;

    GetSetPokedexFlag(JohtoToNationalOrder(1), FLAG_SET_SEEN);
    GetSetPokedexFlag(JohtoToNationalOrder(1), FLAG_SET_CAUGHT);
    gSaveBlock3Ptr->challengeSettings.darkUi = 1;
    ResetPaletteFade();
    ResetTasks();
    ResetPokedexScrollPositions();
    gMain.state = 0;
    SetMainCallback2(CB2_OpenPokedexPlusHGSS);
    RunUntil(0, 120);
    RunUntil(A_BUTTON, 200);
    palette = GetWindowAttribute(1, WINDOW_PALETTE_NUM); // WIN_FOOTPRINT
    tiles = (const u8 *)GetWindowAttribute(1, WINDOW_TILE_DATA);
    for (u32 i = 0; i < 4 * TILE_SIZE_4BPP; i++)
    {
        for (u32 shift = 0; shift < 8; shift += 4)
        {
            u32 pixel = (tiles[i] >> shift) & 0xF;

            if (pixel == 15)
                text++;
            else if (pixel != 0)
                other++;
        }
    }
    RunUntil(B_BUTTON, 200); // back to the list
    RunUntil(B_BUTTON, 240); // and out
    left = gMain.callback2 == CB2_ReturnToFieldWithOpenMenu;

    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.newKeys = 0;
    ResetTasks();

    EXPECT(left);
    EXPECT_EQ(palette, 0); // where 15 is the kit's text
    EXPECT_GT(text, 0);
    EXPECT_EQ(other, 0);
}
