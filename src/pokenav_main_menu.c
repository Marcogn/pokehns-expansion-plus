#include "global.h"
#include "pokenav.h"
#include "constants/songs.h"
#include "sound.h"
#include "constants/rgb.h"
#include "palette.h"
#include "bg.h"
#include "window.h"
#include "strings.h"
#include "graphics.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "menu.h"
#include "dma3.h"
#include "rtc.h"
#include "string_util.h"
#include "strip_start_menu.h"
#include "ui_kit.h"

// BG 0: the header in the first two rows and, below the screen, the bar with
// the buttons. A feature scrolls the BG by 32 pixels: the
// header leaves by the top and the bar takes the last two rows.
#define HEADER_WINDOW       0
#define HELP_BAR_WINDOW     1
#define HELP_BAR_HINTS_Y    2
#define SPINNING_POKENAV_X  48
#define SPINNING_POKENAV_Y  64
#define CLOCK_CHECK_FRAMES  60
#define SPINNING_POKENAV_DOUBLE 0x80 // inverse scale: twice as large on a ball

struct Pokenav_MainMenu
{
    void (*loopTask)(u32);
    u32 (*isLoopTaskActiveFunc)(void);
    u32 currentTaskId;
    const u8 *title;
    u8 clockMinute;
    u8 clockTimer;
    struct Sprite *spinningPokenav;
    ALIGNED(4) u8 tilemapBuffer[BG_SCREEN_SIZE];
};

static void CleanupPokenavMainMenuResources(void);
static void InitPokenavMainMenuResources(void);
static void SetSpinningPokenavSize(struct Sprite *, bool32);
static void InitBarWindows(void);
static u32 LoopedTask_SlideMenuHeaderUp(s32);
static u32 LoopedTask_SlideMenuHeaderDown(s32);
static void DrawHelpBar(u32);
static void SpriteCB_SpinningPokenav(struct Sprite *);
static u32 LoopedTask_InitPokenavMenu(s32);

#if IS_HNS
static const u16 sSpinningPokenav_Pal[] = INCBIN_U16("graphics/pokenav/hns/nav_icon.gbapal");
static const u32 sSpinningPokenav_Gfx[] = INCBIN_U32("graphics/pokenav/hns/nav_icon.4bpp.smol");
#else
static const u16 sSpinningPokenav_Pal[] = INCGFX_U16("graphics/pokenav/nav_icon.png", ".gbapal");
static const u32 sSpinningPokenav_Gfx[] = INCGFX_U32("graphics/pokenav/nav_icon.png", ".4bpp.smol");
#endif
static const u32 sBlueLightCopy[] = INCGFX_U32("graphics/pokenav/blue_light.png", ".4bpp.smol"); // Unused copy of sMatchCallBlueLightTiles

const struct BgTemplate gPokenavMainMenuBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 5,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0,
    }
};

static const struct WindowTemplate sBarWindowTemplates[] =
{
    [HEADER_WINDOW] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 2,
        .paletteNum = 0,
        .baseBlock = 1,
    },
    [HELP_BAR_WINDOW] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 22,
        .width = 30,
        .height = 2,
        .paletteNum = 0,
        .baseBlock = 61,
    },
    DUMMY_WIN_TEMPLATE
};

