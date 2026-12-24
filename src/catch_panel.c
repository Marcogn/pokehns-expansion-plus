#include "global.h"
#include "catch_panel.h"
#include "battle_pyramid.h"
#include "bg.h"
#include "decompress.h"
#include "dma3.h"
#include "gpu_regs.h"
#include "item_icon.h"
#include "option_menu.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sprite.h"
#include "string_util.h"
#include "text.h"
#include "ui_theme.h"
#include "window.h"
#include "constants/rgb.h"

// Hasep: how the overworld catch's selection panel looks (what it shows and
// when is overworld_catch.c, UpdatePanel). A ball at the bottom left with the
// icon of the selected Ball or of the following Pokémon in it, its name on a
// tab like the Start menu's, its number beside it, and dots on both sides when
// there is something to scroll. A tap of L drops the ball behind the tab and
// brings it back up with the other side's icon (user, 24/12).
//
// All of it is one BG0 window drawn in software but the icon, which has 15
// colours of its own: one 32x32 sprite, with its own tiles and palette. If
// those do not fit, the panel goes without the icon.

#define PANEL_LEFT          0   // tiles
#define PANEL_TOP           13
#define PANEL_WIDTH         12
#define PANEL_HEIGHT        7
#define PANEL_BASE_BLOCK    8   // to 91: the catch notes start at 92
// The one BG palette the maps, the dialogues (15) and the frames (14) leave
// free, and that neither the time of day nor the weather tints
// (sBasePaletteColorMapTypes, field_weather.c).
#define PANEL_PAL           13

#define TAG_PANEL_ICON      0x1310
#define PALTAG_PANEL_ICON   (0x1310 | BLEND_IMMUNE_FLAG)

// In the window's pixels. The pictures sit on whole tiles, so they are copied
// 8 pixels at a time (DrawPanelBall).
#define BALL_CENTER_X       42
#define BALL_CENTER_Y       20
#define BALL_TILE_X         2   // the picture: 6x5 tiles, the ball in it is 37 px across
#define BALL_TILES_WIDE     6
#define BALL_HEIGHT         40
#define DOTS_TILE_Y         2
#define TAB_Y               40
#define TAB_TEXT_WIDTH      60  // between the slanted sides
#define NUMBER_X            58  // right of a 32 px icon: the sprite is above BG0
#define NUMBER_Y            27
#define NUMBER_HEIGHT       12

// Entries of the panel's palette, as drawn in graphics/overworld_catch
enum
{
    PANEL_COLOR_TEXT = 1,
    PANEL_COLOR_TEXT_SHADOW,
    PANEL_COLOR_DOT,
    PANEL_COLOR_DOT_RIM,
    PANEL_COLOR_EDGE,
    PANEL_COLOR_RING,
    PANEL_COLOR_RING_LIGHT,
    PANEL_COLOR_INSIDE,
    PANEL_COLOR_TAB,
    PANEL_COLOR_COUNT
};

static const u32 sPanelBallGfx[] = INCBIN_U32("graphics/overworld_catch/panel_ball.4bpp");
static const u32 sPanelBaseGfx[] = INCBIN_U32("graphics/overworld_catch/panel_base.4bpp"); // as wide as the window; tile row 0 the dots, 1-2 the tab

// With COLOR on DEFAULT: the Start menu's colours (graphics/strip_start_menu,
// bg.pal and bg_dark.pal: 1-3 text, 10 bar, 11 name tab, 13 lit band).
static const u16 sPanelPal[2][PANEL_COLOR_COUNT] =
{
    [FALSE] = {
        [PANEL_COLOR_TEXT]        = RGB(31, 31, 31),
        [PANEL_COLOR_TEXT_SHADOW] = RGB(12, 12, 12),
        [PANEL_COLOR_DOT]         = RGB(0, 0, 0),
        [PANEL_COLOR_DOT_RIM]     = RGB(26, 26, 25),
        [PANEL_COLOR_EDGE]        = RGB(5, 5, 5),
        [PANEL_COLOR_RING]        = RGB(27, 6, 8),
        [PANEL_COLOR_RING_LIGHT]  = RGB(31, 20, 20),
        [PANEL_COLOR_INSIDE]      = RGB(31, 31, 31),
        [PANEL_COLOR_TAB]         = RGB(7, 7, 7),
    },
    [TRUE] = {
        [PANEL_COLOR_TEXT]        = RGB(31, 31, 31),
        [PANEL_COLOR_TEXT_SHADOW] = RGB(12, 12, 12),
        [PANEL_COLOR_DOT]         = RGB(0, 0, 0),
        [PANEL_COLOR_DOT_RIM]     = RGB(26, 26, 25),
        [PANEL_COLOR_EDGE]        = RGB(2, 2, 2),
        [PANEL_COLOR_RING]        = RGB(17, 3, 5),
        [PANEL_COLOR_RING_LIGHT]  = RGB(26, 11, 12),
        [PANEL_COLOR_INSIDE]      = RGB(2, 2, 2),
        [PANEL_COLOR_TAB]         = RGB(4, 4, 5),
    },
};

