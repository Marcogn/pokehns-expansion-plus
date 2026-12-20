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
#include "menu_specialized.h"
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
    u8 heartSpriteIds[16];                                   /*0x001*/
    u16 movesToLearn[MAX_RELEARNER_MOVES];                   /*0x01A*/
    u8 partyMon;                                             /*0x044*/
    u8 moveSlot;                                             /*0x045*/
    struct ListMenuItem menuItems[MAX_RELEARNER_MOVES + 1];  /*0x0E8*/
    u8 numMenuChoices;                                       /*0x110*/
    u8 numToShowAtOnce;                                      /*0x111*/
    u8 moveListMenuTask;                                     /*0x112*/
    u8 moveListScrollArrowTask;                              /*0x113*/
    u8 moveDisplayArrowTask;                                 /*0x114*/
    u16 scrollOffset;                                        /*0x116*/
    u8 categoryIconSpriteId;                                 /*0x117*/
    u8 typeIconSpriteId;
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

static const u16 sUI_Pal[] = INCBIN_U16("graphics/interface/ui_learn_move.gbapal");

// The arrow sprites in this spritesheet aren't used. The scroll-arrow system provides its own
// arrow sprites.
static const u8 sUI_Tiles[] = INCBIN_U8("graphics/interface/ui_learn_move.4bpp");

static const struct OamData sHeartSpriteOamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sUnusedOam1 =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sUnusedOam2 =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteSheet sMoveRelearnerSpriteSheet =
{
    .data = sUI_Tiles,
    .size = sizeof(sUI_Tiles),
    .tag = GFXTAG_UI
};

static const struct SpritePalette sMoveRelearnerPalette =
{
    .data = sUI_Pal,
    .tag = PALTAG_UI
};

static const struct ScrollArrowsTemplate sDisplayModeArrowsTemplate =
{
    .firstArrowType = SCROLL_ARROW_LEFT,
    .firstX = 27,
    .firstY = 16,
    .secondArrowType = SCROLL_ARROW_RIGHT,
    .secondX = 117,
    .secondY = 16,
    .fullyUpThreshold = -1,
    .fullyDownThreshold = -1,
    .tileTag = TAG_MODE_ARROWS,
    .palTag = TAG_MODE_ARROWS,
    .palNum = 0,
};

static const struct ScrollArrowsTemplate sMoveListScrollArrowsTemplate =
{
    .firstArrowType = SCROLL_ARROW_UP,
    .firstX = 192,
    .firstY = 8,
    .secondArrowType = SCROLL_ARROW_DOWN,
    .secondX = 192,
    .secondY = 104,
    .fullyUpThreshold = 0,
    .fullyDownThreshold = 0,
    .tileTag = TAG_LIST_ARROWS,
    .palTag = TAG_LIST_ARROWS,
    .palNum = 0,
};

static const union AnimCmd sHeartSprite_AppealEmptyFrame[] =
{
    ANIMCMD_FRAME(8, 5, FALSE, FALSE),
    ANIMCMD_END
};

static const union AnimCmd sHeartSprite_AppealFullFrame[] =
{
    ANIMCMD_FRAME(9, 5, FALSE, FALSE),
    ANIMCMD_END
};

static const union AnimCmd sHeartSprite_JamEmptyFrame[] =
{
    ANIMCMD_FRAME(10, 5, FALSE, FALSE),
    ANIMCMD_END
};

static const union AnimCmd sHeartSprite_JamFullFrame[] =
{
    ANIMCMD_FRAME(11, 5, FALSE, FALSE),
    ANIMCMD_END
};

static const union AnimCmd *const sHeartSpriteAnimationCommands[] =
{
    [APPEAL_HEART_EMPTY] = sHeartSprite_AppealEmptyFrame,
    [APPEAL_HEART_FULL] = sHeartSprite_AppealFullFrame,
    [JAM_HEART_EMPTY] = sHeartSprite_JamEmptyFrame,
    [JAM_HEART_FULL] = sHeartSprite_JamFullFrame,
};

