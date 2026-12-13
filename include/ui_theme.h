#ifndef GUARD_UI_THEME_H
#define GUARD_UI_THEME_H

// COLOR option (docs/plans/ui-theme.md): the interface colors of Gold, Silver
// and Crystal, each in a light and a dark variant picked by DARK UI.
// Stored in ExtraOptions.uiTheme (2 bits): zero is DEFAULT, the look every
// screen had before the option, so older saves keep it.
enum UiTheme
{
    UI_THEME_DEFAULT,
    UI_THEME_GOLD,
    UI_THEME_SILVER,
    UI_THEME_CRYSTAL,
    UI_THEME_COUNT,
};

// The eight roles of a theme. Each screen maps them onto the palette entries
// its own .4bpp uses (counted there, CLAUDE.md §2): a role is a meaning, not
// a palette index.
enum UiThemeColor
{
    UI_COLOR_FRAME_DARK,  // outer border
    UI_COLOR_FRAME,       // frame body
    UI_COLOR_FRAME_LIGHT, // frame highlight, inner line
    UI_COLOR_BG,          // window fill
    UI_COLOR_TEXT,
    UI_COLOR_SHADOW,      // text shadow
    UI_COLOR_ACCENT,      // cursor
    UI_COLOR_SELECT,      // selected row
    UI_COLOR_COUNT,
};

enum UiTheme GetUiTheme(void);

// The colors of the current theme in the current light/dark mode, or NULL
// with DEFAULT: then every screen keeps the palettes it loads today.
const u16 *GetUiThemeColors(void);

// While suspended, GetUiThemeColors() answers as DEFAULT. For a caller that
// loads the shared std frame around a window printed with its own palette
// (the move description in battle prints with battle palette 5): a themed
// frame interior would not match that window's fill.
void SuspendUiTheme(bool32 suspend);

#endif // GUARD_UI_THEME_H