// The same mixes as the Start menu's strip (sStripThemeEntries).
static const struct UiThemeEntry sPanelThemeEntries[] =
{
    UI_THEME_ENTRY(PANEL_COLOR_DOT_RIM, FRAME_LIGHT),
    UI_THEME_ENTRY(PANEL_COLOR_EDGE, FRAME_DARK),
    UI_THEME_MIX(PANEL_COLOR_RING, FRAME, FRAME_DARK, 2),
    UI_THEME_ENTRY(PANEL_COLOR_RING_LIGHT, FRAME_LIGHT),
    UI_THEME_ENTRY(PANEL_COLOR_INSIDE, BG),
    UI_THEME_MIX(PANEL_COLOR_TAB, FRAME_DARK, FRAME, 2),
};

static const u8 sPanelTextColors[] = {TEXT_COLOR_TRANSPARENT, PANEL_COLOR_TEXT, PANEL_COLOR_TEXT_SHADOW};
static const u8 sText_Quantity[] = _("×");
static const u8 sText_Level[] = _("Lv.");

// How far down the ball is at each step of a change of side, two frames each.
// The content changes at SLIDE_BOTTOM, with the ball out of sight.
static const s8 sSlide[] = {0, 3, 9, 18, 30, 44, 40, 24, 11, 3, -2, -1};
#define SLIDE_BOTTOM            6
#define SLIDE_FRAMES_PER_STEP   2

static const struct OamData sPanelIconOam =
{
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 0,
};

