#include "global.h"
#include "battle.h"
#include "battle_bg.h"
#include "battle_message.h"
#include "battle_panel.h"
#include "malloc.h"
#include "move.h"
#include "string_util.h"
#include "text.h"
#include "ui_kit.h"
#include "ui_theme.h"
#include "window.h"
#include "test/test.h"
#include "constants/moves.h"
#include "contrast.h"

static void SetTheme(u32 theme, bool32 dark)
{
    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
}

TEST("Battle panel: every move's name fits in its strip")
{
    for (enum Move move = MOVE_NONE + 1; move < MOVES_COUNT_ALL; move++)
    {
        const u8 *name = GetMoveName(move);
        u32 width = move < MOVES_COUNT ? BATTLE_PANEL_MOVE_TEXT_WIDTH : BATTLE_PANEL_ZMOVE_TEXT_WIDTH;

        EXPECT_LE(GetStringWidth(BattlePanel_GetStripFont(name, width), name, 0), width);
    }
    // Max Moves take the place of the four names.
    for (enum Move move = FIRST_MAX_MOVE; move <= LAST_MAX_MOVE; move++)
        EXPECT_LE(GetStringWidth(BattlePanel_GetStripFont(GetMoveName(move), BATTLE_PANEL_MOVE_TEXT_WIDTH), GetMoveName(move), 0),
                  BATTLE_PANEL_MOVE_TEXT_WIDTH);
}

TEST("Battle panel: every move's description fits in the move info")
{
    for (enum Move move = MOVE_NONE + 1; move < MOVES_COUNT; move++)
    {
        const u8 *text = GetMoveDescription(move);
        u32 lines = 1;

        for (const u8 *c = text; *c != EOS; c++)
            lines += *c == CHAR_NEWLINE;
        EXPECT_LE(lines, 2);
        EXPECT_LE(GetStringWidth(GetFontIdToFit(text, FONT_NARROW, 0, BATTLE_PANEL_INFO_TEXT_WIDTH), text, 0), BATTLE_PANEL_INFO_TEXT_WIDTH);
    }
}

TEST("Battle panel: the commands and the widest nickname fit")
{
    const u8 *prompt = COMPOUND_STRING("What will\nMMMMMMMMMMMM do?");

    for (u32 i = 0; i < 4; i++)
    {
        EXPECT_LE(GetStringWidth(BattlePanel_GetStripFont(gBattlePanelActions[i], BATTLE_PANEL_ACTION_TEXT_WIDTH), gBattlePanelActions[i], 0), BATTLE_PANEL_ACTION_TEXT_WIDTH);
        EXPECT_LE(GetStringWidth(BattlePanel_GetStripFont(gBattlePanelSafariActions[i], BATTLE_PANEL_ACTION_TEXT_WIDTH), gBattlePanelSafariActions[i], 0), BATTLE_PANEL_ACTION_TEXT_WIDTH);
    }
    EXPECT_LE(GetStringWidth(GetFontIdToFit(prompt, FONT_NORMAL, 0, BATTLE_PANEL_PROMPT_TEXT_WIDTH), prompt, 0), BATTLE_PANEL_PROMPT_TEXT_WIDTH);
}

TEST("Battle panel: in every color and mode its texts can be read")
{
    u32 theme = 0, dark = 0;
    u16 panel[UI_KIT_COLOR_COUNT], info[UI_KIT_COLOR_COUNT], page;

    for (u32 i = 0; i < UI_THEME_COUNT * 2; i++)
        PARAMETRIZE { theme = i / 2; dark = i % 2; }
    SetTheme(theme, dark);

    BattlePanel_GetPalette(panel);
    BattlePanel_GetInfoPalette(info);
    page = panel[BATTLE_PANEL_PAGE];
    EXPECT_EQ(info[BATTLE_PANEL_PAGE], page);
    EXPECT_GE(Contrast(panel[UI_KIT_TEXT], page), 45);
    EXPECT_GE(Contrast(panel[UI_KIT_ACCENT], page), 30);
    EXPECT_GE(Contrast(panel[UI_KIT_WHITE], panel[UI_KIT_TAB]), 45);
    EXPECT_GE(Contrast(panel[UI_KIT_WHITE], panel[UI_KIT_BAND_LIT]), 30);
    EXPECT_GE(Contrast(panel[UI_KIT_WHITE], panel[UI_KIT_BAND_LOW]), 30);
    EXPECT_GE(Contrast(panel[UI_KIT_TEXT], panel[UI_KIT_TAB_LIGHT]), 45);

    EXPECT_GE(Contrast(info[UI_KIT_TEXT], page), 45);
    EXPECT_GE(Contrast(info[BATTLE_INFO_SUPER], page), 45);
    EXPECT_GE(Contrast(info[BATTLE_INFO_NOT_VERY], page), 45);
    EXPECT_GE(Contrast(info[BATTLE_INFO_IMMUNE], page), 45);
    for (u32 state = 0; state < 4; state++)
        EXPECT_GE(Contrast(BattlePanel_GetPpColor(state), page), 45);
}

