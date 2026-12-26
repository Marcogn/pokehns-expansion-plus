#include "global.h"
#include "malloc.h"
#include "decompress.h"
#include "bg.h"
#include "palette.h"
#include "gpu_regs.h"
#include "menu.h"
#include "window.h"
#include "pokenav.h"
#include "graphics.h"
#include "sound.h"
#include "window.h"
#include "strings.h"
#include "constants/songs.h"
#include "constants/rgb.h"
#include "event_data.h"
#include "ui_kit.h"

#define GFXTAG_OPTIONS  3
#define PALTAG_OPTIONS  4

#define NUM_OPTION_SUBSPRITES 4

// An option is 128x16 pixels of four sprites, drawn twice: as it is and with
// the band under it. OPTION_X is the center of the first one, with the last
// at the right edge of the screen; every row is 2 pixels further left, as the
// edge of the panel and the band's own end.
#define OPTION_WIDTH        128
#define OPTION_HEIGHT       16
#define OPTION_TILES        (OPTION_WIDTH / 8 * OPTION_HEIGHT / 8)
#define OPTION_GFX_SIZE     (OPTION_TILES * TILE_SIZE_4BPP)
#define OPTION_TEXT_X       20
#define OPTION_SELECTED_X   (DISPLAY_WIDTH - OPTION_WIDTH + 16 + 10)
#define OPTION_DEFAULT_X    (OPTION_SELECTED_X + 6)
#define OPTION_ROW_SHIFT    2
#define OPTION_EXIT_X       (DISPLAY_WIDTH + 16)

// Under the header the panel with the Pokégear, down to the description.
#define PANEL_TOP           UI_KIT_HEADER_HEIGHT
#define PANEL_HEIGHT        104
#define PANEL_WIDTH         104 // at the top; one pixel less every PANEL_SLOPE rows
#define PANEL_SLOPE         8
#define BALL_X              48
#define BALL_Y              48
#define BALL_RADIUS         36
#define DESC_TEXT_Y         3
#define DESC_HINTS_Y        26

struct Pokenav_MenuGfx
{
    bool32 (*isTaskActiveCB)(void);
    u32 loopedTaskId;
    u16 optionDescWindowId;
    u16 panelWindowId;
    u16 scratchWindowId; // never on screen: the options are drawn in it
    u8 cursorPos;
    u8 numIconsBlending;
    bool8 pokenavAlreadyOpen;
    bool32 iconVisible[MAX_POKENAV_MENUITEMS];
    struct Sprite *iconSprites[MAX_POKENAV_MENUITEMS][NUM_OPTION_SUBSPRITES];
    u8 bg1TilemapBuffer[BG_SCREEN_SIZE];
    u8 bg2TilemapBuffer[BG_SCREEN_SIZE];
};

static struct Pokenav_MenuGfx * OpenPokenavMenu(void);
static bool32 GetCurrentLoopedTaskActive(void);
static u32 LoopedTask_OpenMenu(s32);
static u32 LoopedTask_MoveMenuCursor(s32);
static u32 LoopedTask_OpenConditionMenu(s32);
static u32 LoopedTask_ReturnToMainMenu(s32);
static u32 LoopedTask_OpenConditionSearchMenu(s32);
static u32 LoopedTask_ReturnToConditionMenu(s32);
static u32 LoopedTask_SelectRibbonsNoWinners(s32);
static u32 LoopedTask_ReShowDescription(s32);
static u32 LoopedTask_OpenPokenavFeature(s32);
static void LoadPokenavOptionGfx(void);
static void FreeAndDestroyMainMenuSprites(void);
static void CreateMenuOptionSprites(void);
static void DestroyMenuOptionSprites(void);
static void DrawCurrentMenuOptionLabels(void);
static void DrawOptionLabel(u32, const u8 *);
static void UpdateOptionTiles(u32, bool32);
static void DrawMenuHeader(void);
static void StartOptionAnimations_Enter(void);
static void StartOptionAnimations_CursorMoved(void);
static void StartOptionAnimations_Exit(void);
static void StartOptionSlide(struct Sprite **, s32, s32, s32);
static void StartOptionZoom(struct Sprite **);
static bool32 AreMenuOptionSpritesMoving(void);
static void SetOptionInvisibility(struct Sprite **, bool32);
static void SpriteCB_OptionSlide(struct Sprite *);
static void SpriteCB_OptionZoom(struct Sprite *);
static void Task_OptionBlend(u8);
static void AddMenuWindows(void);
static void PrintDescription(const u8 *);
static void PrintCurrentOptionDescription(void);
static void PrintNoRibbonWinners(void);
static bool32 IsDma3ManagerBusyWithBgCopy_(void);
static void ResetBldCnt(void);

static const u8 gText_NoRibbonWinners[] = _("There are no RIBBON winners.");

