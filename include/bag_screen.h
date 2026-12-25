#ifndef GUARD_BAG_SCREEN_H
#define GUARD_BAG_SCREEN_H

// The look of the Bag (plan docs/plans/ui-restyle.md, phase 6): the panel
// drawn with the UI kit behind the list and the description, and the colors
// of the text over it. The logic of the Bag stays in item_menu.c.

#include "list_menu.h"
#include "ui_kit.h"

#define BAG_ROWS_SHOWN      6
#define BAG_ROW_HEIGHT      16
#define BAG_LIST_TOP        16      // screen y of the list window
#define BAG_BAR_TOP         112     // description bar
#define BAG_HINTS_Y         147
// The dark panel on the left: its right edge at the top, a pixel less every two
// rows. The bag is in the middle of its height, at 80% to fit there: of the sizes
// around it, the one that keeps the seams of the picture.
#define BAG_PANEL_RIGHT     96
#define BAG_SPRITE_X        32      // centre
#define BAG_SPRITE_Y        63
#define BAG_SPRITE_SCALE    205     // of 256
#define BAG_BALL_X          18
#define BAG_BALL_Y          131
#define BAG_DESC_X          40
#define BAG_DESC_WIDTH      196     // pixels for the description text
#define BAG_DESC_LINE_STEP  14

// The tiles of BG 2.
#define BAG_CHAR_BASE       2
#define BAG_TILE_HEADER     1       // 60 tiles
#define BAG_TILE_LEFT       61      // 132
#define BAG_TILE_LIST       193     // 228, the only window that stays
#define BAG_TILE_BAR        421     // 180
#define BAG_LIST_TILE_LEFT  11
#define BAG_LIST_TILE_WIDTH (DISPLAY_TILE_WIDTH - BAG_LIST_TILE_LEFT)

// Entries of the list's palette that the badges need: the HM badge and the
// SELECT badges are drawn with fixed colors (.claude/rules/bag.md).
#define BAG_BADGE_PINK      15
#define BAG_BADGE_VIOLET    11
#define BAG_BADGE_BLUE      13
#define BAG_BADGE_RED       5

// Which buttons the bar names.
enum BagHints
{
    BAG_HINTS_USE,      // field and battle
    BAG_HINTS_CHOOSE,   // giving, selling, depositing...
    BAG_HINTS_BUY,      // the shop
    BAG_HINTS_COUNT,
};

extern const u8 gBagMoveDataColors[3];
extern const u8 *const gBagHintTexts[BAG_HINTS_COUNT];

void BagScreen_GetRowPalette(u16 *palette);
// Copies text into dst without its line breaks and breaks it again over the
// width of the bar; returns the font it takes to fit two lines there.
u32 BagScreen_FormatDescription(u8 *dst, const u8 *text);
// listWindowId: the window of BG 2 behind the list, at BAG_LIST_TILE_LEFT.
// The text of the bar in a window over it, broken again over its width.
void BagScreen_PrintDescription(u32 windowId, const u8 *text);
void BagScreen_Init(u32 listWindowId);
void BagScreen_DrawPanel(u32 listWindowId, const u8 *pocketName, u32 pocket, u32 pocketCount,
                         bool32 showPips, const u8 *hints);
// The description bar with its ball and buttons; bare when hints is NULL.
void BagScreen_DrawBar(const u8 *hints);
// The band under the chosen row of the list, or none when row is negative.
void BagScreen_DrawRowBand(u32 listWindowId, s32 row);
u32 BagScreen_GetRowFont(const struct ListMenuTemplate *template, const u8 *name);
void BagScreen_DrawScrollBar(u32 listWindowId, u32 scroll, u32 shown, u32 total);

#endif // GUARD_BAG_SCREEN_H
