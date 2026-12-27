#include "global.h"
#include "malloc.h"
#include "battle.h"
#include "battle_healthbox.h"
#include "option_menu.h"
#include "sprite.h"
#include "string_util.h"
#include "text.h"
#include "ui_kit.h"
#include "ui_theme.h"
#include "constants/characters.h"
#include "constants/rgb.h"

// Rows of a box, from the first of its page.
#define NAME_TEXT_Y     (HEALTHBOX_PAGE_TOP - 2)
#define NAME_ROWS       12
#define BAR_Y           (HEALTHBOX_PAGE_TOP + 14)
#define BAR_HEIGHT      5       // with its outline
#define MARKS_Y         (HEALTHBOX_PAGE_TOP + 13)
#define EXP_Y           (HEALTHBOX_PAGE_TOP + 30)
#define EXP_HEIGHT      2

#define TILES_32        32      // 64x32
#define TILES_64        64      // 64x64
#define OWN_X           (DISPLAY_WIDTH - HEALTHBOX_WIDTH + HEALTHBOX_SPRITE_WIDTH / 2)
#define FOE_X           (HEALTHBOX_SPRITE_WIDTH / 2)
// The center of the sprite that puts the page's first row on this one.
#define PAGE_AT(y, height) ((y) - HEALTHBOX_PAGE_TOP + (height) / 2)

const struct HealthboxLayout gHealthboxLayouts[HEALTHBOX_KIND_COUNT] =
{
    [HEALTHBOX_KIND_PLAYER]         = {OWN_X, PAGE_AT(74, 64), TILES_64, 33, 34, 37, 122, TRUE},
    [HEALTHBOX_KIND_OPPONENT]       = {FOE_X, PAGE_AT(16, 32), TILES_32, 104, 22, 7, 92, FALSE},
    [HEALTHBOX_KIND_PLAYER_LEFT]    = {OWN_X, PAGE_AT(61, 32), TILES_32, 30, 22, 34, 122, TRUE},
    [HEALTHBOX_KIND_PLAYER_RIGHT]   = {OWN_X, PAGE_AT(86, 32), TILES_32, 36, 22, 40, 122, TRUE},
    [HEALTHBOX_KIND_OPPONENT_LEFT]  = {FOE_X, PAGE_AT(5, 32), TILES_32, 107, 22, 7, 95, FALSE},
    [HEALTHBOX_KIND_OPPONENT_RIGHT] = {FOE_X, PAGE_AT(30, 32), TILES_32, 101, 22, 7, 89, FALSE},
    [HEALTHBOX_KIND_SAFARI]         = {OWN_X, PAGE_AT(82, 32), TILES_32, 41, 26, 45, 122, TRUE},
};

// Pictures in rows of tiles, one after the other: caught Ball, star, first
// encounter, then the statuses. The plate of a status is HEALTHBOX_STATUS.
static const u8 sIcons[] = INCBIN_U8("graphics/battle_interface/kit/healthbox_icons.4bpp");
enum { ICON_BALL, ICON_STAR, ICON_FIRST, ICON_STATUS };
#define STATUS_TILES 3

// Under white letters all of these pass 3:1.
static const u16 sStatusColors[] =
{
    [HEALTHBOX_STATUS_PSN] = RGB(21, 9, 23),
    [HEALTHBOX_STATUS_PAR] = RGB(20, 15, 1),
    [HEALTHBOX_STATUS_SLP] = RGB(14, 14, 13),
    [HEALTHBOX_STATUS_FRZ] = RGB(7, 16, 25),
    [HEALTHBOX_STATUS_BRN] = RGB(27, 10, 5),
    [HEALTHBOX_STATUS_FRB] = RGB(7, 16, 25),
};

