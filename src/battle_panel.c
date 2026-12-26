#include "global.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_message.h"
#include "battle_panel.h"
#include "bg.h"
#include "decompress.h"
#include "graphics.h"
#include "option_menu.h"
#include "palette.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "ui_kit.h"
#include "window.h"
#include "constants/rgb.h"

#define STRIP_HEIGHT        17
#define STRIP_ROW_STEP      20
#define STRIP_ROW_SHIFT     5       // of the second row, to the left
#define STRIP_TOP           5       // of the first row, in the window

#define ACTION_LEFT         128
#define ACTION_STEP         58
#define ACTION_WIDTH        54
#define MOVE_LEFT           10
#define MOVE_STEP           84
#define MOVE_WIDTH          80
#define ZMOVE_WIDTH         164
#define YESNO_LEFT          9
#define YESNO_TOP           2
#define YESNO_ROW_STEP      19
#define YESNO_WIDTH         44

// The sides of the grounds lean less than the strips, as the message box of
// graphics/battle_interface/kit/textbox.png: a pixel every seven rows.
#define GROUND_LEAN         7
#define GROUND_TOP          3
#define GROUND_BOTTOM       45

// Entry of the type icons' palettes that no icon draws with.
#define TYPE_ICON_FREE_ENTRY 15

const u8 *const gBattlePanelActions[4] =
{
    COMPOUND_STRING("BATTLE"), COMPOUND_STRING("BAG"), COMPOUND_STRING("POKéMON"), COMPOUND_STRING("RUN"),
};

const u8 *const gBattlePanelSafariActions[4] =
{
#if IS_FRLG
    COMPOUND_STRING("BALL"), COMPOUND_STRING("BAIT"), COMPOUND_STRING("ROCK"), COMPOUND_STRING("RUN"),
#else
    COMPOUND_STRING("BALL"), COMPOUND_STRING("{POKEBLOCK}"), COMPOUND_STRING("GO NEAR"), COMPOUND_STRING("RUN"),
#endif
};

// Uncompressed: the sheet is read at every move of the cursor, and the 8 KB it
// takes unpacked are what the biggest animations find free in a battle's heap.
static const u8 sTypeIcons[] = INCBIN_U8("graphics/types/move_types.4bpp");

#define MOVES_TILES     (22 * 6)
#define PP_TILES        (8 * 6)
#define TYPE_TILES      (4 * 2)

// The windows drawn here share one buffer. The first four are the view of the
// moves; each of the others is on screen without them and is drawn whole when
// it opens. Tiles from 0x200 on belong to the battle animations: only what is
// drawn again at every choice of a move sits there.
static const struct { u8 windowId; u8 firstTile; struct WindowTemplate template; } sPanelWindows[] =
{
    { B_WIN_MOVE_NAME_1, 0,
      {.bg = 0, .tilemapLeft =  0, .tilemapTop = 54, .width = 22, .height =  6, .paletteNum = 0, .baseBlock = 0x0290} },
    { B_WIN_PP, MOVES_TILES,
      {.bg = 0, .tilemapLeft = 22, .tilemapTop = 54, .width =  8, .height =  6, .paletteNum = BATTLE_INFO_PAL_NUM, .baseBlock = 0x0314} },
    { B_WIN_MOVE_TYPE, MOVES_TILES + PP_TILES,
      {.bg = 0, .tilemapLeft = 23, .tilemapTop = 57, .width =  4, .height =  2, .paletteNum = BATTLE_TYPE_PAL_NUM, .baseBlock = 0x0344} },
    { B_WIN_MOVE_DESCRIPTION, MOVES_TILES + PP_TILES + TYPE_TILES,
      {.bg = 0, .tilemapLeft =  0, .tilemapTop = 47, .width = 20, .height =  7, .paletteNum = 0, .baseBlock = 0x0350} },
    { B_WIN_ACTION_MENU, 0,
      {.bg = 0, .tilemapLeft =  0, .tilemapTop = 34, .width = 30, .height =  6, .paletteNum = 0, .baseBlock = 0x011C} },
    { B_WIN_YESNO, 0,
      {.bg = 0, .tilemapLeft = 23, .tilemapTop =  9, .width =  7, .height =  5, .paletteNum = 0, .baseBlock = 0x00F8} },
    { B_WIN_LEVEL_UP_BOX, 0,
      {.bg = 1, .tilemapLeft = 18, .tilemapTop =  1, .width = 12, .height = 13, .paletteNum = 0, .baseBlock = 0x011C} },
};

