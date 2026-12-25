#include "global.h"
#include "bg.h"
#include "menu.h"
#include "option_menu.h"
#include "palette.h"
#include "string_util.h"
#include "text.h"
#include "ui_kit.h"
#include "ui_theme.h"
#include "window.h"
#include "constants/rgb.h"

#define PAGE_PATTERN_WIDTH  6   // tiles: the stripes are 48 px apart
#define PIP_WIDTH           6
#define PIP_STEP            9
#define PIPS_CENTER_X       130

static const u32 sPageGfx[] = INCBIN_U32("graphics/ui_kit/page.4bpp");

// COLOR on DEFAULT. 10-15 are bg.pal and bg_dark.pal of the Start menu's
// strip; the others the values of the approved mockups (make_theme() in
// docs/plans/ui-restyle/mockup.py), rounded down to 5 bits.
static const u16 sDefaultPalettes[2][UI_KIT_COLOR_COUNT] =
{
    [FALSE] = {
        [UI_KIT_PAGE]      = RGB(30, 30, 30),
        [UI_KIT_WHITE]     = RGB(31, 31, 31),
        [UI_KIT_GREY]      = RGB(12, 12, 12),
        [UI_KIT_SHADOW]    = RGB(26, 26, 26),
        [UI_KIT_ACCENT]    = RGB(25, 5, 7),
        [UI_KIT_GLOW]      = RGB(31, 20, 20),
        [UI_KIT_TEXT]      = RGB(7, 7, 7),
        [UI_KIT_DIM]       = RGB(15, 15, 15),
        [UI_KIT_BAND_DIM]  = RGB(29, 25, 25),
        [UI_KIT_LINE]      = RGB(27, 27, 27),
        [UI_KIT_BASE]      = RGB(5, 5, 5),
        [UI_KIT_TAB]       = RGB(7, 7, 7),
        [UI_KIT_BAND_LOW]  = RGB(23, 5, 7),
        [UI_KIT_BAND_LIT]  = RGB(27, 6, 8),
        [UI_KIT_RIM]       = RGB(24, 24, 24),
        [UI_KIT_TAB_LIGHT] = RGB(27, 27, 27),
    },
    [TRUE] = {
        [UI_KIT_PAGE]      = RGB(3, 3, 4),
        [UI_KIT_WHITE]     = RGB(31, 31, 31),
        [UI_KIT_GREY]      = RGB(12, 12, 12),
        [UI_KIT_SHADOW]    = RGB(10, 10, 11),
        [UI_KIT_ACCENT]    = RGB(31, 18, 17),
        [UI_KIT_GLOW]      = RGB(26, 11, 12),
        [UI_KIT_TEXT]      = RGB(31, 31, 31),
        [UI_KIT_DIM]       = RGB(20, 20, 21),
        [UI_KIT_BAND_DIM]  = RGB(23, 21, 21),
        [UI_KIT_LINE]      = RGB(5, 5, 6),
        [UI_KIT_BASE]      = RGB(2, 2, 2),
        [UI_KIT_TAB]       = RGB(4, 4, 5),
        [UI_KIT_BAND_LOW]  = RGB(13, 3, 4),
        [UI_KIT_BAND_LIT]  = RGB(17, 3, 5),
        [UI_KIT_RIM]       = RGB(10, 10, 12),
        [UI_KIT_TAB_LIGHT] = RGB(7, 7, 8),
    },
};

// 10-15 are the mixes of the Start menu's strip (sStripThemeEntries).
static const struct UiThemeEntry sThemeEntries[] =
{
    UI_THEME_ENTRY(UI_KIT_PAGE, BG),
    UI_THEME_ENTRY(UI_KIT_SHADOW, SHADOW),
    UI_THEME_ENTRY(UI_KIT_ACCENT, ACCENT),
    UI_THEME_ENTRY(UI_KIT_GLOW, FRAME_LIGHT),
    UI_THEME_ENTRY(UI_KIT_TEXT, TEXT),
    UI_THEME_MIX(UI_KIT_DIM, TEXT, BG, 3),
    UI_THEME_MIX(UI_KIT_LINE, BG, SHADOW, 4),
    UI_THEME_ENTRY(UI_KIT_BASE, FRAME_DARK),
    UI_THEME_MIX(UI_KIT_TAB, FRAME_DARK, FRAME, 2),
    UI_THEME_MIX(UI_KIT_BAND_LOW, FRAME, FRAME_DARK, 4),
    UI_THEME_MIX(UI_KIT_BAND_LIT, FRAME, FRAME_DARK, 2),
    UI_THEME_ENTRY(UI_KIT_RIM, FRAME),
    UI_THEME_ENTRY(UI_KIT_TAB_LIGHT, SELECT),
};

const u16 *UiKit_GetDefaultPalette(bool32 dark)
{
    return sDefaultPalettes[dark ? TRUE : FALSE];
}