static const struct BgTemplate sPokenavMainMenuBgTemplates[] = {
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 15,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0x000
    }, {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 23,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0x000
    }
};

static const LoopedTask sMenuHandlerLoopTaskFuncs[] =
{
    [POKENAV_MENU_FUNC_NONE]                  = NULL,
    [POKENAV_MENU_FUNC_MOVE_CURSOR]           = LoopedTask_MoveMenuCursor,
    [POKENAV_MENU_FUNC_OPEN_CONDITION]        = LoopedTask_OpenConditionMenu,
    [POKENAV_MENU_FUNC_RETURN_TO_MAIN]        = LoopedTask_ReturnToMainMenu,
    [POKENAV_MENU_FUNC_OPEN_CONDITION_SEARCH] = LoopedTask_OpenConditionSearchMenu,
    [POKENAV_MENU_FUNC_RETURN_TO_CONDITION]   = LoopedTask_ReturnToConditionMenu,
    [POKENAV_MENU_FUNC_NO_RIBBON_WINNERS]     = LoopedTask_SelectRibbonsNoWinners,
    [POKENAV_MENU_FUNC_RESHOW_DESCRIPTION]    = LoopedTask_ReShowDescription,
    [POKENAV_MENU_FUNC_OPEN_FEATURE]          = LoopedTask_OpenPokenavFeature
};

static const u8 sText_Pokegear[] = _("Pokégear");

const u8 *const gPokenavMenuItemNames[] =
{
    [POKENAV_MENUITEM_MAP]                     = COMPOUND_STRING("Map"),
    [POKENAV_MENUITEM_CONDITION]               = COMPOUND_STRING("Condition"),
    [POKENAV_MENUITEM_MATCH_CALL]              = COMPOUND_STRING("Call"),
    [POKENAV_MENUITEM_RIBBONS]                 = COMPOUND_STRING("Ribbons"),
#if IS_HNS
    [POKENAV_MENUITEM_RADIO]                   = COMPOUND_STRING("Radio"),
#endif
    [POKENAV_MENUITEM_SWITCH_OFF]              = COMPOUND_STRING("Switch off"),
    [POKENAV_MENUITEM_CONDITION_CANCEL]        = COMPOUND_STRING("Cancel"),
    [POKENAV_MENUITEM_CONDITION_PARTY]         = COMPOUND_STRING("Party"),
    [POKENAV_MENUITEM_CONDITION_SEARCH]        = COMPOUND_STRING("Search"),
    [POKENAV_MENUITEM_CONDITION_SEARCH_COOL]   = COMPOUND_STRING("Cool"),
    [POKENAV_MENUITEM_CONDITION_SEARCH_BEAUTY] = COMPOUND_STRING("Beauty"),
    [POKENAV_MENUITEM_CONDITION_SEARCH_CUTE]   = COMPOUND_STRING("Cute"),
    [POKENAV_MENUITEM_CONDITION_SEARCH_SMART]  = COMPOUND_STRING("Smart"),
    [POKENAV_MENUITEM_CONDITION_SEARCH_TOUGH]  = COMPOUND_STRING("Tough"),
    [POKENAV_MENUITEM_CONDITION_SEARCH_CANCEL] = COMPOUND_STRING("Cancel"),
};

static const struct WindowTemplate sOptionDescWindowTemplate =
{
    .bg = 1,
    .tilemapLeft = 0,
    .tilemapTop = 15,
    .width = 30,
    .height = 5,
    .paletteNum = 1,
    .baseBlock = 1
};

static const struct WindowTemplate sPanelWindowTemplate =
{
    .bg = 2,
    .tilemapLeft = 0,
    .tilemapTop = PANEL_TOP / 8,
    .width = 14,
    .height = PANEL_HEIGHT / 8,
    .paletteNum = 1,
    .baseBlock = 1
};

static const struct WindowTemplate sScratchWindowTemplate =
{
    .bg = 1,
    .width = OPTION_WIDTH / 8,
    .height = OPTION_HEIGHT / 8,
};

#if IS_HNS
static const u8 *const sHnSMapPageDescriptionJohto = COMPOUND_STRING("Check the map of the JOHTO region");
static const u8 *const sHnSMapPageDescriptionJohtoKanto = COMPOUND_STRING("Check the combined region map");
#endif