// The five colors of a shiny Pokemon's box: gold, or ruby with COLOR on Gold,
// whose boxes are gold already. The pages are full colors on purpose: a shade
// near the normal page is not noticed (issue #146).
struct ShinyColors { u16 page, shadow, text, base, lit; };
static const struct ShinyColors sShinyColors[2][2] =
{
    {
        [FALSE] = {RGB(31, 27, 11), RGB(25, 20, 5), RGB(8, 6, 0), RGB(10, 7, 0), RGB(26, 19, 0)},
        [TRUE]  = {RGB(12, 8, 2), RGB(4, 3, 0), RGB(31, 31, 29), RGB(5, 3, 0), RGB(31, 26, 6)},
    },
    {
        [FALSE] = {RGB(31, 22, 24), RGB(26, 15, 17), RGB(9, 2, 4), RGB(9, 2, 4), RGB(25, 6, 10)},
        [TRUE]  = {RGB(17, 4, 8), RGB(6, 1, 2), RGB(31, 29, 29), RGB(4, 1, 2), RGB(28, 11, 14)},
    },
};

void Healthbox_GetPalette(u16 *palette, bool32 shiny)
{
    bool32 dark = IsDarkUiEnabled() ? TRUE : FALSE;
    u16 kit[UI_KIT_COLOR_COUNT];

    UiKit_GetPalette(kit);
    memset(palette, 0, HEALTHBOX_COLOR_COUNT * sizeof(u16));
    palette[HEALTHBOX_WHITE] = RGB_WHITE;
    palette[HEALTHBOX_PAGE] = kit[UI_KIT_PAGE];
    palette[HEALTHBOX_SHADOW] = kit[UI_KIT_SHADOW];
    palette[HEALTHBOX_TEXT] = kit[UI_KIT_TEXT];
    palette[HEALTHBOX_BASE] = kit[UI_KIT_BASE];
    palette[HEALTHBOX_LIT] = kit[UI_KIT_BAND_LIT];
    if (shiny)
    {
        const struct ShinyColors *colors = &sShinyColors[GetUiTheme() == UI_THEME_GOLD][dark];

        palette[HEALTHBOX_PAGE] = colors->page;
        palette[HEALTHBOX_SHADOW] = colors->shadow;
        palette[HEALTHBOX_TEXT] = colors->text;
        palette[HEALTHBOX_BASE] = colors->base;
        palette[HEALTHBOX_LIT] = colors->lit;
    }
    palette[HEALTHBOX_RED] = RGB(30, 9, 6);
    palette[HEALTHBOX_GREEN] = RGB(10, 26, 14);
    palette[HEALTHBOX_YELLOW] = RGB(31, 24, 4);
    // Those of the party menu.
    palette[HEALTHBOX_FEMALE] = dark ? RGB(31, 21, 21) : RGB(24, 3, 5);
    palette[HEALTHBOX_BLUE] = dark ? RGB(17, 25, 31) : RGB(3, 10, 24);
}

u16 Healthbox_GetStatusColor(enum HealthboxStatus status)
{
    return sStatusColors[status];
}

enum HealthboxStatus Healthbox_GetStatus(u32 status1)
{
    if (status1 & STATUS1_SLEEP)
        return HEALTHBOX_STATUS_SLP;
    if (status1 & STATUS1_PSN_ANY)
        return HEALTHBOX_STATUS_PSN;
    if (status1 & STATUS1_BURN)
        return HEALTHBOX_STATUS_BRN;
    if (status1 & STATUS1_FREEZE)
        return HEALTHBOX_STATUS_FRZ;
    if (status1 & STATUS1_FROSTBITE)
        return HEALTHBOX_STATUS_FRB;
    if (status1 & STATUS1_PARALYSIS)
        return HEALTHBOX_STATUS_PAR;
    return HEALTHBOX_STATUS_NONE;
}

// Whoever has something left shows at least one pixel.
u32 Healthbox_GetBarPixels(s32 value, s32 maxValue, u32 width)
{
    u32 pixels;

    if (value <= 0 || maxValue <= 0)
        return 0;
    if (value >= maxValue)
        return width;
    pixels = (u32)value * width / maxValue;
    return max(pixels, 1);
}

