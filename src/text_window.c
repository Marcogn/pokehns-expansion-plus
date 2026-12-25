#include "global.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "palette.h"
#include "bg.h"
#include "graphics.h"
#include "menu.h"
#include "option_menu.h"
#include "ui_kit.h"
#include "ui_theme.h"
#include "constants/rgb.h"

static const u16 sStdTextWindow_Gfx[]  = INCBIN_U16("graphics/text_window/std.4bpp");

const u8 gTextWindowFrame1_Gfx[] = INCBIN_U8("graphics/text_window/1.4bpp");
static const u8 sTextWindowFrame2_Gfx[] = INCBIN_U8("graphics/text_window/2.4bpp");
static const u8 sTextWindowFrame3_Gfx[] = INCBIN_U8("graphics/text_window/3.4bpp");
static const u8 sTextWindowFrame4_Gfx[] = INCBIN_U8("graphics/text_window/4.4bpp");
static const u8 sTextWindowFrame5_Gfx[] = INCBIN_U8("graphics/text_window/5.4bpp");
static const u8 sTextWindowFrame6_Gfx[] = INCBIN_U8("graphics/text_window/6.4bpp");
static const u8 sTextWindowFrame7_Gfx[] = INCBIN_U8("graphics/text_window/7.4bpp");
static const u8 sTextWindowFrame8_Gfx[] = INCBIN_U8("graphics/text_window/8.4bpp");
static const u8 sTextWindowFrame9_Gfx[] = INCBIN_U8("graphics/text_window/9.4bpp");
static const u8 sTextWindowFrame10_Gfx[] = INCBIN_U8("graphics/text_window/10.4bpp");
static const u8 sTextWindowFrame11_Gfx[] = INCBIN_U8("graphics/text_window/11.4bpp");
static const u8 sTextWindowFrame12_Gfx[] = INCBIN_U8("graphics/text_window/12.4bpp");
static const u8 sTextWindowFrame13_Gfx[] = INCBIN_U8("graphics/text_window/13.4bpp");
static const u8 sTextWindowFrame14_Gfx[] = INCBIN_U8("graphics/text_window/14.4bpp");
static const u8 sTextWindowFrame15_Gfx[] = INCBIN_U8("graphics/text_window/15.4bpp");
static const u8 sTextWindowFrame16_Gfx[] = INCBIN_U8("graphics/text_window/16.4bpp");
static const u8 sTextWindowFrame17_Gfx[] = INCBIN_U8("graphics/text_window/17.4bpp");
static const u8 sTextWindowFrame18_Gfx[] = INCBIN_U8("graphics/text_window/18.4bpp");
static const u8 sTextWindowFrame19_Gfx[] = INCBIN_U8("graphics/text_window/19.4bpp");
static const u8 sTextWindowFrame20_Gfx[] = INCBIN_U8("graphics/text_window/20.4bpp");
static const u8 sTextWindowFrame21_Gfx[] = INCBIN_U8("graphics/text_window/21.4bpp");
static const u8 sTextWindowFrame22_Gfx[] = INCBIN_U8("graphics/text_window/22.4bpp");