static u32 GetPixel(u32 windowId, u32 x, u32 y)
{
    const struct Window *window = &gWindows[windowId];
    u32 pair = window->tileData[(y / 8 * window->window.width + x / 8) * TILE_SIZE_4BPP + y % 8 * 4 + x % 8 / 2];
    return x % 2 ? pair >> 4 : pair & 0xF;
}

static u32 CountPixels(u32 windowId, u32 color)
{
    u32 count = 0;

    for (u32 y = 0; y < gWindows[windowId].window.height * 8u; y++)
        for (u32 x = 0; x < WindowWidthPx(windowId); x++)
            count += GetPixel(windowId, x, y) == color;
    return count;
}

TEST("Battle panel: the cursor changes a strip's colors and leaves its text and the others")
{
    static const u8 sName[] = _("MMMM"); // a COMPOUND_STRING in the loop would end with each turn of it
    const u8 *names[MAX_MON_MOVES];
    u8 *drawn;
    u32 size;

    BattleInitBgsAndWindows();
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        names[i] = sName;
    BattlePanel_DrawMoves(names);
    size = 22 * 6 * TILE_SIZE_4BPP;
    drawn = Alloc(size);
    memcpy(drawn, gWindows[B_WIN_MOVE_NAME_1].tileData, size);

    // The ends of the second strip of the first row, from x 94 to 173.
    EXPECT_EQ(GetPixel(B_WIN_MOVE_NAME_1, 94, 5), UI_KIT_TAB);
    BattlePanel_SetMove(1, BATTLE_STRIP_CHOSEN);
    EXPECT_EQ(GetPixel(B_WIN_MOVE_NAME_1, 94, 5), UI_KIT_BAND_LIT);
    EXPECT_EQ(GetPixel(B_WIN_MOVE_NAME_1, 173, 5), UI_KIT_BAND_LOW);
    EXPECT_EQ(GetPixel(B_WIN_MOVE_NAME_1, 174, 5), UI_KIT_BASE);
    EXPECT_EQ(GetPixel(B_WIN_MOVE_NAME_1, 10, 5), UI_KIT_TAB);
    BattlePanel_SetMove(1, BATTLE_STRIP_HELD);
    EXPECT_EQ(GetPixel(B_WIN_MOVE_NAME_1, 94, 5), UI_KIT_TAB_LIGHT);
    BattlePanel_SetMove(1, BATTLE_STRIP_OFF);
    EXPECT_EQ(memcmp(drawn, gWindows[B_WIN_MOVE_NAME_1].tileData, size), 0);

    Free(drawn);
    FreeAllWindowBuffers();
}

