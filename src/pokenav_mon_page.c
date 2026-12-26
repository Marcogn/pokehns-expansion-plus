#include "global.h"
#include "bg.h"
#include "data.h"
#include "menu.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_storage_system.h"
#include "pokenav.h"
#include "pokenav_mon_page.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "ui_kit.h"
#include "window.h"
#include "constants/rgb.h"

// As the calls' page: BG 2 the header and the panel, BG 3 the list.
#define PAL_KIT             2
#define PAL_LIST            3
#define PAGE_BASE_TILE      0x90 // after the tiles of the list
#define LIST_LEFT           11
#define PANEL_WIDTH         11
#define PANEL_HEIGHT        128
#define PANEL_EDGE_X        81
#define PANEL_EDGE_WIDTH    3
#define PANEL_SLOPE         16
#define BALL_X              38
#define BALL_Y              34
#define BALL_RADIUS         26
#define ICON_X              BALL_X
#define ICON_Y              (UI_KIT_HEADER_HEIGHT + BALL_Y - 2)

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 2, .charBaseIndex = 2, .mapBaseIndex = 0x06, .priority = 2, .baseTile = PAGE_BASE_TILE},
    {.bg = 3, .charBaseIndex = 1, .mapBaseIndex = 0x07, .priority = 3},
};

static const struct WindowTemplate sHeaderWindowTemplate =
{
    .bg = 2,
    .tilemapLeft = 0,
    .tilemapTop = 0,
    .width = 30,
    .height = UI_KIT_HEADER_HEIGHT / 8,
    .paletteNum = PAL_KIT,
    .baseBlock = 1
};

static const struct WindowTemplate sPanelWindowTemplate =
{
    .bg = 2,
    .tilemapLeft = 0,
    .tilemapTop = UI_KIT_HEADER_HEIGHT / 8,
    .width = PANEL_WIDTH,
    .height = PANEL_HEIGHT / 8,
    .paletteNum = PAL_KIT,
    .baseBlock = 61
};

void PokenavMonPage_InitBgs(struct PokenavMonPage *page)
{
    HideBg(1);
    HideBg(2);
    HideBg(3);
    InitBgTemplates(sBgTemplates, ARRAY_COUNT(sBgTemplates));
    ChangeBgX(2, 0, BG_COORD_SET);
    ChangeBgY(2, 0, BG_COORD_SET);
    BgDmaFill(2, 0, 0, 1);
    SetBgTilemapBuffer(2, page->bgTilemapBuffer);
    FillBgTilemapBufferRect(2, PAGE_BASE_TILE, 0, 0, 32, 32, 0); // its blank tile: the map has no base
    CopyBgTilemapBufferToVram(2);
    Pokenav_LoadKitPalette(PAL_KIT);
    Pokenav_LoadKitPalette(PAL_LIST);
    page->icon = NULL;
    page->shown = FALSE;
}

void PokenavMonPage_CreateList(const struct PokenavMonList *list, u32 startIndex, void (*drawRow)(u32, s32, u32, bool32))
{
    struct PokenavListTemplate template = {0};

    template.list = (struct PokenavListItem *)list->monData;
    template.count = list->listCount;
    template.itemSize = sizeof(list->monData[0]);
    template.startIndex = startIndex;
    template.item_X = LIST_LEFT;
    template.windowWidth = MON_PAGE_LIST_WIDTH / 8;
    template.listTop = UI_KIT_HEADER_HEIGHT / 8;
    template.maxShowed = MON_PAGE_ROWS;
    template.fillValue = PAL_LIST;
    template.drawRowFunc = drawRow;
    CreatePokenavList(&sBgTemplates[1], &template, 2);
}

void PokenavMonPage_Open(struct PokenavMonPage *page)
{
    page->headerWindowId = AddWindow(&sHeaderWindowTemplate);
    page->panelWindowId = AddWindow(&sPanelWindowTemplate);
    PutWindowTilemap(page->headerWindowId);
    PutWindowTilemap(page->panelWindowId);
    CopyWindowToVram(page->headerWindowId, COPYWIN_MAP);
    ShowBg(2);
    ShowBg(3);
}

static void FreeIcon(struct PokenavMonPage *page)
{
    if (page->icon == NULL)
        return;
    FreeSpritePaletteByTag(GetSpritePaletteTagByPaletteNum(page->icon->oam.paletteNum));
    FreeAndDestroyMonIconSprite(page->icon);
    page->icon = NULL;
}

// The lists have no eggs in them.
void PokenavMonPage_ShowIcon(struct PokenavMonPage *page, const struct PokenavMonListItem *item)
{
    struct BoxPokemon *mon;
    u32 species, personality, spriteId;

    FreeIcon(page);
    if (item->boxId == TOTAL_BOXES_COUNT)
        mon = &gPlayerParty[item->monId].box;
    else
        mon = GetBoxedMonPtr(item->boxId, item->monId);
    species = GetBoxMonData(mon, MON_DATA_SPECIES);
    personality = GetBoxMonData(mon, MON_DATA_PERSONALITY);
    LoadMonIconPalettePersonality(species, personality);
    spriteId = CreateMonIcon(species, SpriteCallbackDummy, ICON_X, ICON_Y, 0, personality);
    if (spriteId == MAX_SPRITES)
        return;
    page->icon = &gSprites[spriteId];
    page->icon->oam.priority = 1;
    // The first one comes while the screen is black, and the palette is loaded lit.
    if (!page->shown)
        PokenavFillPalette(page->icon->oam.paletteNum, RGB_BLACK);
    page->shown = TRUE;
}