const u16 gTextWindowFrame1_Pal[] = INCBIN_U16("graphics/text_window/1.gbapal");
static const u16 sTextWindowFrame2_Pal[] = INCBIN_U16("graphics/text_window/2.gbapal");
static const u16 sTextWindowFrame3_Pal[] = INCBIN_U16("graphics/text_window/3.gbapal");
static const u16 sTextWindowFrame4_Pal[] = INCBIN_U16("graphics/text_window/4.gbapal");
static const u16 sTextWindowFrame5_Pal[] = INCBIN_U16("graphics/text_window/5.gbapal");
static const u16 sTextWindowFrame6_Pal[] = INCBIN_U16("graphics/text_window/6.gbapal");
static const u16 sTextWindowFrame7_Pal[] = INCBIN_U16("graphics/text_window/7.gbapal");
static const u16 sTextWindowFrame8_Pal[] = INCBIN_U16("graphics/text_window/8.gbapal");
static const u16 sTextWindowFrame9_Pal[] = INCBIN_U16("graphics/text_window/9.gbapal");
static const u16 sTextWindowFrame10_Pal[] = INCBIN_U16("graphics/text_window/10.gbapal");
static const u16 sTextWindowFrame11_Pal[] = INCBIN_U16("graphics/text_window/11.gbapal");
static const u16 sTextWindowFrame12_Pal[] = INCBIN_U16("graphics/text_window/12.gbapal");
static const u16 sTextWindowFrame13_Pal[] = INCBIN_U16("graphics/text_window/13.gbapal");
static const u16 sTextWindowFrame14_Pal[] = INCBIN_U16("graphics/text_window/14.gbapal");
static const u16 sTextWindowFrame15_Pal[] = INCBIN_U16("graphics/text_window/15.gbapal");
static const u16 sTextWindowFrame16_Pal[] = INCBIN_U16("graphics/text_window/16.gbapal");
static const u16 sTextWindowFrame17_Pal[] = INCBIN_U16("graphics/text_window/17.gbapal");
static const u16 sTextWindowFrame18_Pal[] = INCBIN_U16("graphics/text_window/18.gbapal");
static const u16 sTextWindowFrame19_Pal[] = INCBIN_U16("graphics/text_window/19.gbapal");
static const u16 sTextWindowFrame20_Pal[] = INCBIN_U16("graphics/text_window/20.gbapal");
static const u16 sTextWindowFrame21_Pal[] = INCBIN_U16("graphics/text_window/21.gbapal");
static const u16 sTextWindowFrame22_Pal[] = INCBIN_U16("graphics/text_window/22.gbapal");

static const u8 sMessageBoxSlant_Gfx[] = INCBIN_U8("graphics/text_window/hns/message_box_22.4bpp");

static const u16 sTextWindowPalettes[][16] =
{
    INCBIN_U16("graphics/text_window/message_box.gbapal"),
    INCBIN_U16("graphics/text_window/text_pal1.gbapal"),
    INCBIN_U16("graphics/text_window/text_pal2.gbapal"),
    INCBIN_U16("graphics/text_window/text_pal3.gbapal"),
    INCBIN_U16("graphics/text_window/text_pal4.gbapal")
};

static const struct TilesPal sWindowFrames[WINDOW_FRAMES_COUNT] =
{
    {gTextWindowFrame1_Gfx, gTextWindowFrame1_Pal},
    {sTextWindowFrame2_Gfx, sTextWindowFrame2_Pal},
    {sTextWindowFrame3_Gfx, sTextWindowFrame3_Pal},
    {sTextWindowFrame4_Gfx, sTextWindowFrame4_Pal},
    {sTextWindowFrame5_Gfx, sTextWindowFrame5_Pal},
    {sTextWindowFrame6_Gfx, sTextWindowFrame6_Pal},
    {sTextWindowFrame7_Gfx, sTextWindowFrame7_Pal},
    {sTextWindowFrame8_Gfx, sTextWindowFrame8_Pal},
    {sTextWindowFrame9_Gfx, sTextWindowFrame9_Pal},
    {sTextWindowFrame10_Gfx, sTextWindowFrame10_Pal},
    {sTextWindowFrame11_Gfx, sTextWindowFrame11_Pal},
    {sTextWindowFrame12_Gfx, sTextWindowFrame12_Pal},
    {sTextWindowFrame13_Gfx, sTextWindowFrame13_Pal},
    {sTextWindowFrame14_Gfx, sTextWindowFrame14_Pal},
    {sTextWindowFrame15_Gfx, sTextWindowFrame15_Pal},
    {sTextWindowFrame16_Gfx, sTextWindowFrame16_Pal},
    {sTextWindowFrame17_Gfx, sTextWindowFrame17_Pal},
    {sTextWindowFrame18_Gfx, sTextWindowFrame18_Pal},
    {sTextWindowFrame19_Gfx, sTextWindowFrame19_Pal},
    {sTextWindowFrame20_Gfx, sTextWindowFrame20_Pal},
    [WINDOW_FRAME_GBC] = {sTextWindowFrame21_Gfx, sTextWindowFrame21_Pal},
    [WINDOW_FRAME_SLANT] = {sTextWindowFrame22_Gfx, sTextWindowFrame22_Pal},
};

