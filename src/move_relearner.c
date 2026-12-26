#include "global.h"
#include "main.h"
#include "battle.h"
#include "battle_util.h"
#include "bg.h"
#include "contest_effect.h"
#include "data.h"
#include "decompress.h"
#include "contest.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "item.h"
#include "move_relearner.h"
#include "list_menu.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "move_relearner_screen.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "pokemon_storage_system.h"
#include "pokemon_summary_screen.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "constants/party_menu.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "data/pokemon/egg_moves.h"
#include "data/tutor_moves.h"

// Every list is capped at MAX_RELEARNER_MOVES, but the caps must never actually bite
// for TMs, tutors and level-up moves: dropping a move silently would be worse than a
// build error.
STATIC_ASSERT(NUM_ALL_MACHINES <= MAX_RELEARNER_MOVES, RelearnerTooSmallForTMs);
STATIC_ASSERT(ARRAY_COUNT(gTutorMoves) - 1 <= MAX_RELEARNER_MOVES, RelearnerTooSmallForTutors);
// With P_PRE_EVO_MOVES the level-up page joins up to three stages (current, middle, base).
STATIC_ASSERT(MAX_LEVEL_UP_MOVES * (P_PRE_EVO_MOVES ? 3 : 1) <= MAX_RELEARNER_MOVES, RelearnerTooSmallForLevelUp);

/*
 * Move relearner state machine
 * ------------------------
 *
 * Entry point: TeachMoveRelearnerMove
 *
 * TeachMoveRelearnerMove
 * Task_WaitForFadeOut
 * CB2_InitLearnMove
 *   - Creates moveDisplayArrowTask to listen to right/left buttons.
 *   - Creates moveListScrollArrowTask to listen to up/down buttons.
 *   - Whenever the selected move changes (and once on init), the MoveRelearnerCursorCallback
 *     is called (see sMoveRelearnerMovesListTemplate). That callback will reload the contest
 *     display and battle display windows for the new move. Both are always loaded in
 *     memory, but only the currently active one is copied to VRAM. The exception to this
 *     is the appeal and jam hearts, which are sprites. MoveRelearnerShowHideHearts is called
 *     while reloading the contest display to control them.
 * DoMoveRelearnerMain: MENU_STATE_FADE_TO_BLACK
 * DoMoveRelearnerMain: MENU_STATE_WAIT_FOR_FADE
 *   - Go to MENU_STATE_IDLE_BATTLE_MODE
 *
 * DoMoveRelearnerMain: MENU_STATE_SETUP_BATTLE_MODE
 * DoMoveRelearnerMain: MENU_STATE_IDLE_BATTLE_MODE
 *   - If the player selected a move (pressed A), go to MENU_STATE_PRINT_TEACH_MOVE_PROMPT.
 *   - If the player cancelled (pressed B), go to MENU_STATE_PRINT_GIVE_UP_PROMPT.
 *   - If the player pressed left or right (or L/R), switch to the next move category
 *     (TryCycleRelearnerPage) and rebuild the list; not when a script opened the screen.
 *     Hasep: left/right no longer open the contest page, SELECT toggles it
 *     (ToggleRelearnerContestView).
 *
 * DoMoveRelearnerMain: MENU_STATE_SETUP_CONTEST_MODE
 * DoMoveRelearnerMain: MENU_STATE_IDLE_CONTEST_MODE
 *   - Reached with SELECT (ToggleRelearnerContestView): same as battle mode, with the
 *     contest description and hearts. SELECT again goes back to battle mode.
 *
 * DoMoveRelearnerMain: MENU_STATE_PRINT_TEACH_MOVE_PROMPT
 * DoMoveRelearnerMain: MENU_STATE_TEACH_MOVE_CONFIRM
 *   - Wait for the player to confirm.
 *   - If cancelled, go to either MENU_STATE_SETUP_BATTLE_MODE or MENU_STATE_SETUP_CONTEST_MODE.
 *   - If confirmed and the pokemon had an empty move slot, set VAR_0x8004 to TRUE and go to
 *     MENU_STATE_PRINT_TEXT_THEN_FANFARE.
 *   - If confirmed and the pokemon doesn't have an empty move slot, go to
 *     MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT.
 *
 * DoMoveRelearnerMain: MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT
 * DoMoveRelearnerMain: MENU_STATE_WAIT_FOR_TRYING_TO_LEARN
 * DoMoveRelearnerMain: MENU_STATE_CONFIRM_DELETE_OLD_MOVE
 *   - If the player confirms, go to MENU_STATE_PRINT_WHICH_MOVE_PROMPT.
 *   - If the player cancels, go to MENU_STATE_PRINT_STOP_TEACHING
 *
 * DoMoveRelearnerMain: MENU_STATE_PRINT_STOP_TEACHING
 * DoMoveRelearnerMain: MENU_STATE_WAIT_FOR_STOP_TEACHING
 * DoMoveRelearnerMain: MENU_STATE_CONFIRM_STOP_TEACHING
 *   - If the player confirms, go to MENU_STATE_CHOOSE_SETUP_STATE.
 *   - If the player cancels, go back to MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT.
 *
 * DoMoveRelearnerMain: MENU_STATE_PRINT_WHICH_MOVE_PROMPT
 * DoMoveRelearnerMain: MENU_STATE_SHOW_MOVE_SUMMARY_SCREEN
 *   - Go to ShowSelectMovePokemonSummaryScreen. When done, control returns to
 *     CB2_InitLearnMoveReturnFromSelectMove.
 *
 * DoMoveRelearnerMain: MENU_STATE_DOUBLE_FANFARE_FORGOT_MOVE
 * DoMoveRelearnerMain: MENU_STATE_PRINT_TEXT_THEN_FANFARE
 * DoMoveRelearnerMain: MENU_STATE_WAIT_FOR_FANFARE
 * DoMoveRelearnerMain: MENU_STATE_WAIT_FOR_A_BUTTON
 * DoMoveRelearnerMain: MENU_STATE_FADE_AND_RETURN
 * DoMoveRelearnerMain: MENU_STATE_RETURN_TO_FIELD
 *   - Clean up and go to CB2_ReturnToField.
 *
 * DoMoveRelearnerMain: MENU_STATE_PRINT_GIVE_UP_PROMPT
 * DoMoveRelearnerMain: MENU_STATE_GIVE_UP_CONFIRM
 *   - If the player confirms, go to MENU_STATE_FADE_AND_RETURN, and set VAR_0x8004 to FALSE.
 *   - If the player cancels, go to either MENU_STATE_SETUP_BATTLE_MODE or
 *     MENU_STATE_SETUP_CONTEST_MODE.
 *
 * CB2_InitLearnMoveReturnFromSelectMove:
 *   - Do most of the same stuff as CB2_InitLearnMove.
 * DoMoveRelearnerMain: MENU_STATE_FADE_FROM_SUMMARY_SCREEN
 * DoMoveRelearnerMain: MENU_STATE_TRY_OVERWRITE_MOVE
 *   - If any of the pokemon's existing moves were chosen, overwrite the move and
 *     go to MENU_STATE_DOUBLE_FANFARE_FORGOT_MOVE and set VAR_0x8004 to TRUE.
 *   - If the chosen move is the one the player selected before the summary screen,
 *     go to MENU_STATE_PRINT_STOP_TEACHING.
 *
 */

