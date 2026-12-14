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

// Channel-wise mix a + (b - a) * num / 8, for the shades between two roles
// that a graphic needs and the eight roles do not name.
u16 MixUiThemeColor(u16 a, u16 b, u32 num);

// One palette entry painted from the theme: role a mixed num/8 of the way
// towards role b (num 0: role a alone). Each screen lists the entries it
// counted on its own .4bpp files.
struct UiThemeEntry
{
    u8 index;
    u8 role;
    u8 mixRole;
    u8 mix;
};

#define UI_THEME_ENTRY(i, r)            { (i), UI_COLOR_##r, UI_COLOR_##r, 0 }
#define UI_THEME_MIX(i, r, r2, n)       { (i), UI_COLOR_##r, UI_COLOR_##r2, (n) }

// Writes the listed entries of a 16-color palette (theme: a row of
// GetUiThemeColors(), or any table of UI_COLOR_COUNT colors).
void ApplyUiThemeEntries(u16 *palette, const u16 *theme, const struct UiThemeEntry *entries, u32 count);

// The same on a BG palette already loaded with LoadPalette: reads it back from
// gPlttBufferUnfaded and loads it again, for screens that patch the palette
// they loaded instead of loading a whole new one.
void ApplyUiThemeToLoadedBgPalette(u32 palNum, const u16 *theme, const struct UiThemeEntry *entries, u32 count);

// Recolors the palettes the options and challenge menus just loaded (backdrop,
// text at pal 1, user frame at pal 7); a no-op with DEFAULT.
void ApplyUiThemeOptionMenuPalettes(void);

#endif // GUARD_UI_THEME_H