// The effectiveness marks and the numbers of a move short of PP: darker on
// the light pages, lighter on the dark ones, in every COLOR.
static const u16 sMarkColors[2][3] =
{
    [FALSE] = { RGB(3, 15, 5),   RGB(21, 9, 0),  RGB(24, 4, 6) },
    [TRUE]  = { RGB(15, 28, 14), RGB(31, 21, 9), RGB(31, 15, 14) },
};

// By GetCurrentPpToMaxPpState: half or less, a quarter or less, none.
static const u16 sPpColors[2][3] =
{
    [FALSE] = { RGB(16, 12, 0), RGB(21, 9, 0),  RGB(24, 4, 6) },
    [TRUE]  = { RGB(31, 28, 9), RGB(31, 21, 9), RGB(31, 15, 14) },
};

static const struct { const u8 *text; u8 color; } sMarkTexts[] =
{
    [BATTLE_MARK_NORMAL]   = { COMPOUND_STRING("{CIRCLE_HOLLOW}"), UI_KIT_TEXT },
    [BATTLE_MARK_SUPER]    = { COMPOUND_STRING("{CIRCLE_DOT}"),    BATTLE_INFO_SUPER },
    [BATTLE_MARK_NOT_VERY] = { COMPOUND_STRING("{TRIANGLE}"),      BATTLE_INFO_NOT_VERY },
    [BATTLE_MARK_IMMUNE]   = { COMPOUND_STRING("{BIG_MULT_X}"),    BATTLE_INFO_IMMUNE },
};

static const u8 *const sChoices[] = { COMPOUND_STRING("Yes"), COMPOUND_STRING("No") };

static const struct { const u8 *name; u8 stat; } sLevelUpRows[] =
{
    { COMPOUND_STRING("MAX HP"),  STAT_HP },
    { COMPOUND_STRING("ATTACK"),  STAT_ATK },
    { COMPOUND_STRING("DEFENSE"), STAT_DEF },
    { COMPOUND_STRING("SP. ATK"), STAT_SPATK },
    { COMPOUND_STRING("SP. DEF"), STAT_SPDEF },
    { COMPOUND_STRING("SPEED"),   STAT_SPEED },
};

void BattlePanel_InitWindows(void)
{
    for (u32 i = 0; i < ARRAY_COUNT(sPanelWindows); i++)
        BorrowWindowBuffer(sPanelWindows[i].windowId, &sPanelWindows[i].template, B_WIN_PANEL_BUFFER, sPanelWindows[i].firstTile);
}

void BattlePanel_GetPalette(u16 *palette)
{
    UiKit_GetPalette(palette);
    palette[BATTLE_PANEL_PAGE] = palette[UI_KIT_PAGE];
    // In palette 0 it is the battle's backdrop, black behind the intro and the
    // animations that move BG3 away.
    palette[UI_KIT_PAGE] = RGB_BLACK;
}

u16 BattlePanel_GetPpColor(u32 ppState)
{
    u16 palette[UI_KIT_COLOR_COUNT];

    if (ppState < ARRAY_COUNT(sPpColors[0]))
        return sPpColors[IsDarkUiEnabled() ? TRUE : FALSE][ppState];
    UiKit_GetPalette(palette);
    return palette[UI_KIT_TEXT];
}