u32 Healthbox_GetNameWidth(enum HealthboxKind kind)
{
    return gHealthboxLayouts[kind].levelRight - HEALTHBOX_LEVEL_WIDTH - gHealthboxLayouts[kind].nameX;
}

u32 Healthbox_GetNameFont(enum HealthboxKind kind, const u8 *name)
{
    return GetFontIdToFit(name, FONT_SMALL, 0, Healthbox_GetNameWidth(kind));
}

// The box is one picture on two sprites. Eight pixels, the leftmost in the low
// nibble: OBJ VRAM can't be written a byte at a time.
static u32 *GetPixels(u32 spriteId, u32 x, u32 y)
{
    const struct Sprite *sprite = &gSprites[x < HEALTHBOX_SPRITE_WIDTH ? spriteId : gSprites[spriteId].oam.affineParam];
    u32 tile = sprite->oam.tileNum + y / 8 * (HEALTHBOX_SPRITE_WIDTH / 8) + x % HEALTHBOX_SPRITE_WIDTH / 8;

    return (u32 *)(OBJ_VRAM0 + tile * TILE_SIZE_4BPP) + y % 8;
}

static void FillRow(u32 spriteId, s32 left, s32 right, u32 y, u32 color)
{
    s32 x;

    left = max(left, 0);
    right = min(right, HEALTHBOX_WIDTH - 1);
    for (x = left & ~7; x <= right; x += 8)
    {
        u32 mask = 0xFFFFFFFF;
        u32 *pixels = GetPixels(spriteId, x, y);

        if (x < left)
            mask <<= (left - x) * 4;
        if (x + 7 > right)
            mask &= 0xFFFFFFFF >> ((x + 7 - right) * 4);
        *pixels = (*pixels & ~mask) | (color * 0x11111111 & mask);
    }
}

static void FillRect(u32 spriteId, s32 left, u32 top, s32 width, u32 height, u32 color)
{
    u32 y;

    if (width <= 0)
        return;
    for (y = top; y < top + height; y++)
        FillRow(spriteId, left, left + width - 1, y, color);
}

static void DrawIcon(u32 spriteId, u32 left, u32 top, u32 icon, u32 tiles, u32 statusColor, bool32 dim)
{
    u32 x, y;

    for (y = 0; y < 8; y++)
    {
        for (x = 0; x < tiles * 8; x++)
        {
            u32 pair = sIcons[(icon + x / 8) * TILE_SIZE_4BPP + y * 4 + x % 8 / 2];
            u32 color = x % 2 ? pair >> 4 : pair & 0xF;

            if (color == 0 || (dim && (x + y) % 2))
                continue;
            if (color == HEALTHBOX_STATUS)
                color = statusColor;
            FillRow(spriteId, left + x, left + x, top + y, color);
        }
    }
}

static void PrintTextInColor(u32 spriteId, u32 fontId, u32 x, u32 y, const u8 *text, u32 foreground, u32 shadow)
{
    union TextColor color = {.foreground = foreground, .shadow = shadow};
    struct Sprite *left = &gSprites[spriteId];
    struct Sprite *right = &gSprites[left->oam.affineParam];
    // The text printer follows data[1] to the next sprite of the row.
    s16 savedLeft = left->data[1], savedRight = right->data[1];

    left->data[1] = left->oam.affineParam;
    right->data[1] = SPRITE_NONE;
    // A text that begins past the first sprite would lose its first letter.
    if (x < HEALTHBOX_SPRITE_WIDTH)
        AddSpriteTextPrinterParameterized6(spriteId, fontId, x, y, 0, 0, color, 0, text);
    else
        AddSpriteTextPrinterParameterized6(left->oam.affineParam, fontId, x - HEALTHBOX_SPRITE_WIDTH, y, 0, 0, color, 0, text);
    left->data[1] = savedLeft;
    right->data[1] = savedRight;
}

static void PrintText(u32 spriteId, u32 fontId, u32 x, u32 y, const u8 *text)
{
    PrintTextInColor(spriteId, fontId, x, y, text, HEALTHBOX_TEXT, HEALTHBOX_SHADOW);
}