#define MENU_STATE_FADE_TO_BLACK 0
#define MENU_STATE_WAIT_FOR_FADE 1
#define MENU_STATE_UNREACHABLE 2
#define MENU_STATE_SETUP_BATTLE_MODE 3
#define MENU_STATE_IDLE_BATTLE_MODE 4
#define MENU_STATE_SETUP_CONTEST_MODE 5
#define MENU_STATE_IDLE_CONTEST_MODE 6
// State 7 is skipped.
#define MENU_STATE_PRINT_TEACH_MOVE_PROMPT 8
#define MENU_STATE_TEACH_MOVE_CONFIRM 9
// States 10 and 11 are skipped.
#define MENU_STATE_PRINT_GIVE_UP_PROMPT 12
#define MENU_STATE_GIVE_UP_CONFIRM 13
#define MENU_STATE_FADE_AND_RETURN 14
#define MENU_STATE_RETURN_TO_FIELD 15
#define MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT 16
#define MENU_STATE_WAIT_FOR_TRYING_TO_LEARN 17
#define MENU_STATE_CONFIRM_DELETE_OLD_MOVE 18
#define MENU_STATE_PRINT_WHICH_MOVE_PROMPT 19
#define MENU_STATE_SHOW_MOVE_SUMMARY_SCREEN 20
#define MENU_STATE_RETURN_TO_PARTY_MENU 21
// States 22 and 23 are skipped.
#define MENU_STATE_PRINT_STOP_TEACHING 24
#define MENU_STATE_WAIT_FOR_STOP_TEACHING 25
#define MENU_STATE_CONFIRM_STOP_TEACHING 26
#define MENU_STATE_CHOOSE_SETUP_STATE 27
#define MENU_STATE_FADE_FROM_SUMMARY_SCREEN 28
#define MENU_STATE_TRY_OVERWRITE_MOVE 29
#define MENU_STATE_DOUBLE_FANFARE_FORGOT_MOVE 30
#define MENU_STATE_PRINT_TEXT_THEN_FANFARE 31
#define MENU_STATE_WAIT_FOR_FANFARE 32
#define MENU_STATE_WAIT_FOR_A_BUTTON 33

// The different versions of hearts are selected using animation
// commands.
enum {
    APPEAL_HEART_EMPTY,
    APPEAL_HEART_FULL,
    JAM_HEART_EMPTY,
    JAM_HEART_FULL,
};

#define TAG_MODE_ARROWS 5325
#define TAG_LIST_ARROWS 5425
#define GFXTAG_UI       5525
#define PALTAG_UI       5526

struct RelearnType
{
    bool32 (*hasMoveToRelearn)(struct BoxPokemon*);
};

static EWRAM_DATA struct
{
    u8 state;
    u8 partyMon;
    u8 moveSlot;
    u8 numMenuChoices;                          // moves and CANCEL
    u16 movesToLearn[MAX_RELEARNER_MOVES + 1];  // LIST_CANCEL last
    struct UiKitList list;
} *sMoveRelearnerStruct = {0};

static EWRAM_DATA struct {
    u16 listOffset;
    u16 listRow;
    bool8 showContestInfo;
    // Category the screen was opened on; restored on exit (party_menu.c reads it).
    enum MoveRelearnerStates primaryState;
} sMoveRelearnerMenuState = {0};

EWRAM_DATA enum MoveRelearnerStates gMoveRelearnerState = MOVE_RELEARNER_LEVEL_UP_MOVES;
EWRAM_DATA enum RelearnMode gRelearnMode = RELEARN_MODE_NONE;

static void DoMoveRelearnerMain(void);
static void CreateLearnableMovesList(void);
static void Task_WaitForFadeOut(u8 taskId);
static void CB2_InitLearnMoveReturnFromSelectMove(void);
static void HandleInput(void);
static void BufferCurrentRelearnerMoveType(void);
static s8 GetRelearnerPageCycleDirection(void);
static bool32 TryCycleRelearnerPage(s8 direction);
static bool32 TryGetNextRelearnerPage(s8 direction, enum MoveRelearnerStates *nextState);
static bool32 CanCycleRelearnerPages(void);
static u32 GetRelearnerCycle(enum MoveRelearnerStates *pages);
static void RebuildMoveRelearnerMoveList(void);
static void ToggleRelearnerContestView(void);
static void RestorePrimaryRelearnerPage(void);
static void DrawScreen(void);
static void ShowList(void);
static void CountRelearnerPages(u32 *page, u32 *count);
static u16 GetCurrentSelectedMove(void);
static void FreeMoveRelearnerResources(void);
static bool32 HasRelearnerLevelUpMoves(struct BoxPokemon *boxMon);
static bool32 HasRelearnerEggMoves(struct BoxPokemon *boxMon);
static bool32 HasRelearnerTMMoves(struct BoxPokemon *boxMon);
static bool32 HasRelearnerTutorMoves(struct BoxPokemon *boxMon);
static u32 GetRelearnerLevelUpMoves(struct BoxPokemon *mon, u16 *moves);
static u32 GetRelearnerEggMoves(struct BoxPokemon *mon, u16 *moves);
static u32 GetRelearnerTMMoves(struct BoxPokemon *mon, u16 *moves);
static u32 GetRelearnerTutorMoves(struct BoxPokemon *mon, u16 *moves);

static const struct RelearnType sRelearnTypes[MOVE_RELEARNER_COUNT] =
{
    [MOVE_RELEARNER_LEVEL_UP_MOVES] = {HasRelearnerLevelUpMoves},
    [MOVE_RELEARNER_EGG_MOVES] = {HasRelearnerEggMoves},
    [MOVE_RELEARNER_TM_MOVES] = {HasRelearnerTMMoves},
    [MOVE_RELEARNER_TUTOR_MOVES] = {HasRelearnerTutorMoves},
};

// Cycle order, as in the summary: LEVEL, TUTOR, EGG, TM. The category the screen was
// opened on goes first and is skipped here. Soulgold's table has no LEVEL entry, so from
// EGG or TM (a script choice, or START on a mon with nothing at LEVEL) level-up moves
// could never be reached.
static const enum MoveRelearnerStates sExtraRelearnerPages[] =
{
    MOVE_RELEARNER_LEVEL_UP_MOVES,
    MOVE_RELEARNER_TUTOR_MOVES,
    MOVE_RELEARNER_EGG_MOVES,
    MOVE_RELEARNER_TM_MOVES,
};

static void VBlankCB_MoveRelearner(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

// Script arguments: The Pokémon to teach is in VAR_0x8004
void TeachMoveRelearnerMove(void)
{
    LockPlayerFieldControls();
    CreateTask(Task_WaitForFadeOut, 10);
    // Fade to black
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
}

static void Task_WaitForFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(CB2_InitLearnMove);
        gFieldCallback = FieldCB_ContinueScriptHandleMusic;
        DestroyTask(taskId);
    }
}

