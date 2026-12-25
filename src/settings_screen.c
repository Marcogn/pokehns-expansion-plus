#include "global.h"
#include "bg.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "option_menu.h"
#include "palette.h"
#include "scanline_effect.h"
#include "settings_screen.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "ui_kit.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

enum
{
    BG_ROWS,
    BG_BARS,  // header, description, hints
    BG_FRAME, // the sample of a window frame, on the description
    BG_PAGE,
};

enum
{
    WIN_HEADER,
    WIN_ROWS,
    WIN_BOTTOM, // description and hints
};

#define PAL_KIT     0   // its entry 0 is the page, so it has to be the backdrop
#define PAL_FRAME   7

// Tiles, from the character block the four BGs share. 0 stays empty.
#define TILE_PAGE       1   // to 12
#define TILE_FRAME      16  // to 24
#define TILE_HEADER     32
#define TILE_ROWS       92
#define TILE_BOTTOM     452 // to 631

// In the rows' window (it starts at y 16 of the screen).
#define ROW_Y           2
#define ROW_STEP        16
#define ROW_HEIGHT      14
#define ROW_LEFT        6
#define ROW_RIGHT       234
#define SCROLLBAR_X     236

// In the bottom window (it starts at y 112).
#define DESC_Y          4
#define DESC_TEXT_Y     5
#define DESC_LINE_STEP  14
#define DESC_BOTTOM     35
#define HINTS_Y         36
#define ANSWER_WIDTH    58
#define ANSWER_HEIGHT   14

static const struct WindowTemplate sWinTemplates[] =
{
    [WIN_HEADER] = {
        .bg = BG_BARS,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 2,
        .paletteNum = PAL_KIT,
        .baseBlock = TILE_HEADER,
    },
    [WIN_ROWS] = {
        .bg = BG_ROWS,
        .tilemapLeft = 0,
        .tilemapTop = 2,
        .width = 30,
        .height = 12,
        .paletteNum = PAL_KIT,
        .baseBlock = TILE_ROWS,
    },
    [WIN_BOTTOM] = {
        .bg = BG_BARS,
        .tilemapLeft = 0,
        .tilemapTop = 14,
        .width = 30,
        .height = 6,
        .paletteNum = PAL_KIT,
        .baseBlock = TILE_BOTTOM,
    },
    DUMMY_WIN_TEMPLATE,
};

static const struct BgTemplate sBgTemplates[] =
{
    { .bg = BG_ROWS,  .charBaseIndex = 1, .mapBaseIndex = 28, .priority = 2 },
    { .bg = BG_BARS,  .charBaseIndex = 1, .mapBaseIndex = 29, .priority = 1 },
    { .bg = BG_FRAME, .charBaseIndex = 1, .mapBaseIndex = 30, .priority = 0 },
    { .bg = BG_PAGE,  .charBaseIndex = 1, .mapBaseIndex = 31, .priority = 3 },
};

struct SettingsScreen
{
    SettingsGetRowFunc getRow;
    struct UiKitList *cursor;
    u8 answer;
    u8 pageTilemap[BG_SCREEN_SIZE];
    u8 frameTilemap[BG_SCREEN_SIZE];
};

static EWRAM_DATA struct SettingsScreen *sScreen = NULL;

static const u8 sText_Previous[] = _("<");
static const u8 sText_Next[] = _(">");

static void CB2_SettingsScreen(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

// =============================================================================
// Setting up
// =============================================================================

void SettingsScreen_Init(SettingsGetRowFunc getRow)
{
    SetVBlankCallback(NULL);
    DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
    DmaClear32(3, OAM, OAM_SIZE);
    DmaClear16(3, PLTT, PLTT_SIZE);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    ResetPaletteFade();
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();

    sScreen = AllocZeroed(sizeof(*sScreen));
    sScreen->getRow = getRow;
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    ResetBgPositions();
    SetBgTilemapBuffer(BG_PAGE, sScreen->pageTilemap);
    SetBgTilemapBuffer(BG_FRAME, sScreen->frameTilemap);
    InitWindows(sWinTemplates);
    DeactivateAllTextPrinters();
}

void SettingsScreen_LoadGraphics(void)
{
    u32 i;

    UiKit_LoadPalette(PAL_KIT);
    UiKit_LoadPage(BG_PAGE, TILE_PAGE, PAL_KIT);
    CopyBgTilemapBufferToVram(BG_FRAME);
    for (i = WIN_HEADER; i <= WIN_BOTTOM; i++)
    {
        FillWindowPixelBuffer(i, PIXEL_FILL(UI_KIT_PAGE));
        PutWindowTilemap(i);
    }
}

void SettingsScreen_FadeIn(void)
{
    u32 i;

    for (i = WIN_HEADER; i <= WIN_BOTTOM; i++)
        CopyWindowToVram(i, COPYWIN_FULL);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    for (i = BG_ROWS; i <= BG_PAGE; i++)
        ShowBg(i);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB);
    SetMainCallback2(CB2_SettingsScreen);
}

