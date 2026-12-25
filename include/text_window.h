#ifndef GUARD_TEXT_WINDOW_H
#define GUARD_TEXT_WINDOW_H

#define WINDOW_FRAMES_COUNT 22

// FRAME TYPE 21 (index 20): double square line, a nod to Game Boy Color Gold
// and Silver. It also changes the dialogue box (D4).
#define WINDOW_FRAME_GBC 20

// FRAME TYPE 22: the START menu's look (plan ui-restyle, D9 and D10). It also
// changes the dialogue box, the name plate, the signs, and turns the choices
// made on the field into strips with no box (menu.c). A new game starts on it.
// The number is in the saves, like every other: it never changes.
#define WINDOW_FRAME_SLANT 21

// Every one of the 22 window frames in graphics/text_window/ fills its interior
// with entry 14, and in every one of them that entry is pure white.
#define USER_WINDOW_FRAME_FILL_PAL_INDEX 14

// Background of every dark UI box, in battle and out of it.
#define DARK_UI_BG_COLOR RGB(5, 5, 5)

struct TilesPal
{
    const u8 *tiles;
    const u16 *pal;
};

extern const u8 gTextWindowFrame1_Gfx[];
extern const u16 gTextWindowFrame1_Pal[];

const struct TilesPal *GetWindowFrameTilesPal(u8 id);
bool32 IsSlantFrame(void);
void LoadMessageBoxGfx(u8 windowId, u16 destOffset, u8 palOffset);
void LoadStdWindowGfx(u8 windowId, u16 tileStart, u8 palette);
void LoadSignBoxGfx(u8 windowId, u16 destOffset, u8 palOffset);
void LoadWindowGfx(u8 windowId, u8 frameId, u16 destOffset, u8 palOffset);
void LoadUserWindowBorderGfx(u8 windowId, u16 destOffset, u8 palOffset);
void LoadUserWindowBorderGfx_(u8 windowId, u16 destOffset, u8 palOffset);
void LoadSlantWindowBorderGfx(u8 windowId, u16 destOffset, u8 palOffset);
void LoadUserWindowBorderGfxOnBg(u8 bg, u16 destOffset, u8 palOffset);
void DrawTextBorderOuter(u8 windowId, u16 tileNum, u8 palNum);
void DrawTextBorderInner(u8 windowId, u16 tileNum, u8 palNum);
void rbox_fill_rectangle(u8 windowId);
const u16 *GetTextWindowPalette(u8 id);
const u16 *GetOverworldTextboxPalettePtr(void);
void LoadSignPostWindowFrameGfx(void);
// Dark UI and COLOR theme on the two halves of a box (see text_window.c):
// call them only where both the frame and its text palette are loaded.
void ApplyUiThemeTextPalette(u16 palOffset);
void ApplyUiThemeMessageBoxPalette(u16 palOffset);
void ApplyUiThemeSignpostPalette(u16 palOffset);
void ApplyUiThemeWindowFramePalette(u16 palOffset);
void ApplyUiThemeWindowFramePaletteForType(u16 palOffset, u8 frameType);
void ApplyDarkUiBoxPalettes(u16 textPalOffset, u16 messageBoxPalOffset, u16 framePalOffset);

#endif // GUARD_TEXT_WINDOW_H