static const u8 *const sPokenavMenuItemDescriptions[] =
{
    [POKENAV_MENUITEM_MAP]                     = COMPOUND_STRING("Check the map of the HOENN region"),
    [POKENAV_MENUITEM_CONDITION]               = COMPOUND_STRING("Check POKéMON in detail."),
    [POKENAV_MENUITEM_MATCH_CALL]              = COMPOUND_STRING("Call a registered TRAINER."),
    [POKENAV_MENUITEM_RIBBONS]                 = COMPOUND_STRING("Check obtained RIBBONS."),
#if IS_HNS
    [POKENAV_MENUITEM_RADIO]                   = COMPOUND_STRING("Listen to the radio."),
    [POKENAV_MENUITEM_SWITCH_OFF]              = COMPOUND_STRING("Put away the POKéGEAR."),
    [POKENAV_MENUITEM_CONDITION_CANCEL]        = COMPOUND_STRING("Return to the POKéGEAR menu."),
#else
    [POKENAV_MENUITEM_SWITCH_OFF]              = COMPOUND_STRING("Put away the POKéNAV."),
    [POKENAV_MENUITEM_CONDITION_CANCEL]        = COMPOUND_STRING("Return to the POKéNAV menu."),
#endif
    [POKENAV_MENUITEM_CONDITION_PARTY]         = COMPOUND_STRING("Check party POKéMON in detail."),
    [POKENAV_MENUITEM_CONDITION_SEARCH]        = COMPOUND_STRING("Check all POKéMON in detail."),
    [POKENAV_MENUITEM_CONDITION_SEARCH_COOL]   = COMPOUND_STRING("Find cool POKéMON."),
    [POKENAV_MENUITEM_CONDITION_SEARCH_BEAUTY] = COMPOUND_STRING("Find beautiful POKéMON."),
    [POKENAV_MENUITEM_CONDITION_SEARCH_CUTE]   = COMPOUND_STRING("Find cute POKéMON."),
    [POKENAV_MENUITEM_CONDITION_SEARCH_SMART]  = COMPOUND_STRING("Find smart POKéMON."),
    [POKENAV_MENUITEM_CONDITION_SEARCH_TOUGH]  = COMPOUND_STRING("Find tough POKéMON."),
    [POKENAV_MENUITEM_CONDITION_SEARCH_CANCEL] = COMPOUND_STRING("Return to the CONDITION menu.")
};

static const struct OamData sOamData_MenuOption =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x16),
    .x = 0,
    .size = SPRITE_SIZE(32x16),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
};

static const union AffineAnimCmd sAffineAnim_MenuOption_Normal[] =
{
    AFFINEANIMCMD_FRAME(0x100, 0x100, 0, 0),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd sAffineAnim_MenuOption_Zoom[] =
{
    AFFINEANIMCMD_FRAME(0x100, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0x10, 0x10, 0, 0x12),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sAffineAnims_MenuOption[] =
{
    sAffineAnim_MenuOption_Normal,
    sAffineAnim_MenuOption_Zoom
};

static const struct SpriteTemplate sMenuOptionSpriteTemplate =
{
    .tileTag = GFXTAG_OPTIONS,
    .paletteTag = PALTAG_OPTIONS,
    .oam = &sOamData_MenuOption,
    .affineAnims = sAffineAnims_MenuOption,
};

bool32 OpenPokenavMenuInitial(void)
{
    struct Pokenav_MenuGfx *gfx = OpenPokenavMenu();

    if (gfx == NULL)
        return FALSE;

    gfx->pokenavAlreadyOpen = FALSE;
    return TRUE;
}

bool32 OpenPokenavMenuNotInitial(void)
{
    struct Pokenav_MenuGfx *gfx = OpenPokenavMenu();

    if (gfx == NULL)
        return FALSE;

    gfx->pokenavAlreadyOpen = TRUE;
    return TRUE;
}

static struct Pokenav_MenuGfx * OpenPokenavMenu(void)
{
    struct Pokenav_MenuGfx *gfx = AllocSubstruct(POKENAV_SUBSTRUCT_MENU_GFX, sizeof(struct Pokenav_MenuGfx));

    if (gfx != NULL)
    {
        gfx->numIconsBlending = 0;
        gfx->loopedTaskId = CreateLoopedTask(LoopedTask_OpenMenu, 1);
        gfx->isTaskActiveCB = GetCurrentLoopedTaskActive;
    }

    return gfx;
}

void CreateMenuHandlerLoopedTask(s32 ltIdx)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    gfx->loopedTaskId = CreateLoopedTask(sMenuHandlerLoopTaskFuncs[ltIdx], 1);
    gfx->isTaskActiveCB = GetCurrentLoopedTaskActive;
}

bool32 IsMenuHandlerLoopedTaskActive(void)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    return gfx->isTaskActiveCB();
}

void FreeMenuHandlerSubstruct2(void)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    RemoveWindow(gfx->optionDescWindowId);
    RemoveWindow(gfx->panelWindowId);
    RemoveWindow(gfx->scratchWindowId);
    FreeAndDestroyMainMenuSprites();
    ResetBldCnt();
    FreePokenavSubstruct(POKENAV_SUBSTRUCT_MENU_GFX);
}

static bool32 GetCurrentLoopedTaskActive(void)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    return IsLoopedTaskActive(gfx->loopedTaskId);
}