void UiKit_GetPalette(u16 *palette)
{
    const u16 *theme = GetUiThemeColors();

    memcpy(palette, sDefaultPalettes[IsDarkUiEnabled() ? TRUE : FALSE], sizeof(sDefaultPalettes[0]));
    if (theme == NULL)
        return;
    ApplyUiThemeEntries(palette, theme, sThemeEntries, ARRAY_COUNT(sThemeEntries));
    // Only an eighth: Gold's light band is already the lightest of them all.
    palette[UI_KIT_BAND_DIM] = MixUiThemeColor(palette[UI_KIT_WHITE], palette[UI_KIT_BAND_LOW], 1);
}

void UiKit_LoadPalette(u32 palNum)
{
    u16 palette[UI_KIT_COLOR_COUNT];

    UiKit_GetPalette(palette);
    LoadPalette(palette, BG_PLTT_ID(palNum), sizeof(palette));
}

void UiKit_LoadPage(u32 bg, u32 baseTile, u32 palNum)
{
    u32 x, y;

    LoadBgTiles(bg, sPageGfx, sizeof(sPageGfx), baseTile);
    // 16 rows down the stripes are 8 px further left: the next column.
    for (y = 0; y < DISPLAY_TILE_HEIGHT; y++)
    {
        for (x = 0; x < DISPLAY_TILE_WIDTH; x++)
        {
            u32 tile = (y % 2) * PAGE_PATTERN_WIDTH + (x + y / 2) % PAGE_PATTERN_WIDTH;
            FillBgTilemapBufferRect(bg, baseTile + tile, x, y, 1, 1, palNum);
        }
    }
    CopyBgTilemapBufferToVram(bg);
}

// FillWindowPixelRect works a pixel at a time; a page of bands is some twenty
// thousand of them, so here a whole tile's row is one write.
static void FillSpan(u32 windowId, s32 x0, s32 x1, s32 y, u32 color)
{
    const struct Window *window = &gWindows[windowId];
    u32 fill = color * 0x11111111;
    u32 *row;
    s32 tile;

    if (y < 0 || y >= window->window.height * 8)
        return;
    x0 = max(x0, 0);
    x1 = min(x1, window->window.width * 8 - 1);
    row = (u32 *)(window->tileData + (y / 8) * window->window.width * TILE_SIZE_4BPP) + y % 8;
    for (tile = x0 / 8; tile * 8 <= x1; tile++)
    {
        u32 mask = 0xFFFFFFFF;

        if (tile * 8 < x0)
            mask <<= (x0 - tile * 8) * 4;
        if (tile * 8 + 7 > x1)
            mask &= 0xFFFFFFFF >> ((tile * 8 + 7 - x1) * 4);
        row[tile * 8] = (row[tile * 8] & ~mask) | (fill & mask);
    }
}

void UiKit_FillLean(u32 windowId, s32 x0, s32 y0, s32 x1, s32 y1, u32 color, u32 lean)
{
    s32 y;

    for (y = y0; y <= y1; y++)
    {
        s32 shift = (y - y0) / 2;

        FillSpan(windowId, (lean & UI_KIT_LEAN_LEFT) ? x0 - shift : x0,
                 (lean & UI_KIT_LEAN_RIGHT) ? x1 - shift : x1, y, color);
    }
}

void UiKit_FillRect(u32 windowId, s32 x0, s32 y0, s32 x1, s32 y1, u32 color)
{
    UiKit_FillLean(windowId, x0, y0, x1, y1, color, UI_KIT_LEAN_NONE);
}

void UiKit_SetStripe(u32 windowId, s32 x0, s32 y0, s32 x1, s32 y1, bool32 on)
{
    const struct Window *window = &gWindows[windowId];
    s32 y;

    for (y = y0; y <= y1; y++)
    {
        s32 left = x0 - (y - y0) / 2, right = x1 - (y - y0) / 2, tile;
        u32 *row = (u32 *)(window->tileData + (y / 8) * window->window.width * TILE_SIZE_4BPP) + y % 8;

        for (tile = left / 8; tile * 8 <= right; tile++)
        {
            u32 pixels = row[tile * 8], other, mask = 0xFFFFFFFF;

            // One bit per pixel that is not the one to replace.
            other = on ? pixels : pixels ^ (UI_KIT_LINE * 0x11111111u);
            other = (other | other >> 1 | other >> 2 | other >> 3) & 0x11111111;
            if (other == 0x11111111)
                continue;
            if (tile * 8 < left)
                mask <<= (left - tile * 8) * 4;
            if (tile * 8 + 7 > right)
                mask &= 0xFFFFFFFF >> ((tile * 8 + 7 - right) * 4);
            mask &= (other ^ 0x11111111) * 0xF;
            row[tile * 8] = (pixels & ~mask) | (on ? (UI_KIT_LINE * 0x11111111u) & mask : 0);
        }
    }
}

void UiKit_DrawBand(u32 windowId, s32 x0, s32 y0, s32 x1, s32 y1)
{
    UiKit_FillLean(windowId, x0, y0, x1, y1, UI_KIT_BAND_LOW, UI_KIT_LEAN_BOTH);
    UiKit_FillLean(windowId, x0, y0, x0 + (x1 - x0) * 5 / 8, y1, UI_KIT_BAND_LIT, UI_KIT_LEAN_BOTH);
}