static const struct SpriteTemplate sPanelIconTemplate =
{
    .tileTag = TAG_PANEL_ICON,
    .paletteTag = PALTAG_PANEL_ICON,
    .oam = &sPanelIconOam,
    .anims = gDummySpriteAnimTable,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

#define DMA_COPY32      1   // RequestDma3Copy's mode (DMA_REQUEST_COPY32, private to dma3_manager.c)
#define ICON_SIZE       32
#define ICON_GFX_SIZE   (ICON_SIZE * ICON_SIZE / 2)

struct CatchPanel
{
    bool8 up;           // the fields below are valid (zeroed EWRAM is window 0, sprite 0)
    u8 windowId;
    u8 spriteId;
    u8 twinSpriteId;    // the hole in the dark of a cave, as the catch notes'
    u8 slide;           // index in sSlide, 0 = at rest
    u8 slideTimer;
    s8 iconOffsetX;     // centres the art, wherever it sits in its 32x32
    s8 iconOffsetY;
    struct CatchPanelContent shown;
    u32 icon[ICON_GFX_SIZE / sizeof(u32)];
    u32 iconVisible[ICON_GFX_SIZE / sizeof(u32)]; // without the rows behind the tab; the copy to VRAM is queued
};

static EWRAM_DATA struct CatchPanel sPanel = {0};

static void LoadPanelPalette(void)
{
    const u16 *theme = GetUiThemeColors();
    bool32 dark = IsDarkUiEnabled() ? TRUE : FALSE;
    u16 pal[PLTT_SIZE_4BPP / sizeof(u16)] = {0};

    CpuCopy16(sPanelPal[dark], pal, sizeof(sPanelPal[dark]));
    if (theme != NULL)
    {
        ApplyUiThemeEntries(pal, theme, sPanelThemeEntries, ARRAY_COUNT(sPanelThemeEntries));
        // Black or white in the ball (user, 24/12): a dark BG is only a dark
        // blue or brown, FRAME_DARK is the themes' near black.
        if (dark)
            pal[PANEL_COLOR_INSIDE] = theme[UI_COLOR_FRAME_DARK];
    }
    LoadPalette(pal, BG_PLTT_ID(PANEL_PAL), PLTT_SIZE_4BPP);
}

static const u16 *GetMonIconPal(u32 species, u32 personality)
{
    u32 palIndex = gSpeciesInfo[species].iconPalIndex;

#if P_GENDER_DIFFERENCES
    if (gSpeciesInfo[species].iconSpriteFemale != NULL && IsPersonalityFemale(species, personality))
        palIndex = gSpeciesInfo[species].iconPalIndexFemale;
#endif
    return gMonIconPaletteTable[palIndex].data;
}

static void MeasureIcon(void)
{
    s32 left = ICON_SIZE, right = -1, top = ICON_SIZE, bottom = -1;

    for (s32 y = 0; y < ICON_SIZE; y++)
    {
        for (s32 tile = 0; tile < ICON_SIZE / 8; tile++)
        {
            u32 row = sPanel.icon[((y / 8) * 4 + tile) * 8 + y % 8];

            if (row == 0)
                continue;
            top = min(top, y);
            bottom = y;
            for (s32 x = 0; x < 8; x++)
            {
                if ((row >> (x * 4)) & 0xF)
                {
                    left = min(left, tile * 8 + x);
                    right = max(right, tile * 8 + x);
                }
            }
        }
    }
    sPanel.iconOffsetX = (right < 0) ? 0 : ICON_SIZE / 2 - (left + right + 1) / 2;
    sPanel.iconOffsetY = (right < 0) ? 0 : ICON_SIZE / 2 - (top + bottom + 1) / 2;
}

static void LoadPanelIcon(void)
{
    const struct CatchPanelContent *shown = &sPanel.shown;
    const u16 *palette = NULL;
    u32 paletteNum;

    CpuFastFill(0, sPanel.icon, sizeof(sPanel.icon));
    if (shown->id != 0 && shown->isMon)
    {
        CpuCopy32(GetMonIconPtr(shown->id, shown->personality), sPanel.icon, sizeof(sPanel.icon));
        palette = GetMonIconPal(shown->id, shown->personality);
    }
    else if (shown->id != 0 && AllocItemIconTemporaryBuffers())
    {
        DecompressDataWithHeaderWram(GetItemIconPic(shown->id), gItemIconDecompressionBuffer);
        CopyItemIconPicTo4x4Buffer(gItemIconDecompressionBuffer, sPanel.icon);
        FreeItemIconTemporaryBuffers();
        palette = GetItemIconPalette(shown->id);
    }
    MeasureIcon();

    paletteNum = IndexOfSpritePaletteTag(PALTAG_PANEL_ICON);
    if (palette != NULL && paletteNum != 0xFF)
        LoadPalette(palette, OBJ_PLTT_ID(paletteNum), PLTT_SIZE_4BPP);
}

// Puts the icon in the ball, dy pixels lower, without the rows the tab hides.
static void DrawPanelIcon(s32 dy)
{
    s32 top = PANEL_TOP * 8 + BALL_CENTER_Y - ICON_SIZE / 2 + sPanel.iconOffsetY + dy;
    s32 rows = PANEL_TOP * 8 + TAB_Y - top;
    u32 tileStart = GetSpriteTileStartByTag(TAG_PANEL_ICON);
    u8 spriteIds[] = {sPanel.spriteId, sPanel.twinSpriteId};

    for (s32 y = 0; y < ICON_SIZE; y++)
    {
        for (u32 tile = 0; tile < ICON_SIZE / 8; tile++)
        {
            u32 i = ((y / 8) * 4 + tile) * 8 + y % 8;

            sPanel.iconVisible[i] = (y < rows) ? sPanel.icon[i] : 0;
        }
    }
    if (tileStart != TAG_NONE)
        RequestDma3Copy(sPanel.iconVisible, (void *)(OBJ_VRAM0 + tileStart * TILE_SIZE_4BPP), ICON_GFX_SIZE, DMA_COPY32);

    for (u32 i = 0; i < ARRAY_COUNT(spriteIds); i++)
    {
        if (spriteIds[i] == MAX_SPRITES)
            continue;
        gSprites[spriteIds[i]].x = PANEL_LEFT * 8 + BALL_CENTER_X + sPanel.iconOffsetX;
        gSprites[spriteIds[i]].y = top + ICON_SIZE / 2;
    }
}

static void CreatePanelIconSprites(void)
{
    struct SpriteSheet sheet = {.data = sPanel.icon, .size = ICON_GFX_SIZE, .tag = TAG_PANEL_ICON};
    struct SpritePalette palette = {.data = gMonIconPaletteTable[0].data, .tag = PALTAG_PANEL_ICON};

    sPanel.spriteId = sPanel.twinSpriteId = MAX_SPRITES;
    // Any of the two can be full on a crowded map: no icon then. The palettes
    // are looked at first, because on the map LoadSpritePalette makes room by
    // removing the oldest wild Pokémon, a shiny too: not for an icon.
    if (IndexOfSpritePaletteTag(TAG_NONE) == 0xFF)
        return;
    LoadSpriteSheet(&sheet);
    if (GetSpriteTileStartByTag(TAG_PANEL_ICON) == TAG_NONE)
        return;
    LoadSpritePalette(&palette);
    sPanel.spriteId = CreateSprite(&sPanelIconTemplate, 0, 0, 0);
    if (GetFlashLevel() > 0 || InBattlePyramid_())
    {
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJWIN_ON);
        SetGpuRegBits(REG_OFFSET_WINOUT, WINOUT_WINOBJ_OBJ);
        sPanel.twinSpriteId = CreateSprite(&sPanelIconTemplate, 0, 0, 0);
        if (sPanel.twinSpriteId != MAX_SPRITES)
            gSprites[sPanel.twinSpriteId].oam.objMode = ST_OAM_OBJ_WINDOW;
    }
}