static u32 LoopedTask_OpenMenu(s32 state)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    switch (state)
    {
    case 0:
        InitBgTemplates(sPokenavMainMenuBgTemplates, ARRAY_COUNT(sPokenavMainMenuBgTemplates));
        HideBg(3); // a feature's; here the backdrop is the page
        BgDmaFill(1, 0, 0, 1);
        BgDmaFill(2, 0, 0, 1);
        SetBgTilemapBuffer(1, gfx->bg1TilemapBuffer);
        SetBgTilemapBuffer(2, gfx->bg2TilemapBuffer);
        FillBgTilemapBufferRect_Palette0(1, 0, 0, 0, 32, 32);
        FillBgTilemapBufferRect_Palette0(2, 0, 0, 0, 32, 32);
        Pokenav_LoadKitPalette(1);
        SetLeftHeaderSpritesInvisibility();
        ChangeBgX(1, 0, BG_COORD_SET);
        ChangeBgY(1, 0, BG_COORD_SET);
        ChangeBgX(2, 0, BG_COORD_SET);
        ChangeBgY(2, 0, BG_COORD_SET);
        return LT_INC_AND_PAUSE;
    case 1:
        AddMenuWindows();
        LoadPokenavOptionGfx();
        PrintCurrentOptionDescription();
        CreateMenuOptionSprites();
        DrawCurrentMenuOptionLabels();
        DrawMenuHeader();
        ShowSpinningPokenavSprite(TRUE);
        return LT_INC_AND_PAUSE;
    case 2:
        if (IsDma3ManagerBusyWithBgCopy_())
            return LT_PAUSE;
        return LT_INC_AND_CONTINUE;
    case 3:
        ShowBg(1);
        ShowBg(2);
        if (gfx->pokenavAlreadyOpen)
        {
            PokenavFadeScreen(POKENAV_FADE_FROM_BLACK);
        }
        else
        {
            PlaySE(SE_POKENAV_ON);
            PokenavFadeScreen(POKENAV_FADE_FROM_BLACK_ALL);
        }
        return LT_INC_AND_PAUSE;
    case 4:
        if (IsPaletteFadeActive())
            return LT_PAUSE;
        StartOptionAnimations_Enter();
        return LT_INC_AND_CONTINUE;
    case 5:
        if (AreMenuOptionSpritesMoving())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 LoopedTask_MoveMenuCursor(s32 state)
{
    switch (state)
    {
    case 0:
        StartOptionAnimations_CursorMoved();
        PrintCurrentOptionDescription();
        PlaySE(SE_SELECT);
        return LT_INC_AND_PAUSE;
    case 1:
        if (AreMenuOptionSpritesMoving())
            return LT_PAUSE;
        if (IsDma3ManagerBusyWithBgCopy_())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 LoopedTask_OpenConditionMenu(s32 state)
{
    switch (state)
    {
    case 0:
        ResetBldCnt();
        StartOptionAnimations_Exit();
        PlaySE(SE_SELECT);
        return LT_INC_AND_PAUSE;
    case 1:
        if (AreMenuOptionSpritesMoving())
            return LT_PAUSE;
        DrawCurrentMenuOptionLabels();
        return LT_INC_AND_PAUSE;
    case 2:
        StartOptionAnimations_Enter();
        DrawMenuHeader();
        PrintCurrentOptionDescription();
        return LT_INC_AND_PAUSE;
    case 3:
        if (AreMenuOptionSpritesMoving())
            return LT_PAUSE;
        if (IsDma3ManagerBusyWithBgCopy_())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 LoopedTask_ReturnToMainMenu(s32 state)
{
    switch (state)
    {
    case 0:
        ResetBldCnt();
        StartOptionAnimations_Exit();
        return LT_INC_AND_PAUSE;
    case 1:
        if (AreMenuOptionSpritesMoving())
            return LT_PAUSE;
        DrawCurrentMenuOptionLabels();
        return LT_INC_AND_PAUSE;
    case 2:
        StartOptionAnimations_Enter();
        DrawMenuHeader();
        PrintCurrentOptionDescription();
        return LT_INC_AND_PAUSE;
    case 3:
        if (AreMenuOptionSpritesMoving())
            return LT_PAUSE;
        if (IsDma3ManagerBusyWithBgCopy_())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 LoopedTask_OpenConditionSearchMenu(s32 state)
{
    switch (state)
    {
    case 0:
        ResetBldCnt();
        StartOptionAnimations_Exit();
        PlaySE(SE_SELECT);
        return LT_INC_AND_PAUSE;
    case 1:
        if (AreMenuOptionSpritesMoving())
            return LT_PAUSE;
        DrawCurrentMenuOptionLabels();
        return LT_INC_AND_PAUSE;
    case 2:
        StartOptionAnimations_Enter();
        DrawMenuHeader();
        PrintCurrentOptionDescription();
        return LT_INC_AND_PAUSE;
    case 3:
        if (AreMenuOptionSpritesMoving())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 LoopedTask_ReturnToConditionMenu(s32 state)
{
    switch (state)
    {
    case 0:
        ResetBldCnt();
        StartOptionAnimations_Exit();
        return LT_INC_AND_PAUSE;
    case 1:
        if (AreMenuOptionSpritesMoving())
            return LT_PAUSE;
        DrawCurrentMenuOptionLabels();
        return LT_INC_AND_PAUSE;
    case 2:
        StartOptionAnimations_Enter();
        DrawMenuHeader();
        PrintCurrentOptionDescription();
        return LT_INC_AND_PAUSE;
    case 3:
        if (AreMenuOptionSpritesMoving())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

static u32 LoopedTask_SelectRibbonsNoWinners(s32 state)
{
    switch (state)
    {
    case 0:
        PlaySE(SE_FAILURE);
        PrintNoRibbonWinners();
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

// For redisplaying the Ribbons description to replace the No Ribbon Winners message
static u32 LoopedTask_ReShowDescription(s32 state)
{
    switch (state)
    {
    case 0:
        PlaySE(SE_SELECT);
        PrintCurrentOptionDescription();
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;
        break;
    }
    return LT_FINISH;
}

// For selecting a feature option from a menu, e.g. the Map, Match Call, Beauty search, etc.
static u32 LoopedTask_OpenPokenavFeature(s32 state)
{
    switch (state)
    {
    case 0:
        PrintHelpBarText(GetHelpBarTextId());
        return LT_INC_AND_PAUSE;
    case 1:
        if (WaitForHelpBar())
            return LT_PAUSE;
        SlideMenuHeaderUp();
        ResetBldCnt();
        StartOptionAnimations_Exit();
        PlaySE(SE_SELECT);
        return LT_INC_AND_PAUSE;
    case 2:
        if (AreMenuOptionSpritesMoving())
            return LT_PAUSE;
        PokenavFadeScreen(POKENAV_FADE_TO_BLACK);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsPaletteFadeActive())
            return LT_PAUSE;
        ShowSpinningPokenavSprite(FALSE);
        break;
    }
    return LT_FINISH;
}

static void LoadPokenavOptionGfx(void)
{
    u16 palette[UI_KIT_COLOR_COUNT];
    struct SpritePalette spritePalettes[] = {{palette, PALTAG_OPTIONS}, {}};
    u32 size = MAX_POKENAV_MENUITEMS * 2 * OPTION_GFX_SIZE;
    struct SpriteSheet sheet = {AllocZeroed(size), size, GFXTAG_OPTIONS};

    LoadSpriteSheet(&sheet);
    Free((void *)sheet.data);
    UiKit_GetPalette(palette);
    Pokenav_AllocAndLoadPalettes(spritePalettes);
}

static void FreeAndDestroyMainMenuSprites(void)
{
    FreeSpriteTilesByTag(GFXTAG_OPTIONS);
    FreeSpritePaletteByTag(PALTAG_OPTIONS);
    DestroyMenuOptionSprites();
}

static void CreateMenuOptionSprites(void)
{
    s32 i, j;
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    for (i = 0; i < MAX_POKENAV_MENUITEMS; i++)
    {
        for (j = 0; j < NUM_OPTION_SUBSPRITES; j++)
        {
            u8 spriteId = CreateSprite(&sMenuOptionSpriteTemplate, OPTION_EXIT_X, 0, 3);
            gfx->iconSprites[i][j] = &gSprites[spriteId];
            gSprites[spriteId].x2 = 32 * j;
        }
    }
}

static void DestroyMenuOptionSprites(void)
{
    s32 i, j;
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    for (i = 0; i < MAX_POKENAV_MENUITEMS; i++)
    {
        for (j = 0; j < NUM_OPTION_SUBSPRITES; j++)
        {
            FreeSpriteOamMatrix(gfx->iconSprites[i][j]);
            DestroySprite(gfx->iconSprites[i][j]);
        }
    }
}

static s32 GetOptionX(u32 row, bool32 selected)
{
    return (selected ? OPTION_SELECTED_X : OPTION_DEFAULT_X) - (s32)row * OPTION_ROW_SHIFT;
}

static void DrawCurrentMenuOptionLabels(void)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    u32 count = GetPokenavMenuItemCount();
    s32 y = PANEL_TOP + (PANEL_HEIGHT - (s32)count * OPTION_HEIGHT) / 2 + OPTION_HEIGHT / 2;

    for (u32 i = 0; i < MAX_POKENAV_MENUITEMS; i++)
    {
        gfx->iconVisible[i] = i < count;
        SetOptionInvisibility(gfx->iconSprites[i], TRUE);
        if (i >= count)
            continue;
        DrawOptionLabel(i, gPokenavMenuItemNames[GetPokenavMenuItemId(i)]);
        UpdateOptionTiles(i, i == (u32)GetPokenavCursorPos());
        for (u32 j = 0; j < NUM_OPTION_SUBSPRITES; j++)
        {
            gfx->iconSprites[i][j]->y = y + (s32)i * OPTION_HEIGHT;
            gfx->iconSprites[i][j]->x = GetOptionX(i, FALSE);
            gfx->iconSprites[i][j]->x2 = 32 * j;
        }
    }
}

// The two looks of an option, each as four 32x16 sprites.
static void DrawOptionLabel(u32 row, const u8 *name)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    u32 windowId = gfx->scratchWindowId;
    const u8 *tiles = (const u8 *)GetWindowAttribute(windowId, WINDOW_TILE_DATA);
    u8 *dest = (u8 *)OBJ_VRAM0 + (GetSpriteTileStartByTag(GFXTAG_OPTIONS) + row * 2 * OPTION_TILES) * TILE_SIZE_4BPP;
    const u32 spriteRow = 32 / 8 * TILE_SIZE_4BPP;

    for (u32 selected = FALSE; selected <= TRUE; selected++)
    {
        FillWindowPixelBuffer(windowId, PIXEL_FILL(UI_KIT_PAGE));
        if (selected)
            UiKit_DrawBand(windowId, 8, 1, OPTION_WIDTH + 8, OPTION_HEIGHT - 2);
        UiKit_Print(windowId, FONT_NORMAL, OPTION_TEXT_X, 0, selected ? UI_KIT_WHITE : UI_KIT_TEXT, selected ? UI_KIT_GREY : UI_KIT_SHADOW, name);
        for (u32 i = 0; i < NUM_OPTION_SUBSPRITES; i++)
        {
            for (u32 y = 0; y < OPTION_HEIGHT / 8; y++)
            {
                CpuCopy32(tiles + (y * NUM_OPTION_SUBSPRITES + i) * spriteRow, dest, spriteRow);
                dest += spriteRow;
            }
        }
    }
}

static void UpdateOptionTiles(u32 row, bool32 selected)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    u32 tile = GetSpriteTileStartByTag(GFXTAG_OPTIONS) + (row * 2 + (selected ? 1 : 0)) * OPTION_TILES;

    for (u32 i = 0; i < NUM_OPTION_SUBSPRITES; i++)
        gfx->iconSprites[row][i]->oam.tileNum = tile + i * OPTION_TILES / NUM_OPTION_SUBSPRITES;
}

static void DrawMenuHeader(void)
{
    switch (GetPokenavMenuType())
    {
    case POKENAV_MENU_TYPE_CONDITION:
        Pokenav_DrawMenuHeader(gPokenavMenuItemNames[POKENAV_MENUITEM_CONDITION]);
        break;
    case POKENAV_MENU_TYPE_CONDITION_SEARCH:
        Pokenav_DrawMenuHeader(gPokenavMenuItemNames[POKENAV_MENUITEM_CONDITION_SEARCH]);
        break;
    default:
        Pokenav_DrawMenuHeader(sText_Pokegear);
        break;
    }
}

static void StartOptionAnimations_Enter(void)
{
    s32 i;
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    s32 cursorPos = GetPokenavCursorPos();
    s32 iconCount = 0;
    s32 x;

    for (i = 0; i < MAX_POKENAV_MENUITEMS; i++)
    {
        if (gfx->iconVisible[i])
        {
            if (iconCount++ == cursorPos)
            {
                x = GetOptionX(i, TRUE);
                gfx->cursorPos = i;
            }
            else
            {
                // Not selected, set default position
                x = GetOptionX(i, FALSE);
            }

            // Slide new options in
            StartOptionSlide(gfx->iconSprites[i], OPTION_EXIT_X, x, 12);
            SetOptionInvisibility(gfx->iconSprites[i], FALSE);
        }
        else
        {
            SetOptionInvisibility(gfx->iconSprites[i], TRUE);
        }
    }
}

static void StartOptionAnimations_CursorMoved(void)
{
    s32 i;
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    s32 prevPos = GetPokenavCursorPos();
    s32 newPos;

    // Get the index of the next visible option
    for (i = 0, newPos = 0; i < MAX_POKENAV_MENUITEMS; i++)
    {
        if (gfx->iconVisible[i])
        {
            if (newPos == prevPos)
            {
                newPos = i;
                break;
            }
            newPos++;
        }
    }

    // The selected option slides out a bit and the previously
    // selected option slides back to its original position.
    UpdateOptionTiles(gfx->cursorPos, FALSE);
    UpdateOptionTiles(newPos, TRUE);
    StartOptionSlide(gfx->iconSprites[gfx->cursorPos], GetOptionX(gfx->cursorPos, TRUE), GetOptionX(gfx->cursorPos, FALSE), 4);
    StartOptionSlide(gfx->iconSprites[newPos], GetOptionX(newPos, FALSE), GetOptionX(newPos, TRUE), 4);
    gfx->cursorPos = newPos;
}

static void StartOptionAnimations_Exit(void)
{
    s32 i;
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    for (i = 0; i < MAX_POKENAV_MENUITEMS; i++)
    {
        if (gfx->iconVisible[i])
        {
            // Unselected options slide out,
            // selected option zooms in
            if (gfx->cursorPos != i)
                StartOptionSlide(gfx->iconSprites[i], GetOptionX(i, FALSE), OPTION_EXIT_X, 8);
            else
                StartOptionZoom(gfx->iconSprites[i]);
        }
    }
}

static bool32 AreMenuOptionSpritesMoving(void)
{
    s32 i;
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);

    for (i = 0; i < MAX_POKENAV_MENUITEMS; i++)
    {
        if (gfx->iconSprites[i][0]->callback != SpriteCallbackDummy)
            return TRUE;
    }

    if (gfx->numIconsBlending != 0)
        return TRUE;

    return FALSE;
}

#define sSlideTime  data[0]
#define sSlideAccel data[1]
#define sSlideSpeed data[2]
#define sSlideEndX  data[7]

static void StartOptionSlide(struct Sprite **sprites, s32 startX, s32 endX, s32 time)
{
    s32 i;

    for (i = 0; i < NUM_OPTION_SUBSPRITES; i++)
    {
        (*sprites)->x = startX;
        (*sprites)->sSlideTime = time;
        (*sprites)->sSlideAccel = 16 * (endX - startX) / time;
        (*sprites)->sSlideSpeed = 16 * startX;
        (*sprites)->sSlideEndX = endX;
        (*sprites)->callback = SpriteCB_OptionSlide;
        sprites++;
    }
}

#define sZoomDelay       data[0]
#define sZoomSetAffine   data[1]
#define sZoomSpeed       data[2]
#define sZoomSubspriteId data[7]

#define tBlendDelay   data[0]
#define tBlendState   data[1]
#define tBlendTarget1 data[2]
#define tBlendTarget2 data[3]
#define tBlendCounter data[4]

// When an option is selected it zooms in and blends away as part
// of the transition to the next screen.
static void StartOptionZoom(struct Sprite **sprites)
{
    s32 i;
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    u8 taskId;

    for (i = 0; i < NUM_OPTION_SUBSPRITES; i++)
    {
        (*sprites)->oam.objMode = ST_OAM_OBJ_BLEND;
        (*sprites)->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        (*sprites)->callback = SpriteCB_OptionZoom;
        (*sprites)->sZoomDelay = 8;
        (*sprites)->sZoomSetAffine = FALSE;
        (*sprites)->sZoomSubspriteId = i;
        InitSpriteAffineAnim(sprites[0]);
        StartSpriteAffineAnim(sprites[0], 0);
        sprites++;
    }

    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(16, 0));
    taskId = CreateTask(Task_OptionBlend, 3);
    gTasks[taskId].tBlendDelay = 8;
    gfx->numIconsBlending++;
}

static void SetOptionInvisibility(struct Sprite **sprites, bool32 invisible)
{
    s32 i;

    for (i = 0; i < NUM_OPTION_SUBSPRITES; i++)
    {
        (*sprites)->invisible = invisible;
        sprites++;
    }
}

static void SpriteCB_OptionSlide(struct Sprite *sprite)
{
    sprite->sSlideTime--;
    if (sprite->sSlideTime != -1)
    {
        sprite->sSlideSpeed += sprite->sSlideAccel;
        sprite->x = sprite->sSlideSpeed >> 4;
    }
    else
    {
        sprite->x = sprite->sSlideEndX;
        sprite->callback = SpriteCallbackDummy;
    }
}

#undef sSlideTime
#undef sSlideAccel
#undef sSlideSpeed
#undef sSlideEndX

static void SpriteCB_OptionZoom(struct Sprite *sprite)
{
    s32 temp;
    s32 x;
    if (sprite->sZoomDelay == 0)
    {
        if (!sprite->sZoomSetAffine)
        {
            StartSpriteAffineAnim(sprite, 1);
            sprite->sZoomSetAffine++;
            sprite->sZoomSpeed = 0x100;
            sprite->x += sprite->x2;
            sprite->x2 = 0;
        }
        else
        {
            sprite->sZoomSpeed += 16;
            temp = sprite->sZoomSpeed;
            x = temp >> 3;
            x = (x - 32) / 2;

            // Each subsprite needs to zoom to a different degree/direction
            switch (sprite->sZoomSubspriteId)
            {
            case 0:
                sprite->x2 = -x * 3;
                break;
            case 1:
                sprite->x2 = -x;
                break;
            case 2:
                sprite->x2 = x;
                break;
            case 3:
                sprite->x2 = x * 3;
                break;
            }
            if (sprite->affineAnimEnded)
            {
                sprite->invisible = TRUE;
                FreeOamMatrix(sprite->oam.matrixNum);
                CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, ST_OAM_AFFINE_OFF);
                sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
                sprite->oam.objMode = ST_OAM_OBJ_NORMAL;
                sprite->callback = SpriteCallbackDummy;
            }
        }
    }
    else
    {
        sprite->sZoomDelay--;
    }
}

#undef sZoomDelay
#undef sZoomSetAffine
#undef sZoomSpeed
#undef sZoomSubspriteId

static void Task_OptionBlend(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (tBlendDelay == 0)
    {
        switch (tBlendState)
        {
        case 0:
            tBlendTarget1 = 16;
            tBlendTarget2 = 0;
            SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_EFFECT_NONE | BLDCNT_TGT2_ALL);
            SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(16, 0));
            tBlendState++;
            break;
        case 1:
            if (tBlendCounter & 1)
            {
                tBlendTarget1 -= 3;
                if (tBlendTarget1 < 0)
                    tBlendTarget1 = 0;
            }
            else
            {
                tBlendTarget2 += 3;
                if (tBlendTarget2 > 16)
                    tBlendTarget2 = 16;
            }
            SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(tBlendTarget1, tBlendTarget2));
            tBlendCounter++;
            if (tBlendCounter == 12)
            {
                ((struct Pokenav_MenuGfx *)GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX))->numIconsBlending--;
                SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(0, 16));
                DestroyTask(taskId);
            }
            break;
        }
    }
    else
    {
        tBlendDelay--;
    }
}

#undef tBlendDelay
#undef tBlendState
#undef tBlendTarget1
#undef tBlendTarget2
#undef tBlendCounter

static void AddMenuWindows(void)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    u32 windowId;

    gfx->scratchWindowId = AddWindow(&sScratchWindowTemplate);

    windowId = gfx->optionDescWindowId = AddWindow(&sOptionDescWindowTemplate);
    FillWindowPixelBuffer(windowId, PIXEL_FILL(UI_KIT_BASE));
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_MAP);

    windowId = gfx->panelWindowId = AddWindow(&sPanelWindowTemplate);
    FillWindowPixelBuffer(windowId, PIXEL_FILL(UI_KIT_PAGE));
    UiKit_FillLeanBy(windowId, 0, 0, PANEL_WIDTH, PANEL_HEIGHT - 1, UI_KIT_BASE, UI_KIT_LEAN_RIGHT, PANEL_SLOPE);
    UiKit_FillLeanBy(windowId, PANEL_WIDTH + 2, 0, PANEL_WIDTH + 5, PANEL_HEIGHT - 1, UI_KIT_BAND_LIT, UI_KIT_LEAN_BOTH, PANEL_SLOPE);
    UiKit_DrawBall(windowId, BALL_X, BALL_Y, BALL_RADIUS, TRUE, UI_KIT_TAB_LIGHT);
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