// The page, a dark edge along it and a lit strip on the screen's side.
void Healthbox_DrawPage(u32 spriteId, enum HealthboxKind kind)
{
    const struct HealthboxLayout *layout = &gHealthboxLayouts[kind];
    u32 height = layout->tiles / (HEALTHBOX_SPRITE_WIDTH / 8) * 8;
    s32 bottom = HEALTHBOX_PAGE_TOP + layout->rows;
    s32 y;

    for (y = 0; y < (s32)height; y++)
    {
        s32 edge = layout->edge - (y - HEALTHBOX_PAGE_TOP) / 2;
        bool32 inPage = y >= HEALTHBOX_PAGE_TOP && y < bottom;

        FillRow(spriteId, 0, HEALTHBOX_WIDTH - 1, y, 0);
        if (y < HEALTHBOX_PAGE_TOP - 1 || y > bottom)
            continue;
        if (layout->ownSide)
        {
            FillRow(spriteId, edge - 2, HEALTHBOX_WIDTH - 1, y, HEALTHBOX_BASE);
            if (inPage)
            {
                FillRow(spriteId, edge, HEALTHBOX_WIDTH - 1, y, HEALTHBOX_PAGE);
                FillRow(spriteId, HEALTHBOX_WIDTH - 3, HEALTHBOX_WIDTH - 1, y, HEALTHBOX_LIT);
            }
        }
        else
        {
            FillRow(spriteId, 0, edge + 2, y, HEALTHBOX_BASE);
            if (inPage)
            {
                FillRow(spriteId, 0, edge, y, HEALTHBOX_PAGE);
                FillRow(spriteId, 0, 2, y, HEALTHBOX_LIT);
            }
        }
    }
}

void Healthbox_DrawName(u32 spriteId, enum HealthboxKind kind, const u8 *name)
{
    const struct HealthboxLayout *layout = &gHealthboxLayouts[kind];

    FillRect(spriteId, layout->nameX, HEALTHBOX_PAGE_TOP, Healthbox_GetNameWidth(kind), NAME_ROWS, HEALTHBOX_PAGE);
    PrintText(spriteId, Healthbox_GetNameFont(kind, name), layout->nameX, NAME_TEXT_Y, name);
}

u32 Healthbox_DrawLevel(u32 spriteId, enum HealthboxKind kind, u32 level, bool32 hasIndicator)
{
    const struct HealthboxLayout *layout = &gHealthboxLayouts[kind];
    u8 text[8], *digits = text;
    u32 width;

    // The indicator of a gimmick is a sprite over the place of "Lv".
    if (!hasIndicator)
        *digits++ = CHAR_LV;
    ConvertIntToDecimalStringN(digits, level, STR_CONV_MODE_LEFT_ALIGN, 3);
    width = GetStringWidth(FONT_SMALL, text, 0);
    FillRect(spriteId, layout->levelRight - HEALTHBOX_LEVEL_WIDTH, HEALTHBOX_PAGE_TOP, HEALTHBOX_LEVEL_WIDTH, NAME_ROWS, HEALTHBOX_PAGE);
    PrintText(spriteId, FONT_SMALL, layout->levelRight - width, NAME_TEXT_Y, text);
    return layout->levelRight - width;
}