static void FillDisc(u32 windowId, s32 centerX, s32 centerY, s32 radius, u32 color)
{
    s32 x = radius, y;

    // From the middle row out the half width only shrinks.
    for (y = 0; y <= radius; y++)
    {
        while (x * x + y * y > radius * radius + radius / 2)
            x--;
        FillSpan(windowId, centerX - x, centerX + x, centerY - y, color);
        FillSpan(windowId, centerX - x, centerX + x, centerY + y, color);
    }
}

void UiKit_DrawBall(u32 windowId, s32 centerX, s32 centerY, s32 radius, bool32 on, u32 insideColor)
{
    FillDisc(windowId, centerX, centerY, radius, UI_KIT_BASE);
    FillDisc(windowId, centerX, centerY, radius - 1, on ? UI_KIT_BAND_LIT : UI_KIT_GREY);
    FillDisc(windowId, centerX, centerY, radius - 2, on ? UI_KIT_GLOW : UI_KIT_RIM);
    FillDisc(windowId, centerX, centerY, radius - 3, insideColor);
}

void UiKit_Print(u32 windowId, u32 fontId, s32 x, s32 y, u32 color, u32 shadow, const u8 *text)
{
    u8 colors[3] = {TEXT_COLOR_TRANSPARENT, color, shadow};

    AddTextPrinterParameterized4(windowId, fontId, x, y, 0, 0, colors, TEXT_SKIP_DRAW, text);
}

void UiKit_DrawHeader(u32 windowId, const u8 *title, u32 page, u32 pageCount, const u8 *right)
{
    const s32 bottom = UI_KIT_HEADER_HEIGHT - 1;
    s32 end = WindowWidthPx(windowId);
    s32 width = GetStringWidth(FONT_SMALL, title, 0) + 24;
    u32 i;

    UiKit_FillRect(windowId, 0, 0, end - 1, bottom, UI_KIT_BASE);
    UiKit_FillLean(windowId, 0, 0, width, bottom, UI_KIT_TAB, UI_KIT_LEAN_RIGHT);
    UiKit_FillLean(windowId, width + 2, 0, width + 5, bottom, UI_KIT_BAND_LIT, UI_KIT_LEAN_BOTH);
    UiKit_Print(windowId, FONT_SMALL, 8, 1, UI_KIT_WHITE, UI_KIT_GREY, title);
    for (i = 0; pageCount > 1 && i < pageCount; i++)
    {
        s32 x = PIPS_CENTER_X - (s32)(pageCount * PIP_STEP) / 2 + (s32)i * PIP_STEP;

        UiKit_FillLean(windowId, x, 5, x + PIP_WIDTH - 1, 10, i == page ? UI_KIT_GLOW : UI_KIT_GREY, UI_KIT_LEAN_BOTH);
    }
    if (right != NULL)
    {
        width = GetStringWidth(FONT_SMALL, right, 0);
        UiKit_FillLean(windowId, end - width - 16, 0, end - 1, bottom, UI_KIT_RIM, UI_KIT_LEAN_LEFT);
        UiKit_FillLean(windowId, end - width - 14, 0, end - 1, bottom, UI_KIT_TAB_LIGHT, UI_KIT_LEAN_LEFT);
        UiKit_Print(windowId, FONT_SMALL, end - width - 6, 1, UI_KIT_TEXT, UI_KIT_SHADOW, right);
    }
}

void UiKit_DrawHints(u32 windowId, s32 y, const u8 *text)
{
    s32 end = WindowWidthPx(windowId);

    UiKit_FillRect(windowId, 0, y, end - 1, gWindows[windowId].window.height * 8 - 1, UI_KIT_BASE);
    UiKit_Print(windowId, FONT_SMALL_NARROWER, end - 4 - GetStringWidth(FONT_SMALL_NARROWER, text, 0), y - 1,
                UI_KIT_WHITE, UI_KIT_GREY, text);
}

bool32 UiKitList_Move(struct UiKitList *list, bool32 down, bool32 wrap)
{
    u32 selected = UiKitList_GetSelected(list);
    u32 lastScroll = list->count > list->shown ? list->count - list->shown : 0;

    if (list->count < 2)
        return FALSE;
    if (down)
    {
        if (selected == list->count - 1)
        {
            if (!wrap)
                return FALSE;
            list->scroll = 0;
            list->row = 0;
        }
        else if (list->scroll == lastScroll || list->row < (list->shown + 1) / 2)
        {
            list->row++;
        }
        else
        {
            list->scroll++;
        }
    }
    else
    {
        if (selected == 0)
        {
            if (!wrap)
                return FALSE;
            list->scroll = lastScroll;
            list->row = list->count - 1 - lastScroll;
        }
        else if (list->scroll == 0 || list->row > (s32)list->shown / 2 - 1)
        {
            list->row--;
        }
        else
        {
            list->scroll--;
        }
    }
    return TRUE;
}