static const u8 *const sHelpBarTexts[HELPBAR_COUNT] =
{
    [HELPBAR_NONE]                  = COMPOUND_STRING(""),
#if IS_HNS
    [HELPBAR_MAP_ZOOMED_OUT]        = COMPOUND_STRING("{B_BUTTON} Back"),
    [HELPBAR_MAP_ZOOMED_IN]         = COMPOUND_STRING("{B_BUTTON} Back"),
    [HELPBAR_MAP_ZOOMED_OUT_CANFLY] = COMPOUND_STRING("{B_BUTTON} Back  {R_BUTTON} Fly"),
    [HELPBAR_MAP_ZOOMED_IN_CANFLY]  = COMPOUND_STRING("{B_BUTTON} Back  {R_BUTTON} Fly"),
#else
    [HELPBAR_MAP_ZOOMED_OUT]        = COMPOUND_STRING("{A_BUTTON} Zoom  {B_BUTTON} Back"),
    [HELPBAR_MAP_ZOOMED_IN]         = COMPOUND_STRING("{A_BUTTON} Full  {B_BUTTON} Back"),
    [HELPBAR_MAP_ZOOMED_OUT_CANFLY] = COMPOUND_STRING("{A_BUTTON} Zoom  {B_BUTTON} Back  {R_BUTTON} Fly"),
    [HELPBAR_MAP_ZOOMED_IN_CANFLY]  = COMPOUND_STRING("{A_BUTTON} Full  {B_BUTTON} Back  {R_BUTTON} Fly"),
#endif
    [HELPBAR_CONDITION_MON_LIST]    = COMPOUND_STRING("{A_BUTTON} Condition  {B_BUTTON} Back"),
    [HELPBAR_CONDITION_MON_STATUS]  = COMPOUND_STRING("{A_BUTTON} Markings  {B_BUTTON} Back"),
    [HELPBAR_CONDITION_MARKINGS]    = COMPOUND_STRING("{A_BUTTON} Select mark  {B_BUTTON} Back"),
    [HELPBAR_MC_TRAINER_LIST]       = COMPOUND_STRING("{A_BUTTON} Menu  {B_BUTTON} Back"),
    [HELPBAR_MC_CALL_MENU]          = COMPOUND_STRING("{A_BUTTON} OK  {B_BUTTON} Back"),
    [HELPBAR_MC_CHECK_PAGE]         = COMPOUND_STRING("{B_BUTTON} Back"),
    [HELPBAR_RIBBONS_MON_LIST]      = COMPOUND_STRING("{A_BUTTON} Ribbons  {B_BUTTON} Back"),
    [HELPBAR_RIBBONS_LIST]          = COMPOUND_STRING("{A_BUTTON} Check  {B_BUTTON} Back"),
    [HELPBAR_RIBBONS_CHECK]         = COMPOUND_STRING("{B_BUTTON} Back"),
    [HELPBAR_RADIO]                 = COMPOUND_STRING("{DPAD_LEFTRIGHT} Tune  {B_BUTTON} Back"),
};

static const struct CompressedSpriteSheet sSpinningPokenavSpriteSheet[] =
{
    {
        .data = sSpinningPokenav_Gfx,
        .size = 0x1000,
        .tag = 0,
    }
};

static const struct SpritePalette sSpinningNavgearPalettes[] =
{
    {
        .data = sSpinningPokenav_Pal,
        .tag = 0,
    },
    {}
};

static const struct OamData sSpinningPokenavSpriteOam =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
};

static const union AnimCmd sSpinningPokenavAnims[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(16, 8),
    ANIMCMD_FRAME(32, 8),
    ANIMCMD_FRAME(48, 8),
    ANIMCMD_FRAME(64, 8),
    ANIMCMD_FRAME(80, 8),
    ANIMCMD_FRAME(96, 8),
    ANIMCMD_FRAME(112, 8),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd *const sSpinningPokenavAnimTable[] =
{
    sSpinningPokenavAnims
};

static const struct SpriteTemplate sSpinningPokenavSpriteTemplate =
{
    .tileTag = 0,
    .paletteTag = 0,
    .oam = &sSpinningPokenavSpriteOam,
    .anims = sSpinningPokenavAnimTable,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_SpinningPokenav
};

bool32 InitPokenavMainMenu(void)
{
    struct Pokenav_MainMenu *menu;

    menu = AllocSubstruct(POKENAV_SUBSTRUCT_MAIN_MENU, sizeof(struct Pokenav_MainMenu));
    if (menu == NULL)
        return FALSE;

    ResetSpriteData();
    FreeAllSpritePalettes();
    menu->currentTaskId = CreateLoopedTask(LoopedTask_InitPokenavMenu, 1);
    return TRUE;
}

u32 PokenavMainMenuLoopedTaskIsActive(void)
{
    struct Pokenav_MainMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_MAIN_MENU);
    return IsLoopedTaskActive(menu->currentTaskId);
}

void ShutdownPokenav(void)
{
    PlaySE(SE_POKENAV_OFF);
    ResetBldCnt_();
    BeginNormalPaletteFade(PALETTES_ALL, -1, 0, 16, RGB_BLACK);
}