static const struct SpriteTemplate sConstestMoveHeartSprite =
{
    .tileTag = GFXTAG_UI,
    .paletteTag = PALTAG_UI,
    .oam = &sHeartSpriteOamData,
    .anims = sHeartSpriteAnimationCommands,
};

static const struct BgTemplate sMoveRelearnerMenuBackgroundTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0,
    },
    {
        .bg = 1,
        .charBaseIndex = 0,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0,
    },
};

static void DoMoveRelearnerMain(void);
static void CreateLearnableMovesList(void);
static void CreateUISprites(void);
static void CB2_MoveRelearnerMain(void);
static void Task_WaitForFadeOut(u8 taskId);
static void CB2_InitLearnMoveReturnFromSelectMove(void);
static void InitMoveRelearnerBackgroundLayers(void);
static void AddScrollArrows(void);
static void HandleInput(void);
static void BufferCurrentRelearnerMoveType(void);
static s8 GetRelearnerPageCycleDirection(void);
static bool32 TryCycleRelearnerPage(s8 direction);
static bool32 CanCycleRelearnerPage(s8 direction);
static bool32 TryGetNextRelearnerPage(s8 direction, enum MoveRelearnerStates *nextState);
static void RebuildMoveRelearnerMoveList(void);
static void ToggleRelearnerContestView(void);
static void RestorePrimaryRelearnerPage(void);
static void ShowTeachMoveText(u8);
static s32 GetCurrentSelectedMove(void);
static void FreeMoveRelearnerResources(void);
static void RemoveScrollArrows(void);
static void HideHeartSpritesAndShowTeachMoveText(bool8);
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

void CB2_InitLearnMove(void)
{
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    ClearScheduledBgCopiesToVram();
    sMoveRelearnerStruct = AllocZeroed(sizeof(*sMoveRelearnerStruct));
    sMoveRelearnerStruct->partyMon = gSpecialVar_0x8004;
    SetVBlankCallback(VBlankCB_MoveRelearner);

    InitMoveRelearnerBackgroundLayers();
    // Opens on battle data: left/right change category, as in Soulgold, and SELECT
    // swaps to contest data (ToggleRelearnerContestView).
    InitMoveRelearnerWindows(FALSE);

    sMoveRelearnerMenuState.listOffset = 0;
    sMoveRelearnerMenuState.listRow = 0;
    sMoveRelearnerMenuState.showContestInfo = FALSE;
    sMoveRelearnerMenuState.primaryState = gMoveRelearnerState;
    BufferCurrentRelearnerMoveType();

    CreateLearnableMovesList();

    LoadSpriteSheet(&sMoveRelearnerSpriteSheet);
    LoadSpritePalette(&sMoveRelearnerPalette);
    CreateUISprites();

    sMoveRelearnerStruct->moveListMenuTask = ListMenuInit(&gMultiuseListMenuTemplate, sMoveRelearnerMenuState.listOffset, sMoveRelearnerMenuState.listRow);
    SetBackdropFromColor(RGB_BLACK);
    SetMainCallback2(CB2_MoveRelearnerMain);
}

static void CB2_InitLearnMoveReturnFromSelectMove(void)
{
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    ClearScheduledBgCopiesToVram();
    sMoveRelearnerStruct = AllocZeroed(sizeof(*sMoveRelearnerStruct));
    sMoveRelearnerStruct->state = MENU_STATE_FADE_FROM_SUMMARY_SCREEN;
    sMoveRelearnerStruct->partyMon = gSpecialVar_0x8004;
    sMoveRelearnerStruct->moveSlot = gSpecialVar_0x8005;
    SetVBlankCallback(VBlankCB_MoveRelearner);

    InitMoveRelearnerBackgroundLayers();
    InitMoveRelearnerWindows(sMoveRelearnerMenuState.showContestInfo);
    CreateLearnableMovesList();

    LoadSpriteSheet(&sMoveRelearnerSpriteSheet);
    LoadSpritePalette(&sMoveRelearnerPalette);
    CreateUISprites();

    sMoveRelearnerStruct->moveListMenuTask = ListMenuInit(&gMultiuseListMenuTemplate, sMoveRelearnerMenuState.listOffset, sMoveRelearnerMenuState.listRow);
    SetBackdropFromColor(RGB_BLACK);
    SetMainCallback2(CB2_MoveRelearnerMain);
}

