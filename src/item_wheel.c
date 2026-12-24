#include "global.h"
#include "item_wheel.h"
#include "bg.h"
#include "catch_panel.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_lock.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "item.h"
#include "item_icon.h"
#include "item_menu.h"
#include "main.h"
#include "malloc.h"
#include "map_name_popup.h"
#include "menu.h"
#include "overworld.h"
#include "overworld_auto_battle.h"
#include "overworld_catch.h"
#include "palette.h"
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/songs.h"

// Hasep: the wheel of registered items, opened by holding SELECT on the map.
// The D-pad picks one of the four, letting go of SELECT uses it, B closes.
// The idea of the wheel is aarant's (key-item-wheel branch of
// aarant/pokeemerald), hold-choose-release is HnS Legends Redux's; the code
// and the pictures are ours. The items themselves: GetRegisteredItem, item.c.
//
// It looks like the overworld catch's panel (user, 24/12) and takes its
// colours from there: four balls in a cross around the player, the ring of the
// chosen one lit, its name on a tab below.
//
// No sprites. On a crowded map the OBJ palettes are finished, and in a dark
// cave every sprite needs a twin. It is all on BG0, where the maps leave three
// palettes: the panel's, and the two of the message boxes, lent for the icons
// and given back. Four icons in two palettes means two icons in each, so their
// closest colours are merged (LoadIconPair).

#define WHEEL_BASE_BLOCK    8   // the panel's and the Start menu's tiles, none of them up with the wheel
#define BALL_SIZE           5   // tiles
#define BALL_TILES          (BALL_SIZE * BALL_SIZE)
#define ICON_SIZE           3   // tiles, in the middle of the ball
#define ICON_TILES          (ICON_SIZE * ICON_SIZE)
#define ICON_GFX_SIZE       (ICON_TILES * TILE_SIZE_4BPP)

#define ICONS_BASE_BLOCK    (WHEEL_BASE_BLOCK + 2 * BALL_TILES)
#define TAB_BASE_BLOCK      (ICONS_BASE_BLOCK + REGISTERED_ITEM_SLOTS * ICON_TILES)

#define TAB_LEFT            9
#define TAB_TOP             17
#define TAB_WIDTH           13
#define TAB_HEIGHT          2
#define TAB_TEXT_WIDTH      84  // between the slanted sides

// Balls and tab are an odd number of tiles wide: half a tile to the left puts
// them on the centre of the screen, where the player is.
#define WHEEL_SCROLL_X      4

#define ICON_PAL_FIRST      14
#define ICONS_PER_PAL       2
#define ICON_PALS           (REGISTERED_ITEM_SLOTS / ICONS_PER_PAL)
#define ICON_COLOR_INSIDE   1   // the ball behind the icon; 2 to 15 are the icons'
#define ICON_COLOR_FIRST    2
#define ICON_COLOR_COUNT    14

#define SLOT_NONE           REGISTERED_ITEM_SLOTS

struct ItemWheel
{
    u8 windowId;
    u8 selected;
    u16 items[REGISTERED_ITEM_SLOTS];   // ITEM_NONE also if the bag has none left
    u16 savedPals[ICON_PALS * 16];
    u32 icons[REGISTERED_ITEM_SLOTS][ICON_GFX_SIZE / sizeof(u32)]; // the copy to VRAM is queued
};

struct IconColor
{
    u16 color;
    u16 pixels;
    u8 mergedInto;
};

static EWRAM_DATA struct ItemWheel *sWheel = NULL;

static const u32 sWheelBallGfx[] = INCBIN_U32("graphics/overworld_catch/wheel_ball.4bpp"); // ring off, then lit
static const u32 sWheelTabGfx[] = INCBIN_U32("graphics/overworld_catch/wheel_tab.4bpp");

static const u8 sText_ChooseItem[] = _("Choose an item");