TEST("Battle panel: its windows share one buffer and only that one is freed")
{
    static const u8 sView[] = { B_WIN_MOVE_NAME_1, B_WIN_PP, B_WIN_MOVE_TYPE, B_WIN_MOVE_DESCRIPTION };
    const u8 *buffer, *next;

    BattleInitBgsAndWindows();
    buffer = next = gWindows[B_WIN_PANEL_BUFFER].tileData;
    // What is on screen together doesn't overlap, and fills it.
    for (u32 i = 0; i < ARRAY_COUNT(sView); i++)
    {
        const struct Window *window = &gWindows[sView[i]];

        EXPECT_EQ((u32)window->tileData, (u32)next);
        next += window->window.width * window->window.height * TILE_SIZE_4BPP;
    }
    EXPECT_EQ(next - buffer, BATTLE_PANEL_BUFFER_TILES * TILE_SIZE_4BPP);
    EXPECT_EQ((u32)gWindows[B_WIN_ACTION_MENU].tileData, (u32)buffer);
    EXPECT_EQ((u32)gWindows[B_WIN_YESNO].tileData, (u32)buffer);
    EXPECT_EQ((u32)gWindows[B_WIN_LEVEL_UP_BOX].tileData, (u32)buffer);

    // A second free of the buffer would stop the game; a leak fails the test.
    FreeAllWindowBuffers();
    for (u32 i = 0; i < WINDOWS_MAX; i++)
        EXPECT(gWindows[i].tileData == NULL);
}

TEST("Battle panel: the referee of the Battle Arena speaks in the message box")
{
    u32 flags = gBattleTypeFlags;
    const struct WindowTemplate *text, *message;
    u32 ground;

    gBattleTypeFlags = BATTLE_TYPE_ARENA;
    BattleInitBgsAndWindows();
    BattlePutTextOnWindow(COMPOUND_STRING("REFEREE"), ARENA_WIN_JUDGMENT_TEXT);
    ground = GetPixel(ARENA_WIN_JUDGMENT_TEXT, 200, 31);
    DeactivateAllTextPrinters();
    gBattleTypeFlags = flags;
    gBattleScripting.windowsType = B_WIN_TYPE_NORMAL;

    text = &gWindows[ARENA_WIN_JUDGMENT_TEXT].window;
    message = &gWindows[B_WIN_MSG].window;
    EXPECT_EQ(ground, BATTLE_PANEL_PAGE);
    EXPECT_EQ(text->tilemapLeft, message->tilemapLeft);
    EXPECT_EQ(text->tilemapTop, message->tilemapTop);
    EXPECT_EQ(text->baseBlock, message->baseBlock);
    EXPECT_EQ(text->paletteNum, message->paletteNum);
    FreeAllWindowBuffers();
}

TEST("Battle panel: the effectiveness mark follows the target without taking PP and type away")
{
    u32 pp, type;

    BattleInitBgsAndWindows();
    BattlePanel_DrawInfoBox();
    BattlePanel_DrawPp(COMPOUND_STRING("10/10"));
    BattlePanel_DrawType(TYPE_FIRE);
    pp = CountPixels(B_WIN_PP, BATTLE_INFO_PP);
    type = gWindows[B_WIN_MOVE_TYPE].tileData[20];
    EXPECT_GT(pp, 0);

    BattlePanel_DrawMark(BATTLE_MARK_SUPER);
    EXPECT_GT(CountPixels(B_WIN_PP, BATTLE_INFO_SUPER), 0);
    BattlePanel_DrawMark(BATTLE_MARK_NOT_VERY);
    EXPECT_EQ(CountPixels(B_WIN_PP, BATTLE_INFO_SUPER), 0);
    EXPECT_GT(CountPixels(B_WIN_PP, BATTLE_INFO_NOT_VERY), 0);
    EXPECT_EQ(CountPixels(B_WIN_PP, BATTLE_INFO_PP), pp);
    EXPECT_EQ(gWindows[B_WIN_MOVE_TYPE].tileData[20], type);
    FreeAllWindowBuffers();
}

TEST("Battle panel: the VS cards are the panel's page, their Balls readable on it")
{
    u32 theme = 0, dark = 0;
    u16 panel[UI_KIT_COLOR_COUNT], cards[UI_KIT_COLOR_COUNT];

    for (u32 i = 0; i < UI_THEME_COUNT * 2; i++)
        PARAMETRIZE { theme = i / 2; dark = i % 2; }
    SetTheme(theme, dark);

    BattlePanel_GetPalette(panel);
    BattlePanel_GetVsPalette(cards);
    // The names are written in a window of the panel's page, over the card.
    EXPECT_EQ(cards[2], panel[BATTLE_PANEL_PAGE]);
    EXPECT_GE(Contrast(cards[15], cards[2]), 45);
    // The edge between the frame and the page.
    EXPECT_GE(Contrast(cards[3], cards[2]), 30);
}