// Drawing takes several frames and LoadPalette writes the faded buffer too: without
// this the screen was on for a moment, went black and then faded in.
static void StartScreen(void)
{
    DrawScreen();
    BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
    SetVBlankCallback(VBlankCB_MoveRelearner);
    SetMainCallback2(CB2_MoveRelearnerMain);
}

void CB2_InitLearnMove(void)
{
    SetVBlankCallback(NULL); // until StartScreen
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    ClearScheduledBgCopiesToVram();
    sMoveRelearnerStruct = AllocZeroed(sizeof(*sMoveRelearnerStruct));
    sMoveRelearnerStruct->partyMon = gSpecialVar_0x8004;

    // Opens on battle data: left/right change category, as in Soulgold, and SELECT
    // swaps to contest data (ToggleRelearnerContestView).
    RelearnerScreen_Init(GetSelectedBoxMonFromPcOrParty());

    sMoveRelearnerMenuState.listOffset = 0;
    sMoveRelearnerMenuState.listRow = 0;
    sMoveRelearnerMenuState.showContestInfo = FALSE;
    sMoveRelearnerMenuState.primaryState = gMoveRelearnerState;
    BufferCurrentRelearnerMoveType();

    CreateLearnableMovesList();
    StartScreen();
}

static void CB2_InitLearnMoveReturnFromSelectMove(void)
{
    SetVBlankCallback(NULL); // until StartScreen
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    ClearScheduledBgCopiesToVram();
    sMoveRelearnerStruct = AllocZeroed(sizeof(*sMoveRelearnerStruct));
    sMoveRelearnerStruct->state = MENU_STATE_FADE_FROM_SUMMARY_SCREEN;
    sMoveRelearnerStruct->partyMon = gSpecialVar_0x8004;
    sMoveRelearnerStruct->moveSlot = gSpecialVar_0x8005;

    RelearnerScreen_Init(GetSelectedBoxMonFromPcOrParty());
    CreateLearnableMovesList();
    StartScreen();
}