// In the order of the slots: up, right, down, left
static const u8 sBallPositions[REGISTERED_ITEM_SLOTS][2] =
{
    {13, 2}, {18, 7}, {13, 12}, {8, 7},
};

static void Task_ItemWheel(u8 taskId);

static u32 GetColorDistance(u16 a, u16 b)
{
    s32 red = (a & 31) - (b & 31);
    s32 green = ((a >> 5) & 31) - ((b >> 5) & 31);
    s32 blue = ((a >> 10) & 31) - ((b >> 10) & 31);

    return red * red + green * green + blue * blue;
}

// Until they fit, the two colours whose merging is seen the least become one:
// close to each other, or on few pixels.
static void MergeIconColors(struct IconColor *colors, u32 count)
{
    u32 left = count;

    while (left > ICON_COLOR_COUNT)
    {
        u32 bestCost = UINT32_MAX, keep = 0, drop = 0;

        for (u32 i = 0; i < count; i++)
        {
            if (colors[i].mergedInto != i)
                continue;
            for (u32 j = i + 1; j < count; j++)
            {
                u32 cost;

                if (colors[j].mergedInto != j)
                    continue;
                cost = GetColorDistance(colors[i].color, colors[j].color) * min(colors[i].pixels, colors[j].pixels);
                if (cost < bestCost)
                {
                    bestCost = cost;
                    keep = (colors[i].pixels >= colors[j].pixels) ? i : j;
                    drop = (keep == i) ? j : i;
                }
            }
        }
        colors[keep].pixels += colors[drop].pixels;
        for (u32 i = 0; i < count; i++)
        {
            if (colors[i].mergedInto == drop)
                colors[i].mergedInto = keep;
        }
        left--;
    }
}

// The icons of two slots, redrawn in one palette.
static void LoadIconPair(u32 pair)
{
    struct IconColor colors[ICONS_PER_PAL * 15];
    u8 colorOf[ICONS_PER_PAL][16] = {0};    // index in colors[] of each entry of an icon's palette
    u8 entryOf[ICONS_PER_PAL * 15] = {0};   // entry of the shared palette of each of colors[]
    u16 palette[16] = {0};
    u32 count = 0, entry = ICON_COLOR_FIRST;

    for (u32 i = 0; i < ICONS_PER_PAL; i++)
    {
        u32 slot = pair * ICONS_PER_PAL + i;
        const u8 *pixels = (const u8 *)sWheel->icons[slot];
        const u16 *iconPal;
        u16 used[16] = {0};

        if (sWheel->items[slot] == ITEM_NONE)
            continue;
        DecompressDataWithHeaderWram(GetItemIconPic(sWheel->items[slot]), sWheel->icons[slot]);
        iconPal = GetItemIconPalette(sWheel->items[slot]);
        for (u32 j = 0; j < ICON_GFX_SIZE; j++)
        {
            used[pixels[j] & 0xF]++;
            used[pixels[j] >> 4]++;
        }
        for (u32 j = 1; j < ARRAY_COUNT(used); j++)
        {
            u32 k;

            if (used[j] == 0)
                continue;
            for (k = 0; k < count && colors[k].color != iconPal[j]; k++)
                ;
            if (k == count)
            {
                colors[k].color = iconPal[j];
                colors[k].pixels = 0;
                colors[k].mergedInto = k;
                count++;
            }
            colors[k].pixels += used[j];
            colorOf[i][j] = k;
        }
    }

    MergeIconColors(colors, count);
    palette[ICON_COLOR_INSIDE] = gPlttBufferUnfaded[BG_PLTT_ID(CATCH_PANEL_PAL) + PANEL_COLOR_INSIDE];
    for (u32 i = 0; i < count; i++)
    {
        if (colors[i].mergedInto == i)
        {
            entryOf[i] = entry;
            palette[entry++] = colors[i].color;
        }
    }

    for (u32 i = 0; i < ICONS_PER_PAL; i++)
    {
        u8 *pixels = (u8 *)sWheel->icons[pair * ICONS_PER_PAL + i];
        u8 newEntry[16];

        newEntry[0] = ICON_COLOR_INSIDE;
        for (u32 j = 1; j < ARRAY_COUNT(newEntry); j++)
            newEntry[j] = (count == 0) ? ICON_COLOR_INSIDE : entryOf[colors[colorOf[i][j]].mergedInto];
        // An empty slot is all zeros: an empty ball
        for (u32 j = 0; j < ICON_GFX_SIZE; j++)
            pixels[j] = newEntry[pixels[j] & 0xF] | (newEntry[pixels[j] >> 4] << 4);
    }
    LoadPalette(palette, BG_PLTT_ID(ICON_PAL_FIRST + pair), PLTT_SIZE_4BPP);
}

