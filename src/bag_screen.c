#include "global.h"
#include "bag_screen.h"
#include "bg.h"
#include "gpu_regs.h"
#include "menu.h"
#include "line_break.h"
#include "palette.h"
#include "constants/rgb.h"
#include "string_util.h"
#include "text.h"
#include "window.h"

// Of the whole panel only the strip behind the list stays in the heap: the
// rest is drawn in a window of its own, copied to VRAM and freed, because
// in battle there is no room for a window of the whole screen.
#define LIST_X          (BAG_LIST_TILE_LEFT * 8)    // screen x of that window
#define LIST_LEFT       98
#define LIST_RIGHT      236
#define PANEL_RIGHT     96
#define SCROLL_X        238

const u8 *const gBagHintTexts[BAG_HINTS_COUNT] =
{
    [BAG_HINTS_USE]    = COMPOUND_STRING("{A_BUTTON}Use {DPAD_LEFTRIGHT}Pocket {SELECT_BUTTON}Move {START_BUTTON}Sort {B_BUTTON}Back"),
    [BAG_HINTS_CHOOSE] = COMPOUND_STRING("{A_BUTTON}Choose {DPAD_LEFTRIGHT}Pocket {START_BUTTON}Sort {B_BUTTON}Back"),
    [BAG_HINTS_BUY] = COMPOUND_STRING("{A_BUTTON}Buy {B_BUTTON}Back"),
};

void BagScreen_GetRowPalette(u16 *palette)
{
    UiKit_GetPalette(palette);
    palette[BAG_BADGE_RED] = RGB(31, 0, 0);
    palette[BAG_BADGE_VIOLET] = RGB(11, 0, 15);
    palette[BAG_BADGE_BLUE] = RGB(9, 16, 31);
    palette[BAG_BADGE_PINK] = RGB(31, 18, 22);
}

static const u8 sTail_mon[] = _("mon");
static const u8 sTail_ating[] = _("ating");
static const u8 sTail_ckle[] = _("ckle");
static const u8 sTail_ef[] = _("ef");
static const u8 sTail_ing[] = _("ing");
static const u8 sTail_motes[] = _("motes");
static const u8 sTail_riat[] = _("riat");
static const u8 sTail_scribable[] = _("scribable");
static const u8 sTail_tric[] = _("tric");
static const u8 *const sWordTails[] =
{
    sTail_mon, sTail_ating, sTail_ckle, sTail_ef, sTail_ing,
    sTail_motes, sTail_riat, sTail_scribable, sTail_tric,
};

// Whether the word starting at text is the rest of a word that a line of an
// item's description broke, as in "Poké-\nmon"; a compound such as
// "Psychic-\ntype" keeps its hyphen.
static bool32 IsWordTail(const u8 *text)
{
    u32 length = 0, i;

    while (text[length] != EOS && text[length] != CHAR_SPACE && text[length] != CHAR_HYPHEN
        && text[length] != CHAR_PERIOD && text[length] != CHAR_SGL_QUOTE_RIGHT && text[length] != CHAR_NEWLINE)
        length++;
    for (i = 0; i < ARRAY_COUNT(sWordTails); i++)
    {
        if (StringLength(sWordTails[i]) == length && StringCompareN(sWordTails[i], text, length) == 0)
            return TRUE;
    }
    return FALSE;
}

// Puts back together the words the source's line breaks cut.
static void JoinBrokenWords(u8 *dst, const u8 *src)
{
    while (*src != EOS)
    {
        if (src[0] == CHAR_HYPHEN && src[1] == CHAR_NEWLINE)
        {
            if (!IsWordTail(src + 2))
                *dst++ = CHAR_HYPHEN;
            src += 2;
        }
        else
        {
            *dst++ = *src++;
        }
    }
    *dst = EOS;
}

u32 BagScreen_FormatDescription(u8 *dst, const u8 *text)
{
    static const u8 sFonts[] = { FONT_SMALL, FONT_SMALL_NARROW, FONT_SMALL_NARROWER };
    u32 i;

    for (i = 0; ; i++)
    {
        JoinBrokenWords(dst, text);
        StripLineBreaks(dst);
        BreakStringAutomatic(dst, BAG_DESC_WIDTH, 2, sFonts[i], HIDE_SCROLL_PROMPT);
        if (i == ARRAY_COUNT(sFonts) - 1
         || (CountLineBreaks(dst) <= 1 && GetStringWidth(sFonts[i], dst, 0) <= BAG_DESC_WIDTH))
            return sFonts[i];
    }
}