void CB2_MoveRelearnerMain(void)
{
    DoMoveRelearnerMain();
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void PrintMessageWithPlaceholders(const u8 *src)
{
    StringExpandPlaceholders(gStringVar4, src);
    RelearnerScreen_PrintMessage(gStringVar4);
}

// If reusable TMs is off, remove the TM from the bag
static void RemoveRelearnerTMFromBag(enum Move move)
{
    enum Item item = GetTMHMItemIdFromMoveId(move);

    // GetItemImportance() reports every TM as important while the INFINITE TMS
    // mode is on, which is what keeps Task_LearnedMove from consuming one when
    // a TM is taught the normal way (src/party_menu.c). RemoveBagItem() does
    // not check importance itself, so without this the relearner would eat TMs
    // that teaching them does not.
    if (!I_REUSABLE_TMS && !P_ENABLE_ALL_TM_MOVES && !GetItemImportance(item)
     && gMoveRelearnerState == MOVE_RELEARNER_TM_MOVES && GetItemTMHMIndex(item) <= NUM_TECHNICAL_MACHINES)
    {
        RemoveBagItem(item, 1);
    }
}

// See the state machine doc at the top of the file.
static void DoMoveRelearnerMain(void)
{
    switch (sMoveRelearnerStruct->state)
    {
    case MENU_STATE_FADE_TO_BLACK:
        // Already drawn: again would load the arrows' palette over the black.
        sMoveRelearnerStruct->state++;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        break;
    case MENU_STATE_WAIT_FOR_FADE:
        if (!gPaletteFade.active)
        {
            sMoveRelearnerStruct->state = MENU_STATE_IDLE_BATTLE_MODE;
        }
        break;
    case MENU_STATE_UNREACHABLE:
        sMoveRelearnerStruct->state++;
        break;
    case MENU_STATE_SETUP_BATTLE_MODE:
        ShowList();
        sMoveRelearnerStruct->state++;
        break;
    case MENU_STATE_IDLE_BATTLE_MODE:
        HandleInput();
        break;
    case MENU_STATE_SETUP_CONTEST_MODE:
        ShowList();
        sMoveRelearnerStruct->state++;
        break;
    case MENU_STATE_IDLE_CONTEST_MODE:
        HandleInput();
        break;
    case MENU_STATE_PRINT_TEACH_MOVE_PROMPT:
        if (!RelearnerScreen_RunTextPrinters())
        {
            RelearnerScreen_CreateYesNoMenu();
            sMoveRelearnerStruct->state++;
        }
        break;
    case MENU_STATE_TEACH_MOVE_CONFIRM:
        {
            s8 selection = Menu_ProcessInputNoWrapClearOnChoose();

            if (selection == 0)
            {
                struct BoxPokemon *boxmon;
                if (sMoveRelearnerStruct->partyMon == PC_MON_CHOSEN)
                    boxmon = GetBoxedMonPtr(gSpecialVar_MonBoxId, gSpecialVar_MonBoxPos);
                else
                    boxmon = &(gPlayerParty[sMoveRelearnerStruct->partyMon].box);
                if (GiveMoveToBoxMon(boxmon, GetCurrentSelectedMove()) != MON_HAS_MAX_MOVES)
                {
                    PrintMessageWithPlaceholders(gText_MoveRelearnerPkmnLearnedMove);
                    gSpecialVar_0x8004 = TRUE;
                    sMoveRelearnerStruct->state = MENU_STATE_PRINT_TEXT_THEN_FANFARE;
                }
                else
                {
                    sMoveRelearnerStruct->state = MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT;
                }
            }
            else if (selection == MENU_B_PRESSED || selection == 1)
            {
                if (sMoveRelearnerMenuState.showContestInfo == FALSE)
                {
                    sMoveRelearnerStruct->state = MENU_STATE_SETUP_BATTLE_MODE;
                }
                else if (sMoveRelearnerMenuState.showContestInfo == TRUE)
                {
                    sMoveRelearnerStruct->state = MENU_STATE_SETUP_CONTEST_MODE;
                }
            }
        }
        break;
    case MENU_STATE_PRINT_GIVE_UP_PROMPT:
        if (!RelearnerScreen_RunTextPrinters())
        {
            RelearnerScreen_CreateYesNoMenu();
            sMoveRelearnerStruct->state++;
        }
        break;
    case MENU_STATE_GIVE_UP_CONFIRM:
        {
            s8 selection = Menu_ProcessInputNoWrapClearOnChoose();

            if (selection == 0)
            {
                gSpecialVar_0x8004 = FALSE;
                sMoveRelearnerStruct->state = MENU_STATE_FADE_AND_RETURN;
            }
            else if (selection == MENU_B_PRESSED || selection == 1)
            {
                if (sMoveRelearnerMenuState.showContestInfo == FALSE)
                {
                    sMoveRelearnerStruct->state = MENU_STATE_SETUP_BATTLE_MODE;
                }
                else if (sMoveRelearnerMenuState.showContestInfo == TRUE)
                {
                    sMoveRelearnerStruct->state = MENU_STATE_SETUP_CONTEST_MODE;
                }
            }
        }
        break;
    case MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT:
        PrintMessageWithPlaceholders(gText_MoveRelearnerPkmnTryingToLearnMove);
        sMoveRelearnerStruct->state++;
        break;
    case MENU_STATE_WAIT_FOR_TRYING_TO_LEARN:
        if (!RelearnerScreen_RunTextPrinters())
        {
            RelearnerScreen_CreateYesNoMenu();
            sMoveRelearnerStruct->state = MENU_STATE_CONFIRM_DELETE_OLD_MOVE;
        }
        break;
    case MENU_STATE_CONFIRM_DELETE_OLD_MOVE:
        {
            s8 selection = Menu_ProcessInputNoWrapClearOnChoose();

            if (selection == 0)
            {
                PrintMessageWithPlaceholders(gText_MoveRelearnerWhichMoveToForget);
                sMoveRelearnerStruct->state = MENU_STATE_PRINT_WHICH_MOVE_PROMPT;
            }
            else if (selection == MENU_B_PRESSED || selection == 1)
            {
                if (P_ASK_MOVE_CONFIRMATION)
                {
                    sMoveRelearnerStruct->state = MENU_STATE_PRINT_STOP_TEACHING;
                }
                else
                {
                    if (sMoveRelearnerMenuState.showContestInfo == FALSE)
                    {
                        sMoveRelearnerStruct->state = MENU_STATE_SETUP_BATTLE_MODE;
                    }
                    else if (sMoveRelearnerMenuState.showContestInfo == TRUE)
                    {
                        sMoveRelearnerStruct->state = MENU_STATE_SETUP_CONTEST_MODE;
                    }
                }
            }
        }
        break;
    case MENU_STATE_PRINT_STOP_TEACHING:
        StringCopy(gStringVar2, GetMoveName(GetCurrentSelectedMove()));
        PrintMessageWithPlaceholders(gText_MoveRelearnerStopTryingToTeachMove);
        sMoveRelearnerStruct->state++;
        break;
    case MENU_STATE_WAIT_FOR_STOP_TEACHING:
        if (!RelearnerScreen_RunTextPrinters())
        {
            RelearnerScreen_CreateYesNoMenu();
            sMoveRelearnerStruct->state++;
        }
        break;
    case MENU_STATE_CONFIRM_STOP_TEACHING:
        {
            s8 selection = Menu_ProcessInputNoWrapClearOnChoose();

            if (selection == 0)
            {
                sMoveRelearnerStruct->state = MENU_STATE_CHOOSE_SETUP_STATE;
            }
            else if (selection == MENU_B_PRESSED || selection == 1)
            {
                // What's the point? It gets set to MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT, anyway.
                if (sMoveRelearnerMenuState.showContestInfo == FALSE)
                {
                    sMoveRelearnerStruct->state = MENU_STATE_SETUP_BATTLE_MODE;
                }
                else if (sMoveRelearnerMenuState.showContestInfo == TRUE)
                {
                    sMoveRelearnerStruct->state = MENU_STATE_SETUP_CONTEST_MODE;
                }
                sMoveRelearnerStruct->state = MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT;
            }
        }
        break;
    case MENU_STATE_CHOOSE_SETUP_STATE:
        if (!RelearnerScreen_RunTextPrinters())
        {
            if (sMoveRelearnerMenuState.showContestInfo == FALSE)
            {
                sMoveRelearnerStruct->state = MENU_STATE_SETUP_BATTLE_MODE;
            }
            else if (sMoveRelearnerMenuState.showContestInfo == TRUE)
            {
                sMoveRelearnerStruct->state = MENU_STATE_SETUP_CONTEST_MODE;
            }
        }
        break;
    case MENU_STATE_PRINT_WHICH_MOVE_PROMPT:
        if (!RelearnerScreen_RunTextPrinters())
        {
            sMoveRelearnerStruct->state = MENU_STATE_SHOW_MOVE_SUMMARY_SCREEN;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        }
        break;
    case MENU_STATE_SHOW_MOVE_SUMMARY_SCREEN:
        if (!gPaletteFade.active)
        {
            ShowSelectMovePokemonSummaryScreen(gPlayerParty, gSpecialVar_0x8004, CB2_InitLearnMoveReturnFromSelectMove, GetCurrentSelectedMove());
            FreeMoveRelearnerResources();
        }
        break;
    case MENU_STATE_RETURN_TO_PARTY_MENU:
        if (!gPaletteFade.active)
        {
            RestorePrimaryRelearnerPage();
            FreeMoveRelearnerResources();
            // Left as PARTY_MENU, the next NPC opened with a PC mon would inherit it:
            // category cycling and a return to the party menu instead of the script.
            gRelearnMode = RELEARN_MODE_NONE;
            SetMainCallback2(CB2_ReturnToPartyMenuFromSummaryScreen);
        }
        break;
    case 22:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        break;
    case MENU_STATE_FADE_AND_RETURN:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        if (gRelearnMode == RELEARN_MODE_PARTY_MENU)
            sMoveRelearnerStruct->state = MENU_STATE_RETURN_TO_PARTY_MENU;
        else
            sMoveRelearnerStruct->state++;
        break;
    case MENU_STATE_RETURN_TO_FIELD:
        if (!gPaletteFade.active)
        {
            RestorePrimaryRelearnerPage();
            if (gInitialSummaryScreenCallback != NULL)
            {
                // A PC mon goes back as PC_MON_CHOSEN: ShowPokemonSummaryScreen then
                // reads the box (gSpecialVar_MonBoxId/MonBoxPos) as BoxPokemon. Passed
                // as a plain index with a RELEARNER mode it was taken for a party
                // array (isBoxMon is only set by SUMMARY_MODE_BOX or PC_MON_CHOSEN):
                // the 80-byte box entries were read 100 bytes apart, an egg or a
                // mon with random moves, or the "INVALID MOVE" assert (#197).
                u8 partyMon = sMoveRelearnerStruct->partyMon;

                if (partyMon != PC_MON_CHOSEN && partyMon >= gPlayerPartyCount)
                    partyMon = 0;
                switch (gRelearnMode)
                {
                case RELEARN_MODE_PSS_PAGE_BATTLE_MOVES:
                    ShowPokemonSummaryScreen(SUMMARY_MODE_RELEARNER_BATTLE, gPlayerParty, partyMon, gPlayerPartyCount - 1, gInitialSummaryScreenCallback);
                    break;
                case RELEARN_MODE_PSS_PAGE_CONTEST_MOVES:
                    ShowPokemonSummaryScreen(SUMMARY_MODE_RELEARNER_CONTEST, gPlayerParty, partyMon, gPlayerPartyCount - 1, gInitialSummaryScreenCallback);
                    break;
                case RELEARN_MODE_BOX_PSS_PAGE_BATTLE_MOVES:
                    ShowPokemonSummaryScreen(SUMMARY_MODE_RELEARNER_BATTLE, NULL, PC_MON_CHOSEN, IN_BOX_COUNT - 1, gInitialSummaryScreenCallback);
                    break;
                case RELEARN_MODE_BOX_PSS_PAGE_CONTEST_MOVES:
                    ShowPokemonSummaryScreen(SUMMARY_MODE_RELEARNER_CONTEST, NULL, PC_MON_CHOSEN, IN_BOX_COUNT - 1, gInitialSummaryScreenCallback);
                    break;
                default:
                    ShowPokemonSummaryScreen(SUMMARY_MODE_NORMAL, gPlayerParty, partyMon == PC_MON_CHOSEN ? 0 : partyMon, gPlayerPartyCount - 1, gInitialSummaryScreenCallback);
                    break;
                }
            }
            else
            {
                SetMainCallback2(CB2_ReturnToField);
            }

            FreeMoveRelearnerResources();
            gRelearnMode = RELEARN_MODE_NONE;
        }
        break;
    case MENU_STATE_FADE_FROM_SUMMARY_SCREEN:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        sMoveRelearnerStruct->state++;
        break;
    case MENU_STATE_TRY_OVERWRITE_MOVE:
        if (!gPaletteFade.active)
        {
            if (sMoveRelearnerStruct->moveSlot == MAX_MON_MOVES)
            {
                sMoveRelearnerStruct->state = MENU_STATE_PRINT_STOP_TEACHING;
            }
            else
            {
                enum Move move;
                struct BoxPokemon *boxmon;
                if (sMoveRelearnerStruct->partyMon == PC_MON_CHOSEN)
                    boxmon = GetBoxedMonPtr(gSpecialVar_MonBoxId, gSpecialVar_MonBoxPos);
                else
                    boxmon = &(gPlayerParty[sMoveRelearnerStruct->partyMon].box);
                move = GetBoxMonData(boxmon, MON_DATA_MOVE1 + sMoveRelearnerStruct->moveSlot);
                u8 originalPP = GetBoxMonData(boxmon, MON_DATA_PP1 + sMoveRelearnerStruct->moveSlot);

                RemoveBoxMonPPBonus(boxmon, sMoveRelearnerStruct->moveSlot);
                SetBoxMonMoveSlot(boxmon, GetCurrentSelectedMove(), sMoveRelearnerStruct->moveSlot);
                u8 newPP = GetBoxMonData(boxmon, MON_DATA_PP1 + sMoveRelearnerStruct->moveSlot);
                if (!P_SUMMARY_MOVE_RELEARNER_FULL_PP
                 && (gRelearnMode == RELEARN_MODE_PSS_PAGE_BATTLE_MOVES || gRelearnMode == RELEARN_MODE_PSS_PAGE_CONTEST_MOVES) && originalPP < newPP)
                    SetBoxMonData(boxmon, MON_DATA_PP1 + sMoveRelearnerStruct->moveSlot, &originalPP);

                StringCopy(gStringVar3, GetMoveName(move));
                StringCopy(gStringVar2, GetMoveName(GetCurrentSelectedMove()));
                PrintMessageWithPlaceholders(gText_MoveRelearnerAndPoof);
                sMoveRelearnerStruct->state = MENU_STATE_DOUBLE_FANFARE_FORGOT_MOVE;
                gSpecialVar_0x8004 = TRUE;
            }
        }
        break;
    case MENU_STATE_DOUBLE_FANFARE_FORGOT_MOVE:
        if (!RelearnerScreen_RunTextPrinters())
        {
            PrintMessageWithPlaceholders(gText_MoveRelearnerPkmnForgotMoveAndLearnedNew);
            sMoveRelearnerStruct->state = MENU_STATE_PRINT_TEXT_THEN_FANFARE;
            PlayFanfare(MUS_LEVEL_UP);
        }
        break;
    case MENU_STATE_PRINT_TEXT_THEN_FANFARE:
        if (!RelearnerScreen_RunTextPrinters())
        {
            PlayFanfare(MUS_LEVEL_UP);
            RemoveRelearnerTMFromBag(GetCurrentSelectedMove());
            sMoveRelearnerStruct->state = MENU_STATE_WAIT_FOR_FANFARE;
        }
        break;
    case MENU_STATE_WAIT_FOR_FANFARE:
        if (IsFanfareTaskInactive())
        {
            sMoveRelearnerStruct->state = MENU_STATE_WAIT_FOR_A_BUTTON;
        }
        break;
    case MENU_STATE_WAIT_FOR_A_BUTTON:
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            sMoveRelearnerStruct->state = MENU_STATE_FADE_AND_RETURN;
        }
        break;
    }
}