static const u16 sTextWindowDexNavFrame[] = INCBIN_U16("graphics/text_window/dexnav_pal.gbapal");
static const struct TilesPal sDexNavWindowFrame = {gTextWindowFrame1_Gfx, sTextWindowDexNavFrame};

// code
bool32 IsSlantFrame(void)
{
    return gSaveBlock2Ptr->optionsWindowFrameType == WINDOW_FRAME_SLANT;
}

const struct TilesPal *GetWindowFrameTilesPal(u8 id)
{
    if (id >= WINDOW_FRAMES_COUNT)
        return &sWindowFrames[0];
    else
        return &sWindowFrames[id];
}

// ---------------------------------------------------------------------------
// Dark UI: dialogue boxes, signposts and menu windows
//
// Soulgold has nothing to take here: its dark option only covers battle and
// the Bag, and its message box stays white either way. The values are derived
// from HnS's own files instead, with the background shared with the dark
// battle UI so the two look like one theme.
//
//  - Text is printed with entries 1 (background), 2 (glyph) and 3 (shadow);
//    the coloured placeholders use the glyph/shadow pairs 4/5, 6/7 and 8/9.
//    On a dark background the glyph has to be the light half of each pair and
//    the shadow the dark half, so the pairs are re-picked, not swapped.
//  - hns/message_box.4bpp paints the tile behind the text (tile 9) with entry
//    12 and its inner bevel with entry 11; 13 and 14 are the outer border,
//    dark already, and stay as they are.
//  - signpost.4bpp, drawn with text_pal1, uses entry 1 for its interior, 11
//    for the inner bevel and 15 for the outline.
//  - The user frames all fill their interior from entry 14 (see
//    USER_WINDOW_FRAME_FILL_PAL_INDEX).
//
// None of this is applied by the plain loaders above: a box is the frame of
// one palette around a window printed with another, and the two only go dark
// together. Darkening every frame load left screens such as the Bag with a
// dark ring around a white menu, so each caller that loads both halves applies
// both (see LoadMessageBoxAndBorderGfx in menu.c).
// ---------------------------------------------------------------------------

struct DarkTextboxEntry
{
    u8 index;
    u16 color;
};

static const struct DarkTextboxEntry sDarkTextColors[] =
{
    { TEXT_COLOR_WHITE,       DARK_UI_BG_COLOR },  // was RGB(31, 31, 31)
    { TEXT_COLOR_DARK_GRAY,   RGB(28, 28, 28)  },  // was RGB(12, 12, 12)
    { TEXT_COLOR_LIGHT_GRAY,  RGB(1, 1, 1)     },  // was RGB(26, 26, 25)
    { TEXT_COLOR_RED,         RGB(31, 12, 12)  },  // was RGB(28, 1, 1)
    { TEXT_COLOR_LIGHT_RED,   RGB(10, 2, 2)    },  // was RGB(31, 23, 14)
    { TEXT_COLOR_GREEN,       RGB(14, 29, 10)  },  // was RGB(4, 19, 1)
    { TEXT_COLOR_LIGHT_GREEN, RGB(2, 9, 1)     },  // was RGB(18, 30, 18)
    { TEXT_COLOR_BLUE,        RGB(15, 20, 31)  },  // was RGB(6, 10, 25)
    { TEXT_COLOR_LIGHT_BLUE,  RGB(3, 5, 14)    },  // was RGB(20, 24, 30)
};

static const struct DarkTextboxEntry sDarkMessageBoxColors[] =
{
    { 11, RGB(10, 10, 11)   },  // inner bevel, was RGB(28, 29, 28)
    { 12, DARK_UI_BG_COLOR  },  // behind the text, was RGB(31, 31, 31)
};

static const struct DarkTextboxEntry sDarkSignpostColors[] =
{
    { 11, RGB(10, 10, 12)   },  // inner bevel, was RGB(25, 25, 27)
};

