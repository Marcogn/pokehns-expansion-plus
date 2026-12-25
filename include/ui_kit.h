#ifndef GUARD_UI_KIT_H
#define GUARD_UI_KIT_H

// The look of the Start menu's strip, the item wheel and the catch panel, as
// a set of parts any full-screen menu can draw itself with (plan
// docs/plans/ui-restyle.md). Everything is drawn in software on a window's
// pixels with one 16-color palette, whose entries are the roles below.

// One BG palette. Entry 0 is a window's transparent pixel; loaded in palette 0
// it is also the backdrop, so the page shows wherever nothing is drawn.
// 1 and 2 are where the {A_BUTTON} glyphs are drawn (keypad_icons.png); 10-15
// are the entries of graphics/strip_start_menu/bg.pal.
enum UiKitColor
{
    UI_KIT_PAGE,        // the page behind everything
    UI_KIT_WHITE,       // text on the dark parts and on the bands
    UI_KIT_GREY,        // its shadow; fill of a tab that can't be changed
    UI_KIT_SHADOW,      // shadow of the text on the page
    UI_KIT_ACCENT,      // a word that stands out on the page
    UI_KIT_GLOW,        // a word that stands out on the dark parts
    UI_KIT_TEXT,        // text on the page
    UI_KIT_DIM,         // text on the page that is not chosen, or locked
    UI_KIT_BAND_DIM,    // the same on the selected row
    UI_KIT_LINE,        // the page's stripes and every other row
    UI_KIT_BASE,        // header, description, hints
    UI_KIT_TAB,         // tab on them
    UI_KIT_BAND_LOW,    // selected row, right part
    UI_KIT_BAND_LIT,    // selected row, left part; a chosen tab
    UI_KIT_RIM,         // edge of the light tab
    UI_KIT_TAB_LIGHT,   // light tab: its text is UI_KIT_TEXT
    UI_KIT_COLOR_COUNT,
};

// Which ends of a band are oblique. The slant is always "/".
#define UI_KIT_LEAN_NONE    0
#define UI_KIT_LEAN_LEFT    (1 << 0)
#define UI_KIT_LEAN_RIGHT   (1 << 1)
#define UI_KIT_LEAN_BOTH    (UI_KIT_LEAN_LEFT | UI_KIT_LEAN_RIGHT)

#define UI_KIT_HEADER_HEIGHT    16
#define UI_KIT_PAGE_TILES       12

// The palette for the current COLOR and DARK UI. Unlike GetUiThemeColors(),
// DEFAULT has its own colors, light and dark.
void UiKit_GetPalette(u16 *palette);
void UiKit_LoadPalette(u32 palNum);
// The one of COLOR on DEFAULT, light or dark whatever the options say.
const u16 *UiKit_GetDefaultPalette(bool32 dark);

// The striped page: UI_KIT_PAGE_TILES tiles at baseTile and the whole tilemap
// of the BG, which has to have a buffer.
void UiKit_LoadPage(u32 bg, u32 baseTile, u32 palNum);

// Rows y0 to y1 included, columns x0 to x1 included at the top row, one pixel
// further left every two rows. Clipped to the window.
void UiKit_FillLean(u32 windowId, s32 x0, s32 y0, s32 x1, s32 y1, u32 color, u32 lean);
void UiKit_FillRect(u32 windowId, s32 x0, s32 y0, s32 x1, s32 y1, u32 color);
void UiKit_DrawBand(u32 windowId, s32 x0, s32 y0, s32 x1, s32 y1);
// Turns the ground of a row that is already drawn into a stripe or back into
// the page, around its text: for the rows of a list that scrolls, so that the
// stripes stay where they are. Inside the window, with both ends oblique.
void UiKit_SetStripe(u32 windowId, s32 x0, s32 y0, s32 x1, s32 y1, bool32 on);
// Ring in the band's colors, or grey when off, around a disc of insideColor.
void UiKit_DrawBall(u32 windowId, s32 centerX, s32 centerY, s32 radius, bool32 on, u32 insideColor);

void UiKit_Print(u32 windowId, u32 fontId, s32 x, s32 y, u32 color, u32 shadow, const u8 *text);
// The bar at the top of the window: name of the screen or page, one pip per
// page (none with a single one) and a light tab on the right (NULL: none).
void UiKit_DrawHeader(u32 windowId, const u8 *title, u32 page, u32 pageCount, const u8 *right);
// Buttons and what they do, right-aligned on a dark bar of the window from
// row y on. The text holds the {A_BUTTON} glyphs.
void UiKit_DrawHints(u32 windowId, s32 y, const u8 *text);

// Cursor of a list, with the rules of list_menu.c: past the middle row the
// list moves instead of the cursor.
struct UiKitList
{
    u8 count;
    u8 shown;
    u8 scroll;
    u8 row;
};

// One step up or down; with wrap, from one end to the other. FALSE if nothing
// moved.
bool32 UiKitList_Move(struct UiKitList *list, bool32 down, bool32 wrap);
static inline u32 UiKitList_GetSelected(const struct UiKitList *list)
{
    return list->scroll + list->row;
}

#endif // GUARD_UI_KIT_H