static void FreeMoveRelearnerResources(void)
{
    sMoveRelearnerMenuState.listOffset = sMoveRelearnerStruct->list.scroll;
    sMoveRelearnerMenuState.listRow = sMoveRelearnerStruct->list.row;
    RelearnerScreen_Free();
    FREE_AND_SET_NULL(sMoveRelearnerStruct);
    ResetSpriteData();
    FreeAllSpritePalettes();
}

static const u8 sText_TitleLevelUp[] = _("LEVEL-UP MOVES");
static const u8 sText_TitleEgg[] = _("EGG MOVES");
static const u8 sText_TitleTM[] = _("TM MOVES");
static const u8 sText_TitleTutor[] = _("TUTOR MOVES");

// The title names the category, which left/right change.
static const u8 *const sCategoryTitles[MOVE_RELEARNER_COUNT] =
{
    [MOVE_RELEARNER_LEVEL_UP_MOVES] = sText_TitleLevelUp,
    [MOVE_RELEARNER_EGG_MOVES]      = sText_TitleEgg,
    [MOVE_RELEARNER_TM_MOVES]       = sText_TitleTM,
    [MOVE_RELEARNER_TUTOR_MOVES]    = sText_TitleTutor,
};

static void DrawScreen(void)
{
    struct RelearnerScreenView view =
    {
        .moves = sMoveRelearnerStruct->movesToLearn,
        .list = sMoveRelearnerStruct->list,
        .title = sCategoryTitles[gMoveRelearnerState],
        .contest = sMoveRelearnerMenuState.showContestInfo,
    };

    CountRelearnerPages(&view.page, &view.pageCount);
    RelearnerScreen_Draw(&view);
}

static void ShowList(void)
{
    RelearnerScreen_HideMessage();
    DrawScreen();
}

