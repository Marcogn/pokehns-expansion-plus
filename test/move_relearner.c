#include "global.h"
#include "event_data.h"
#include "list_menu.h"
#include "main.h"
#include "move_relearner.h"
#include "move_relearner_screen.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "string_util.h"
#include "test/test.h"
#include "constants/moves.h"
#include "constants/rgb.h"

static void CB2_AfterRelearner(void)
{
}

// Runs the real screen with a key held for its first frame.
static void PressOn(u32 key, u32 frames)
{
    gMain.newKeys = key;
    gMain.newAndRepeatedKeys = key;
    for (u32 i = 0; i < frames && gMain.callback2 != CB2_AfterRelearner; i++)
    {
        gMain.callback2();
        gMain.newKeys = 0;
        gMain.newAndRepeatedKeys = 0;
        VBlankIntrWait(); // a fade waits for the palettes to be copied
    }
}

static void OpenRelearner(enum RelearnMode mode)
{
    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("TEST"));
    ZeroPlayerPartyMons();
    CreateMonWithIVs(&gPlayerParty[0], SPECIES_TYPHLOSION, 60, 0, OTID_STRUCT_PLAYER_ID, 7);
    CalculateMonStats(&gPlayerParty[0]);
    CalculatePlayerPartyCount();
    gSpecialVar_0x8004 = 0;
    gRelearnMode = mode;
    gMoveRelearnerState = MOVE_RELEARNER_LEVEL_UP_MOVES;
    gInitialSummaryScreenCallback = CB2_AfterRelearner;
    gMain.callback2 = CB2_InitLearnMove;
    PressOn(0, 40);
}

// Gives up, which goes to the summary, and leaves it.
static void CloseRelearner(void)
{
    PressOn(B_BUTTON, 400); // the question, whatever the text speed
    PressOn(A_BUTTON, 200); // yes: back to the summary
    PressOn(B_BUTTON, 200);
}

TEST("Relearner: CANCEL is last, SELECT shows the contest data, and the messages keep the name")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    struct RelearnerScreenTestState first = {0}, cancel = {0}, contest = {0}, giveUp = {0}, back = {0};
    u8 nickname[POKEMON_NAME_BUFFER_SIZE], shown[POKEMON_NAME_BUFFER_SIZE];
    bool32 open, closed;

    OpenRelearner(RELEARN_MODE_PSS_PAGE_BATTLE_MOVES);
    open = RelearnerScreen_TestGetState(&first);
    PressOn(DPAD_UP, 5);
    RelearnerScreen_TestGetState(&cancel);
    PressOn(SELECT_BUTTON, 5);
    RelearnerScreen_TestGetState(&contest);
    PressOn(B_BUTTON, 400);
    RelearnerScreen_TestGetState(&giveUp);
    StringCopy(shown, gStringVar1);
    PressOn(B_BUTTON, 10);
    RelearnerScreen_TestGetState(&back);
    GetMonData(&gPlayerParty[0], MON_DATA_NICKNAME, nickname);
    CloseRelearner();
    closed = gMain.callback2 == CB2_AfterRelearner;

    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.newKeys = 0;

    EXPECT(open);
    EXPECT(closed);
    EXPECT_NE(first.chosenMove, (u16)LIST_CANCEL);
    EXPECT_EQ(first.cursorRow, 0);
    EXPECT_EQ(cancel.chosenMove, (u16)LIST_CANCEL);
    EXPECT_EQ(cancel.cursorRow, RELEARNER_ROWS - 1);
    EXPECT(!cancel.contest);
    EXPECT(contest.contest);
    EXPECT(giveUp.messageShown);
    EXPECT(!back.messageShown);
    // The plates print numbers: not where the name of the message is.
    EXPECT_EQ(StringCompare(shown, nickname), 0);
}

TEST("Relearner: the dots count the categories with moves, and an NPC's has one only")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    struct RelearnerScreenTestState level = {0}, tutor = {0}, script = {0};

    FlagSet(FLAG_TUTOR_MOVES_UNLOCKED);
    OpenRelearner(RELEARN_MODE_PSS_PAGE_BATTLE_MOVES);
    RelearnerScreen_TestGetState(&level);
    PressOn(DPAD_RIGHT, 5);
    RelearnerScreen_TestGetState(&tutor);
    CloseRelearner();

    OpenRelearner(RELEARN_MODE_SCRIPT);
    RelearnerScreen_TestGetState(&script);
    CloseRelearner();

    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.newKeys = 0;

    EXPECT_EQ(level.page, 0);
    EXPECT_GE(level.pageCount, 2);
    EXPECT_EQ(tutor.page, 1);
    EXPECT_EQ(tutor.pageCount, level.pageCount);
    EXPECT_EQ(script.pageCount, 0);
}

// Opening takes several frames: shown before the fade in, the screen flashed and
// then came back from black, as if it had opened twice.
TEST("Relearner: nothing is shown until the fade in")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    u32 shown = 0, faded = 0, loaded = 0;

    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("TEST"));
    ZeroPlayerPartyMons();
    CreateMonWithIVs(&gPlayerParty[0], SPECIES_TYPHLOSION, 60, 0, OTID_STRUCT_PLAYER_ID, 7);
    CalculatePlayerPartyCount();
    gSpecialVar_0x8004 = 0;
    gRelearnMode = RELEARN_MODE_PSS_PAGE_BATTLE_MOVES;
    gMoveRelearnerState = MOVE_RELEARNER_LEVEL_UP_MOVES;
    gInitialSummaryScreenCallback = CB2_AfterRelearner;
    // The caller has faded to black.
    CpuFill16(RGB_BLACK, gPlttBufferFaded, PLTT_SIZE);
    CpuFill16(RGB_BLACK, (void *)PLTT, PLTT_SIZE);
    CB2_InitLearnMove();
    for (u32 i = 0; i < PLTT_BUFFER_SIZE; i++)
    {
        shown += ((vu16 *)PLTT)[i] != RGB_BLACK;
        faded += gPlttBufferFaded[i] != RGB_BLACK;
        loaded += gPlttBufferUnfaded[i] != RGB_BLACK;
    }
    gMain.callback2 = CB2_MoveRelearnerMain;
    PressOn(0, 40);
    CloseRelearner();

    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.newKeys = 0;

    EXPECT_GT(loaded, 0);
    EXPECT_EQ(shown, 0);
    EXPECT_EQ(faded, 0);
}
