#include "global.h"
#include "bg.h"
#include "data.h"
#include "decompress.h"
#include "dma3.h"
#include "international_string_util.h"
#include "main.h"
#include "match_call.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokenav.h"
#include "region_map.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "trig.h"
#include "ui_kit.h"
#include "window.h"
#include "match_call_page.h"
#include "constants/game_stat.h"
#include "constants/region_map_sections.h"
#include "constants/songs.h"

#define GFXTAG_TRAINER_PIC 8
#define PALTAG_TRAINER_PIC 13
#define OPTIONS_CLOSED (-1)

// The page: header, the list on the left on a BG of its own, which scrolls, and
// on the right a panel with who is chosen. Its edge leans and holds the scroll
// bar. Coordinates of the panel are of its window.
#define PAL_KIT             2
#define PAL_LIST            3
#define PAL_MESSAGE         1
#define PAGE_BASE_TILE      0x90 // after the tiles of the list: 20 columns of a ring of 32 rows, from the char before
#define PANEL_LEFT          19
#define PANEL_HEIGHT        128
#define PANEL_EDGE_X        17
#define PANEL_EDGE_WIDTH    3
#define PANEL_SLOPE         16
#define PANEL_BALL_X        53
#define PANEL_BALL_Y        36
#define PANEL_BALL_RADIUS   31
#define PANEL_TEXT_X        17 // a pixel after the edge, down there
#define PANEL_OPTIONS_X     18
#define PANEL_PLACE_Y       66 // clear of the message box, which starts 80 pixels down
#define PANEL_REMATCH_Y     82
#define PANEL_BATTLES_Y     98
#define PANEL_OPTIONS_Y     84
#define PANEL_OPTION_HEIGHT 14
#define PIC_X               (PANEL_LEFT * 8 + PANEL_BALL_X)
#define PIC_Y               (UI_KIT_HEADER_HEIGHT + PANEL_BALL_Y)
#define MESSAGE_FRAME_TILE  1
#define MESSAGE_ICON_X      24
#define MESSAGE_ICON_Y      120

struct Pokenav_MatchCallGfx
{
    bool32 (*isTaskActiveCB)(void);
    u32 loopTaskId;
    u8 filler8[6];
    bool8 skipHangUpSE;
    bool8 newRematchRequest;
    u16 headerWindowId;
    u16 panelWindowId;
    u16 msgBoxWindowId;
    s16 pageDelta;
    u8 unused18;
    u8 unused19;
    u16 trainerPicPalOffset;
    struct Sprite *trainerPicSprite;
    u8 bgTilemapBuffer1[BG_SCREEN_SIZE];
    u8 bgTilemapBuffer2[BG_SCREEN_SIZE];
    u8 *trainerPicGfxPtr;
    u8 trainerPicGfx[TRAINER_PIC_SIZE];
    u16 trainerPicPal[16];
};

static bool32 GetCurrentLoopedTaskActive(void);
static u32 LoopedTask_OpenMatchCall(s32);
static void CreateMatchCallList(void);
static void DestroyMatchCallList(void);
static void FreeMatchCallSprites(void);
static void LoadCallWindowAndFade(struct Pokenav_MatchCallGfx *);
static void AddPageWindows(struct Pokenav_MatchCallGfx *);
static void DrawPage(struct Pokenav_MatchCallGfx *, int, int);
static void ShowContactPicture(struct Pokenav_MatchCallGfx *, int);
static void DrawCallRow(u32, s32, u32, bool32);
static void AllocMatchCallSprites(void);
static bool32 IsDma3ManagerBusyWithBgCopy1(struct Pokenav_MatchCallGfx *);
static void DrawMsgBoxForMatchCallMsg(struct Pokenav_MatchCallGfx *);
static bool32 IsDma3ManagerBusyWithBgCopy2(struct Pokenav_MatchCallGfx *);
static void PrintCallingDots(struct Pokenav_MatchCallGfx *);
static bool32 WaitForCallingDotsText(struct Pokenav_MatchCallGfx *);
static void PrintMatchCallMessage(struct Pokenav_MatchCallGfx *);
static bool32 WaitForMatchCallMessageText(struct Pokenav_MatchCallGfx *);
static void DrawMsgBoxForCloseByMsg(struct Pokenav_MatchCallGfx *);
static void PrintTrainerIsCloseBy(struct Pokenav_MatchCallGfx *);
static bool32 WaitForTrainerIsCloseByText(struct Pokenav_MatchCallGfx *);
static void EraseCallMessageBox(struct Pokenav_MatchCallGfx *);
static bool32 WaitForCallMessageBoxErase(struct Pokenav_MatchCallGfx *);
static bool32 WaitForTrainerPic(struct Pokenav_MatchCallGfx *);
static struct Sprite *CreateTrainerPicSprite(void);
static void SpriteCB_ShowTrainerPic(struct Sprite *);
static u32 MatchCallListCursorDown(s32);
static u32 MatchCallListCursorUp(s32);
static u32 MatchCallListPageDown(s32);
static u32 MatchCallListPageUp(s32);
static u32 SelectMatchCallEntry(s32);
static u32 MoveMatchCallOptionsCursor(s32);
static u32 CancelMatchCallSelection(s32);
static u32 DoMatchCallMessage(s32);
static u32 DoTrainerCloseByMessage(s32);
static u32 CloseMatchCallMessage(s32);
static u32 ShowCheckPage(s32);
static u32 ShowCheckPageUp(s32);
static u32 ShowCheckPageDown(s32);
static u32 ExitCheckPage(s32);
static u32 ExitMatchCall(s32);