static const u16 sDarkUiBgColor = DARK_UI_BG_COLOR;

static void LoadDarkEntries(const struct DarkTextboxEntry *entries, u32 count, u16 palOffset)
{
    u32 i;

    for (i = 0; i < count; i++)
        LoadPalette(&entries[i].color, palOffset + entries[i].index, PLTT_SIZEOF(1));
}

// ---------------------------------------------------------------------------
// COLOR option (docs/plans/ui-theme.md): the same loaders, with the theme's
// eight roles instead of the dark colors. With DEFAULT, GetUiThemeColors()
// is NULL and every function below does exactly what the dark UI did.
// The roles land on the entries counted on this repo's .4bpp files:
//
//  - hns/message_box.4bpp: 13 outer border, 14 frame body, 11 inner bevel,
//    12 behind the text (and 1, two pixels of it).
//  - name_box.4bpp, drawn with the message box palette: 15 body (used by no
//    other window graphic), 13 border, 14 and 11 where it joins the box. The
//    plate itself rewrites 15 and 10 and prints its name with 10/13
//    (field_name_box.c, SetPlateColors, #213): ACCENT below is its default.
//  - signpost.4bpp: 1 interior, 11 inner bevel, 15 outline.
//  - 1.4bpp (FRAME TYPE 1, the only frame the theme recolors, D3): 1 outline,
//    2 inner shadow line, 3 body, 4/5/6 the lighter top and corner strokes,
//    7/8 the rim next to the interior, 14 interior.
// ---------------------------------------------------------------------------

#define THEME(role) (theme[UI_COLOR_##role])

static void LoadThemeEntry(u16 color, u16 palOffset, u32 index)
{
    LoadPalette(&color, palOffset + index, PLTT_SIZEOF(1));
}

// Text background, glyph and shadow from the theme. The colored glyph/shadow
// pairs 4/5, 6/7 and 8/9 keep their meaning: as they are on a light theme,
// re-picked as the dark UI does on a dark one (the pairs are the entries
// after the first three of sDarkTextColors).
static void LoadThemeTextEntries(const u16 *theme, u16 palOffset)
{
    LoadThemeEntry(THEME(BG), palOffset, TEXT_COLOR_WHITE);
    LoadThemeEntry(THEME(TEXT), palOffset, TEXT_COLOR_DARK_GRAY);
    LoadThemeEntry(THEME(SHADOW), palOffset, TEXT_COLOR_LIGHT_GRAY);
    if (IsDarkUiEnabled())
        LoadDarkEntries(&sDarkTextColors[3], ARRAY_COUNT(sDarkTextColors) - 3, palOffset);
}

// FRAME TYPE 22 (WINDOW_FRAME_SLANT): its graphics (docs/plans/ui-restyle/
// frame22.py) take the UI kit's colors, in every COLOR and DARK UI.
//
// message_box_22.4bpp and name_box_22.4bpp: 11 the oblique stripes, 12 behind
// the text (left to the caller: it is the text's own background), 13 the bar
// around, 14 the wedge at the right end, 15 the body of the name plate. A sign
// has the same shape with both ends grey: no one is speaking.
static void LoadSlantBoxEntries(const u16 *kit, u32 stripe, u32 wedge, u16 palOffset)
{
    LoadThemeEntry(kit[stripe], palOffset, 11);
    LoadThemeEntry(kit[UI_KIT_BASE], palOffset, 13);
    LoadThemeEntry(kit[wedge], palOffset, 14);
    LoadThemeEntry(kit[UI_KIT_TAB], palOffset, 15);
}

// 22.4bpp: the kit's entries, but for the inside (14 in every frame) and for
// the second BAND_LOW that menu.c needs on 8.
static void LoadSlantFrameEntries(const u16 *kit, u16 inside, u16 palOffset)
{
    u16 palette[UI_KIT_COLOR_COUNT];

    memcpy(palette, kit, sizeof(palette));
    palette[UI_KIT_BAND_DIM] = kit[UI_KIT_BAND_LOW];
    palette[USER_WINDOW_FRAME_FILL_PAL_INDEX] = inside;
    LoadPalette(&palette[1], palOffset + 1, sizeof(palette) - sizeof(palette[0]));
}