static void DrawPanelEdge(u32 windowId)
{
    u32 count = PokenavList_GetCount();
    u32 top = PokenavList_GetTopIndex();
    s32 thumb = count > MON_PAGE_ROWS ? max(PANEL_HEIGHT * MON_PAGE_ROWS / count, 12) : PANEL_HEIGHT;
    s32 start = count > MON_PAGE_ROWS ? (PANEL_HEIGHT - thumb) * top / (count - MON_PAGE_ROWS) : 0;

    for (s32 y = 0; y < PANEL_HEIGHT; y++)
    {
        s32 x = PANEL_EDGE_X - y / PANEL_SLOPE;
        bool32 lit = count > MON_PAGE_ROWS && y >= start && y < start + thumb;

        UiKit_FillRect(windowId, x, y, x + PANEL_EDGE_WIDTH - 1, y, lit ? UI_KIT_GLOW : UI_KIT_BAND_LIT);
    }
}

static void PrintPanel(u32 windowId, u32 fontId, s32 y, const u8 *text)
{
    if (text != NULL)
        UiKit_Print(windowId, GetFontIdToFit(text, fontId, 0, 2 * BALL_X), BALL_X - GetStringWidth(GetFontIdToFit(text, fontId, 0, 2 * BALL_X), text, 0) / 2,
                    y, UI_KIT_WHITE, UI_KIT_GREY, text);
}

void PokenavMonPage_Update(struct PokenavMonPage *page, const u8 *title, const u8 *right, const u8 *label, const u8 *value, const struct PokenavMonListItem *item)
{
    u32 windowId = page->panelWindowId;

    UiKit_DrawHeader(page->headerWindowId, title, 0, 1, right);
    CopyWindowToVram(page->headerWindowId, COPYWIN_GFX);
    FillWindowPixelBuffer(windowId, PIXEL_FILL(UI_KIT_PAGE));
    UiKit_FillLeanBy(windowId, 0, 0, PANEL_EDGE_X - 1, PANEL_HEIGHT - 1, UI_KIT_BASE, UI_KIT_LEAN_RIGHT, PANEL_SLOPE);
    DrawPanelEdge(windowId);
    UiKit_DrawBall(windowId, BALL_X, BALL_Y, BALL_RADIUS, TRUE, UI_KIT_TAB_LIGHT);
    PrintPanel(windowId, FONT_NARROW, 68, label);
    PrintPanel(windowId, FONT_NORMAL, 86, value);
    CopyWindowToVram(windowId, COPYWIN_GFX);
    if (item != NULL)
        PokenavMonPage_ShowIcon(page, item);
}

void PokenavMonPage_Close(struct PokenavMonPage *page)
{
    FreeIcon(page);
    RemoveWindow(page->headerWindowId);
    RemoveWindow(page->panelWindowId);
}

void PokenavMonPage_DrawRow(u32 windowId, s32 y, const struct PokenavMonListItem *item, s32 value, bool32 selected)
{
    u8 text[POKEMON_NAME_BUFFER_SIZE + 4];
    u8 *end;
    u32 gender, level;
    u32 color = selected ? UI_KIT_WHITE : UI_KIT_TEXT;
    u32 shadow = selected ? UI_KIT_GREY : UI_KIT_SHADOW;
    u32 dim = selected ? UI_KIT_BAND_DIM : UI_KIT_DIM;

    if (selected)
        UiKit_DrawBand(windowId, 0, y + 1, MON_PAGE_LIST_WIDTH - 2, y + 14);
    if (item->boxId == TOTAL_BOXES_COUNT)
    {
        struct Pokemon *mon = &gPlayerParty[item->monId];

        gender = GetMonGender(mon);
        level = GetLevelFromMonExp(mon);
        GetMonData(mon, MON_DATA_NICKNAME, text);
    }
    else
    {
        struct BoxPokemon *mon = GetBoxedMonPtr(item->boxId, item->monId);

        gender = GetBoxMonGender(mon);
        level = GetLevelFromBoxMonExp(mon);
        GetBoxMonData(mon, MON_DATA_NICKNAME, text);
    }
    StringGet_Nickname(text);
    UiKit_Print(windowId, GetFontIdToFit(text, FONT_NARROW, 0, MON_PAGE_NAME_WIDTH), MON_PAGE_NAME_X, y + 1, color, shadow, text);
    if (gender == MON_MALE || gender == MON_FEMALE)
        UiKit_Print(windowId, FONT_NARROW, MON_PAGE_GENDER_X, y + 1, dim, shadow, gender == MON_MALE ? gText_MaleSymbol : gText_FemaleSymbol);
    end = StringCopy(text, COMPOUND_STRING("Lv"));
    ConvertIntToDecimalStringN(end, level, STR_CONV_MODE_LEFT_ALIGN, 3);
    UiKit_Print(windowId, FONT_NARROW, MON_PAGE_LEVEL_X, y + 1, dim, shadow, text);
    if (value >= 0)
    {
        ConvertIntToDecimalStringN(text, value, STR_CONV_MODE_LEFT_ALIGN, 3);
        UiKit_Print(windowId, FONT_NARROW, MON_PAGE_VALUE_RIGHT - GetStringWidth(FONT_NARROW, text, 0), y + 1, color, shadow, text);
    }
}