bool32 WaitForPokenavShutdownFade(void)
{
    if (!gPaletteFade.active)
    {
        FreeMenuHandlerSubstruct2();
        CleanupPokenavMainMenuResources();
        FreeAllWindowBuffers();
        return FALSE;
    }

    return TRUE;
}

static u32 LoopedTask_InitPokenavMenu(s32 state)
{
    struct Pokenav_MainMenu *menu;

    switch (state)
    {
    case 0:
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        FreeAllWindowBuffers();
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, gPokenavMainMenuBgTemplates, ARRAY_COUNT(gPokenavMainMenuBgTemplates));
        ResetBgPositions();
        ResetTempTileDataBuffers();
        return LT_INC_AND_CONTINUE;
    case 1:
        menu = GetSubstructPtr(POKENAV_SUBSTRUCT_MAIN_MENU);
        BgDmaFill(0, 0, 0, 1);
        SetBgTilemapBuffer(0, menu->tilemapBuffer);
        FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, 32, 32);
        Pokenav_LoadKitPalette(0); // its entry 0 is the page behind the menu and the calls
        CopyBgTilemapBufferToVram(0);
        return LT_INC_AND_PAUSE;
    case 2:
        if (FreeTempTileDataBuffersIfPossible())
            return LT_PAUSE;

        InitBarWindows();
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsDma3ManagerBusyWithBgCopy())
            return LT_PAUSE;

        InitPokenavMainMenuResources();
        ShowBg(0);
        return LT_FINISH;
    default:
        return LT_FINISH;
    }
}

void SetActiveMenuLoopTasks(void *createLoopTask, void *isLoopTaskActive) // Fix types later.
{
    struct Pokenav_MainMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_MAIN_MENU);
    menu->loopTask = createLoopTask;
    menu->isLoopTaskActiveFunc = isLoopTaskActive;
}

void RunMainMenuLoopedTask(u32 state)
{
    struct Pokenav_MainMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_MAIN_MENU);
    menu->loopTask(state);
}

u32 IsActiveMenuLoopTaskActive(void)
{
    struct Pokenav_MainMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_MAIN_MENU);
    return menu->isLoopTaskActiveFunc();
}

void SlideMenuHeaderUp(void)
{
    struct Pokenav_MainMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_MAIN_MENU);
    menu->currentTaskId = CreateLoopedTask(LoopedTask_SlideMenuHeaderUp, 4);
}

void SlideMenuHeaderDown(void)
{
    struct Pokenav_MainMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_MAIN_MENU);
    menu->currentTaskId = CreateLoopedTask(LoopedTask_SlideMenuHeaderDown, 4);
}

bool32 MainMenuLoopedTaskIsBusy(void)
{
    struct Pokenav_MainMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_MAIN_MENU);
    return IsLoopedTaskActive(menu->currentTaskId);
}

static u32 LoopedTask_SlideMenuHeaderUp(s32 state)
{
    switch (state)
    {
    default:
        return LT_FINISH;
    case 1:
        return LT_INC_AND_PAUSE;
    case 0:
        return LT_INC_AND_PAUSE;
    case 2:
        if (ChangeBgY(0, 384, BG_COORD_ADD) >= 0x2000u)
        {
            ChangeBgY(0, 0x2000, BG_COORD_SET);
            return LT_FINISH;
        }

        return LT_PAUSE;
    }
}

static u32 LoopedTask_SlideMenuHeaderDown(s32 state)
{
    if (ChangeBgY(0, 384, BG_COORD_SUB) <= 0)
    {
        ChangeBgY(0, 0, BG_COORD_SET);
        return LT_FINISH;
    }
    return LT_PAUSE;
}

void CopyPaletteIntoBufferUnfaded(const u16 *palette, u32 bufferOffset, u32 size)
{
    CpuCopy16(palette, &gPlttBufferUnfaded[bufferOffset], size);
}