void BattlePanel_GetInfoPalette(u16 *palette)
{
    const u16 *marks = sMarkColors[IsDarkUiEnabled() ? TRUE : FALSE];

    BattlePanel_GetPalette(palette);
    palette[BATTLE_INFO_PP] = palette[UI_KIT_TEXT];
    palette[BATTLE_INFO_SUPER] = marks[0];
    palette[BATTLE_INFO_NOT_VERY] = marks[1];
    palette[BATTLE_INFO_IMMUNE] = marks[2];
}

void BattlePanel_GetVsPalette(u16 *palette)
{
    // The entries the frame of the cards draws with; 6 is a fainted Ball too.
    static const u8 sFrame[] = {5, 6, 7, 8};
    u16 panel[16];

    BattlePanel_GetPalette(panel);
    CpuCopy16(gBattleVSFrame_Pal, palette, PLTT_SIZE_4BPP);
    palette[2] = panel[BATTLE_PANEL_PAGE];  // was RGB(31, 31, 31)
    palette[3] = palette[4] = panel[UI_KIT_ACCENT]; // were RGB(29, 28, 24) and RGB(26, 25, 16)
    palette[15] = panel[UI_KIT_TEXT];       // outline of the Balls, was RGB(9, 8, 11)
    for (u32 i = 0; i < ARRAY_COUNT(sFrame); i++)
        palette[sFrame[i]] = panel[UI_KIT_BASE];
}

void LoadBattlePanelPalette(void)
{
    u16 palette[UI_KIT_COLOR_COUNT];

    BattlePanel_GetPalette(palette);
    LoadPalette(palette, BG_PLTT_ID(0), sizeof(palette));
}

void LoadBattlePanelWindowPalettes(void)
{
    u16 palette[UI_KIT_COLOR_COUNT];

    BattlePanel_GetInfoPalette(palette);
    LoadPalette(palette, BG_PLTT_ID(BATTLE_INFO_PAL_NUM), sizeof(palette));
}

u32 BattlePanel_GetStripFont(const u8 *text, u32 width)
{
    return GetFontIdToFit(text, FONT_SMALL, 0, width);
}

static u32 GetStripGround(enum BattlePanelStrip state, bool32 lit)
{
    switch (state)
    {
    case BATTLE_STRIP_CHOSEN:
        return lit ? UI_KIT_BAND_LIT : UI_KIT_BAND_LOW;
    case BATTLE_STRIP_HELD:
        return UI_KIT_TAB_LIGHT;
    default:
        return UI_KIT_TAB;
    }
}

// Moving the cursor only changes the ground and the text's colors: nothing is
// printed again, and a window whose text is not drawn yet (the battle coming
// back from the bag) stays as it is.
static void SetStrip(u32 windowId, s32 x, s32 y, s32 width, enum BattlePanelStrip state)
{
    u8 colors[2][UI_KIT_COLOR_COUNT];
    const struct Window *window = &gWindows[windowId];

    for (u32 lit = FALSE; lit <= TRUE; lit++)
    {
        u32 ground = GetStripGround(state, lit);

        for (u32 i = 0; i < UI_KIT_COLOR_COUNT; i++)
            colors[lit][i] = i;
        colors[lit][UI_KIT_TAB] = colors[lit][UI_KIT_TAB_LIGHT] = ground;
        colors[lit][UI_KIT_BAND_LOW] = colors[lit][UI_KIT_BAND_LIT] = ground;
        colors[lit][UI_KIT_WHITE] = colors[lit][UI_KIT_TEXT] = state == BATTLE_STRIP_HELD ? UI_KIT_TEXT : UI_KIT_WHITE;
        colors[lit][UI_KIT_GREY] = colors[lit][UI_KIT_SHADOW] = state == BATTLE_STRIP_HELD ? UI_KIT_SHADOW : UI_KIT_GREY;
    }

    for (s32 row = 0; row < STRIP_HEIGHT; row++)
    {
        s32 left = x - row / 2;
        s32 litEnd = left + (width - 1) * 5 / 8;    // as UiKit_DrawBand

        for (s32 column = left; column < left + width; column++)
        {
            u8 *pixels = window->tileData
                + ((y + row) / 8 * window->window.width + column / 8) * TILE_SIZE_4BPP
                + (y + row) % 8 * 4 + column % 8 / 2;
            u32 shift = (column & 1) * 4;
            u32 color = colors[column <= litEnd][(*pixels >> shift) & 0xF];

            *pixels = (*pixels & (0xF0 >> shift)) | (color << shift);
        }
    }
}

