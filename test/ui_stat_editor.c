#include "global.h"
#include "event_data.h"
#include "main.h"
#include "overworld.h"
#include "script.h"
#include "palette.h"
#include "pokemon.h"
#include "string_util.h"
#include "task.h"
#include "ui_kit.h"
#include "ui_stat_editor.h"
#include "ui_theme.h"
#include "test/test.h"

// Before the screen takes over, only its opening task and the fade run.
static void CB2_WaitForStatEditor(void)
{
    RunTasks();
    UpdatePaletteFade();
}

static void PressOn(u32 key, u32 frames)
{
    gMain.newKeys = key;
    gMain.newAndRepeatedKeys = key;
    for (u32 i = 0; i < frames && gMain.callback2 != CB2_ReturnToField; i++)
    {
        gMain.callback2();
        gMain.newKeys = 0;
        gMain.newAndRepeatedKeys = 0;
        VBlankIntrWait();
    }
}

TEST("Stat editor: it wears the UI kit's colors, and its keys still edit the Pokémon")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    u32 theme = 0, dark = 0, ev, frames = 0;
    u16 kit[UI_KIT_COLOR_COUNT], shown[UI_KIT_COLOR_COUNT], backdrop;
    bool32 closed;

    PARAMETRIZE { theme = UI_THEME_DEFAULT; dark = 0; }
    PARAMETRIZE { theme = UI_THEME_GOLD; dark = 1; }

    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
    ResetPaletteFade();
    ResetTasks();
    ZeroPlayerPartyMons();
    CreateMonWithIVs(&gPlayerParty[0], SPECIES_TYPHLOSION, 50, 0, OTID_STRUCT_PLAYER_ID, 7);
    CalculateMonStats(&gPlayerParty[0]);
    gSpecialVar_0x8004 = 0;
    gSpecialVar_0x8005 = 0;

    SetVBlankCallback(TransferPlttBuffer); // a fade waits for the copy
    OpenStatEditor();
    gMain.callback2 = CB2_WaitForStatEditor;
    PressOn(0, 80);
    UiKit_GetPalette(kit);
    memcpy(shown, &gPlttBufferUnfaded[BG_PLTT_ID(15)], sizeof(shown));
    backdrop = gPlttBufferUnfaded[0];
    PressOn(A_BUTTON, 3); // edit HP's EVs
    PressOn(DPAD_RIGHT, 3);
    PressOn(B_BUTTON, 3);
    PressOn(B_BUTTON, 120);
    closed = gMain.callback2 == CB2_ReturnToField;
    ev = GetMonData(&gPlayerParty[0], MON_DATA_HP_EV);

    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.newKeys = 0;
    gFieldCallback = NULL;
    UnlockPlayerFieldControls();

    EXPECT(closed);
    EXPECT_EQ(ev, 1);
    for (frames = 0; frames < UI_KIT_COLOR_COUNT; frames++)
        EXPECT_EQ(shown[frames], kit[frames]);
    EXPECT_EQ(backdrop, kit[UI_KIT_PAGE]);
}