void SettingsScreen_Free(void)
{
    FreeAllWindowBuffers();
    UnsetBgTilemapBuffer(BG_PAGE);
    UnsetBgTilemapBuffer(BG_FRAME);
    FREE_AND_SET_NULL(sScreen);
}

// =============================================================================
// Rows
// =============================================================================

// Where the first of the choices starts if they all fit beside the name, or 0.
static s32 GetChoicesLeft(const struct SettingsRow *row)
{
    s32 left = SETTINGS_CHOICES_RIGHT - (row->choiceCount - 1) * SETTINGS_CHOICES_GAP;
    s32 nameEnd = SETTINGS_NAME_X + GetStringWidth(SETTINGS_FONT, row->name, 0) + SETTINGS_TEXT_GAP;
    u32 i;

    for (i = 0; i < row->choiceCount; i++)
    {
        left -= GetStringWidth(SETTINGS_FONT, row->choices[i], 0);
        if (left < nameEnd)
            return 0;
    }
    return left;
}

bool32 SettingsScreen_ChoicesFit(const struct SettingsRow *row)
{
    return GetChoicesLeft(row) != 0;
}

// Chosen: on a tab, white on the selected row's band, grey if it can't change.
// Returns the width of the name.
static s32 DrawChoice(s32 x, s32 y, const u8 *text, bool32 chosen, bool32 selected, bool32 locked)
{
    u32 tab = UI_KIT_BAND_LIT, color = UI_KIT_WHITE, shadow = UI_KIT_BAND_LOW;
    s32 width = GetStringWidth(SETTINGS_FONT, text, 0);

    if (!chosen)
    {
        UiKit_Print(WIN_ROWS, SETTINGS_FONT, x, y - 1, selected ? UI_KIT_BAND_DIM : UI_KIT_DIM,
                    selected ? UI_KIT_BAND_LOW : UI_KIT_SHADOW, text);
        return width;
    }
    if (locked)
    {
        tab = UI_KIT_GREY;
        shadow = UI_KIT_BASE;
    }
    else if (selected)
    {
        tab = UI_KIT_WHITE;
        color = UI_KIT_BAND_LOW;
        shadow = UI_KIT_BAND_DIM;
    }
    UiKit_FillLean(WIN_ROWS, x - 3, y + 1, x + width + 7, y + 12, tab, UI_KIT_LEAN_BOTH);
    UiKit_Print(WIN_ROWS, SETTINGS_FONT, x, y - 1, color, shadow, text);
    return width;
}

static void DrawRow(u32 slot)
{
    const struct UiKitList *cursor = sScreen->cursor;
    bool32 selected = slot == cursor->row;
    s32 y = ROW_Y + slot * ROW_STEP;
    struct SettingsRow row = {0};
    u8 buffer[16];
    u32 color, i;
    s32 x;

    UiKit_FillRect(WIN_ROWS, 0, y, ROW_RIGHT, y + ROW_HEIGHT - 1, UI_KIT_PAGE);
    if (slot >= cursor->count)
        return;
    sScreen->getRow(cursor->scroll + slot, &row, buffer);

    if (selected)
        UiKit_DrawBand(WIN_ROWS, ROW_LEFT, y, ROW_RIGHT, y + ROW_HEIGHT - 1);
    else if (slot % 2 == 0) // of the place, not of the item: the page stays still while the list scrolls
        UiKit_FillLean(WIN_ROWS, ROW_LEFT, y, ROW_RIGHT, y + ROW_HEIGHT - 1, UI_KIT_LINE, UI_KIT_LEAN_BOTH);

    if (selected)
        color = row.locked ? UI_KIT_BAND_DIM : UI_KIT_WHITE;
    else
        color = row.locked ? UI_KIT_DIM : UI_KIT_TEXT;
    UiKit_Print(WIN_ROWS, SETTINGS_FONT, SETTINGS_NAME_X, y - 1, color, selected ? UI_KIT_BAND_LOW : UI_KIT_SHADOW, row.name);

    if (row.choiceCount == 0)
        return;
    x = row.choiceCount > 1 ? GetChoicesLeft(&row) : 0;
    if (x != 0)
    {
        for (i = 0; i < row.choiceCount; i++)
            x += DrawChoice(x, y, row.choices[i], i == row.chosen, selected, row.locked) + SETTINGS_CHOICES_GAP;
    }
    else
    {
        // Too many names: the chosen one, between "<" and ">".
        const u8 *text = row.choices[row.chosen];
        s32 right = SETTINGS_CHOICES_RIGHT - GetStringWidth(SETTINGS_FONT, sText_Next, 0);
        s32 left = SETTINGS_CYCLE_LEFT + GetStringWidth(SETTINGS_FONT, sText_Previous, 0);

        DrawChoice(SETTINGS_CYCLE_LEFT, y, sText_Previous, FALSE, selected, row.locked);
        DrawChoice(right, y, sText_Next, FALSE, selected, row.locked);
        DrawChoice((left + right - GetStringWidth(SETTINGS_FONT, text, 0)) / 2, y, text, TRUE, selected, row.locked);
    }
}