static void DrawStrip(u32 windowId, s32 x, s32 y, s32 width, s32 textWidth, const u8 *text)
{
    UiKit_FillLean(windowId, x, y, x + width - 1, y + STRIP_HEIGHT - 1, UI_KIT_TAB, UI_KIT_LEAN_BOTH);
    if (text != NULL)
        UiKit_Print(windowId, BattlePanel_GetStripFont(text, textWidth), x + 3, y + 1, UI_KIT_WHITE, UI_KIT_GREY, text);
}

static void ShowWindow(u32 windowId)
{
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

// Commands

static void PrintActionPrompt(const u8 *prompt)
{
    u32 font = GetFontIdToFit(prompt, FONT_NORMAL, 0, BATTLE_PANEL_PROMPT_TEXT_WIDTH);

    UiKit_FillLeanBy(B_WIN_ACTION_MENU, 0, GROUND_TOP, 6, GROUND_BOTTOM, UI_KIT_BAND_LIT, UI_KIT_LEAN_RIGHT, GROUND_LEAN);
    UiKit_FillLeanBy(B_WIN_ACTION_MENU, 9, GROUND_TOP, 115, GROUND_BOTTOM, BATTLE_PANEL_PAGE, UI_KIT_LEAN_BOTH, GROUND_LEAN);
    UiKit_Print(B_WIN_ACTION_MENU, font, 14, 7, UI_KIT_TEXT, UI_KIT_SHADOW, prompt);
}

static void GetActionPosition(u32 action, s32 *x, s32 *y)
{
    *x = ACTION_LEFT + ACTION_STEP * (action & 1) - STRIP_ROW_SHIFT * (action / 2);
    *y = STRIP_TOP + STRIP_ROW_STEP * (action / 2);
}

void BattlePanel_DrawActions(const u8 *prompt, const u8 *const labels[4])
{
    s32 x, y;

    FillWindowPixelBuffer(B_WIN_ACTION_MENU, PIXEL_FILL(UI_KIT_BASE));
    PrintActionPrompt(prompt);
    for (u32 i = 0; i < 4; i++)
    {
        GetActionPosition(i, &x, &y);
        DrawStrip(B_WIN_ACTION_MENU, x, y, ACTION_WIDTH, BATTLE_PANEL_ACTION_TEXT_WIDTH, labels[i]);
    }
    ShowWindow(B_WIN_ACTION_MENU);
}

void BattlePanel_DrawActionPrompt(const u8 *prompt)
{
    PrintActionPrompt(prompt);
    CopyWindowToVram(B_WIN_ACTION_MENU, COPYWIN_GFX);
}

void BattlePanel_SetAction(u32 action, enum BattlePanelStrip state)
{
    s32 x, y;

    GetActionPosition(action, &x, &y);
    SetStrip(B_WIN_ACTION_MENU, x, y, ACTION_WIDTH, state);
    CopyWindowToVram(B_WIN_ACTION_MENU, COPYWIN_GFX);
}

// Moves

static void GetMovePosition(u32 slot, s32 *x, s32 *y)
{
    *x = MOVE_LEFT + MOVE_STEP * (slot & 1) - STRIP_ROW_SHIFT * (slot / 2);
    *y = STRIP_TOP + STRIP_ROW_STEP * (slot / 2);
}

void BattlePanel_DrawMoves(const u8 *const names[MAX_MON_MOVES])
{
    s32 x, y;

    FillWindowPixelBuffer(B_WIN_MOVE_NAME_1, PIXEL_FILL(UI_KIT_BASE));
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        GetMovePosition(i, &x, &y);
        DrawStrip(B_WIN_MOVE_NAME_1, x, y, MOVE_WIDTH, BATTLE_PANEL_MOVE_TEXT_WIDTH, names[i]);
    }
    ShowWindow(B_WIN_MOVE_NAME_1);
}