static const u8 sText_Call[] = _("Call");
static const u8 sText_TotalBattles[] = _("All battles");
static const u8 sText_Rematch[] = _("Rematch!");
static const u8 gText_TrainerCloseBy[] = _("That TRAINER is close by.\nTalk to the TRAINER in person!");
static const u8 gText_Unknown[] = _("UNKNOWN");

static const struct BgTemplate sMatchCallBgTemplates[3] =
{
    {
        .bg = 1,
        .charBaseIndex = 3,
        .mapBaseIndex = 0x1F,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 0x06,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = PAGE_BASE_TILE
    },
    {
        .bg = 3,
        .charBaseIndex = 1,
        .mapBaseIndex = 0x07,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    }
};

static const LoopedTask sMatchCallLoopTaskFuncs[] =
{
    [POKENAV_MC_FUNC_NONE]                = NULL,
    [POKENAV_MC_FUNC_DOWN]                = MatchCallListCursorDown,
    [POKENAV_MC_FUNC_UP]                  = MatchCallListCursorUp,
    [POKENAV_MC_FUNC_PG_DOWN]             = MatchCallListPageDown,
    [POKENAV_MC_FUNC_PG_UP]               = MatchCallListPageUp,
    [POKENAV_MC_FUNC_SELECT]              = SelectMatchCallEntry,
    [POKENAV_MC_FUNC_MOVE_OPTIONS_CURSOR] = MoveMatchCallOptionsCursor,
    [POKENAV_MC_FUNC_CANCEL]              = CancelMatchCallSelection,
    [POKENAV_MC_FUNC_CALL_MSG]            = DoMatchCallMessage,
    [POKENAV_MC_FUNC_NEARBY_MSG]          = DoTrainerCloseByMessage,
    [POKENAV_MC_FUNC_EXIT_CALL]           = CloseMatchCallMessage,
    [POKENAV_MC_FUNC_SHOW_CHECK_PAGE]     = ShowCheckPage,
    [POKENAV_MC_FUNC_CHECK_PAGE_UP]       = ShowCheckPageUp,
    [POKENAV_MC_FUNC_CHECK_PAGE_DOWN]     = ShowCheckPageDown,
    [POKENAV_MC_FUNC_EXIT_CHECK_PAGE]     = ExitCheckPage,
    [POKENAV_MC_FUNC_EXIT]                = ExitMatchCall
};

static const struct WindowTemplate sHeaderWindowTemplate =
{
    .bg = 2,
    .tilemapLeft = 0,
    .tilemapTop = 0,
    .width = 30,
    .height = UI_KIT_HEADER_HEIGHT / 8,
    .paletteNum = PAL_KIT,
    .baseBlock = 1
};

static const struct WindowTemplate sPanelWindowTemplate =
{
    .bg = 2,
    .tilemapLeft = PANEL_LEFT,
    .tilemapTop = UI_KIT_HEADER_HEIGHT / 8,
    .width = 30 - PANEL_LEFT,
    .height = PANEL_HEIGHT / 8,
    .paletteNum = PAL_KIT,
    .baseBlock = 61
};

static const u8 *const sMatchCallOptionTexts[MATCH_CALL_OPTION_COUNT] =
{
    [MATCH_CALL_OPTION_CALL]   = COMPOUND_STRING("Call"),
    [MATCH_CALL_OPTION_CHECK]  = COMPOUND_STRING("Check"),
    [MATCH_CALL_OPTION_CANCEL] = COMPOUND_STRING("Cancel")
};

// The series of 5 dots that appear when someone is called with Match Call
static const u8 sText_CallingDots[] = _("·{PAUSE 4}·{PAUSE 4}·{PAUSE 4}·{PAUSE 4}·\p");

static const struct WindowTemplate sCallMsgBoxWindowTemplate =
{
    .bg = 1,
    .tilemapLeft = 2,
    .tilemapTop = 13,
    .width = 27,
    .height = 4,
    .paletteNum = PAL_MESSAGE,
    .baseBlock = 16
};