static void PrintPanelText(const u8 *text, u32 fontId, s32 x, s32 y)
{
    AddTextPrinterParameterized3(sPanel.windowId, fontId, x, y, sPanelTextColors, TEXT_SKIP_DRAW, text);
}

// "×24" or "Lv.57", on a small plate at the lower right of the ball.
static void DrawPanelNumber(void)
{
    u8 text[8];
    u32 width;

    StringCopy(text, sPanel.shown.isMon ? sText_Level : sText_Quantity);
    ConvertIntToDecimalStringN(&text[StringLength(text)], sPanel.shown.number, STR_CONV_MODE_LEFT_ALIGN, 4);
    width = GetStringWidth(FONT_SMALL, text, 0) + 5;
    FillWindowPixelRect(sPanel.windowId, PIXEL_FILL(PANEL_COLOR_RING), NUMBER_X + 1, NUMBER_Y, width - 2, NUMBER_HEIGHT);
    FillWindowPixelRect(sPanel.windowId, PIXEL_FILL(PANEL_COLOR_RING), NUMBER_X, NUMBER_Y + 1, width, NUMBER_HEIGHT - 2);
    FillWindowPixelRect(sPanel.windowId, PIXEL_FILL(PANEL_COLOR_TAB), NUMBER_X + 1, NUMBER_Y + 1, width - 2, NUMBER_HEIGHT - 2);
    PrintPanelText(text, FONT_SMALL, NUMBER_X + 3, NUMBER_Y - 1);
}

#define TILE_ROW_WORDS      (PANEL_WIDTH * TILE_SIZE_4BPP / sizeof(u32))

// All that is above the tab: the ball where the slide has it, the dots, the
// number once it stands still. Word by word, not with BlitBitmapRectToWindow:
// that goes pixel by pixel, and redrawing the panel with it took over two
// frames for each step of the slide (user, 24/12: the game slowed down).
static void DrawPanelBall(void)
{
    u32 *window = (u32 *)GetWindowAttribute(sPanel.windowId, WINDOW_TILE_DATA);
    s32 dy = sSlide[sPanel.slide];
    s32 ballY = BALL_CENTER_Y - BALL_HEIGHT / 2 + dy;

    CpuFastFill(0, window, TAB_Y / 8 * TILE_ROW_WORDS * sizeof(u32));
    for (s32 y = max(ballY, 0); y < min(ballY + BALL_HEIGHT, TAB_Y); y++)
    {
        u32 srcY = y - ballY;
        const u32 *src = &sPanelBallGfx[srcY / 8 * BALL_TILES_WIDE * 8 + srcY % 8];
        u32 *dest = &window[y / 8 * TILE_ROW_WORDS + BALL_TILE_X * 8 + y % 8];

        for (u32 tile = 0; tile < BALL_TILES_WIDE; tile++)
            dest[tile * 8] = src[tile * 8];
    }
    // The dots share tiles with the ball but no pixels.
    if (sPanel.shown.canScroll)
    {
        for (u32 i = 0; i < TILE_ROW_WORDS; i++)
            window[DOTS_TILE_Y * TILE_ROW_WORDS + i] |= sPanelBaseGfx[i];
    }
    if (sPanel.shown.number != 0 && sPanel.slide == 0)
        DrawPanelNumber();
    CopyWindowRectToVram(sPanel.windowId, COPYWIN_GFX, 0, 0, PANEL_WIDTH, TAB_Y / 8);
    DrawPanelIcon(dy);
}

