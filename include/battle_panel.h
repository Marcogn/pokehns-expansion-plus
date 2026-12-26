#ifndef GUARD_BATTLE_PANEL_H
#define GUARD_BATTLE_PANEL_H

#include "ui_kit.h"

// The bottom panel of the battle in the look of the UI kit: ground of the
// messages, commands, moves, Yes/No, level-up and move info. All of it is
// drawn on the windows of battle_bg.c; B_WIN_MSG, the names of the VS screen
// and the Arena's windows still go through BattlePutTextOnWindow.
//
// Entry 0 is transparent there and shows the battle behind, so the page's
// color sits on UI_KIT_LINE, which this panel has no use for.
#define BATTLE_PANEL_PAGE   UI_KIT_LINE

// Palette of the PP and type box, of the Arena's texts and of the VS names:
// the same roles, with the entries they don't draw with taken by the numbers
// and marks that change color.
#define BATTLE_INFO_PAL_NUM 5
enum BattleInfoColor
{
    BATTLE_INFO_PP = UI_KIT_DIM,
    BATTLE_INFO_SUPER = UI_KIT_TAB,
    BATTLE_INFO_NOT_VERY = UI_KIT_BAND_LOW,
    BATTLE_INFO_IMMUNE = UI_KIT_BAND_LIT,
};
// The type's icon: its three OBJ palettes don't fit in the one above.
#define BATTLE_TYPE_PAL_NUM 13

// The widest text of each strip; GetFontIdToFit picks the font.
#define BATTLE_PANEL_PROMPT_TEXT_WIDTH  96
#define BATTLE_PANEL_ACTION_TEXT_WIDTH  46
#define BATTLE_PANEL_MOVE_TEXT_WIDTH    70
#define BATTLE_PANEL_ZMOVE_TEXT_WIDTH   150
#define BATTLE_PANEL_INFO_TEXT_WIDTH    138

enum BattlePanelStrip
{
    BATTLE_STRIP_OFF,
    BATTLE_STRIP_CHOSEN,
    BATTLE_STRIP_HELD,      // the move picked up to swap it
};

enum BattlePanelMark
{
    BATTLE_MARK_NONE,
    BATTLE_MARK_NORMAL,
    BATTLE_MARK_SUPER,
    BATTLE_MARK_NOT_VERY,
    BATTLE_MARK_IMMUNE,
};

// What B_WIN_PANEL_BUFFER holds: moves, PP, type and move info together.
#define BATTLE_PANEL_BUFFER_TILES   (22 * 6 + 8 * 6 + 4 * 2 + 20 * 7)
#define BATTLE_PANEL_BUFFER_TEMPLATE \
    {.bg = 0, .tilemapLeft = 0, .tilemapTop = 0, .width = 4, .height = BATTLE_PANEL_BUFFER_TILES / 4, .paletteNum = 0, .baseBlock = 0}

extern const u8 *const gBattlePanelActions[4];
extern const u8 *const gBattlePanelSafariActions[4];

void BattlePanel_InitWindows(void);
void BattlePanel_GetPalette(u16 *palette);
void BattlePanel_GetInfoPalette(u16 *palette);
// The cards of a link battle's VS screen (graphics/battle_transitions/vs_frame.png).
void BattlePanel_GetVsPalette(u16 *palette);
u16 BattlePanel_GetPpColor(u32 ppState);
void LoadBattlePanelPalette(void);
void LoadBattlePanelWindowPalettes(void);

u32 BattlePanel_GetStripFont(const u8 *text, u32 width);
void BattlePanel_DrawActions(const u8 *prompt, const u8 *const labels[4]);
void BattlePanel_DrawActionPrompt(const u8 *prompt);
void BattlePanel_SetAction(u32 action, enum BattlePanelStrip state);

void BattlePanel_DrawMoves(const u8 *const names[MAX_MON_MOVES]);
void BattlePanel_DrawZMove(const u8 *name, const u8 *effect);
void BattlePanel_SetMove(u32 slot, enum BattlePanelStrip state);

// The box next to the moves. Drawing it, or the prompt in its place, takes
// everything away; the other three only draw their own part.
void BattlePanel_DrawInfoBox(void);
void BattlePanel_DrawMark(enum BattlePanelMark mark);
void BattlePanel_DrawSwitchPrompt(void);
void BattlePanel_DrawPp(const u8 *text);
void BattlePanel_DrawType(enum Type type);

void BattlePanel_DrawMoveInfo(u32 power, u32 accuracy, const u8 *description);
void BattlePanel_ClearMoveInfo(void);

void BattlePanel_DrawYesNo(void);
void BattlePanel_ClearYesNo(void);
void BattlePanel_SetYesNo(u32 choice, enum BattlePanelStrip state);

// before NULL: the new values; else how much each one changed. Both are in
// the order of enum Stat.
void BattlePanel_DrawLevelUp(u32 level, const u16 *before, const u16 *after);

#endif // GUARD_BATTLE_PANEL_H