u32 Healthbox_DrawMarks(u32 spriteId, enum HealthboxKind kind, u32 marks, enum HealthboxStatus status, u32 statusColor)
{
    const struct HealthboxLayout *layout = &gHealthboxLayouts[kind];
    u32 x = layout->ownSide ? layout->nameX - 4 : layout->nameX;
    // Halfway between the band on the screen's edge and the bar.
    u32 markX = layout->ownSide ? x : x - 2;

    // In doubles the numbers can be here, and they are taller.
    FillRect(spriteId, markX, MARKS_Y - 1, layout->levelRight - markX, kind == HEALTHBOX_KIND_PLAYER ? 8 : 10, HEALTHBOX_PAGE);
    if (marks & (HEALTHBOX_MARK_CAUGHT | HEALTHBOX_MARK_CAUGHT_DIM))
    {
        DrawIcon(spriteId, markX, MARKS_Y, ICON_BALL, 1, 0, (marks & HEALTHBOX_MARK_CAUGHT_DIM) != 0);
        x += 9;
    }
    else if (marks & HEALTHBOX_MARK_FIRST)
    {
        DrawIcon(spriteId, markX, MARKS_Y, ICON_FIRST, 1, 0, FALSE);
        x += 8;
    }
    if (marks & HEALTHBOX_MARK_SHINY)
    {
        DrawIcon(spriteId, x, MARKS_Y - 1, ICON_STAR, 1, 0, FALSE);
        x += 10;
    }
    if (status != HEALTHBOX_STATUS_NONE)
    {
        DrawIcon(spriteId, x, MARKS_Y - 1, ICON_STATUS + status * STATUS_TILES, STATUS_TILES, statusColor, FALSE);
        x += 22;
    }
    return x;
}

void Healthbox_DrawHpBar(u32 spriteId, enum HealthboxKind kind, u32 left, u32 pixels, u32 color)
{
    s32 width = gHealthboxLayouts[kind].levelRight - left;

    FillRect(spriteId, left, BAR_Y, width, BAR_HEIGHT, HEALTHBOX_BASE);
    FillRect(spriteId, left + 1, BAR_Y + 1, pixels, BAR_HEIGHT - 2, color);
}

// Under the bar in singles, in its place in doubles.
void Healthbox_DrawHpNumbers(u32 spriteId, enum HealthboxKind kind, u32 left, s32 hp, s32 maxHp)
{
    const struct HealthboxLayout *layout = &gHealthboxLayouts[kind];
    u32 top = HEALTHBOX_PAGE_TOP + (kind == HEALTHBOX_KIND_PLAYER ? 19 : 11);
    u8 text[12], *end;
    u32 width;

    end = ConvertIntToDecimalStringN(text, hp, STR_CONV_MODE_LEFT_ALIGN, 4);
    *end++ = CHAR_SLASH;
    ConvertIntToDecimalStringN(end, maxHp, STR_CONV_MODE_LEFT_ALIGN, 4);
    width = GetStringWidth(FONT_SMALL, text, 0);
    FillRect(spriteId, left, top, layout->levelRight - left, 10, HEALTHBOX_PAGE);
    PrintText(spriteId, FONT_SMALL, layout->levelRight - width, top - 2, text);
}

// Eight pixels from the oblique edge, on the bar's row.
static u32 GetExpBarLeft(enum HealthboxKind kind)
{
    return gHealthboxLayouts[kind].edge - (EXP_Y - HEALTHBOX_PAGE_TOP) / 2 + 8;
}

u32 Healthbox_GetExpBarWidth(enum HealthboxKind kind)
{
    return gHealthboxLayouts[kind].levelRight - GetExpBarLeft(kind);
}

void Healthbox_DrawExpBar(u32 spriteId, enum HealthboxKind kind, u32 pixels)
{
    FillRect(spriteId, GetExpBarLeft(kind), EXP_Y, Healthbox_GetExpBarWidth(kind), EXP_HEIGHT, HEALTHBOX_SHADOW);
    FillRect(spriteId, GetExpBarLeft(kind), EXP_Y, pixels, EXP_HEIGHT, HEALTHBOX_BLUE);
}

void Healthbox_DrawSafari(u32 spriteId, const u8 *title, const u8 *left)
{
    const struct HealthboxLayout *layout = &gHealthboxLayouts[HEALTHBOX_KIND_SAFARI];

    FillRect(spriteId, layout->nameX, HEALTHBOX_PAGE_TOP, layout->levelRight - layout->nameX, layout->rows, HEALTHBOX_PAGE);
    PrintText(spriteId, FONT_SMALL, layout->nameX, NAME_TEXT_Y, title);
    PrintText(spriteId, FONT_SMALL, layout->levelRight - GetStringWidth(FONT_SMALL, left, 0), NAME_TEXT_Y + 12, left);
}