static void DrawScrollbar(void)
{
    const struct UiKitList *cursor = sScreen->cursor;
    s32 height = SETTINGS_ROWS_SHOWN * ROW_STEP - 2;
    s32 thumb, top;

    UiKit_FillRect(WIN_ROWS, SCROLLBAR_X, ROW_Y, SCROLLBAR_X + 2, ROW_Y + height - 1, UI_KIT_PAGE);
    if (cursor->count <= cursor->shown)
        return;
    thumb = height * cursor->shown / cursor->count;
    top = ROW_Y + (height - thumb) * cursor->scroll / (cursor->count - cursor->shown);
    UiKit_FillRect(WIN_ROWS, SCROLLBAR_X, ROW_Y, SCROLLBAR_X + 2, ROW_Y + height - 1, UI_KIT_SHADOW);
    UiKit_FillRect(WIN_ROWS, SCROLLBAR_X, top, SCROLLBAR_X + 2, top + thumb - 1, UI_KIT_BAND_LIT);
}

// One step of the list under a still cursor. Six rows of text take longer than
// a held key's five frames, so the pixels move and only the rows that change
// are drawn: the one coming in, the one selected and the one that was. The
// others only take the ground of their new place.
static void ScrollRows(bool32 down)
{
    const u32 step = sWinTemplates[WIN_ROWS].width * TILE_SIZE_4BPP * ROW_STEP / 8;
    const u32 size = sWinTemplates[WIN_ROWS].width * TILE_SIZE_4BPP * sWinTemplates[WIN_ROWS].height - step;
    u8 *pixels = gWindows[WIN_ROWS].tileData;
    u32 row = sScreen->cursor->row, before = down ? row - 1 : row + 1, incoming = down ? SETTINGS_ROWS_SHOWN - 1 : 0;
    u32 i;

    if (down)
        memmove(pixels, pixels + step, size);
    else
        memmove(pixels + step, pixels, size);
    for (i = 0; i < SETTINGS_ROWS_SHOWN; i++)
    {
        s32 y = ROW_Y + i * ROW_STEP;

        if (i == row || i == before || i == incoming)
            DrawRow(i);
        else
            UiKit_SetStripe(WIN_ROWS, ROW_LEFT, y, ROW_RIGHT, y + ROW_HEIGHT - 1, i % 2 == 0);
    }
    DrawScrollbar();
    CopyWindowToVram(WIN_ROWS, COPYWIN_GFX);
}

void SettingsScreen_DrawRows(void)
{
    u32 i;

    for (i = 0; i < SETTINGS_ROWS_SHOWN; i++)
        DrawRow(i);
    DrawScrollbar();
    CopyWindowToVram(WIN_ROWS, COPYWIN_GFX);
}