static void DrawPanelTab(void)
{
    u32 *window = (u32 *)GetWindowAttribute(sPanel.windowId, WINDOW_TILE_DATA);
    u32 fontId = GetFontIdToFit(sPanel.shown.name, FONT_SMALL, 0, TAB_TEXT_WIDTH);

    CpuFastCopy(&sPanelBaseGfx[TILE_ROW_WORDS], &window[TAB_Y / 8 * TILE_ROW_WORDS], 2 * TILE_ROW_WORDS * sizeof(u32));
    PrintPanelText(sPanel.shown.name, fontId,
                   BALL_CENTER_X - GetStringWidth(fontId, sPanel.shown.name, 0) / 2, TAB_Y);
    CopyWindowRectToVram(sPanel.windowId, COPYWIN_GFX, 0, TAB_Y / 8, PANEL_WIDTH, 2);
}

static bool32 OpenPanel(void)
{
    struct WindowTemplate template;

    SetWindowTemplateFields(&template, 0, PANEL_LEFT, PANEL_TOP, PANEL_WIDTH, PANEL_HEIGHT, PANEL_PAL, PANEL_BASE_BLOCK);
    sPanel.windowId = AddWindow(&template);
    if (sPanel.windowId == WINDOW_NONE)
        return FALSE;
    sPanel.up = TRUE;
    sPanel.slide = 0;
    LoadPanelPalette();
    FillWindowPixelBuffer(sPanel.windowId, PIXEL_FILL(0));
    PutWindowTilemap(sPanel.windowId);
    CopyWindowToVram(sPanel.windowId, COPYWIN_MAP);
    CpuFastFill(0, sPanel.icon, sizeof(sPanel.icon));
    CreatePanelIconSprites();
    return TRUE;
}

// Every frame the panel is up: opens it, redraws it if something changed, and
// slides the ball when the side did.
void CatchPanel_Show(const struct CatchPanelContent *content)
{
    bool32 redraw = FALSE;
    bool32 takeContent;

    if (!sPanel.up)
    {
        if (!OpenPanel())
            return;
        redraw = takeContent = TRUE;
    }
    else
    {
        if (sPanel.slide == 0 && content->isMon != sPanel.shown.isMon)
        {
            sPanel.slide = 1;
            sPanel.slideTimer = 0;
            redraw = TRUE;
        }
        else if (sPanel.slide != 0 && ++sPanel.slideTimer == SLIDE_FRAMES_PER_STEP)
        {
            sPanel.slideTimer = 0;
            sPanel.slide = (sPanel.slide + 1) % ARRAY_COUNT(sSlide);
            redraw = TRUE;
        }
        // The other side only with the ball out of sight; the same side (a
        // Ball scrolled or thrown) at once.
        takeContent = (content->isMon == sPanel.shown.isMon || sPanel.slide == SLIDE_BOTTOM)
                   && memcmp(content, &sPanel.shown, sizeof(*content)) != 0;
    }

    if (takeContent)
    {
        sPanel.shown = *content;
        LoadPanelIcon();
        DrawPanelTab();
        redraw = TRUE;
    }
    if (redraw)
        DrawPanelBall();
}

void CatchPanel_Hide(void)
{
    if (!sPanel.up)
        return;
    sPanel.up = FALSE;
    if (sPanel.spriteId != MAX_SPRITES)
        DestroySprite(&gSprites[sPanel.spriteId]);
    if (sPanel.twinSpriteId != MAX_SPRITES)
        DestroySprite(&gSprites[sPanel.twinSpriteId]);
    FreeSpriteTilesByTag(TAG_PANEL_ICON);
    FreeSpritePaletteByTag(PALTAG_PANEL_ICON);
    FillWindowPixelBuffer(sPanel.windowId, PIXEL_FILL(0));
    ClearWindowTilemap(sPanel.windowId);
    CopyWindowToVram(sPanel.windowId, COPYWIN_FULL);
    RemoveWindow(sPanel.windowId);
}