void BattlePanel_DrawZMove(const u8 *name, const u8 *effect)
{
    FillWindowPixelBuffer(B_WIN_MOVE_NAME_1, PIXEL_FILL(UI_KIT_BASE));
    DrawStrip(B_WIN_MOVE_NAME_1, MOVE_LEFT, STRIP_TOP, ZMOVE_WIDTH, BATTLE_PANEL_ZMOVE_TEXT_WIDTH, name);
    SetStrip(B_WIN_MOVE_NAME_1, MOVE_LEFT, STRIP_TOP, ZMOVE_WIDTH, BATTLE_STRIP_CHOSEN);
    UiKit_Print(B_WIN_MOVE_NAME_1, BattlePanel_GetStripFont(effect, BATTLE_PANEL_ZMOVE_TEXT_WIDTH),
                MOVE_LEFT + 3, STRIP_TOP + STRIP_ROW_STEP + 1, UI_KIT_WHITE, UI_KIT_GREY, effect);
    ShowWindow(B_WIN_MOVE_NAME_1);
}

void BattlePanel_SetMove(u32 slot, enum BattlePanelStrip state)
{
    s32 x, y;

    GetMovePosition(slot, &x, &y);
    SetStrip(B_WIN_MOVE_NAME_1, x, y, MOVE_WIDTH, state);
    CopyWindowToVram(B_WIN_MOVE_NAME_1, COPYWIN_GFX);
}

// PP and type

static void FillInfoBox(void)
{
    FillWindowPixelBuffer(B_WIN_PP, PIXEL_FILL(UI_KIT_BASE));
    UiKit_FillLeanBy(B_WIN_PP, 8, GROUND_TOP, WindowWidthPx(B_WIN_PP) - 1, GROUND_BOTTOM,
                     BATTLE_PANEL_PAGE, UI_KIT_LEAN_LEFT, GROUND_LEAN);
}

void BattlePanel_DrawInfoBox(void)
{
    FillInfoBox();
    UiKit_Print(B_WIN_PP, FONT_SMALL, 12, 5, UI_KIT_TEXT, UI_KIT_SHADOW, COMPOUND_STRING("PP"));
    ShowWindow(B_WIN_PP);
}

// Alone: while a target is being chosen only this follows the cursor.
void BattlePanel_DrawMark(enum BattlePanelMark mark)
{
    UiKit_FillRect(B_WIN_PP, 41, 24, WindowWidthPx(B_WIN_PP) - 1, 40, BATTLE_PANEL_PAGE);
    if (mark != BATTLE_MARK_NONE)
        UiKit_Print(B_WIN_PP, FONT_NORMAL, 45, 25, sMarkTexts[mark].color, UI_KIT_SHADOW, sMarkTexts[mark].text);
    CopyWindowToVram(B_WIN_PP, COPYWIN_GFX);
}

void BattlePanel_DrawSwitchPrompt(void)
{
    FillInfoBox();
    UiKit_Print(B_WIN_PP, FONT_NORMAL, 14, 7, UI_KIT_TEXT, UI_KIT_SHADOW, COMPOUND_STRING("Switch\nwhich?"));
    ShowWindow(B_WIN_PP);
}

void BattlePanel_DrawPp(const u8 *text)
{
    UiKit_FillRect(B_WIN_PP, 26, 5, WindowWidthPx(B_WIN_PP) - 1, 20, BATTLE_PANEL_PAGE);
    UiKit_Print(B_WIN_PP, FONT_SMALL, 58 - GetStringWidth(FONT_SMALL, text, 0), 5, BATTLE_INFO_PP, UI_KIT_SHADOW, text);
    CopyWindowToVram(B_WIN_PP, COPYWIN_GFX);
}