void ApplyUiThemeTextPalette(u16 palOffset)
{
    const u16 *theme = GetUiThemeColors();

    if (theme != NULL)
        LoadThemeTextEntries(theme, palOffset);
    else if (IsDarkUiEnabled())
        LoadDarkEntries(sDarkTextColors, ARRAY_COUNT(sDarkTextColors), palOffset);
}

void ApplyUiThemeMessageBoxPalette(u16 palOffset)
{
    const u16 *theme = GetUiThemeColors();

    if (theme != NULL)
    {
        LoadThemeTextEntries(theme, palOffset);
        LoadThemeEntry(THEME(FRAME_LIGHT), palOffset, 11);
        LoadThemeEntry(THEME(BG), palOffset, 12);
        LoadThemeEntry(THEME(FRAME_DARK), palOffset, 13);
        LoadThemeEntry(THEME(FRAME), palOffset, 14);
        LoadThemeEntry(THEME(ACCENT), palOffset, 15); // name box body
    }
    else if (IsDarkUiEnabled())
    {
        LoadDarkEntries(sDarkTextColors, ARRAY_COUNT(sDarkTextColors), palOffset);
        LoadDarkEntries(sDarkMessageBoxColors, ARRAY_COUNT(sDarkMessageBoxColors), palOffset);
    }
    if (IsSlantFrame())
    {
        u16 kit[UI_KIT_COLOR_COUNT];

        UiKit_GetPalette(kit);
        LoadSlantBoxEntries(kit, UI_KIT_BAND_LIT, UI_KIT_BASE, palOffset);
    }
}

void ApplyUiThemeSignpostPalette(u16 palOffset)
{
    const u16 *theme = GetUiThemeColors();

    if (theme != NULL)
    {
        LoadThemeTextEntries(theme, palOffset);
        LoadThemeEntry(THEME(FRAME_LIGHT), palOffset, 11);
        LoadThemeEntry(THEME(FRAME_DARK), palOffset, 15);
    }
    else if (IsDarkUiEnabled())
    {
        LoadDarkEntries(sDarkTextColors, ARRAY_COUNT(sDarkTextColors), palOffset);
        LoadDarkEntries(sDarkSignpostColors, ARRAY_COUNT(sDarkSignpostColors), palOffset);
    }
    if (IsSlantFrame())
    {
        u16 kit[UI_KIT_COLOR_COUNT];

        UiKit_GetPalette(kit);
        LoadSlantBoxEntries(kit, UI_KIT_RIM, UI_KIT_RIM, palOffset);
        // Behind the text: signpost.4bpp used the text's own background, 1.
        LoadThemeEntry(theme != NULL ? THEME(BG) : IsDarkUiEnabled() ? DARK_UI_BG_COLOR : RGB_WHITE, palOffset, 12);
    }
}

// The user's frame around a window printed with a themed text palette. Only
// TYPE 1, TYPE 21 (the GBC frame) and TYPE 22 take the theme's colors (D3);
// every other frame keeps its own and only its interior follows the text background, as with the dark UI.
void ApplyUiThemeWindowFramePalette(u16 palOffset)
{
    ApplyUiThemeWindowFramePaletteForType(palOffset, gSaveBlock2Ptr->optionsWindowFrameType);
}