// A move's numbers on the bar, in the palette of the move icons beside them
// (menu_info2.pal): white with the grey of the icons' pills. Entry 14 as the
// text, which the light Bag had, is as dark as the bar.
const u8 gBagMoveDataColors[3] = {TEXT_COLOR_TRANSPARENT, TEXT_DYNAMIC_COLOR_6, TEXT_DYNAMIC_COLOR_5};

void BagScreen_PrintDescription(u32 windowId, const u8 *text)
{
    static const u8 colors[3] = {TEXT_COLOR_TRANSPARENT, UI_KIT_WHITE, UI_KIT_GREY};
    u8 buffer[256];
    u32 font = BagScreen_FormatDescription(buffer, text);

    FillWindowPixelBuffer(windowId, PIXEL_FILL(0));
    AddTextPrinterParameterized4(windowId, font, 0, 1, 0, BAG_DESC_LINE_STEP - GetFontAttribute(font, FONTATTR_MAX_LETTER_HEIGHT),
                                 colors, 0, buffer);
}

void BagScreen_Init(u32 listWindowId)
{
    u16 palette[UI_KIT_COLOR_COUNT];

    UiKit_LoadPalette(0);
    BagScreen_GetRowPalette(palette);
    LoadPalette(palette, BG_PLTT_ID(1), sizeof(palette));
    UiKit_LoadPage(3, BAG_TILE_PAGE, 0);
    FillWindowPixelBuffer(listWindowId, PIXEL_FILL(0));
    PutWindowTilemap(listWindowId);
}

// A strip of the panel: draw fills a window over it, which is copied to VRAM
// at once, not through the DMA queue, and removed.
static void DrawStrip(const struct WindowTemplate *template, void (*draw)(u32 windowId, const void *data), const void *data)
{
    u32 windowId = AddWindow(template);

    if (windowId == WINDOW_NONE)
        return;
    FillWindowPixelBuffer(windowId, PIXEL_FILL(0));
    draw(windowId, data);
    CpuCopy32((const void *)GetWindowAttribute(windowId, WINDOW_TILE_DATA),
              (void *)(BG_CHAR_ADDR(BAG_CHAR_BASE) + template->baseBlock * TILE_SIZE_4BPP),
              template->width * template->height * TILE_SIZE_4BPP);
    PutWindowTilemap(windowId);
    RemoveWindow(windowId);
    ScheduleBgCopyTilemapToVram(template->bg);
}

static const struct WindowTemplate sHeaderStrip =
{
    .bg = 2, .tilemapLeft = 0, .tilemapTop = 0, .width = DISPLAY_TILE_WIDTH, .height = 2,
    .paletteNum = 0, .baseBlock = BAG_TILE_HEADER,
};

static const struct WindowTemplate sLeftStrip =
{
    .bg = 2, .tilemapLeft = 0, .tilemapTop = BAG_LIST_TOP / 8, .width = BAG_LIST_TILE_LEFT, .height = 12,
    .paletteNum = 0, .baseBlock = BAG_TILE_LEFT,
};

static const struct WindowTemplate sBarStrip =
{
    .bg = 2, .tilemapLeft = 0, .tilemapTop = BAG_BAR_TOP / 8, .width = DISPLAY_TILE_WIDTH,
    .height = (DISPLAY_HEIGHT - BAG_BAR_TOP) / 8, .paletteNum = 0, .baseBlock = BAG_TILE_BAR,
};

struct HeaderData
{
    const u8 *pocketName;
    u32 pocket;
    u32 pageCount;
};

static void DrawHeaderStrip(u32 windowId, const void *data)
{
    const struct HeaderData *header = data;
    UiKit_DrawHeader(windowId, header->pocketName, header->pocket, header->pageCount, NULL);
}

