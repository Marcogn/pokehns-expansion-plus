#include "global.h"
#include "main.h"
#include "main_menu.h"
#include "palette.h"
#include "save.h"
#include "task.h"
#include "title_screen.h"
#include "ui_kit.h"
#include "ui_theme.h"
#include "test/test.h"

static void RunMenu(u32 key, u32 frames)
{
    gMain.newKeys = key;
    for (u32 i = 0; i < frames && gMain.callback2 != CB2_InitTitleScreen; i++)
    {
        gMain.callback2();
        gMain.newKeys = 0;
        VBlankIntrWait(); // a fade waits for the palettes to be copied
    }
}

TEST("Main menu: it wears the COLOR and DARK UI of the save that is loaded")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    IntrCallback testHBlank = gMain.hblankCallback;
    u8 status = gSaveFileStatus;
    u32 theme = 0, dark = 0;
    u16 kit[UI_KIT_COLOR_COUNT], shown[UI_KIT_COLOR_COUNT], backdrop;
    bool32 left;

    PARAMETRIZE { theme = UI_THEME_DEFAULT; dark = 0; }
    PARAMETRIZE { theme = UI_THEME_SILVER; dark = 1; }

    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
    gSaveFileStatus = SAVE_STATUS_OK;
    ResetPaletteFade();
    ResetTasks();

    CB2_InitMainMenu();
    RunMenu(0, 80);
    UiKit_GetPalette(kit);
    memcpy(shown, &gPlttBufferUnfaded[BG_PLTT_ID(15)], sizeof(shown));
    backdrop = gPlttBufferUnfaded[0];
    RunMenu(B_BUTTON, 80); // back to the title screen
    left = gMain.callback2 == CB2_InitTitleScreen;

    SetVBlankCallback(testVBlank);
    SetHBlankCallback(testHBlank);
    gMain.callback2 = testCallback;
    gMain.newKeys = 0;
    gSaveFileStatus = status;

    EXPECT(left);
    for (u32 i = 0; i < UI_KIT_COLOR_COUNT; i++)
        EXPECT_EQ(shown[i], kit[i]);
    EXPECT_EQ(backdrop, kit[UI_KIT_PAGE]);
}