static void HandleInput(void)
{
    struct UiKitList *list = &sMoveRelearnerStruct->list;

    if (JOY_REPEAT(DPAD_UP))
    {
        if (UiKitList_Move(list, FALSE, JOY_NEW(DPAD_UP) != 0))
        {
            PlaySE(SE_SELECT);
            DrawScreen();
        }
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        if (UiKitList_Move(list, TRUE, JOY_NEW(DPAD_DOWN) != 0))
        {
            PlaySE(SE_SELECT);
            DrawScreen();
        }
    }
    else if (JOY_NEW(A_BUTTON) && GetCurrentSelectedMove() != (u16)LIST_CANCEL)
    {
        PlaySE(SE_SELECT);
        sMoveRelearnerStruct->state = MENU_STATE_PRINT_TEACH_MOVE_PROMPT;
        StringCopy(gStringVar2, GetMoveName(GetCurrentSelectedMove()));
        PrintMessageWithPlaceholders(gText_MoveRelearnerTeachMoveConfirm);
    }
    else if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        PlaySE(SE_SELECT);
        sMoveRelearnerStruct->state = MENU_STATE_PRINT_GIVE_UP_PROMPT;
        PrintMessageWithPlaceholders(gText_MoveRelearnerGiveUp);
    }
    else if (JOY_NEW(SELECT_BUTTON))
    {
        PlaySE(SE_SELECT);
        ToggleRelearnerContestView();
    }
    else
    {
        s8 direction = GetRelearnerPageCycleDirection();

        if (direction != 0 && TryCycleRelearnerPage(direction))
            PlaySE(SE_SELECT);
    }
}

static u16 GetCurrentSelectedMove(void)
{
    return sMoveRelearnerStruct->movesToLearn[UiKitList_GetSelected(&sMoveRelearnerStruct->list)];
}

static void BufferCurrentRelearnerMoveType(void)
{
    if ((!P_ENABLE_MOVE_RELEARNERS
    && !P_TM_MOVES_RELEARNER
    && !FlagGet(P_FLAG_EGG_MOVES)
    && !FlagGet(P_FLAG_TUTOR_MOVES)))
    {
        StringCopy(gStringVar3, MoveRelearner_Text_MoveLWR);
        return;
    }

    switch (gMoveRelearnerState)
    {
    case MOVE_RELEARNER_EGG_MOVES:
        StringCopy(gStringVar3, MoveRelearner_Text_EggMoveLWR);
        break;
    case MOVE_RELEARNER_TM_MOVES:
        StringCopy(gStringVar3, MoveRelearner_Text_TMMoveLWR);
        break;
    case MOVE_RELEARNER_TUTOR_MOVES:
        StringCopy(gStringVar3, MoveRelearner_Text_TutorMoveLWR);
        break;
    case MOVE_RELEARNER_LEVEL_UP_MOVES:
    default:
        StringCopy(gStringVar3, MoveRelearner_Text_LevelUpMoveLWR);
        break;
    }
}

// L/R read raw, as the summary reads them on its skills page (pokemon_summary_screen.c).
// Soulgold uses GetLRKeysPressed, which answers only in the L/R button mode, so with the
// default mode L/R did nothing here. In L=A mode the list takes L as A before we get here.
static s8 GetRelearnerPageCycleDirection(void)
{
    if (JOY_NEW(DPAD_LEFT | L_BUTTON))
        return -1;
    if (JOY_NEW(DPAD_RIGHT | R_BUTTON))
        return 1;

    return 0;
}

static bool32 TryCycleRelearnerPage(s8 direction)
{
    enum MoveRelearnerStates newState;

    if (!TryGetNextRelearnerPage(direction, &newState))
        return FALSE;

    gMoveRelearnerState = newState;
    BufferCurrentRelearnerMoveType();
    RebuildMoveRelearnerMoveList();
    return TRUE;
}

// The categories of the cycle: the one the screen was opened on, then
// sExtraRelearnerPages. A script keeps its own category.
static u32 GetRelearnerCycle(enum MoveRelearnerStates *pages)
{
    u32 count = 0, i;

    pages[count++] = sMoveRelearnerMenuState.primaryState;
    for (i = 0; i < ARRAY_COUNT(sExtraRelearnerPages); i++)
    {
        if (sExtraRelearnerPages[i] != sMoveRelearnerMenuState.primaryState)
            pages[count++] = sExtraRelearnerPages[i];
    }
    return count;
}

static bool32 CanCycleRelearnerPages(void)
{
    // An NPC teaches only the category its script chose: the Heart Scale relearners
    // (Blackthorn, Fallarbor) set LEVEL and take the scale for whatever move is taught,
    // so cycling there would sell TM or paid egg/tutor moves for a Heart Scale.
    // A script leaves RELEARN_MODE_SCRIPT when the mon comes from the party
    // (ChooseMonForMoveRelearner) and RELEARN_MODE_NONE when it comes from the PC.
    return gRelearnMode != RELEARN_MODE_SCRIPT && gRelearnMode != RELEARN_MODE_NONE;
}

// The dots of the header: the categories with moves, and the one shown.
static void CountRelearnerPages(u32 *page, u32 *count)
{
    enum MoveRelearnerStates pages[ARRAY_COUNT(sExtraRelearnerPages) + 1];
    u32 total = GetRelearnerCycle(pages), i;
    struct BoxPokemon *boxMon = GetSelectedBoxMonFromPcOrParty();

    *page = 0;
    *count = 0;
    if (!CanCycleRelearnerPages())
        return;
    for (i = 0; i < total; i++)
    {
        if (pages[i] != gMoveRelearnerState && !CanBoxMonRelearnMoves(boxMon, pages[i]))
            continue;
        if (pages[i] == gMoveRelearnerState)
            *page = *count;
        (*count)++;
    }
}

// Next category in the cycle that has moves; closed or empty ones are skipped.
// CanBoxMonRelearnMoves decides (paid flags included).
static bool32 TryGetNextRelearnerPage(s8 direction, enum MoveRelearnerStates *nextState)
{
    enum MoveRelearnerStates pages[ARRAY_COUNT(sExtraRelearnerPages) + 1];
    struct BoxPokemon *boxMon;
    u32 count;
    u32 currentIndex = 0;
    u32 i;

    if (!CanCycleRelearnerPages())
        return FALSE;

    boxMon = GetSelectedBoxMonFromPcOrParty();
    count = GetRelearnerCycle(pages);
    for (i = 0; i < count; i++)
    {
        if (pages[i] == gMoveRelearnerState)
        {
            currentIndex = i;
            break;
        }
    }

    for (i = 1; i < count; i++)
    {
        s32 nextIndex = (s32)currentIndex + (direction * (s32)i);
        enum MoveRelearnerStates state;

        while (nextIndex < 0)
            nextIndex += (s32)count;
        nextIndex %= (s32)count;

        state = pages[nextIndex];
        if (CanBoxMonRelearnMoves(boxMon, state))
        {
            *nextState = state;
            return TRUE;
        }
    }

    return FALSE;
}

// SELECT swaps the plates and the box between battle data and contest data (the
// old left/right page, now that left/right change category). The view survives a
// category change and a trip to the summary; the screen always opens on battle data.
static void ToggleRelearnerContestView(void)
{
    sMoveRelearnerMenuState.showContestInfo = !sMoveRelearnerMenuState.showContestInfo;
    sMoveRelearnerStruct->state = sMoveRelearnerMenuState.showContestInfo ? MENU_STATE_SETUP_CONTEST_MODE : MENU_STATE_SETUP_BATTLE_MODE;
}