void Pokenav_AllocAndLoadPalettes(const struct SpritePalette *palettes)
{
    const struct SpritePalette *current;
    u32 index;

    for (current = palettes; current->data != NULL; current++)
    {
        index = AllocSpritePalette(current->tag);
        if (index == 0xFF)
        {
            break;
        }
        else
        {
            index = OBJ_PLTT_ID(index);
            CopyPaletteIntoBufferUnfaded(current->data, index, PLTT_SIZE_4BPP);
        }
    }
}

// Into the unfaded buffer, as every palette here: the fade brings it up.
void Pokenav_LoadKitPalette(u32 palNum)
{
    u16 palette[UI_KIT_COLOR_COUNT];

    UiKit_GetPalette(palette);
    CopyPaletteIntoBufferUnfaded(palette, BG_PLTT_ID(palNum), sizeof(palette));
}

void PokenavFillPalette(u32 palIndex, u16 fillValue)
{
    CpuFill16(fillValue, &gPlttBufferFaded[OBJ_PLTT_ID(palIndex)], PLTT_SIZE_4BPP);
}

void PokenavCopyPalette(const u16 *src, const u16 *dest, int size, int a3, int a4, u16 *palette)
{
    if (a4 == 0)
    {
        CpuCopy16(src, palette, size * 2);
    }
    else if (a4 >= a3)
    {
        CpuCopy16(dest, palette, size * 2);
    }
    else
    {
        int r, g, b;
        int r1, g1, b1;
        while (size--)
        {
            r = GET_R(*src);
            g = GET_G(*src);
            b = GET_B(*src);

            r1 = ((((GET_R(*dest) << 8) - (r << 8)) / a3) * a4) >> 8;
            g1 = ((((GET_G(*dest) << 8) - (g << 8)) / a3) * a4) >> 8;
            b1 = ((((GET_B(*dest) << 8) - (b << 8)) / a3) * a4) >> 8;

            r = (r + r1) & 0x1F; //_RGB(r + r1, g + g1, b + b1); doesn't match
            g = (g + g1) & 0x1F;
            b = (b + b1) & 0x1F;

            *palette = RGB2(r, g, b);

            src++, dest++;
            palette++;
        }
    }
}

void PokenavFadeScreen(s32 fadeType)
{
    switch (fadeType)
    {
    case POKENAV_FADE_TO_BLACK:
        BeginNormalPaletteFade(PALETTES_ALL, -2, 0, 16, RGB_BLACK);
        break;
    case POKENAV_FADE_FROM_BLACK:
        BeginNormalPaletteFade(PALETTES_ALL, -2, 16, 0, RGB_BLACK);
        break;
    case POKENAV_FADE_TO_BLACK_ALL:
        BeginNormalPaletteFade(PALETTES_ALL, -2, 0, 16, RGB_BLACK);
        break;
    case POKENAV_FADE_FROM_BLACK_ALL:
        BeginNormalPaletteFade(PALETTES_ALL, -2, 16, 0, RGB_BLACK);
        break;
    }
}

bool32 IsPaletteFadeActive(void)
{
    return gPaletteFade.active;
}

void Pokenav_BlendToBlack(void)
{
    BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
}

void InitBgTemplates(const struct BgTemplate *templates, int count)
{
    int i;

    for (i = 0; i < count; i++)
        InitBgFromTemplate(templates++);
}

static void InitBarWindows(void)
{
    InitWindows(sBarWindowTemplates);
    DrawHelpBar(HELPBAR_NONE);
    PutWindowTilemap(HELP_BAR_WINDOW);
    CopyWindowToVram(HELP_BAR_WINDOW, COPYWIN_FULL);
    UiKit_FillRect(HEADER_WINDOW, 0, 0, WindowWidthPx(HEADER_WINDOW) - 1, UI_KIT_HEADER_HEIGHT - 1, UI_KIT_BASE);
    PutWindowTilemap(HEADER_WINDOW);
    CopyWindowToVram(HEADER_WINDOW, COPYWIN_FULL);
}

// The header of the menus, with the clock: a feature scrolls it away.
void Pokenav_DrawMenuHeader(const u8 *title)
{
    struct Pokenav_MainMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_MAIN_MENU);
    u8 clock[24];

    StripMenu_BufferClock(clock);
    menu->title = title;
    menu->clockMinute = gLocalTime.minutes;
    menu->clockTimer = 0;
    UiKit_DrawHeader(HEADER_WINDOW, title, 0, 1, clock);
    CopyWindowToVram(HEADER_WINDOW, COPYWIN_GFX);
}