// The same for a frame that is not the saved one yet (the OPTIONS menu previews
// each FRAME TYPE as the player cycles through them).
void ApplyUiThemeWindowFramePaletteForType(u16 palOffset, u8 frameType)
{
    const u16 *theme = GetUiThemeColors();

    if (frameType == WINDOW_FRAME_SLANT)
    {
        u16 kit[UI_KIT_COLOR_COUNT];

        UiKit_GetPalette(kit);
        LoadSlantFrameEntries(kit, theme != NULL ? THEME(BG) : IsDarkUiEnabled() ? DARK_UI_BG_COLOR : RGB_WHITE, palOffset);
    }
    else if (theme != NULL)
    {
        if (frameType == 0)
        {
            // Four strokes between body and highlight: eighths keep entry 7,
            // the inner rim, apart from entry 6.
            LoadThemeEntry(THEME(FRAME_DARK), palOffset, 1);                       // was RGB(5, 6, 6)
            LoadThemeEntry(MixUiThemeColor(THEME(FRAME_DARK), THEME(FRAME), 4), palOffset, 2); // was RGB(9, 9, 13)
            LoadThemeEntry(THEME(FRAME), palOffset, 3);                            // was RGB(14, 13, 16)
            LoadThemeEntry(MixUiThemeColor(THEME(FRAME), THEME(FRAME_LIGHT), 2), palOffset, 4); // was RGB(12, 12, 18)
            LoadThemeEntry(MixUiThemeColor(THEME(FRAME), THEME(FRAME_LIGHT), 4), palOffset, 5); // was RGB(14, 14, 21)
            LoadThemeEntry(MixUiThemeColor(THEME(FRAME), THEME(FRAME_LIGHT), 6), palOffset, 6); // was RGB(17, 17, 25)
            LoadThemeEntry(MixUiThemeColor(THEME(FRAME), THEME(FRAME_LIGHT), 7), palOffset, 7); // was RGB(21, 23, 21)
            LoadThemeEntry(THEME(FRAME_LIGHT), palOffset, 8);                      // was RGB(27, 26, 27)
        }
        else if (frameType == WINDOW_FRAME_GBC)
        {
            // 21.4bpp: entry 1 is both lines, entry 3 the gap between them.
            LoadThemeEntry(THEME(FRAME_DARK), palOffset, 1);
            LoadThemeEntry(THEME(FRAME), palOffset, 3);
        }
        LoadThemeEntry(THEME(BG), palOffset, USER_WINDOW_FRAME_FILL_PAL_INDEX);
    }
    else if (IsDarkUiEnabled())
    {
        LoadPalette(&sDarkUiBgColor, palOffset + USER_WINDOW_FRAME_FILL_PAL_INDEX, PLTT_SIZEOF(1));
    }
}

#undef THEME

// The dark UI alone, whatever the COLOR theme, on the three palettes of a
// screen that follows light/dark only (the buy menu, docs/plans/gen8-ui.md D3):
// text, message box and the user's frame, as the dialogue boxes get them.
void ApplyDarkUiBoxPalettes(u16 textPalOffset, u16 messageBoxPalOffset, u16 framePalOffset)
{
    if (!IsDarkUiEnabled())
        return;
    LoadDarkEntries(sDarkTextColors, ARRAY_COUNT(sDarkTextColors), textPalOffset);
    LoadDarkEntries(sDarkTextColors, ARRAY_COUNT(sDarkTextColors), messageBoxPalOffset);
    LoadDarkEntries(sDarkMessageBoxColors, ARRAY_COUNT(sDarkMessageBoxColors), messageBoxPalOffset);
    LoadPalette(&sDarkUiBgColor, framePalOffset + USER_WINDOW_FRAME_FILL_PAL_INDEX, PLTT_SIZEOF(1));
    if (IsSlantFrame())
    {
        LoadSlantBoxEntries(UiKit_GetDefaultPalette(TRUE), UI_KIT_BAND_LIT, UI_KIT_BASE, messageBoxPalOffset);
        LoadSlantFrameEntries(UiKit_GetDefaultPalette(TRUE), DARK_UI_BG_COLOR, framePalOffset);
    }
}

void LoadMessageBoxGfx(u8 windowId, u16 destOffset, u8 palOffset)
{
    bool32 gbc = gSaveBlock2Ptr->optionsWindowFrameType == WINDOW_FRAME_GBC;

    STATIC_ASSERT(sizeof(sMessageBoxSlant_Gfx) == 0x1C0, slantMessageBoxHasFourteenTiles);
    LoadBgTiles(GetWindowAttribute(windowId, WINDOW_BG), IsSlantFrame() ? sMessageBoxSlant_Gfx : gbc ? gMessageBoxGbc_Gfx : gMessageBox_Gfx, 0x1C0, destOffset);
    LoadPalette(GetOverworldTextboxPalettePtr(), palOffset, PLTT_SIZE_4BPP);
    if (gbc)
    {
        // message_box_gbc.4bpp uses the same entries: 13 lines, 14 the gap.
        // DEFAULT gets the neutral grays of 21.png (line = TYPE 1 outline).
        LoadThemeEntry(RGB(5, 6, 6), palOffset, 13);
        LoadThemeEntry(RGB(16, 16, 16), palOffset, 14);
    }
    else if (IsSlantFrame())
    {
        LoadSlantBoxEntries(UiKit_GetDefaultPalette(FALSE), UI_KIT_BAND_LIT, UI_KIT_BASE, palOffset);
    }
}