static void RebuildMoveRelearnerMoveList(void)
{
    sMoveRelearnerMenuState.listOffset = 0;
    sMoveRelearnerMenuState.listRow = 0;
    CreateLearnableMovesList();
    DrawScreen();
}

static void RestorePrimaryRelearnerPage(void)
{
    gMoveRelearnerState = sMoveRelearnerMenuState.primaryState;
    BufferCurrentRelearnerMoveType();
}

static void CreateLearnableMovesList(void)
{
    struct BoxPokemon *boxmon = GetSelectedBoxMonFromPcOrParty();
    switch (gMoveRelearnerState)
    {
    case MOVE_RELEARNER_EGG_MOVES:
        sMoveRelearnerStruct->numMenuChoices = GetRelearnerEggMoves(boxmon, sMoveRelearnerStruct->movesToLearn);
        break;
    case MOVE_RELEARNER_TM_MOVES:
        sMoveRelearnerStruct->numMenuChoices = GetRelearnerTMMoves(boxmon, sMoveRelearnerStruct->movesToLearn);
        break;
    case MOVE_RELEARNER_TUTOR_MOVES:
        sMoveRelearnerStruct->numMenuChoices = GetRelearnerTutorMoves(boxmon, sMoveRelearnerStruct->movesToLearn);
        break;
    case MOVE_RELEARNER_LEVEL_UP_MOVES:
    default:
        sMoveRelearnerStruct->numMenuChoices = GetRelearnerLevelUpMoves(boxmon, sMoveRelearnerStruct->movesToLearn);
        break;
    }

    GetBoxMonData(boxmon, MON_DATA_NICKNAME, gStringVar1);

    sMoveRelearnerStruct->movesToLearn[sMoveRelearnerStruct->numMenuChoices] = (u16)LIST_CANCEL;
    sMoveRelearnerStruct->numMenuChoices++;
    sMoveRelearnerStruct->list.count = sMoveRelearnerStruct->numMenuChoices;
    sMoveRelearnerStruct->list.shown = min(sMoveRelearnerStruct->numMenuChoices, RELEARNER_ROWS);
    sMoveRelearnerStruct->list.scroll = sMoveRelearnerMenuState.listOffset;
    sMoveRelearnerStruct->list.row = sMoveRelearnerMenuState.listRow;
    // A move taught from the list leaves it shorter.
    if (UiKitList_GetSelected(&sMoveRelearnerStruct->list) >= sMoveRelearnerStruct->list.count)
    {
        sMoveRelearnerStruct->list.scroll = 0;
        sMoveRelearnerStruct->list.row = 0;
    }
}

static void QuickSortMoves(u16 *moves, s32 left, s32 right)
{
    if (left >= right)
        return;

    u16 pivot = moves[(left + right) / 2];
    s32 i = left, j = right;

    while (i <= j)
    {
        while (moves[i] != MOVE_NONE && StringCompare(GetMoveName(moves[i]), GetMoveName(pivot)) < 0)
            i++;
        while (moves[j] != MOVE_NONE && StringCompare(GetMoveName(moves[j]), GetMoveName(pivot)) > 0)
            j--;

        if (i <= j)
        {
            u16 temp = moves[i];
            moves[i] = moves[j];
            moves[j] = temp;
            i++;
            j--;
        }
    }

    QuickSortMoves(moves, left, j);
    QuickSortMoves(moves, i, right);
}

static void SortMovesAlphabetically(u16 *moves, u32 numMoves)
{
    if (numMoves > 1)
        QuickSortMoves(moves, 0, numMoves - 1);
}

static u32 GetRelearnerLevelUpMoves(struct BoxPokemon *mon, u16 *moves)
{
    u32 numMoves = 0;
    u32 species = GetBoxMonData(mon, MON_DATA_SPECIES_OR_EGG);

    if (species == SPECIES_EGG)
        return 0;

    u32 level = (P_ENABLE_ALL_LEVEL_UP_MOVES ? MAX_LEVEL : GetLevelFromBoxMonExp(mon));
    do
    {
        const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);

        for (u32 i = 0; i < MAX_LEVEL_UP_MOVES && learnset[i].move != LEVEL_UP_MOVE_END && numMoves < MAX_RELEARNER_MOVES; i++)
        {
            if (learnset[i].level > level)
                break;

            if (BoxMonKnowsMove(mon, learnset[i].move))
                continue;

            bool32 alreadyInList = FALSE;
            for (u32 j = 0; j < numMoves; j++)
            {
                if (learnset[i].move == moves[j])
                    alreadyInList = TRUE;
            }
            if (!alreadyInList)
                moves[numMoves++] = learnset[i].move;
        }

        species = (P_PRE_EVO_MOVES ? GetSpeciesPreEvolution(species) : SPECIES_NONE);
    } while (species != SPECIES_NONE);

    if (P_SORT_MOVES)
        SortMovesAlphabetically(moves, numMoves);

    return numMoves;
}

// Egg moves of one stage of the line. With classic (Gen 3) moves GetSpeciesEggMoves falls
// back to the modern list when a species has no Gen 3 entry; for a middle stage that would
// add modern moves to a Gen 3 list (Galarian Mr. Mime on top of Mime Jr.), so only the
// base form, whose fallback the old base-only lookup already had, keeps it.
static const u16 *GetRelearnerStageEggMoves(u32 species)
{
    if (gSaveBlock3Ptr->challengeSettings.tx_Mode_Modern_Moves == 0
     && gEggMoves_Gen3[SanitizeSpeciesId(species)] == NULL
     && GetSpeciesPreEvolution(species) != SPECIES_NONE)
        return sNoneEggMoveLearnset;

    return GetSpeciesEggMoves(species);
}

static u32 GetRelearnerEggMoves(struct BoxPokemon *mon, u16 *moves)
{
    if (!FlagGet(P_FLAG_EGG_MOVES))
        return 0;

    return GetBoxMonEggMoves(mon, moves);
}

// The egg moves the Pokémon does not know, whether or not the relearner is
// paid for: an alpha's special move comes from here (overworld catch plan,
// phase 13, P14), so it is always one the relearner would list.
u32 GetBoxMonEggMoves(struct BoxPokemon *mon, u16 *moves)
{
    u32 species = GetBoxMonData(mon, MON_DATA_SPECIES_OR_EGG);

    if (species == SPECIES_EGG)
        return 0;

    u32 numMoves = 0;

    // Egg moves of every stage from the current one down to the base form: some
    // middle stages have their own (Snorlax, Chansey, Marill, Sudowoodo, Roselia in
    // egg_moves.h), which looking only at the base form used to hide.
    do
    {
        const u16 *eggMoves = GetRelearnerStageEggMoves(species);

        if (eggMoves != sNoneEggMoveLearnset)
        {
            for (u32 i = 0; eggMoves[i] != MOVE_UNAVAILABLE && numMoves < MAX_RELEARNER_MOVES; i++)
            {
                if (BoxMonKnowsMove(mon, eggMoves[i]))
                    continue;

                bool32 alreadyInList = FALSE;
                for (u32 j = 0; j < numMoves; j++)
                {
                    if (eggMoves[i] == moves[j])
                        alreadyInList = TRUE;
                }
                if (!alreadyInList)
                    moves[numMoves++] = eggMoves[i];
            }
        }

        species = GetSpeciesPreEvolution(species);
    } while (species != SPECIES_NONE);

    if (P_SORT_MOVES)
        SortMovesAlphabetically(moves, numMoves);

    return numMoves;
}

