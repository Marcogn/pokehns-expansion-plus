#include "global.h"
#include "main.h"
#include "naming_screen.h"
#include "palette.h"
#include "string_util.h"
#include "task.h"
#include "ui_kit.h"
#include "ui_theme.h"
#include "test/test.h"
#include "constants/characters.h"

static void CB2_AfterNaming(void)
{
}

static void PressOn(u32 key, u32 frames)
{
    gMain.newKeys = key;
    for (u32 i = 0; i < frames && gMain.callback2 != CB2_AfterNaming; i++)
    {
        gMain.callback2();
        gMain.newKeys = 0;
        VBlankIntrWait(); // a fade waits for the palettes to be copied
    }
}

TEST("Naming screen: it wears the COLOR and DARK UI, and a name can still be typed")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    u32 theme = 0, dark = 0;
    u16 kit[UI_KIT_COLOR_COUNT], shown[UI_KIT_COLOR_COUNT];
    u8 name[16];
    bool32 left;

    PARAMETRIZE { theme = UI_THEME_DEFAULT; dark = 1; }
    PARAMETRIZE { theme = UI_THEME_CRYSTAL; dark = 0; }

    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
    ResetPaletteFade();
    ResetTasks();
    name[0] = EOS;

    DoNamingScreen(NAMING_SCREEN_BOX, name, 0, 0, 0, 0, CB2_AfterNaming);
    PressOn(0, 80);
    UiKit_GetPalette(kit);
    memcpy(shown, &gPlttBufferUnfaded[BG_PLTT_ID(10)], sizeof(shown));
    PressOn(A_BUTTON, 40);    // the first key, A
    PressOn(SELECT_BUTTON, 80); // the page it changes to is already lower case
    PressOn(A_BUTTON, 40);
    PressOn(START_BUTTON, 40); // to OK
    PressOn(A_BUTTON, 120);
    left = gMain.callback2 == CB2_AfterNaming;
    ResetTasks(); // the screen leaves its input tasks to the next one

    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.newKeys = 0;

    EXPECT(left);
    EXPECT_EQ(StringLength(name), 2);
    EXPECT_EQ(name[0], CHAR_A);
    for (u32 i = 0; i < UI_KIT_COLOR_COUNT; i++)
        EXPECT_EQ(shown[i], kit[i]);
}