void LoadStdWindowGfx(u8 windowId, u16 destOffset, u8 palOffset)
{
    LoadBgTiles(GetWindowAttribute(windowId, WINDOW_BG), sStdTextWindow_Gfx, 0x120, destOffset);
    LoadPalette(GetTextWindowPalette(3), palOffset, PLTT_SIZE_4BPP);
}

void LoadSignBoxGfx(u8 windowId, u16 destOffset, u8 palOffset)
{
    LoadBgTiles(GetWindowAttribute(windowId, WINDOW_BG), IsSlantFrame() ? sMessageBoxSlant_Gfx : gSignpostWindow_Gfx, 0x1C0, destOffset);
    LoadPalette(GetTextWindowPalette(1), palOffset, PLTT_SIZE_4BPP);
    if (IsSlantFrame())
    {
        LoadSlantBoxEntries(UiKit_GetDefaultPalette(FALSE), UI_KIT_RIM, UI_KIT_RIM, palOffset);
        LoadThemeEntry(RGB_WHITE, palOffset, 12);
    }
}

void LoadUserWindowBorderGfx_(u8 windowId, u16 destOffset, u8 palOffset)
{
    LoadUserWindowBorderGfx(windowId, destOffset, palOffset);
}

void LoadWindowGfx(u8 windowId, u8 frameId, u16 destOffset, u8 palOffset)
{
    LoadBgTiles(GetWindowAttribute(windowId, WINDOW_BG), sWindowFrames[frameId].tiles, 0x120, destOffset);
    LoadPalette(sWindowFrames[frameId].pal, palOffset, PLTT_SIZE_4BPP);
}

void LoadUserWindowBorderGfx(u8 windowId, u16 destOffset, u8 palOffset)
{
    LoadWindowGfx(windowId, gSaveBlock2Ptr->optionsWindowFrameType, destOffset, palOffset);
}

void DrawTextBorderOuter(u8 windowId, u16 tileNum, u8 palNum)
{
    u8 bgLayer = GetWindowAttribute(windowId, WINDOW_BG);
    u16 tilemapLeft = GetWindowAttribute(windowId, WINDOW_TILEMAP_LEFT);
    u16 tilemapTop = GetWindowAttribute(windowId, WINDOW_TILEMAP_TOP);
    u16 width = GetWindowAttribute(windowId, WINDOW_WIDTH);
    u16 height = GetWindowAttribute(windowId, WINDOW_HEIGHT);

    FillBgTilemapBufferRect(bgLayer, tileNum + 0, tilemapLeft - 1,      tilemapTop - 1,         1,      1,      palNum);
    FillBgTilemapBufferRect(bgLayer, tileNum + 1, tilemapLeft,          tilemapTop - 1,         width,  1,      palNum);
    FillBgTilemapBufferRect(bgLayer, tileNum + 2, tilemapLeft + width,  tilemapTop - 1,         1,      1,      palNum);
    FillBgTilemapBufferRect(bgLayer, tileNum + 3, tilemapLeft - 1,      tilemapTop,             1,      height, palNum);
    FillBgTilemapBufferRect(bgLayer, tileNum + 5, tilemapLeft + width,  tilemapTop,             1,      height, palNum);
    FillBgTilemapBufferRect(bgLayer, tileNum + 6, tilemapLeft - 1,      tilemapTop + height,    1,      1,      palNum);
    FillBgTilemapBufferRect(bgLayer, tileNum + 7, tilemapLeft,          tilemapTop + height,    width,  1,      palNum);
    FillBgTilemapBufferRect(bgLayer, tileNum + 8, tilemapLeft + width,  tilemapTop + height,    1,      1,      palNum);
}