static void InitMoveRelearnerBackgroundLayers(void)
{
    ResetVramOamAndBgCntRegs();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sMoveRelearnerMenuBackgroundTemplates, ARRAY_COUNT(sMoveRelearnerMenuBackgroundTemplates));
    ResetAllBgsCoordinates();
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 |
                                  DISPCNT_OBJ_1D_MAP |
                                  DISPCNT_OBJ_ON);
    ShowBg(0);
    ShowBg(1);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
}

static void CB2_MoveRelearnerMain(void)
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
    MoveRelearnerPrintMessage(gStringVar4);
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
        sMoveRelearnerStruct->state++;
        HideHeartSpritesAndShowTeachMoveText(FALSE);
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
        HideHeartSpritesAndShowTeachMoveText(FALSE);
        sMoveRelearnerStruct->state++;
        AddScrollArrows();
        break;
    case MENU_STATE_IDLE_BATTLE_MODE:
        HandleInput();
        break;
    case MENU_STATE_SETUP_CONTEST_MODE:
        ShowTeachMoveText(FALSE);
        sMoveRelearnerStruct->state++;
        AddScrollArrows();
        break;
    case MENU_STATE_IDLE_CONTEST_MODE:
        HandleInput();
        break;
    case MENU_STATE_PRINT_TEACH_MOVE_PROMPT:
        if (!MoveRelearnerRunTextPrinters())
        {
            MoveRelearnerCreateYesNoMenu();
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
        if (!MoveRelearnerRunTextPrinters())
        {
            MoveRelearnerCreateYesNoMenu();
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
        if (!MoveRelearnerRunTextPrinters())
        {
            MoveRelearnerCreateYesNoMenu();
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
        if (!MoveRelearnerRunTextPrinters())
        {
            MoveRelearnerCreateYesNoMenu();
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
        if (!MoveRelearnerRunTextPrinters())
        {
            FillWindowPixelBuffer(RELEARNERWIN_MSG, 0x11);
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
        if (!MoveRelearnerRunTextPrinters())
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
        if (sMoveRelearnerMenuState.showContestInfo == FALSE)
        {
            HideHeartSpritesAndShowTeachMoveText(TRUE);
        }
        else if (sMoveRelearnerMenuState.showContestInfo == TRUE)
        {
            ShowTeachMoveText(TRUE);
        }
        RemoveScrollArrows();
        CopyWindowToVram(RELEARNERWIN_MSG, COPYWIN_GFX);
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
        if (!MoveRelearnerRunTextPrinters())
        {
            PrintMessageWithPlaceholders(gText_MoveRelearnerPkmnForgotMoveAndLearnedNew);
            sMoveRelearnerStruct->state = MENU_STATE_PRINT_TEXT_THEN_FANFARE;
            PlayFanfare(MUS_LEVEL_UP);
        }
        break;
    case MENU_STATE_PRINT_TEXT_THEN_FANFARE:
        if (!MoveRelearnerRunTextPrinters())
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
    RemoveScrollArrows();
    DestroyListMenuTask(sMoveRelearnerStruct->moveListMenuTask, &sMoveRelearnerMenuState.listOffset, &sMoveRelearnerMenuState.listRow);
    FreeAllWindowBuffers();
    FREE_AND_SET_NULL(sMoveRelearnerStruct);
    ResetSpriteData();
    FreeAllSpritePalettes();
}

// Note: The hearts are already made invisible by MoveRelearnerShowHideHearts,
// which is called whenever the cursor in either list changes.
static void HideHeartSpritesAndShowTeachMoveText(bool8 onlyHideSprites)
{
    s32 i;

    for (i = 0; i < 16; i++)
        gSprites[sMoveRelearnerStruct->heartSpriteIds[i]].invisible = TRUE;

    if (!onlyHideSprites)
    {
        StringExpandPlaceholders(gStringVar4, gText_TeachWhichMoveToPkmn);
        FillWindowPixelBuffer(RELEARNERWIN_MSG, 0x11);
        AddTextPrinterParameterized(RELEARNERWIN_MSG, FONT_NORMAL, gStringVar4, 0, 1, 0, NULL);
    }
}

static void HandleInput(void)
{
    s32 itemId = ListMenu_ProcessInput(sMoveRelearnerStruct->moveListMenuTask);
    ListMenuGetScrollAndRow(sMoveRelearnerStruct->moveListMenuTask, &sMoveRelearnerMenuState.listOffset, &sMoveRelearnerMenuState.listRow);

    switch (itemId)
    {
    case LIST_NOTHING_CHOSEN:
        if (JOY_NEW(SELECT_BUTTON))
        {
            PlaySE(SE_SELECT);
            ToggleRelearnerContestView();
            break;
        }
        {
            s8 direction = GetRelearnerPageCycleDirection();

            if (direction == 0)
                break;

            if (!TryCycleRelearnerPage(direction))
                break;

            PlaySE(SE_SELECT);
        }
        break;
    case LIST_CANCEL:
        PlaySE(SE_SELECT);
        RemoveScrollArrows();
        sMoveRelearnerStruct->state = MENU_STATE_PRINT_GIVE_UP_PROMPT;
        StringExpandPlaceholders(gStringVar4, gText_MoveRelearnerGiveUp);
        MoveRelearnerPrintMessage(gStringVar4);
        break;
    default:
        PlaySE(SE_SELECT);
        RemoveScrollArrows();
        sMoveRelearnerStruct->state = MENU_STATE_PRINT_TEACH_MOVE_PROMPT;
        StringCopy(gStringVar2, GetMoveName(itemId));
        StringExpandPlaceholders(gStringVar4, gText_MoveRelearnerTeachMoveConfirm);
        MoveRelearnerPrintMessage(gStringVar4);
        break;
    }
}

static s32 GetCurrentSelectedMove(void)
{
    return sMoveRelearnerStruct->menuItems[sMoveRelearnerMenuState.listRow + sMoveRelearnerMenuState.listOffset].id;
}

// Theory: This used to make the heart sprites visible again (i.e.
// this was the inverse of HideHeartsAndShowTeachMoveText), but the
// code was commented out. The bool argument would have been named
// "justShowHearts." The code for showing/hiding the heards was moved
// to MoveRelearnerShowHideHearts, which is called whenever a new move is
// selected and whenever the display mode changes.
static void ShowTeachMoveText(bool8 shouldDoNothingInstead)
{
    if (shouldDoNothingInstead == FALSE)
    {
        StringExpandPlaceholders(gStringVar4, gText_TeachWhichMoveToPkmn);
        FillWindowPixelBuffer(RELEARNERWIN_MSG, 0x11);
        AddTextPrinterParameterized(RELEARNERWIN_MSG, FONT_NORMAL, gStringVar4, 0, 1, 0, NULL);
    }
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

static bool32 CanCycleRelearnerPage(s8 direction)
{
    enum MoveRelearnerStates newState;

    return TryGetNextRelearnerPage(direction, &newState);
}

// Next category in the cycle (primary first, then sExtraRelearnerPages) that has moves;
// closed or empty ones are skipped. CanBoxMonRelearnMoves decides (paid flags included),
// except that a script (NPC) keeps its own category.
static bool32 TryGetNextRelearnerPage(s8 direction, enum MoveRelearnerStates *nextState)
{
    enum MoveRelearnerStates pages[ARRAY_COUNT(sExtraRelearnerPages) + 1];
    struct BoxPokemon *boxMon;
    u32 count = 0;
    u32 currentIndex = 0;
    u32 i;

    // An NPC teaches only the category its script chose: the Heart Scale relearners
    // (Blackthorn, Fallarbor) set LEVEL and take the scale for whatever move is taught,
    // so cycling there would sell TM or paid egg/tutor moves for a Heart Scale.
    // A script leaves RELEARN_MODE_SCRIPT when the mon comes from the party
    // (ChooseMonForMoveRelearner) and RELEARN_MODE_NONE when it comes from the PC.
    if (gRelearnMode == RELEARN_MODE_SCRIPT || gRelearnMode == RELEARN_MODE_NONE)
        return FALSE;

    boxMon = GetSelectedBoxMonFromPcOrParty();

    pages[count++] = sMoveRelearnerMenuState.primaryState;

    for (i = 0; i < ARRAY_COUNT(sExtraRelearnerPages); i++)
    {
        if (sExtraRelearnerPages[i] != sMoveRelearnerMenuState.primaryState)
            pages[count++] = sExtraRelearnerPages[i];
    }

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

// SELECT swaps the description box between battle data and contest data (the old
// left/right page, now that left/right change category). The view survives a category
// change and a trip to the summary; the screen always opens on battle data.
static void ToggleRelearnerContestView(void)
{
    s32 move = GetCurrentSelectedMove();

    sMoveRelearnerMenuState.showContestInfo = !sMoveRelearnerMenuState.showContestInfo;
    if (sMoveRelearnerMenuState.showContestInfo)
    {
        PutWindowTilemap(RELEARNERWIN_DESC_CONTEST);
        sMoveRelearnerStruct->state = MENU_STATE_SETUP_CONTEST_MODE;
    }
    else
    {
        PutWindowTilemap(RELEARNERWIN_DESC_BATTLE);
        sMoveRelearnerStruct->state = MENU_STATE_SETUP_BATTLE_MODE;
    }
    ScheduleBgCopyTilemapToVram(1);
    MoveRelearnerPrintLegend(sMoveRelearnerMenuState.showContestInfo);
    MoveRelearnerShowHideHearts(move);
    MoveRelearnerShowHideTypeIcon(move);
    if (B_SHOW_CATEGORY_ICON == TRUE)
        MoveRelearnerShowHideCategoryIcon(move);
}

static void RebuildMoveRelearnerMoveList(void)
{
    RemoveScrollArrows();
    DestroyListMenuTask(sMoveRelearnerStruct->moveListMenuTask, NULL, NULL);
    FillWindowPixelBuffer(RELEARNERWIN_MOVE_LIST, PIXEL_FILL(1));
    sMoveRelearnerMenuState.listOffset = 0;
    sMoveRelearnerMenuState.listRow = 0;

    CreateLearnableMovesList();
    // Runs the cursor callback, which redraws both description boxes and the hearts.
    sMoveRelearnerStruct->moveListMenuTask = ListMenuInit(&gMultiuseListMenuTemplate, 0, 0);

    PutWindowTilemap(sMoveRelearnerMenuState.showContestInfo ? RELEARNERWIN_DESC_CONTEST : RELEARNERWIN_DESC_BATTLE);
    ShowTeachMoveText(FALSE);
    AddScrollArrows();
    ScheduleBgCopyTilemapToVram(1);
    CopyWindowToVram(RELEARNERWIN_MOVE_LIST, COPYWIN_FULL);
    CopyWindowToVram(RELEARNERWIN_MSG, COPYWIN_GFX);
}

static void RestorePrimaryRelearnerPage(void)
{
    gMoveRelearnerState = sMoveRelearnerMenuState.primaryState;
    BufferCurrentRelearnerMoveType();
}

static void CreateUISprites(void)
{
    int i;

    sMoveRelearnerStruct->moveDisplayArrowTask = TASK_NONE;
    sMoveRelearnerStruct->moveListScrollArrowTask = TASK_NONE;
    AddScrollArrows();

    sMoveRelearnerStruct->categoryIconSpriteId = 0xFF;
    LoadCompressedSpriteSheet(&gSpriteSheet_CategoryIcons);
    LoadSpritePalette(&gSpritePal_CategoryIcons);

    // The summary's type and contest-category icons, in place of the type and
    // category names. Their palettes are fixed slots (gTypesInfo[].palette and
    // gContestCategoryInfo[].palette are 13-15), loaded the way the summary
    // does; the tagged palettes of this screen take the lowest free slots.
    LoadCompressedSpriteSheet(&gSpriteSheet_MoveTypes);
    LoadPalette(gMoveTypes_Pal, OBJ_PLTT_ID(13), 3 * PLTT_SIZE_4BPP);
    sMoveRelearnerStruct->typeIconSpriteId = CreateSprite(&gSpriteTemplate_MoveTypes, 0, 0, 0);
    gSprites[sMoveRelearnerStruct->typeIconSpriteId].invisible = TRUE;

    // These are the appeal hearts.
    for (i = 0; i < 8; i++)
        sMoveRelearnerStruct->heartSpriteIds[i] = CreateSprite(&sConstestMoveHeartSprite, (i - (i / 4) * 4) * 8 + 104, (i / 4) * 8 + 36, 0);

    // These are the jam harts.
    // The animation is used to toggle between full/empty heart sprites.
    for (i = 0; i < 8; i++)
    {
        sMoveRelearnerStruct->heartSpriteIds[i + 8] = CreateSprite(&sConstestMoveHeartSprite, (i - (i / 4) * 4) * 8 + 104, (i / 4) * 8 + 52, 0);
        StartSpriteAnim(&gSprites[sMoveRelearnerStruct->heartSpriteIds[i + 8]], 2);
    }

    for (i = 0; i < 16; i++)
        gSprites[sMoveRelearnerStruct->heartSpriteIds[i]].invisible = TRUE;
}

static void AddScrollArrows(void)
{
    // Side arrows only when there is another category to go to.
    if (sMoveRelearnerStruct->moveDisplayArrowTask == TASK_NONE
     && CanCycleRelearnerPage(1)) // the cycle wraps: if one way works, both do
    {
        sMoveRelearnerStruct->moveDisplayArrowTask = AddScrollIndicatorArrowPair(&sDisplayModeArrowsTemplate, &sMoveRelearnerStruct->scrollOffset);
    }

    if (sMoveRelearnerStruct->moveListScrollArrowTask == TASK_NONE)
    {
        gTempScrollArrowTemplate = sMoveListScrollArrowsTemplate;
        gTempScrollArrowTemplate.fullyDownThreshold = sMoveRelearnerStruct->numMenuChoices - sMoveRelearnerStruct->numToShowAtOnce;
        sMoveRelearnerStruct->moveListScrollArrowTask = AddScrollIndicatorArrowPair(&gTempScrollArrowTemplate, &sMoveRelearnerMenuState.listOffset);
    }
}

static void RemoveScrollArrows(void)
{
    if (sMoveRelearnerStruct->moveDisplayArrowTask != TASK_NONE)
    {
        RemoveScrollIndicatorArrowPair(sMoveRelearnerStruct->moveDisplayArrowTask);
        sMoveRelearnerStruct->moveDisplayArrowTask = TASK_NONE;
    }

    if (sMoveRelearnerStruct->moveListScrollArrowTask != TASK_NONE)
    {
        RemoveScrollIndicatorArrowPair(sMoveRelearnerStruct->moveListScrollArrowTask);
        sMoveRelearnerStruct->moveListScrollArrowTask = TASK_NONE;
    }
}

static void CreateLearnableMovesList(void)
{
    s32 i;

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

    for (i = 0; i < sMoveRelearnerStruct->numMenuChoices; i++)
    {
        sMoveRelearnerStruct->menuItems[i].name = GetMoveName(sMoveRelearnerStruct->movesToLearn[i]);
        sMoveRelearnerStruct->menuItems[i].id = sMoveRelearnerStruct->movesToLearn[i];
    }

    GetBoxMonData(boxmon, MON_DATA_NICKNAME, gStringVar1);

    sMoveRelearnerStruct->menuItems[sMoveRelearnerStruct->numMenuChoices].name = gText_Cancel;
    sMoveRelearnerStruct->menuItems[sMoveRelearnerStruct->numMenuChoices].id = LIST_CANCEL;
    sMoveRelearnerStruct->numMenuChoices++;
    sMoveRelearnerStruct->numToShowAtOnce = LoadMoveRelearnerMovesList(sMoveRelearnerStruct->menuItems, sMoveRelearnerStruct->numMenuChoices);
}

void MoveRelearnerShowHideHearts(s32 move)
{
    u16 numHearts;
    u16 i;

    if (!sMoveRelearnerMenuState.showContestInfo || move == LIST_CANCEL)
    {
        for (i = 0; i < 16; i++)
            gSprites[sMoveRelearnerStruct->heartSpriteIds[i]].invisible = TRUE;
    }
    else
    {
        numHearts = (u8)(gContestEffects[GetMoveContestEffect(move)].appeal / 10);

        if (numHearts == 0xFF)
            numHearts = 0;

        for (i = 0; i < 8; i++)
        {
            if (i < numHearts)
                StartSpriteAnim(&gSprites[sMoveRelearnerStruct->heartSpriteIds[i]], 1);
            else
                StartSpriteAnim(&gSprites[sMoveRelearnerStruct->heartSpriteIds[i]], 0);
            gSprites[sMoveRelearnerStruct->heartSpriteIds[i]].invisible = FALSE;
        }

        numHearts = (u8)(gContestEffects[GetMoveContestEffect(move)].jam / 10);

        if (numHearts == 0xFF)
            numHearts = 0;

        for (i = 0; i < 8; i++)
        {
            if (i < numHearts)
                StartSpriteAnim(&gSprites[sMoveRelearnerStruct->heartSpriteIds[i + 8]], 3);
            else
                StartSpriteAnim(&gSprites[sMoveRelearnerStruct->heartSpriteIds[i + 8]], 2);
            gSprites[sMoveRelearnerStruct->heartSpriteIds[i + 8]].invisible = FALSE;
        }
    }
}

void MoveRelearnerShowHideCategoryIcon(s32 moveId)
{
    if (sMoveRelearnerMenuState.showContestInfo || moveId == LIST_CANCEL)
    {
        if (sMoveRelearnerStruct->categoryIconSpriteId != 0xFF)
            DestroySprite(&gSprites[sMoveRelearnerStruct->categoryIconSpriteId]);

        sMoveRelearnerStruct->categoryIconSpriteId = 0xFF;
    }
    else
    {
        if (sMoveRelearnerStruct->categoryIconSpriteId == 0xFF)
            sMoveRelearnerStruct->categoryIconSpriteId = CreateSprite(&gSpriteTemplate_CategoryIcons, 66, 40, 0);

        gSprites[sMoveRelearnerStruct->categoryIconSpriteId].invisible = FALSE;
        StartSpriteAnim(&gSprites[sMoveRelearnerStruct->categoryIconSpriteId], GetBattleMoveCategory(moveId));
    }
}

// Where the type (battle view) or the contest category (contest view) name
// used to be printed: (4,25) in a description window that starts at tile (1,1).
#define RELEARNER_TYPE_ICON_X (8 + 4)
#define RELEARNER_TYPE_ICON_Y (8 + 25)

void MoveRelearnerShowHideTypeIcon(s32 moveId)
{
    struct Sprite *sprite;
    u32 anim;

    if (sMoveRelearnerStruct->typeIconSpriteId == MAX_SPRITES)
        return;

    sprite = &gSprites[sMoveRelearnerStruct->typeIconSpriteId];
    if (moveId == LIST_CANCEL)
    {
        sprite->invisible = TRUE;
        return;
    }

    if (sMoveRelearnerMenuState.showContestInfo)
    {
        anim = NUMBER_OF_MON_TYPES + GetMoveContestCategory(moveId);
        sprite->oam.paletteNum = gContestCategoryInfo[GetMoveContestCategory(moveId)].palette;
    }
    else
    {
        anim = GetMoveType(moveId);
        sprite->oam.paletteNum = gTypesInfo[anim].palette;
    }
    StartSpriteAnim(sprite, anim);
    // 32x16, centred: same offsets as SetTypeSpritePosAndPal.
    sprite->x = RELEARNER_TYPE_ICON_X + 16;
    sprite->y = RELEARNER_TYPE_ICON_Y + 8;
    sprite->invisible = FALSE;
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