static const struct OamData sTrainerPicOamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
};

static const struct SpriteTemplate sTrainerPicSpriteTemplate =
{
    .tileTag = GFXTAG_TRAINER_PIC,
    .paletteTag = PALTAG_TRAINER_PIC,
    .oam = &sTrainerPicOamData,
};

bool32 OpenMatchCall(void)
{
    struct Pokenav_MatchCallGfx *gfx = AllocSubstruct(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN, sizeof(struct Pokenav_MatchCallGfx));
    if (!gfx)
        return FALSE;

    gfx->unused19 = 0;
    gfx->loopTaskId = CreateLoopedTask(LoopedTask_OpenMatchCall, 1);
    gfx->isTaskActiveCB = GetCurrentLoopedTaskActive;
    return TRUE;
}

void CreateMatchCallLoopedTask(s32 index)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    gfx->loopTaskId = CreateLoopedTask(sMatchCallLoopTaskFuncs[index], 1);
    gfx->isTaskActiveCB = GetCurrentLoopedTaskActive;
}

bool32 IsMatchCallLoopedTaskActive(void)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    return gfx->isTaskActiveCB();
}

void FreeMatchCallSubstruct2(void)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    FreeMatchCallSprites();
    DestroyMatchCallList();
    RemoveWindow(gfx->panelWindowId);
    RemoveWindow(gfx->headerWindowId);
    RemoveWindow(gfx->msgBoxWindowId);
    FreePokenavSubstruct(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
}

static bool32 GetCurrentLoopedTaskActive(void)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    return IsLoopedTaskActive(gfx->loopTaskId);
}

static u32 LoopedTask_OpenMatchCall(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        InitBgTemplates(sMatchCallBgTemplates, ARRAY_COUNT(sMatchCallBgTemplates));
        ChangeBgX(2, 0, BG_COORD_SET);
        ChangeBgY(2, 0, BG_COORD_SET);
        BgDmaFill(2, 0, 0, 1);
        SetBgTilemapBuffer(2, gfx->bgTilemapBuffer2);
        FillBgTilemapBufferRect(2, PAGE_BASE_TILE, 0, 0, 32, 32, 0); // its blank tile: the map has no base
        CopyBgTilemapBufferToVram(2);
        Pokenav_LoadKitPalette(PAL_KIT);
        Pokenav_LoadKitPalette(PAL_LIST);
        return LT_INC_AND_PAUSE;
    case 1:
        BgDmaFill(1, 0, 0, 1);
        SetBgTilemapBuffer(1, gfx->bgTilemapBuffer1);
        FillBgTilemapBufferRect_Palette0(1, 0, 0, 0, 32, 32);
        CopyBgTilemapBufferToVram(1);
        return LT_INC_AND_PAUSE;
    case 2:
        LoadCallWindowAndFade(gfx);
        return LT_INC_AND_PAUSE;
    case 3:
        if (!IsMatchCallListInitFinished())
            return LT_PAUSE;

        CreateMatchCallList();
        return LT_INC_AND_PAUSE;
    case 4:
        if (IsCreatePokenavListTaskActive())
            return LT_PAUSE;

        AddPageWindows(gfx);
        return LT_INC_AND_PAUSE;
    case 5:
        AllocMatchCallSprites();
        DrawPage(gfx, 0, OPTIONS_CLOSED);
        ShowContactPicture(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 6:
        ChangeBgX(1, 0, BG_COORD_SET);
        ChangeBgY(1, 0, BG_COORD_SET);
        ShowBg(2);
        ShowBg(3);
        ShowBg(1);
        PokenavFadeScreen(POKENAV_FADE_FROM_BLACK);
        return LT_INC_AND_PAUSE;
    case 7:
        if (IsPaletteFadeActive())
            return LT_PAUSE;
        return LT_FINISH;
    default:
        return LT_FINISH;
    }
}