void PrintHelpBarText(u32 textId)
{
    DrawHelpBar(textId);
    CopyWindowToVram(HELP_BAR_WINDOW, COPYWIN_GFX);
}

bool32 WaitForHelpBar(void)
{
    return IsDma3ManagerBusyWithBgCopy();
}

static void DrawHelpBar(u32 textId)
{
    UiKit_DrawHints(HELP_BAR_WINDOW, HELP_BAR_HINTS_Y, sHelpBarTexts[textId]);
    UiKit_FillRect(HELP_BAR_WINDOW, 0, 0, WindowWidthPx(HELP_BAR_WINDOW) - 1, HELP_BAR_HINTS_Y - 1, UI_KIT_BASE);
}

static void InitPokenavMainMenuResources(void)
{
    s32 i;
    u8 spriteId;
    struct Pokenav_MainMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_MAIN_MENU);

    for (i = 0; i < ARRAY_COUNT(sSpinningPokenavSpriteSheet); i++)
        LoadCompressedSpriteSheet(&sSpinningPokenavSpriteSheet[i]);

    Pokenav_AllocAndLoadPalettes(sSpinningNavgearPalettes);
    spriteId = CreateSprite(&sSpinningPokenavSpriteTemplate, SPINNING_POKENAV_X, SPINNING_POKENAV_Y, 0);
    menu->spinningPokenav = &gSprites[spriteId];
}

static void CleanupPokenavMainMenuResources(void)
{
    struct Pokenav_MainMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_MAIN_MENU);

    FreeSpriteOamMatrix(menu->spinningPokenav);
    DestroySprite(menu->spinningPokenav);
    FreeSpriteTilesByTag(0);
    FreeSpritePaletteByTag(0);
}

static void SpriteCB_SpinningPokenav(struct Sprite *sprite)
{
    struct Pokenav_MainMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_MAIN_MENU);

    // The menu's: a feature has the header scrolled away. It turns before the
    // first header is drawn, too.
    if (GetBgY(0) != 0 || menu->title == NULL)
        return;
    if (++menu->clockTimer >= CLOCK_CHECK_FRAMES)
    {
        menu->clockTimer = 0;
        RtcCalcLocalTime();
        if (gLocalTime.minutes != menu->clockMinute)
            Pokenav_DrawMenuHeader(menu->title);
    }
}

// Of the callers' own from here on, until ShowSpinningPokenavSprite.
void PlaceSpinningPokenavSprite(s32 x, s32 y, bool32 onBall)
{
    struct Pokenav_MainMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_MAIN_MENU);
    struct Sprite *sprite = menu->spinningPokenav;

    sprite->callback = SpriteCallbackDummy;
    sprite->x = x;
    sprite->y = y;
    sprite->invisible = FALSE;
    SetSpinningPokenavSize(sprite, onBall);
}

void ShowSpinningPokenavSprite(bool32 show)
{
    struct Pokenav_MainMenu *menu = GetSubstructPtr(POKENAV_SUBSTRUCT_MAIN_MENU);

    menu->spinningPokenav->x = SPINNING_POKENAV_X;
    menu->spinningPokenav->y = SPINNING_POKENAV_Y;
    menu->spinningPokenav->callback = SpriteCB_SpinningPokenav;
    menu->spinningPokenav->invisible = !show;
    SetSpinningPokenavSize(menu->spinningPokenav, TRUE);
    menu->spinningPokenav->oam.priority = 0;
    menu->spinningPokenav->subpriority = 0;
}

static void SetSpinningPokenavSize(struct Sprite *sprite, bool32 onBall)
{
    u32 scale = onBall ? SPINNING_POKENAV_DOUBLE : 0x100;

    if (sprite->oam.affineMode == ST_OAM_AFFINE_OFF)
        InitSpriteAffineAnim(sprite);
    sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
    sprite->affineAnimPaused = TRUE;
    CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, sprite->oam.affineMode);
    SetOamMatrix(sprite->oam.matrixNum, scale, 0, 0, scale);
}