const u8 *GetPokenavMenuItemDescription(u32 menuItem)
{
#if IS_HNS
    if (menuItem == POKENAV_MENUITEM_MAP)
        return FlagGet(FLAG_VISITED_KANTO) ? sHnSMapPageDescriptionJohtoKanto : sHnSMapPageDescriptionJohto;
#endif
    return sPokenavMenuItemDescriptions[menuItem];
}

static void PrintCurrentOptionDescription(void)
{
    PrintDescription(GetPokenavMenuItemDescription(GetCurrentMenuItemId()));
}

// Printed when Ribbons is selected if no PC/party mons have ribbons
// Can occur by obtaining a mon with a ribbon and then releasing all ribbon winners
static void PrintNoRibbonWinners(void)
{
    PrintDescription(gText_NoRibbonWinners);
}

static void PrintDescription(const u8 *text)
{
    struct Pokenav_MenuGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_MENU_GFX);
    u32 windowId = gfx->optionDescWindowId;

    FillWindowPixelBuffer(windowId, PIXEL_FILL(UI_KIT_BASE));
    UiKit_Print(windowId, FONT_NORMAL, 8, DESC_TEXT_Y, UI_KIT_WHITE, UI_KIT_GREY, text);
    UiKit_DrawHints(windowId, DESC_HINTS_Y, COMPOUND_STRING("{A_BUTTON} Open  {B_BUTTON} Back"));
    CopyWindowToVram(windowId, COPYWIN_GFX);
}

static bool32 IsDma3ManagerBusyWithBgCopy_(void)
{
    return IsDma3ManagerBusyWithBgCopy();
}

static void ResetBldCnt(void)
{
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
}

void ResetBldCnt_(void)
{
    ResetBldCnt();
}
