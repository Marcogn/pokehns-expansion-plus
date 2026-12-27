#include "global.h"
#include "battle.h"
#include "battle_bg.h"
#include "battle_panel.h"
#include "battle_script_commands.h"
#include "battle_scripts.h"
#include "bg.h"
#include "event_data.h"
#include "main.h"
#include "palette.h"
#include "window.h"
#include "test/test.h"
#include "constants/battle_script_commands.h"

// The two questions after a catch. The runner's battles are recorded ones,
// which skip them: the commands are run by hand here.

static void RunCommand(void)
{
    gBattleScriptingCommandsTable[gBattlescriptCurrInstr[0]]();
}

TEST("Caught Pokémon: with NICKNAMES off the question is never printed (#311)")
{
    u32 skip = 0, nuzlocke = 0;

    PARAMETRIZE { skip = FALSE; nuzlocke = FALSE; }
    PARAMETRIZE { skip = TRUE;  nuzlocke = FALSE; }
    PARAMETRIZE { skip = TRUE;  nuzlocke = TRUE; } // compulsory nicknames win over the option

    FlagClear(FLAG_END_NUZLOCKE);
    gSaveBlock3Ptr->challengeSettings.skipNicknamePrompt = skip;
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke = nuzlocke;
    gSaveBlock3Ptr->challengeSettings.tx_Nuzlocke_Nicknaming = nuzlocke;

    gBattleCommunication[0] = 5; // as the Pokédex page of a new species leaves it
    gBattlescriptCurrInstr = BattleScript_TryNicknameCaughtMon;
    while (gBattlescriptCurrInstr[0] != B_SCR_OP_PRINTSTRING && gBattlescriptCurrInstr != BattleScript_GiveCaughtMon)
        RunCommand();

    EXPECT_EQ(gBattlescriptCurrInstr == BattleScript_GiveCaughtMon, skip && !nuzlocke);
    // givecaughtmon has to start from its first state.
    EXPECT_EQ(gBattleCommunication[0], 0);
}

TEST("Caught Pokémon: no button skips the compulsory nickname of a Nuzlocke (#327)")
{
    static const u8 sNickname[] = { B_SCR_OP_TRYGIVECAUGHTMONNICK };
    u32 keys = 0, cursor = 0;

    PARAMETRIZE { keys = 0; cursor = 0; }
    PARAMETRIZE { keys = A_BUTTON; cursor = 0; }
    PARAMETRIZE { keys = A_BUTTON; cursor = 1; } // an earlier question's No
    PARAMETRIZE { keys = B_BUTTON; cursor = 0; }

    FlagClear(FLAG_END_NUZLOCKE);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke = TRUE;
    gSaveBlock3Ptr->challengeSettings.tx_Nuzlocke_Nicknaming = TRUE;

    BattleInitBgsAndWindows();
    gBattlescriptCurrInstr = sNickname;
    gBattleCommunication[MULTIUSE_STATE] = 0;
    gBattleCommunication[CURSOR_POSITION] = cursor;
    gMain.newKeys = 0;
    RunCommand(); // the fade
    gMain.newKeys = keys;
    RunCommand();
    gMain.newKeys = 0;

    EXPECT_EQ(gBattleCommunication[MULTIUSE_STATE], 2); // the naming screen, after the fade
    EXPECT_EQ(gBattlescriptCurrInstr, sNickname);

    ResetPaletteFade();
    FreeAllWindowBuffers();
}

static bool32 IsYesNoOnScreen(void)
{
    const struct WindowTemplate *window = &gWindows[B_WIN_YESNO].window;
    const u16 *tilemap = GetBgTilemapBuffer(window->bg);

    return tilemap[window->tilemapTop * 32 + window->tilemapLeft] != 0;
}

TEST("Caught Pokémon: the Yes/No box goes away with every answer (#322)")
{
    static const u8 sNickname[] = { B_SCR_OP_TRYGIVECAUGHTMONNICK };
    static const u8 sParty[] = { B_SCR_OP_GIVECAUGHTMON, 0, 0, 0, 0 };
    const u8 *command = NULL;
    u32 state = 0, answer = 0;

    for (u32 i = 0; i < 3; i++)
    {
        PARAMETRIZE { command = sNickname; state = 0; answer = i; }
        PARAMETRIZE { command = sParty; state = GIVECAUGHTMON_ASK_ADD_TO_PARTY; answer = i; }
    }

    BattleInitBgsAndWindows();
    gBattlescriptCurrInstr = command;
    gBattleCommunication[MULTIUSE_STATE] = state;
    gMain.newKeys = 0;
    RunCommand();
    EXPECT(IsYesNoOnScreen());
    if (answer == 1) // No with the cursor, rather than with B
    {
        gMain.newKeys = DPAD_DOWN;
        RunCommand();
        EXPECT(IsYesNoOnScreen());
    }
    gMain.newKeys = answer == 2 ? B_BUTTON : A_BUTTON;
    RunCommand();
    gMain.newKeys = 0;
    EXPECT(!IsYesNoOnScreen());

    ResetPaletteFade();
    FreeAllWindowBuffers();
}