// The pop-up comes from the edge its Pokemon stands at: the player's is on the
// left of the screen, the opponent's on the right.
#define POP_UP_OWNER_ROWS   12
#define POP_UP_ROWS         24
#define POP_UP_OWN_EDGE     107
#define POP_UP_FOE_EDGE     21
#define POP_UP_ABILITY_Y    (HEALTHBOX_PAGE_TOP + POP_UP_OWNER_ROWS)

static void FillPopUpRows(u32 spriteId, bool32 ownSide, u32 top, u32 rows, u32 color)
{
    for (u32 y = top; y < top + rows; y++)
    {
        s32 slope = (y - HEALTHBOX_PAGE_TOP) / 2;

        if (ownSide)
            FillRow(spriteId, 3, POP_UP_OWN_EDGE - slope, y, color);
        else
            FillRow(spriteId, POP_UP_FOE_EDGE - slope, HEALTHBOX_WIDTH - 4, y, color);
    }
}

void Healthbox_DrawPopUp(u32 spriteId, bool32 ownSide)
{
    for (u32 y = 0; y < 32; y++)
        FillRow(spriteId, 0, HEALTHBOX_WIDTH - 1, y, 0);
    for (u32 y = HEALTHBOX_PAGE_TOP - 1; y <= HEALTHBOX_PAGE_TOP + POP_UP_ROWS; y++)
    {
        s32 slope = ((s32)y - HEALTHBOX_PAGE_TOP) / 2;

        if (ownSide)
            FillRow(spriteId, 0, POP_UP_OWN_EDGE + 2 - slope, y, HEALTHBOX_BASE);
        else
            FillRow(spriteId, POP_UP_FOE_EDGE - 2 - slope, HEALTHBOX_WIDTH - 1, y, HEALTHBOX_BASE);
    }
    FillRect(spriteId, ownSide ? 0 : HEALTHBOX_WIDTH - 3, HEALTHBOX_PAGE_TOP, 3, POP_UP_ROWS, HEALTHBOX_LIT);
    FillPopUpRows(spriteId, ownSide, POP_UP_ABILITY_Y, POP_UP_ROWS - POP_UP_OWNER_ROWS, HEALTHBOX_PAGE);
}

u32 Healthbox_GetPopUpFont(const u8 *text)
{
    return GetFontIdToFit(text, FONT_SMALL, 0, HEALTHBOX_POP_UP_TEXT_WIDTH);
}

void Healthbox_DrawPopUpOwner(u32 spriteId, bool32 ownSide, const u8 *owner)
{
    PrintTextInColor(spriteId, Healthbox_GetPopUpFont(owner), ownSide ? 9 : POP_UP_FOE_EDGE + 4, HEALTHBOX_PAGE_TOP - 2, owner, HEALTHBOX_WHITE, HEALTHBOX_BASE);
}

void Healthbox_DrawPopUpAbility(u32 spriteId, bool32 ownSide, const u8 *ability)
{
    FillPopUpRows(spriteId, ownSide, POP_UP_ABILITY_Y, POP_UP_ROWS - POP_UP_OWNER_ROWS, HEALTHBOX_PAGE);
    PrintText(spriteId, Healthbox_GetPopUpFont(ability), ownSide ? 9 : POP_UP_FOE_EDGE - 2, POP_UP_ABILITY_Y - 2, ability);
}

// gBlankGfxCompressed is 64 tiles: a singles box of the player's has 128.
void Healthbox_LoadBlankTiles(u16 tag, u32 tiles)
{
    struct SpriteSheet sheet = {AllocZeroed(tiles * TILE_SIZE_4BPP), tiles * TILE_SIZE_4BPP, tag};

    LoadSpriteSheet(&sheet);
    Free((void *)sheet.data);
}