void BattlePanel_DrawType(enum Type type)
{
    u8 icon[8 * TILE_SIZE_4BPP];
    u16 palette[16], page[UI_KIT_COLOR_COUNT];

    BattlePanel_GetPalette(page);
    memcpy(palette, &gMoveTypes_Pal[(gTypesInfo[type].palette - 13) * 16], sizeof(palette));
    palette[TYPE_ICON_FREE_ENTRY] = page[BATTLE_PANEL_PAGE];
    LoadPalette(palette, BG_PLTT_ID(BATTLE_TYPE_PAL_NUM), sizeof(palette));

    // The icon's transparent pixels would show the battle through the panel.
    for (u32 i = 0; i < sizeof(icon); i++)
    {
        icon[i] = sTypeIcons[type * sizeof(icon) + i];
        if ((icon[i] & 0x0F) == 0)
            icon[i] |= TYPE_ICON_FREE_ENTRY;
        if ((icon[i] & 0xF0) == 0)
            icon[i] |= TYPE_ICON_FREE_ENTRY << 4;
    }
    CopyToWindowPixelBuffer(B_WIN_MOVE_TYPE, icon, sizeof(icon), 0);
    ShowWindow(B_WIN_MOVE_TYPE);
}

// Move info

static u8 *AppendMoveNumber(u8 *text, u32 value)
{
    if (value < 2)      // no number, or one that depends on the battle
        return StringCopy(text, COMPOUND_STRING("-"));
    return ConvertIntToDecimalStringN(text, value, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// The category's icon is a sprite of the caller's.
void BattlePanel_DrawMoveInfo(u32 power, u32 accuracy, const u8 *description)
{
    s32 end = WindowWidthPx(B_WIN_MOVE_DESCRIPTION) - 1;
    u8 text[16];

    FillWindowPixelBuffer(B_WIN_MOVE_DESCRIPTION, PIXEL_FILL(0));
    UiKit_FillLeanBy(B_WIN_MOVE_DESCRIPTION, 0, 0, end, 55, UI_KIT_BAND_LIT, UI_KIT_LEAN_RIGHT, GROUND_LEAN);
    UiKit_FillLeanBy(B_WIN_MOVE_DESCRIPTION, 0, 0, end - 3, 55, UI_KIT_BASE, UI_KIT_LEAN_RIGHT, GROUND_LEAN);
    UiKit_FillLeanBy(B_WIN_MOVE_DESCRIPTION, 0, 17, end - 5, 54, BATTLE_PANEL_PAGE, UI_KIT_LEAN_RIGHT, GROUND_LEAN);

    UiKit_Print(B_WIN_MOVE_DESCRIPTION, FONT_SMALL, 6, 1, UI_KIT_WHITE, UI_KIT_GREY, COMPOUND_STRING("CAT"));
    StringCopy(text, COMPOUND_STRING("PWR "));
    AppendMoveNumber(text + 4, power);
    UiKit_Print(B_WIN_MOVE_DESCRIPTION, FONT_SMALL, 58, 1, UI_KIT_WHITE, UI_KIT_GREY, text);
    StringCopy(text, COMPOUND_STRING("ACC "));
    AppendMoveNumber(text + 4, accuracy);
    UiKit_Print(B_WIN_MOVE_DESCRIPTION, FONT_SMALL, 106, 1, UI_KIT_WHITE, UI_KIT_GREY, text);

    UiKit_Print(B_WIN_MOVE_DESCRIPTION, GetFontIdToFit(description, FONT_NARROW, 0, BATTLE_PANEL_INFO_TEXT_WIDTH),
                6, 20, UI_KIT_TEXT, UI_KIT_SHADOW, description);
    ShowWindow(B_WIN_MOVE_DESCRIPTION);
}

void BattlePanel_ClearMoveInfo(void)
{
    ClearWindowTilemap(B_WIN_MOVE_DESCRIPTION);
    CopyWindowToVram(B_WIN_MOVE_DESCRIPTION, COPYWIN_MAP);
}

// Yes/No

void BattlePanel_DrawYesNo(void)
{
    FillWindowPixelBuffer(B_WIN_YESNO, PIXEL_FILL(0));
    for (u32 i = 0; i < ARRAY_COUNT(sChoices); i++)
    {
        s32 y = YESNO_TOP + YESNO_ROW_STEP * i;

        // Over the battle the strip needs an edge.
        UiKit_FillLean(B_WIN_YESNO, YESNO_LEFT - 1, y - 1, YESNO_LEFT + YESNO_WIDTH + 1, y + STRIP_HEIGHT, UI_KIT_BASE, UI_KIT_LEAN_BOTH);
        DrawStrip(B_WIN_YESNO, YESNO_LEFT, y, YESNO_WIDTH, YESNO_WIDTH - 12, sChoices[i]);
    }
    ShowWindow(B_WIN_YESNO);
}

void BattlePanel_ClearYesNo(void)
{
    ClearWindowTilemap(B_WIN_YESNO);
    CopyWindowToVram(B_WIN_YESNO, COPYWIN_MAP);
}

void BattlePanel_SetYesNo(u32 choice, enum BattlePanelStrip state)
{
    SetStrip(B_WIN_YESNO, YESNO_LEFT, YESNO_TOP + YESNO_ROW_STEP * choice, YESNO_WIDTH, state);
    CopyWindowToVram(B_WIN_YESNO, COPYWIN_GFX);
}

// Level up

void BattlePanel_DrawLevelUp(u32 level, const u16 *before, const u16 *after)
{
    s32 end = WindowWidthPx(B_WIN_LEVEL_UP_BOX) - 1;
    u8 text[16];

    FillWindowPixelBuffer(B_WIN_LEVEL_UP_BOX, PIXEL_FILL(UI_KIT_BASE));
    UiKit_FillRect(B_WIN_LEVEL_UP_BOX, 2, 17, end - 2, 101, BATTLE_PANEL_PAGE);
    ConvertIntToDecimalStringN(StringCopy(text, COMPOUND_STRING("LV. ")), level, STR_CONV_MODE_LEFT_ALIGN, 3);
    UiKit_FillLean(B_WIN_LEVEL_UP_BOX, 0, 0, 56, 16, UI_KIT_BAND_LIT, UI_KIT_LEAN_RIGHT);
    UiKit_Print(B_WIN_LEVEL_UP_BOX, FONT_SMALL, 7, 1, UI_KIT_WHITE, UI_KIT_GREY, text);

    for (u32 i = 0; i < ARRAY_COUNT(sLevelUpRows); i++)
    {
        u32 color = UI_KIT_TEXT;
        s32 value = after[sLevelUpRows[i].stat], y = 17 + 14 * i;
        u8 *number = text;

        if (before != NULL)
        {
            value -= before[sLevelUpRows[i].stat];
            if (value != 0)
                color = UI_KIT_ACCENT;
            *number++ = value < 0 ? CHAR_HYPHEN : CHAR_PLUS;
            value = abs(value);
        }
        ConvertIntToDecimalStringN(number, value, STR_CONV_MODE_LEFT_ALIGN, 4);
        UiKit_Print(B_WIN_LEVEL_UP_BOX, FONT_SMALL, 7, y, UI_KIT_TEXT, UI_KIT_SHADOW, sLevelUpRows[i].name);
        UiKit_Print(B_WIN_LEVEL_UP_BOX, FONT_SMALL, end - 6 - GetStringWidth(FONT_SMALL, text, 0), y,
                    color, UI_KIT_SHADOW, text);
    }
}