static void DrawBall(u32 slot)
{
    u32 x = sBallPositions[slot][0], y = sBallPositions[slot][1];
    u32 ballTile = WHEEL_BASE_BLOCK + (sWheel->selected == slot ? BALL_TILES : 0);

    for (u32 i = 0; i < BALL_TILES; i++)
        FillBgTilemapBufferRect(0, ballTile + i, x + i % BALL_SIZE, y + i / BALL_SIZE, 1, 1, CATCH_PANEL_PAL);
    for (u32 i = 0; i < ICON_TILES; i++)
        FillBgTilemapBufferRect(0, ICONS_BASE_BLOCK + slot * ICON_TILES + i, x + 1 + i % ICON_SIZE, y + 1 + i / ICON_SIZE, 1, 1, ICON_PAL_FIRST + slot / ICONS_PER_PAL);
}

static void DrawTab(void)
{
    static const u8 textColors[] = {TEXT_COLOR_TRANSPARENT, PANEL_COLOR_TEXT, PANEL_COLOR_TEXT_SHADOW};
    const u8 *text = (sWheel->selected == SLOT_NONE) ? sText_ChooseItem : GetItemName(sWheel->items[sWheel->selected]);
    u32 fontId = GetFontIdToFit(text, FONT_SMALL, 0, TAB_TEXT_WIDTH);
    s32 x = (TAB_WIDTH * 8 - GetStringWidth(fontId, text, 0)) / 2;

    CopyToWindowPixelBuffer(sWheel->windowId, sWheelTabGfx, sizeof(sWheelTabGfx), 0);
    AddTextPrinterParameterized3(sWheel->windowId, fontId, x, 0, textColors, TEXT_SKIP_DRAW, text);
    CopyWindowToVram(sWheel->windowId, COPYWIN_GFX);
}

static void SelectSlot(u32 slot)
{
    u32 previous = sWheel->selected;

    if (slot == previous || sWheel->items[slot] == ITEM_NONE)
        return;
    PlaySE(SE_SELECT);
    sWheel->selected = slot;
    if (previous != SLOT_NONE)
        DrawBall(previous);
    DrawBall(slot);
    DrawTab();
    CopyBgTilemapBufferToVram(0);
}