void SettingsScreen_OpenPage(struct UiKitList *cursor, const u8 *title, u32 page, u32 pageCount, const u8 *hints)
{
    u8 number[8];
    u8 *end;

    end = ConvertIntToDecimalStringN(number, page + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
    *end++ = CHAR_SLASH;
    ConvertIntToDecimalStringN(end, pageCount, STR_CONV_MODE_LEFT_ALIGN, 1);
    UiKit_DrawHeader(WIN_HEADER, title, page, pageCount, number);
    CopyWindowToVram(WIN_HEADER, COPYWIN_GFX);

    sScreen->cursor = cursor;
    SettingsScreen_DrawRows();
    SettingsScreen_SetHints(hints);
}

bool32 SettingsScreen_MoveCursor(void)
{
    struct UiKitList *cursor = sScreen->cursor;
    struct UiKitList before = *cursor;
    bool32 moved = FALSE;

    // As in every list: a held key stops at the ends, a new press goes round.
    if (JOY_REPEAT(DPAD_UP))
        moved = UiKitList_Move(cursor, FALSE, JOY_NEW(DPAD_UP) != 0);
    else if (JOY_REPEAT(DPAD_DOWN))
        moved = UiKitList_Move(cursor, TRUE, JOY_NEW(DPAD_DOWN) != 0);
    if (!moved)
        return FALSE;

    PlaySE(SE_SELECT);
    if (cursor->scroll == before.scroll)
    {
        DrawRow(before.row);
        DrawRow(cursor->row);
        CopyWindowToVram(WIN_ROWS, COPYWIN_GFX);
    }
    else if (abs(cursor->scroll - before.scroll) == 1)
    {
        ScrollRows(cursor->scroll > before.scroll);
    }
    else
    {
        SettingsScreen_DrawRows();
    }
    return TRUE;
}

// =============================================================================
// Bottom
// =============================================================================

void SettingsScreen_SetHints(const u8 *hints)
{
    UiKit_DrawHints(WIN_BOTTOM, HINTS_Y, hints);
    CopyWindowToVram(WIN_BOTTOM, COPYWIN_GFX);
}

static void DrawBottomText(const u8 *text)
{
    const u8 colors[3] = {TEXT_COLOR_TRANSPARENT, UI_KIT_WHITE, UI_KIT_GREY};
    u32 lineSpacing = DESC_LINE_STEP - GetFontAttribute(SETTINGS_FONT, FONTATTR_MAX_LETTER_HEIGHT);

    UiKit_FillRect(WIN_BOTTOM, 0, DESC_Y, DISPLAY_WIDTH - 1, DESC_BOTTOM, UI_KIT_BASE);
    UiKit_FillLean(WIN_BOTTOM, 0, DESC_Y, 6, DESC_BOTTOM, UI_KIT_BAND_LIT, UI_KIT_LEAN_RIGHT);
    if (text != NULL)
        AddTextPrinterParameterized4(WIN_BOTTOM, SETTINGS_FONT, SETTINGS_DESC_X, DESC_TEXT_Y, 0, lineSpacing, colors, TEXT_SKIP_DRAW, text);
    FillBgTilemapBufferRect(BG_FRAME, 0, SETTINGS_FRAME_LEFT / 8, 15, 6, 3, PAL_FRAME);
    CopyBgTilemapBufferToVram(BG_FRAME);
}

void SettingsScreen_DrawDescription(const u8 *text)
{
    DrawBottomText(text);
    CopyWindowToVram(WIN_BOTTOM, COPYWIN_GFX);
}

void SettingsScreen_DrawFrameSample(u32 frameType)
{
    const struct TilesPal *frame = GetWindowFrameTilesPal(frameType);
    const u32 left = SETTINGS_FRAME_LEFT / 8, top = 15, width = 6;
    u32 row;

    LoadBgTiles(BG_FRAME, frame->tiles, 9 * TILE_SIZE_4BPP, TILE_FRAME);
    LoadPalette(frame->pal, BG_PLTT_ID(PAL_FRAME), PLTT_SIZE_4BPP);
    ApplyUiThemeWindowFramePaletteForType(BG_PLTT_ID(PAL_FRAME), frameType);
    for (row = 0; row < 3; row++)
    {
        u32 tile = TILE_FRAME + row * 3;

        FillBgTilemapBufferRect(BG_FRAME, tile, left, top + row, 1, 1, PAL_FRAME);
        FillBgTilemapBufferRect(BG_FRAME, tile + 1, left + 1, top + row, width - 2, 1, PAL_FRAME);
        FillBgTilemapBufferRect(BG_FRAME, tile + 2, left + width - 1, top + row, 1, 1, PAL_FRAME);
    }
    CopyBgTilemapBufferToVram(BG_FRAME);
}

// =============================================================================
// Yes and No
// =============================================================================

static void DrawAnswer(u32 answer, const u8 *text)
{
    const s32 x = SETTINGS_CONFIRM_LEFT, y = DESC_Y + 2 + answer * (ANSWER_HEIGHT + 1);

    if (answer == sScreen->answer)
        UiKit_DrawBand(WIN_BOTTOM, x, y, x + ANSWER_WIDTH, y + ANSWER_HEIGHT - 1);
    else
        UiKit_FillLean(WIN_BOTTOM, x, y, x + ANSWER_WIDTH, y + ANSWER_HEIGHT - 1, UI_KIT_TAB, UI_KIT_LEAN_BOTH);
    UiKit_Print(WIN_BOTTOM, SETTINGS_FONT, x + 8, y - 1, UI_KIT_WHITE, UI_KIT_GREY, text);
}

static void DrawAnswers(void)
{
    DrawAnswer(0, gText_Yes);
    DrawAnswer(1, gText_No);
    CopyWindowToVram(WIN_BOTTOM, COPYWIN_GFX);
}

void SettingsScreen_AskYesNo(const u8 *question)
{
    sScreen->answer = 0;
    DrawBottomText(question);
    DrawAnswers();
}

s32 SettingsScreen_ProcessYesNo(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return sScreen->answer;
    }
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        return MENU_B_PRESSED;
    }
    if ((JOY_NEW(DPAD_UP) && sScreen->answer != 0) || (JOY_NEW(DPAD_DOWN) && sScreen->answer == 0))
    {
        PlaySE(SE_SELECT);
        sScreen->answer ^= 1;
        DrawAnswers();
    }
    return MENU_NOTHING_CHOSEN;
}