static u32 GetRelearnerTMMoves(struct BoxPokemon *mon, u16 *moves)
{
    if (!P_TM_MOVES_RELEARNER && !P_ENABLE_MOVE_RELEARNERS)
        return 0;

    u32 species = GetBoxMonData(mon, MON_DATA_SPECIES_OR_EGG);

    if (species == SPECIES_EGG)
        return 0;

    u32 numMoves = 0;

    for (u32 i = 0; i < NUM_ALL_MACHINES; i++)
    {
        enum Item item = GetTMHMItemId(i + 1);
        enum Move move = GetTMHMMoveId(i + 1);

        if (move == MOVE_NONE)
            continue;

        if (!P_ENABLE_ALL_TM_MOVES && !CheckBagHasItem(item, 1))
            continue;

        if (!CanLearnTeachableMove(species, move))
            continue;

        if (!BoxMonKnowsMove(mon, move) && numMoves < MAX_RELEARNER_MOVES)
            moves[numMoves++] = move;
    }

    if (P_SORT_MOVES)
        SortMovesAlphabetically(moves, numMoves);

    return numMoves;
}

static u32 GetRelearnerTutorMoves(struct BoxPokemon *mon, u16 *moves)
{
    if (!FlagGet(P_FLAG_TUTOR_MOVES))
        return 0;

    return GetBoxMonTutorMoves(mon, moves);
}

// As GetBoxMonEggMoves, for the tutor moves.
u32 GetBoxMonTutorMoves(struct BoxPokemon *mon, u16 *moves)
{
    u32 species = GetBoxMonData(mon, MON_DATA_SPECIES_OR_EGG);

    if (species == SPECIES_EGG)
        return 0;

    u32 numMoves = 0;

    for (u32 i = 0; gTutorMoves[i] != MOVE_UNAVAILABLE; i++)
    {
        enum Move move = gTutorMoves[i];

        if (!CanLearnTeachableMove(species, move))
            continue;

        if (!BoxMonKnowsMove(mon, move) && numMoves < MAX_RELEARNER_MOVES)
            moves[numMoves++] = move;
    }

    if (P_SORT_MOVES)
        SortMovesAlphabetically(moves, numMoves);

    return numMoves;
}

void HasMovesToRelearn(void)
{
    struct BoxPokemon *boxmon = GetSelectedBoxMonFromPcOrParty();
    if (CanBoxMonRelearnMoves(boxmon, gMoveRelearnerState))
        gSpecialVar_Result = TRUE;
    else
        gSpecialVar_Result = FALSE;
}

bool32 CanBoxMonRelearnAnyMove(struct BoxPokemon *boxMon)
{
    for (u32 i = MOVE_RELEARNER_LEVEL_UP_MOVES; i < MOVE_RELEARNER_COUNT; i++)
    {
        if (sRelearnTypes[i].hasMoveToRelearn(boxMon))
            return TRUE;
    }
    return FALSE;
}

bool32 CanBoxMonRelearnMoves(struct BoxPokemon *boxMon, enum MoveRelearnerStates state)
{
    return sRelearnTypes[state].hasMoveToRelearn(boxMon);
}

static bool32 HasRelearnerLevelUpMoves(struct BoxPokemon *boxMon)
{
    u32 species = GetBoxMonData(boxMon, MON_DATA_SPECIES_OR_EGG);

    if (species == SPECIES_EGG)
        return FALSE;

    u32 level = (P_ENABLE_ALL_LEVEL_UP_MOVES == TRUE) ? MAX_LEVEL : GetLevelFromBoxMonExp(boxMon);

    do
    {
        const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);

        for (u32 i = 0; i < MAX_LEVEL_UP_MOVES && learnset[i].move != LEVEL_UP_MOVE_END; i++)
        {
            if (learnset[i].level > level)
                break;

            if (!BoxMonKnowsMove(boxMon, learnset[i].move))
                return TRUE;
        }

        species = (P_PRE_EVO_MOVES ? GetSpeciesPreEvolution(species) : SPECIES_NONE);

    } while (species != SPECIES_NONE);

    return FALSE;
}

static bool32 HasRelearnerEggMoves(struct BoxPokemon *boxMon)
{
    if (!FlagGet(P_FLAG_EGG_MOVES))
        return FALSE;

    u32 species = GetBoxMonData(boxMon, MON_DATA_SPECIES_OR_EGG);

    if (species == SPECIES_EGG)
        return FALSE;

    // Same stages as GetRelearnerEggMoves, or the summary tag would disagree with the list.
    do
    {
        const u16 *eggMoves = GetRelearnerStageEggMoves(species);

        if (eggMoves != sNoneEggMoveLearnset)
        {
            for (u32 i = 0; eggMoves[i] != MOVE_UNAVAILABLE; i++)
            {
                if (!BoxMonKnowsMove(boxMon, eggMoves[i]))
                    return TRUE;
            }
        }

        species = GetSpeciesPreEvolution(species);
    } while (species != SPECIES_NONE);

    return FALSE;
}

static bool32 HasRelearnerTMMoves(struct BoxPokemon *boxMon)
{
    if (!P_TM_MOVES_RELEARNER && !P_ENABLE_MOVE_RELEARNERS)
        return FALSE;

    u32 species = GetBoxMonData(boxMon, MON_DATA_SPECIES_OR_EGG);

    if (species == SPECIES_EGG)
        return FALSE;

    for (u32 i = 0; i < NUM_ALL_MACHINES; i++)
    {
        enum Item item = GetTMHMItemId(i + 1);
        enum Move move = GetTMHMMoveId(i + 1);

        if (move == MOVE_NONE)
            continue;

        if (!P_ENABLE_ALL_TM_MOVES && !CheckBagHasItem(item, 1))
            continue;

        if (!CanLearnTeachableMove(species, move))
            continue;

        if (!BoxMonKnowsMove(boxMon, move))
            return TRUE;
    }

    return FALSE;
}

static bool32 HasRelearnerTutorMoves(struct BoxPokemon *boxMon)
{
    if (!FlagGet(P_FLAG_TUTOR_MOVES))
        return FALSE;

    u32 species = GetBoxMonData(boxMon, MON_DATA_SPECIES_OR_EGG);

    if (species == SPECIES_EGG)
        return FALSE;

    for (u32 i = 0; gTutorMoves[i] != MOVE_UNAVAILABLE; i++)
    {
        enum Move move = gTutorMoves[i];

        if (!CanLearnTeachableMove(species, move))
            continue;

        if (!BoxMonKnowsMove(boxMon, move))
            return TRUE;
    }

    return FALSE;
}