void DrawTextBorderInner(u8 windowId, u16 tileNum, u8 palNum)
{
    u8 bgLayer = GetWindowAttribute(windowId, WINDOW_BG);
    u16 tilemapLeft = GetWindowAttribute(windowId, WINDOW_TILEMAP_LEFT);
    u16 tilemapTop = GetWindowAttribute(windowId, WINDOW_TILEMAP_TOP);
    u16 width = GetWindowAttribute(windowId, WINDOW_WIDTH);
    u16 height = GetWindowAttribute(windowId, WINDOW_HEIGHT);

    FillBgTilemapBufferRect(bgLayer, tileNum + 0, tilemapLeft,              tilemapTop,                 1,          1,          palNum);
    FillBgTilemapBufferRect(bgLayer, tileNum + 1, tilemapLeft + 1,          tilemapTop,                 width - 2,  1,          palNum);
    FillBgTilemapBufferRect(bgLayer, tileNum + 2, tilemapLeft + width - 1,  tilemapTop,                 1,          1,          palNum);
    FillBgTilemapBufferRect(bgLayer, tileNum + 3, tilemapLeft,              tilemapTop + 1,             1,          height - 2, palNum);
    FillBgTilemapBufferRect(bgLayer, tileNum + 5, tilemapLeft + width - 1,  tilemapTop + 1,             1,          height - 2, palNum);
    FillBgTilemapBufferRect(bgLayer, tileNum + 6, tilemapLeft,              tilemapTop + height - 1,    1,          1,          palNum);
    FillBgTilemapBufferRect(bgLayer, tileNum + 7, tilemapLeft + 1,          tilemapTop + height - 1,    width -     2,  1,      palNum);
    FillBgTilemapBufferRect(bgLayer, tileNum + 8, tilemapLeft + width - 1,  tilemapTop + height - 1,    1,          1,          palNum);
}

void rbox_fill_rectangle(u8 windowId)
{
    u8 bgLayer = GetWindowAttribute(windowId, WINDOW_BG);
    u16 tilemapLeft = GetWindowAttribute(windowId, WINDOW_TILEMAP_LEFT);
    u16 tilemapTop = GetWindowAttribute(windowId, WINDOW_TILEMAP_TOP);
    u16 width = GetWindowAttribute(windowId, WINDOW_WIDTH);
    u16 height = GetWindowAttribute(windowId, WINDOW_HEIGHT);

    FillBgTilemapBufferRect(bgLayer, 0, tilemapLeft - 1, tilemapTop - 1, width + 2, height + 2, 0x11);
}

const u16 *GetTextWindowPalette(u8 id)
{
    switch (id)
    {
    case 0:
        id = 0x00;
        break;
    case 1:
        id = 0x10;
        break;
    case 2:
        id = 0x20;
        break;
    case 3:
        id = 0x30;
        break;
    case 4:
    default:
        id = 0x40;
        break;
    }

    return (const u16 *)(sTextWindowPalettes) + id;
}

const u16 *GetOverworldTextboxPalettePtr(void)
{
    return gMessageBox_Pal;
}

// Effectively LoadUserWindowBorderGfx but specifying the bg directly instead of a window from that bg
void LoadUserWindowBorderGfxOnBg(u8 bg, u16 destOffset, u8 palOffset)
{
    LoadBgTiles(bg, sWindowFrames[gSaveBlock2Ptr->optionsWindowFrameType].tiles, 0x120, destOffset);
    LoadPalette(GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->pal, palOffset, PLTT_SIZE_4BPP);
}

void LoadDexNavWindowGfx(u8 windowId, u16 destOffset, u8 palOffset)
{
    LoadBgTiles(GetWindowAttribute(windowId, WINDOW_BG), sDexNavWindowFrame.tiles, 0x120, destOffset);
    LoadPalette(sDexNavWindowFrame.pal, palOffset, 32);
}
