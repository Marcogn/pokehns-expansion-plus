#include "global.h"
#include "battle.h"
#include "battle_bg.h"
#include "battle_panel.h"
#include "battle_script_commands.h"
#include "battle_scripts.h"
#include "bg.h"
#include "event_data.h"
#include "main.h"
#include "malloc.h"
#include "palette.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "window.h"
#include "test/test.h"
#include "constants/battle_script_commands.h"
#include "constants/species.h"
#include "constants/vars.h"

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

TEST("Caught Pokémon: the one sent away to make room is said to go to the box it went to")
{
    static const u8 sParty[] = { B_SCR_OP_GIVECAUGHTMON, 0, 0, 0, 0 };
    struct Pokemon *mon = &gPlayerParty[0];
    u32 inCurrent = 0;
    bool32 rightBox, inBox;

    PARAMETRIZE { inCurrent = IN_BOX_COUNT; } // full: it goes to the next one
    PARAMETRIZE { inCurrent = 0; }

    gBattleStruct = AllocZeroed(sizeof(*gBattleStruct));
    ResetPokemonStorageSystem();
    gPokemonStoragePtr->currentBox = 8;
    VarSet(VAR_PC_BOX_TO_SEND_MON, 8);
    ZeroPlayerPartyMons();
    CreateMon(mon, SPECIES_WOBBUFFET, 5, 0, OTID_STRUCT_PLAYER_ID);
    for (u32 i = 0; i < inCurrent; i++)
        *GetBoxedMonPtr(8, i) = mon->box;

    gSelectedMonPartyId = 0;
    gBattlescriptCurrInstr = sParty;
    gBattleCommunication[MULTIUSE_STATE] = GIVECAUGHTMON_HANDLE_CHOSEN_MON;
    RunCommand();
    rightBox = StringCompare(gStringVar1, GetBoxNamePtr(inCurrent == 0 ? 8 : 9)) == 0;
    inBox = GetBoxMonData(GetBoxedMonPtr(inCurrent == 0 ? 8 : 9, 0), MON_DATA_SPECIES) == SPECIES_WOBBUFFET;

    FREE_AND_SET_NULL(gBattleStruct);
    ResetPokemonStorageSystem();

    EXPECT(inBox);
    EXPECT(rightBox);
    EXPECT_EQ(gBattleCommunication[MULTISTRING_CHOOSER], B_MSG_SWAPPED_INTO_PARTY);
}