// SELECT held on the map. Returns TRUE if the wheel, or the message of who has
// nothing registered, took the controls.
bool32 ItemWheel_TryOpen(void)
{
    struct WindowTemplate template;
    bool32 anyItem = FALSE;

    if (!CanUseRegisteredItemsHere())
        return FALSE;
    // The window of a DexNav search is on the same tiles, and has its own
    // colours in palette 14.
    if (FlagGet(DN_FLAG_SEARCHING))
        return FALSE;
    // Locking the controls ends the fight on the map with no outcome
    // (OverworldCatch_UpdatePanel): not for a look at the wheel. The Start menu
    // does not open either.
    if (AutoBattle_IsActive())
        return FALSE;

    sWheel = AllocZeroed(sizeof(*sWheel));
    if (sWheel == NULL)
        return FALSE;
    for (u32 slot = 0; slot < REGISTERED_ITEM_SLOTS; slot++)
    {
        u16 item = GetRegisteredItem(slot);

        if (item != ITEM_NONE && CheckBagHasItem(item, 1))
        {
            sWheel->items[slot] = item;
            anyItem = TRUE;
        }
    }
    if (!anyItem)
    {
        FREE_AND_SET_NULL(sWheel);
        return UseRegisteredKeyItemOnField(); // the message
    }

    // All that may be on BG0 goes first: the wheel is drawn right away.
    HideMapNamePopUpWindow();
    OverworldCatch_ClearScreenForMenu();
    SetWindowTemplateFields(&template, 0, TAB_LEFT, TAB_TOP, TAB_WIDTH, TAB_HEIGHT, CATCH_PANEL_PAL, TAB_BASE_BLOCK);
    sWheel->windowId = AddWindow(&template);
    if (sWheel->windowId == WINDOW_NONE)
    {
        FREE_AND_SET_NULL(sWheel);
        return FALSE;
    }
    LockPlayerFieldControls();
    FreezeObjectEvents();
    PlayerFreeze();
    StopPlayerAvatar();

    CpuCopy16(&gPlttBufferUnfaded[BG_PLTT_ID(ICON_PAL_FIRST)], sWheel->savedPals, sizeof(sWheel->savedPals));
    CatchPanel_LoadPalette();
    for (u32 pair = 0; pair < ICON_PALS; pair++)
        LoadIconPair(pair);
    LoadBgTiles(0, sWheelBallGfx, sizeof(sWheelBallGfx), WHEEL_BASE_BLOCK);
    LoadBgTiles(0, sWheel->icons, sizeof(sWheel->icons), ICONS_BASE_BLOCK);

    sWheel->selected = SLOT_NONE;
    ChangeBgX(0, WHEEL_SCROLL_X << 8, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    for (u32 slot = 0; slot < REGISTERED_ITEM_SLOTS; slot++)
        DrawBall(slot);
    PutWindowTilemap(sWheel->windowId);
    DrawTab();
    CopyBgTilemapBufferToVram(0);
    PlaySE(SE_WIN_OPEN);
    CreateTask(Task_ItemWheel, 8);
    return TRUE;
}

static void CloseWheel(void)
{
    for (u32 slot = 0; slot < REGISTERED_ITEM_SLOTS; slot++)
        FillBgTilemapBufferRect(0, 0, sBallPositions[slot][0], sBallPositions[slot][1], BALL_SIZE, BALL_SIZE, 0);
    ClearWindowTilemap(sWheel->windowId);
    RemoveWindow(sWheel->windowId);
    CopyBgTilemapBufferToVram(0);
    ChangeBgX(0, 0, BG_COORD_SET);
    LoadPalette(sWheel->savedPals, BG_PLTT_ID(ICON_PAL_FIRST), sizeof(sWheel->savedPals));
    FREE_AND_SET_NULL(sWheel);
}

static void Task_ItemWheel(u8 taskId)
{
    u32 selected = sWheel->selected;

    if (JOY_NEW(B_BUTTON))
    {
        selected = SLOT_NONE;
    }
    else if (JOY_HELD(SELECT_BUTTON))
    {
        if (JOY_NEW(DPAD_UP))
            SelectSlot(0);
        else if (JOY_NEW(DPAD_RIGHT))
            SelectSlot(1);
        else if (JOY_NEW(DPAD_DOWN))
            SelectSlot(2);
        else if (JOY_NEW(DPAD_LEFT))
            SelectSlot(3);
        return;
    }

    CloseWheel();
    DestroyTask(taskId);
    PlaySE(SE_SELECT);
    if (selected != SLOT_NONE)
    {
        UseRegisteredItemSlotOnField(selected);
        return;
    }
    ScriptUnfreezeObjectEvents();
    UnlockPlayerFieldControls();
}