// The tab behind the bag, with x relative to a window starting at left.
static void DrawBagTab(u32 windowId, s32 left)
{
    UiKit_FillLean(windowId, -left, 0, PANEL_RIGHT - left, BAG_BAR_TOP - BAG_LIST_TOP - 1, UI_KIT_TAB, UI_KIT_LEAN_RIGHT);
}

static void DrawLeftStrip(u32 windowId, const void *data)
{
    DrawBagTab(windowId, 0);
}

static void DrawBarStrip(u32 windowId, const void *hints)
{
    UiKit_FillRect(windowId, 0, 0, DISPLAY_WIDTH - 1, DISPLAY_HEIGHT - BAG_BAR_TOP - 1, UI_KIT_BASE);
    if (hints == NULL)
        return;
    UiKit_FillLean(windowId, 0, 0, 30, BAG_HINTS_Y - BAG_BAR_TOP - 1, UI_KIT_TAB, UI_KIT_LEAN_RIGHT);
    UiKit_DrawBall(windowId, BAG_BALL_X, BAG_BALL_Y - BAG_BAR_TOP, 15, TRUE, UI_KIT_WHITE);
    UiKit_DrawHints(windowId, BAG_HINTS_Y - BAG_BAR_TOP, hints);
}

static s32 RowTop(u32 row)
{
    return 1 + row * BAG_ROW_HEIGHT;
}

static void DrawRowGround(u32 windowId, u32 row, bool32 chosen)
{
    s32 y = RowTop(row);

    if (chosen)
        UiKit_DrawBand(windowId, LIST_LEFT - LIST_X, y, LIST_RIGHT - LIST_X, y + 13);
    else
        UiKit_FillLean(windowId, LIST_LEFT - LIST_X, y, LIST_RIGHT - LIST_X, y + 13,
                       (row & 1) ? UI_KIT_LINE : UI_KIT_PAGE, UI_KIT_LEAN_BOTH);
}

void BagScreen_DrawPanel(u32 listWindowId, const u8 *pocketName, u32 pocket, u32 pocketCount,
                         bool32 showPips, const u8 *hints)
{
    struct HeaderData header = {pocketName, pocket, showPips ? pocketCount : 1};
    u32 i;

    DrawStrip(&sHeaderStrip, DrawHeaderStrip, &header);
    DrawStrip(&sLeftStrip, DrawLeftStrip, NULL);
    FillWindowPixelBuffer(listWindowId, PIXEL_FILL(0));
    for (i = 0; i < BAG_ROWS_SHOWN; i++)
        DrawRowGround(listWindowId, i, FALSE);
    DrawBagTab(listWindowId, LIST_X);
    BagScreen_DrawBar(hints);
}

void BagScreen_DrawBar(const u8 *hints)
{
    DrawStrip(&sBarStrip, DrawBarStrip, hints);
}

void BagScreen_DrawRowBand(u32 listWindowId, s32 row)
{
    u32 i;

    for (i = 0; i < BAG_ROWS_SHOWN; i++)
        DrawRowGround(listWindowId, i, (s32)i == row);
}

// The font list_menu.c prints a row in: who paints a row again has to agree.
u32 BagScreen_GetRowFont(const struct ListMenuTemplate *template, const u8 *name)
{
    if (template->textNarrowWidth == 0)
        return template->fontId;
    return GetFontIdToFit(name, template->fontId, template->lettersSpacing, template->textNarrowWidth);
}

void BagScreen_DrawScrollBar(u32 listWindowId, u32 scroll, u32 shown, u32 total)
{
    s32 top = RowTop(0);
    s32 height = BAG_ROWS_SHOWN * BAG_ROW_HEIGHT - 2;
    s32 x0 = SCROLL_X - LIST_X, x1 = DISPLAY_WIDTH - 1 - LIST_X;

    UiKit_FillRect(listWindowId, x0, top, x1, top + height - 1, UI_KIT_PAGE);
    if (total <= shown)
        return;
    UiKit_FillRect(listWindowId, x0, top, x1, top + height - 1, UI_KIT_LINE);
    UiKit_FillRect(listWindowId, x0, top + scroll * height / total, x1,
                   top + (scroll + shown) * height / total - 1, UI_KIT_BAND_LIT);
}