static u32 MatchCallListCursorDown(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        switch (PokenavList_MoveCursorDown())
        {
        case 0:
            break;
        case 1:
            PlaySE(SE_SELECT);
            return LT_SET_STATE(2);
        case 2:
            PlaySE(SE_SELECT);
            // fall through
        default:
            return LT_INC_AND_PAUSE;
        }
        break;
    case 1:
        if (PokenavList_IsMoveWindowTaskActive())
            return LT_PAUSE;

        DrawPage(gfx, 0, OPTIONS_CLOSED);
        ShowContactPicture(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 2:
        DrawPage(gfx, 0, OPTIONS_CLOSED);
        ShowContactPicture(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 MatchCallListCursorUp(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        switch (PokenavList_MoveCursorUp())
        {
        case 0:
            break;
        case 1:
            PlaySE(SE_SELECT);
            return LT_SET_STATE(2);
        case 2:
            PlaySE(SE_SELECT);
            // fall through
        default:
            return LT_INC_AND_PAUSE;
        }
        break;
    case 1:
        if (PokenavList_IsMoveWindowTaskActive())
            return LT_PAUSE;

        DrawPage(gfx, 0, OPTIONS_CLOSED);
        ShowContactPicture(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 2:
        DrawPage(gfx, 0, OPTIONS_CLOSED);
        ShowContactPicture(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 MatchCallListPageDown(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        switch (PokenavList_PageDown())
        {
        case 0:
            break;
        case 1:
            PlaySE(SE_SELECT);
            return LT_SET_STATE(2);
        case 2:
            PlaySE(SE_SELECT);
            // fall through
        default:
            return LT_INC_AND_PAUSE;
        }
        break;
    case 1:
        if (PokenavList_IsMoveWindowTaskActive())
            return LT_PAUSE;

        DrawPage(gfx, 0, OPTIONS_CLOSED);
        ShowContactPicture(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 2:
        DrawPage(gfx, 0, OPTIONS_CLOSED);
        ShowContactPicture(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 MatchCallListPageUp(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        switch (PokenavList_PageUp())
        {
        case 0:
            break;
        case 1:
            PlaySE(SE_SELECT);
            return LT_SET_STATE(2);
        case 2:
            PlaySE(SE_SELECT);
            // fall through
        default:
            return LT_INC_AND_PAUSE;
        }
        break;
    case 1:
        if (PokenavList_IsMoveWindowTaskActive())
            return LT_PAUSE;

        DrawPage(gfx, 0, OPTIONS_CLOSED);
        ShowContactPicture(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 2:
        DrawPage(gfx, 0, OPTIONS_CLOSED);
        ShowContactPicture(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 SelectMatchCallEntry(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        DrawPage(gfx, 0, GetMatchCallOptionCursorPos());
        PrintHelpBarText(HELPBAR_MC_CALL_MENU);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 MoveMatchCallOptionsCursor(s32 state)
{
    PlaySE(SE_SELECT);
    DrawPage(GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN), 0, GetMatchCallOptionCursorPos());
    return LT_FINISH;
}

static u32 CancelMatchCallSelection(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        DrawPage(gfx, 0, OPTIONS_CLOSED);
        PrintHelpBarText(HELPBAR_MC_TRAINER_LIST);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy1(gfx))
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 DoMatchCallMessage(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        PokenavList_ToggleVerticalArrows(TRUE);
        DrawMsgBoxForMatchCallMsg(gfx);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy2(gfx))
            return LT_PAUSE;

        PrintCallingDots(gfx);
        PlaySE(SE_POKENAV_CALL);
        gfx->skipHangUpSE = FALSE;
        return LT_INC_AND_PAUSE;
    case 2:
        if (WaitForCallingDotsText(gfx))
            return LT_PAUSE;

        PrintMatchCallMessage(gfx);
        return LT_INC_AND_PAUSE;
    case 3:
        if (WaitForMatchCallMessageText(gfx))
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 DoTrainerCloseByMessage(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        DrawMsgBoxForCloseByMsg(gfx);
        PokenavList_ToggleVerticalArrows(TRUE);
        gfx->skipHangUpSE = TRUE;
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy2(gfx))
            return LT_PAUSE;

        PrintTrainerIsCloseBy(gfx);
        return LT_INC_AND_PAUSE;
    case 2:
        if (WaitForTrainerIsCloseByText(gfx))
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 CloseMatchCallMessage(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    u32 result = LT_INC_AND_PAUSE;

    switch (state)
    {
    case 0:
        if (!gfx->skipHangUpSE)
            PlaySE(SE_POKENAV_HANG_UP);

        PlaySE(SE_SELECT);
        break;
    case 1:
        EraseCallMessageBox(gfx);
        break;
    case 2:
        if (WaitForCallMessageBoxErase(gfx))
            result = LT_PAUSE;
        break;
    case 3:
        DrawPage(gfx, 0, OPTIONS_CLOSED);
        break;
    case 4:
        if (IsDma3ManagerBusyWithBgCopy1(gfx))
            result = LT_PAUSE;

        PrintHelpBarText(HELPBAR_MC_TRAINER_LIST);
        break;
    case 5:
        if (WaitForHelpBar())
        {
            result = LT_PAUSE;
        }
        else
        {
            if (gfx->newRematchRequest)
            {
                // This call was a new rematch request,
                // add the Pokéball icon to their entry
                PokenavList_DrawCurrentItemIcon();
                result = LT_INC_AND_CONTINUE;
            }
            else
            {
                PokenavList_ToggleVerticalArrows(FALSE);
                result = LT_FINISH;
            }
        }
        break;
    case 6:
        if (IsDma3ManagerBusyWithBgCopy())
        {
            result = LT_PAUSE;
        }
        else
        {
            PokenavList_ToggleVerticalArrows(FALSE);
            result = LT_FINISH;
        }
        break;
    }

    return result;
}

static u32 ShowCheckPage(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        PokenavList_EraseListForCheckPage();
        DrawPage(gfx, 0, OPTIONS_CLOSED);
        return LT_INC_AND_PAUSE;
    case 1:
        if (PokenavList_IsTaskActive() || IsDma3ManagerBusyWithBgCopy1(gfx))
            return LT_PAUSE;

        PrintHelpBarText(HELPBAR_MC_CHECK_PAGE);
        return LT_INC_AND_PAUSE;
    case 2:
        PrintCheckPageInfo(0);
        return LT_INC_AND_PAUSE;
    case 3:
        if (PokenavList_IsTaskActive() || WaitForTrainerPic(gfx) || WaitForHelpBar())
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 ShowCheckPageDown(s32 state)
{
    int topId;
    int delta;
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        topId = PokenavList_GetTopIndex();
        delta = GetIndexDeltaOfNextCheckPageDown(topId);
        if (delta)
        {
            PlaySE(SE_SELECT);
            gfx->pageDelta = delta;
            return LT_INC_AND_PAUSE;
        }
        break;
    case 1:
        if (WaitForTrainerPic(gfx))
            return LT_PAUSE;

        DrawPage(gfx, gfx->pageDelta, OPTIONS_CLOSED);
        return LT_INC_AND_PAUSE;
    case 2:
        PrintCheckPageInfo(gfx->pageDelta);
        return LT_INC_AND_PAUSE;
    case 3:
        ShowContactPicture(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 4:
        if (PokenavList_IsTaskActive() || WaitForTrainerPic(gfx))
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 ExitCheckPage(s32 state)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        PokenavList_ReshowListFromCheckPage();
        return LT_INC_AND_PAUSE;
    case 1:
        if (PokenavList_IsTaskActive() || WaitForTrainerPic(gfx))
            return LT_PAUSE;

        PrintHelpBarText(HELPBAR_MC_TRAINER_LIST);
        DrawPage(gfx, 0, OPTIONS_CLOSED);
        return LT_INC_AND_PAUSE;
    case 2:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 ShowCheckPageUp(s32 state)
{
    int topId;
    int delta;
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    switch (state)
    {
    case 0:
        topId = PokenavList_GetTopIndex();
        delta = GetIndexDeltaOfNextCheckPageUp(topId);
        if (delta)
        {
            PlaySE(SE_SELECT);
            gfx->pageDelta = delta;
            return LT_INC_AND_PAUSE;
        }
        break;
    case 1:
        if (WaitForTrainerPic(gfx))
            return LT_PAUSE;

        DrawPage(gfx, gfx->pageDelta, OPTIONS_CLOSED);
        return LT_INC_AND_PAUSE;
    case 2:
        PrintCheckPageInfo(gfx->pageDelta);
        return LT_INC_AND_PAUSE;
    case 3:
        ShowContactPicture(gfx, 0);
        return LT_INC_AND_PAUSE;
    case 4:
        if (PokenavList_IsTaskActive() || WaitForTrainerPic(gfx))
            return LT_PAUSE;
        break;
    }

    return LT_FINISH;
}

static u32 ExitMatchCall(s32 state)
{
    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        PokenavFadeScreen(POKENAV_FADE_TO_BLACK);
        SlideMenuHeaderDown();
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsPaletteFadeActive() || MainMenuLoopedTaskIsBusy())
            return LT_PAUSE;

        ShowSpinningPokenavSprite(FALSE);
        break;
    }

    return LT_FINISH;
}

static void CreateMatchCallList(void)
{
    struct PokenavListTemplate template = {0};

    template.list = (struct PokenavListItem *)GetMatchCallList();
    template.count = GetNumberRegistered();
    template.itemSize = sizeof(struct PokenavListItem);
    template.item_X = 0;
    template.windowWidth = CALL_LIST_WIDTH / 8;
    template.listTop = UI_KIT_HEADER_HEIGHT / 8;
    template.maxShowed = CALL_LIST_ROWS;
    template.fillValue = PAL_LIST;
    template.drawRowFunc = DrawCallRow;
    CreatePokenavList(&sMatchCallBgTemplates[2], &template, 2);
}

static void DestroyMatchCallList(void)
{
    DestroyPokenavList();
}

// 8x8, where the band's white and the page both show it.
static void DrawSmallBall(u32 windowId, s32 x, s32 y, bool32 selected)
{
    static const u8 sHalfWidths[] = {2, 3, 4, 4, 4, 4, 3, 2};

    for (u32 row = 0; row < ARRAY_COUNT(sHalfWidths); row++)
    {
        s32 half = sHalfWidths[row];

        UiKit_FillRect(windowId, x + 4 - half, y + row, x + 3 + half, y + row, UI_KIT_BASE);
        if (row != 0 && row != 7 && row != 4)
            UiKit_FillRect(windowId, x + 5 - half, y + row, x + 2 + half, y + row, row < 4 ? (selected ? UI_KIT_GLOW : UI_KIT_ACCENT) : UI_KIT_WHITE);
    }
}

static void DrawCallRow(u32 windowId, s32 y, u32 index, bool32 selected)
{
    const u8 *className, *name;
    u32 shadow = selected ? UI_KIT_GREY : UI_KIT_SHADOW;

    if (selected)
        UiKit_DrawBand(windowId, 0, y + 1, CALL_LIST_WIDTH - 2, y + 14);
    GetMatchCallNameAndDesc(index, &className, &name);
    UiKit_Print(windowId, GetFontIdToFit(className, FONT_NARROW, 0, CALL_CLASS_WIDTH), CALL_CLASS_X, y + 1,
                selected ? UI_KIT_BAND_DIM : UI_KIT_DIM, shadow, className);
    UiKit_Print(windowId, GetFontIdToFit(name, FONT_NARROW, 0, CALL_NAME_WIDTH), CALL_NAME_X, y + 1,
                selected ? UI_KIT_WHITE : UI_KIT_TEXT, shadow, name);
    if (ShouldDrawRematchPokeballIcon(index))
        DrawSmallBall(windowId, CALL_BALL_X, y + 4, selected);
}

static void AddPageWindows(struct Pokenav_MatchCallGfx *gfx)
{
    gfx->headerWindowId = AddWindow(&sHeaderWindowTemplate);
    gfx->panelWindowId = AddWindow(&sPanelWindowTemplate);
    PutWindowTilemap(gfx->headerWindowId);
    PutWindowTilemap(gfx->panelWindowId);
    CopyWindowToVram(gfx->headerWindowId, COPYWIN_MAP);
}

const u8 *GetMatchCallPlaceName(mapsec_s32_t mapSec, u8 *dest)
{
    if (mapSec == MAPSEC_NONE)
        return gText_Unknown;
    GetMapName(dest, mapSec, 0);
    return dest;
}

static void PrintPanelText(u32 windowId, s32 y, u32 color, const u8 *text)
{
    UiKit_Print(windowId, GetFontIdToFit(text, FONT_NARROW, 0, CALL_PANEL_TEXT_WIDTH), PANEL_TEXT_X, y, color, UI_KIT_GREY, text);
}

static void DrawPanelEdge(u32 windowId, u32 selected, u32 count)
{
    s32 thumb = count > CALL_LIST_ROWS ? max(PANEL_HEIGHT * CALL_LIST_ROWS / count, 12) : PANEL_HEIGHT;
    s32 top = count > CALL_LIST_ROWS ? (PANEL_HEIGHT - thumb) * selected / (count - CALL_LIST_ROWS) : 0;

    for (s32 y = 0; y < PANEL_HEIGHT; y++)
    {
        s32 x = PANEL_EDGE_X - y / PANEL_SLOPE;
        bool32 lit = count > CALL_LIST_ROWS && y >= top && y < top + thumb;

        UiKit_FillRect(windowId, x, y, x + PANEL_EDGE_WIDTH - 1, y, lit ? UI_KIT_GLOW : UI_KIT_BAND_LIT);
    }
}

// Header and panel for the contact delta rows from the chosen one; option is
// the cursor on what to do with it, or OPTIONS_CLOSED.
static void DrawPage(struct Pokenav_MatchCallGfx *gfx, int delta, int option)
{
    u32 windowId = gfx->panelWindowId;
    int index = PokenavList_GetSelectedIndex() + delta;
    u8 text[32];
    u8 *end;

    end = ConvertIntToDecimalStringN(text, index + 1, STR_CONV_MODE_LEFT_ALIGN, 3);
    *end++ = CHAR_SLASH;
    ConvertIntToDecimalStringN(end, PokenavList_GetCount(), STR_CONV_MODE_LEFT_ALIGN, 3);
    UiKit_DrawHeader(gfx->headerWindowId, sText_Call, 0, 1, text);
    CopyWindowToVram(gfx->headerWindowId, COPYWIN_GFX);

    FillWindowPixelBuffer(windowId, PIXEL_FILL(UI_KIT_PAGE));
    UiKit_FillLeanBy(windowId, PANEL_EDGE_X + PANEL_EDGE_WIDTH + 1, 0, WindowWidthPx(windowId) - 1, PANEL_HEIGHT - 1, UI_KIT_BASE, UI_KIT_LEAN_LEFT, PANEL_SLOPE);
    DrawPanelEdge(windowId, PokenavList_GetTopIndex(), PokenavList_GetCount());
    UiKit_DrawBall(windowId, PANEL_BALL_X, PANEL_BALL_Y, PANEL_BALL_RADIUS, TRUE, UI_KIT_TAB_LIGHT);
    PrintPanelText(windowId, PANEL_PLACE_Y, UI_KIT_WHITE, GetMatchCallPlaceName(GetMatchCallMapSec(index), text));

    if (option != OPTIONS_CLOSED)
    {
        for (u32 i = 0; i < MATCH_CALL_OPTION_COUNT && GetMatchCallOptionId(i) != MATCH_CALL_OPTION_COUNT; i++)
        {
            s32 y = PANEL_OPTIONS_Y + i * PANEL_OPTION_HEIGHT;

            if (i == option)
                UiKit_DrawBand(windowId, PANEL_OPTIONS_X, y, WindowWidthPx(windowId) + 8, y + PANEL_OPTION_HEIGHT - 1);
            UiKit_Print(windowId, FONT_NARROW, PANEL_OPTIONS_X + 8, y - 1, UI_KIT_WHITE, UI_KIT_GREY, sMatchCallOptionTexts[GetMatchCallOptionId(i)]);
        }
    }
    else
    {
        if (ShouldDrawRematchPokeballIcon(index))
            PrintPanelText(windowId, PANEL_REMATCH_Y, UI_KIT_GLOW, sText_Rematch);
        PrintPanelText(windowId, PANEL_BATTLES_Y, UI_KIT_BAND_DIM, sText_TotalBattles);
        ConvertIntToDecimalStringN(text, min(GetGameStat(GAME_STAT_TRAINER_BATTLES), 99999), STR_CONV_MODE_LEFT_ALIGN, 5);
        PrintPanelText(windowId, PANEL_BATTLES_Y + 13, UI_KIT_WHITE, text);
    }
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static bool32 IsDma3ManagerBusyWithBgCopy1(struct Pokenav_MatchCallGfx *gfx)
{
    return IsDma3ManagerBusyWithBgCopy();
}

static void LoadCallWindowAndFade(struct Pokenav_MatchCallGfx *gfx)
{
    gfx->msgBoxWindowId = AddWindow(&sCallMsgBoxWindowTemplate);
    LoadMatchCallWindowGfx(gfx->msgBoxWindowId, MESSAGE_FRAME_TILE, PAL_MESSAGE);
    Pokenav_BlendToBlack();
}

static void DrawMessageBox(struct Pokenav_MatchCallGfx *gfx)
{
    DrawMatchCallTextBoxBorder(gfx->msgBoxWindowId, MESSAGE_FRAME_TILE, PAL_MESSAGE);
    FillWindowPixelBuffer(gfx->msgBoxWindowId, PIXEL_FILL(1));
    PutWindowTilemap(gfx->msgBoxWindowId);
    CopyWindowToVram(gfx->msgBoxWindowId, COPYWIN_FULL);
}

static void DrawMsgBoxForMatchCallMsg(struct Pokenav_MatchCallGfx *gfx)
{
    DrawMessageBox(gfx);
    PlaceSpinningPokenavSprite(MESSAGE_ICON_X, MESSAGE_ICON_Y, FALSE);
}

static void DrawMsgBoxForCloseByMsg(struct Pokenav_MatchCallGfx *gfx)
{
    DrawMessageBox(gfx);
}

static bool32 IsDma3ManagerBusyWithBgCopy2(struct Pokenav_MatchCallGfx *gfx)
{
    return IsDma3ManagerBusyWithBgCopy();
}

static void PrintCallingDots(struct Pokenav_MatchCallGfx *gfx)
{
    AddTextPrinterParameterized(gfx->msgBoxWindowId, FONT_NORMAL, sText_CallingDots, MATCH_CALL_TEXT_X, 1, 1, NULL);
}

static bool32 WaitForCallingDotsText(struct Pokenav_MatchCallGfx *gfx)
{
    RunTextPrinters();
    return IsTextPrinterActiveOnWindow(gfx->msgBoxWindowId);
}

static void PrintTrainerIsCloseBy(struct Pokenav_MatchCallGfx *gfx)
{
    AddTextPrinterParameterized(gfx->msgBoxWindowId, FONT_NORMAL, gText_TrainerCloseBy, 8, 1, 1, NULL);
}

static bool32 WaitForTrainerIsCloseByText(struct Pokenav_MatchCallGfx *gfx)
{
    RunTextPrinters();
    return IsTextPrinterActiveOnWindow(gfx->msgBoxWindowId);
}

static void PrintMatchCallMessage(struct Pokenav_MatchCallGfx *gfx)
{
    int index = PokenavList_GetSelectedIndex();
    const u8 *str = GetMatchCallMessageText(index, &gfx->newRematchRequest);
    u8 speed = GetPlayerTextSpeedDelay();
    AddTextPrinterParameterized(gfx->msgBoxWindowId, FONT_NORMAL, str, MATCH_CALL_TEXT_X, 1, speed, NULL);
}

static bool32 WaitForMatchCallMessageText(struct Pokenav_MatchCallGfx *gfx)
{
    if (JOY_HELD(A_BUTTON))
        gTextFlags.canABSpeedUpPrint = TRUE;
    else
        gTextFlags.canABSpeedUpPrint = FALSE;

    RunTextPrinters();
    return IsTextPrinterActiveOnWindow(gfx->msgBoxWindowId);
}

static void EraseCallMessageBox(struct Pokenav_MatchCallGfx *gfx)
{
    FillBgTilemapBufferRect_Palette0(1, 0, 0, 0, 32, 20);
    CopyBgTilemapBufferToVram(1);
    ShowContactPicture(gfx, 0); // the Pokégear may have been in its place
}

static bool32 WaitForCallMessageBoxErase(struct Pokenav_MatchCallGfx *gfx)
{
    return IsDma3ManagerBusyWithBgCopy();
}

static void AllocMatchCallSprites(void)
{
    u8 paletteNum;
    struct SpriteSheet spriteSheet;
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);

    // Load trainer pic gfx
    spriteSheet.data = gfx->trainerPicGfx;
    spriteSheet.size = sizeof(gfx->trainerPicGfx);
    spriteSheet.tag = GFXTAG_TRAINER_PIC;
    gfx->trainerPicGfxPtr = (u8 *)OBJ_VRAM0 + LoadSpriteSheet(&spriteSheet) * 0x20;
    paletteNum = AllocSpritePalette(PALTAG_TRAINER_PIC);
    gfx->trainerPicPalOffset = OBJ_PLTT_ID(paletteNum);
    gfx->trainerPicSprite = CreateTrainerPicSprite();
    gfx->trainerPicSprite->invisible = TRUE;
}

static void FreeMatchCallSprites(void)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);
    if (gfx->trainerPicSprite)
        DestroySprite(gfx->trainerPicSprite);

    FreeSpriteTilesByTag(GFXTAG_TRAINER_PIC);
    FreeSpritePaletteByTag(PALTAG_TRAINER_PIC);
}

static struct Sprite *CreateTrainerPicSprite(void)
{
    u8 spriteId = CreateSprite(&sTrainerPicSpriteTemplate, PIC_X, PIC_Y, 6);
    return &gSprites[spriteId];
}

// Who is chosen, on the ball of the panel: the picture they fight with, or the
// Pokégear for those who have none.
static void ShowContactPicture(struct Pokenav_MatchCallGfx *gfx, int delta)
{
    enum TrainerPicID trainerPic = GetMatchCallTrainerPic(PokenavList_GetSelectedIndex() + delta);

    gfx->trainerPicSprite->invisible = TRUE;
    gfx->trainerPicSprite->callback = SpriteCallbackDummy;
    if (trainerPic == TRAINER_PIC_COUNT)
    {
        PlaceSpinningPokenavSprite(PIC_X, PIC_Y, TRUE);
        return;
    }
    ShowSpinningPokenavSprite(FALSE);

    DecompressPicFromTable(&gTrainerSprites[trainerPic].frontPic, gfx->trainerPicGfx);
    memcpy(gfx->trainerPicPal, gTrainerSprites[trainerPic].palette.data, sizeof(gfx->trainerPicPal));
    gfx->trainerPicSprite->data[7] = RequestDma3Copy(gfx->trainerPicGfx, gfx->trainerPicGfxPtr, sizeof(gfx->trainerPicGfx), 1);
    gfx->trainerPicSprite->callback = SpriteCB_ShowTrainerPic;
}

static bool32 WaitForTrainerPic(struct Pokenav_MatchCallGfx *gfx)
{
    return gfx->trainerPicSprite->callback != SpriteCallbackDummy;
}

// Picture and colors change in the same frame, with the tiles already there.
static void SpriteCB_ShowTrainerPic(struct Sprite *sprite)
{
    struct Pokenav_MatchCallGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MATCH_CALL_OPEN);

    if (CheckForSpaceForDma3Request(sprite->data[7]) == -1)
        return;
    CopyPaletteIntoBufferUnfaded(gfx->trainerPicPal, gfx->trainerPicPalOffset, sizeof(gfx->trainerPicPal));
    if (!gPaletteFade.active)
        LoadPalette(gfx->trainerPicPal, gfx->trainerPicPalOffset, sizeof(gfx->trainerPicPal));
    sprite->invisible = FALSE;
    sprite->callback = SpriteCallbackDummy;
}
