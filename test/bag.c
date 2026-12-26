#include "global.h"
#include "bag_screen.h"
#include "battle.h"
#include "decoration.h"
#include "line_break.h"
#include "list_menu.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "string_util.h"
#include "window.h"
#include "ui_theme.h"
#include "text.h"
#include "constants/decorations.h"
#include "event_data.h"
#include "item.h"
#include "item_menu.h"
#include "pokeball.h"
#include "pokemon.h"
#include "test/overworld_script.h"
#include "test/test.h"

TEST("TMs and HMs are sorted correctly in the bag")
{
    struct BagPocket *pocket = &gBagPockets[POCKET_TM_HM];

    ASSUME(GetItemPocket(ITEM_HM07) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM25) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM14) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM42) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_HM05) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM05) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM01) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_HM02) == POCKET_TM_HM);

    /*
     * Note: I would add a test to make sure that TMs are sorted correctly by move name,
     * but downstream users are likely to rearrange TMs so this would just be a nuisance.
     */

    RUN_OVERWORLD_SCRIPT(
        additem ITEM_HM07;
        additem ITEM_TM25;
        additem ITEM_TM14;
        additem ITEM_TM42;
        additem ITEM_HM05;
        additem ITEM_TM05;
        additem ITEM_TM01;
        additem ITEM_HM02;
    );

    SortItemsInBag(&gBagPockets[POCKET_TM_HM], SORT_BY_INDEX);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_TM01);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_TM05);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_TM14);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_TM25);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_TM42);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_HM02);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_HM05);
    EXPECT_EQ(pocket->itemSlots[7].itemId, ITEM_HM07);
    EXPECT_EQ(pocket->itemSlots[8].itemId, ITEM_NONE);
}

TEST("Berries are sorted correctly in the bag")
{
    struct BagPocket *pocket = &gBagPockets[POCKET_BERRIES];

    ASSUME(GetItemPocket(ITEM_POMEG_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_MAGOST_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_KELPSY_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_MICLE_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_CHARTI_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_GANLON_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_ORAN_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_CHERI_BERRY) == POCKET_BERRIES);

    RUN_OVERWORLD_SCRIPT(
        additem ITEM_POMEG_BERRY;
        additem ITEM_MAGOST_BERRY;
        additem ITEM_KELPSY_BERRY;
        additem ITEM_MICLE_BERRY;
        additem ITEM_CHARTI_BERRY;
        additem ITEM_GANLON_BERRY;
        additem ITEM_ORAN_BERRY;
        additem ITEM_CHERI_BERRY;
    );

    SortItemsInBag(&gBagPockets[POCKET_BERRIES], SORT_BY_INDEX);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_CHERI_BERRY);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_ORAN_BERRY);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_POMEG_BERRY);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_KELPSY_BERRY);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_MAGOST_BERRY);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_CHARTI_BERRY);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_GANLON_BERRY);
    EXPECT_EQ(pocket->itemSlots[7].itemId, ITEM_MICLE_BERRY);
    EXPECT_EQ(pocket->itemSlots[8].itemId, ITEM_NONE);

    SortItemsInBag(&gBagPockets[POCKET_BERRIES], SORT_ALPHABETICALLY);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_CHARTI_BERRY);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_CHERI_BERRY);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_GANLON_BERRY);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_KELPSY_BERRY);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_MAGOST_BERRY);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_MICLE_BERRY);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_ORAN_BERRY);
    EXPECT_EQ(pocket->itemSlots[7].itemId, ITEM_POMEG_BERRY);
    EXPECT_EQ(pocket->itemSlots[8].itemId, ITEM_NONE);
}

TEST("Items are correctly sorted and compacted in the bag")
{
    struct BagPocket *pocket = &gBagPockets[POCKET_ITEMS];
    memset(pocket->itemSlots, 0, sizeof(gSaveBlock1Ptr->bag.items));

    ASSUME(GetItemPocket(ITEM_NUGGET) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_BIG_NUGGET) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_TINY_MUSHROOM) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_BIG_MUSHROOM) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_PEARL) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_BIG_PEARL) == POCKET_ITEMS);

    RUN_OVERWORLD_SCRIPT(
        additem ITEM_NUGGET;
        additem ITEM_BIG_NUGGET;
        additem ITEM_TINY_MUSHROOM;
        additem ITEM_BIG_MUSHROOM;
        additem ITEM_PEARL;
        additem ITEM_BIG_PEARL;
    );

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_NUGGET);
    EXPECT_EQ(pocket->itemSlots[0].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_BIG_NUGGET);
    EXPECT_EQ(pocket->itemSlots[1].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_TINY_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[2].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_BIG_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[3].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_PEARL);
    EXPECT_EQ(pocket->itemSlots[4].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_BIG_PEARL);
    EXPECT_EQ(pocket->itemSlots[5].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_NONE);

    SortItemsInBag(&gBagPockets[POCKET_ITEMS], SORT_ALPHABETICALLY);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_BIG_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_BIG_NUGGET);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_BIG_PEARL);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_NUGGET);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_PEARL);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_TINY_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_NONE);

    // Try removing the big items, check that everything is compacted correctly

    RUN_OVERWORLD_SCRIPT(
        removeitem ITEM_BIG_NUGGET;
        removeitem ITEM_BIG_MUSHROOM;
        removeitem ITEM_BIG_PEARL;
    );

    CompactItemsInBagPocket(POCKET_ITEMS);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_NUGGET);
    EXPECT_EQ(pocket->itemSlots[0].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_PEARL);
    EXPECT_EQ(pocket->itemSlots[1].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_TINY_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[2].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_NONE);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_NONE);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_NONE);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_NONE);
}

TEST("The GS Ball is a Key Item: not thrown, sold or tossed")
{
    ClearBag();
    EXPECT(AddBagItem(ITEM_GS_BALL, 1));
    EXPECT(CheckBagHasItem(ITEM_GS_BALL, 1)); // what Kurt and the shrine ask
    EXPECT_EQ(GetItemPocket(ITEM_GS_BALL), POCKET_KEY_ITEMS);
    EXPECT(GetItemImportance(ITEM_GS_BALL));
    EXPECT_EQ(GetItemPrice(ITEM_GS_BALL), 0);
    EXPECT_EQ(GetItemBattleUsage(ITEM_GS_BALL), 0);
    // In battle, R + D-Pad goes through gPokeBalls, where it still is.
    EXPECT(!CheckBagHasBall(BALL_GS));
    EXPECT(!HasAtLeastOnePokeBall());
    EXPECT(AddBagItem(ITEM_GREAT_BALL, 1));
    EXPECT(CheckBagHasBall(BALL_GREAT));
    EXPECT(HasAtLeastOnePokeBall());
    // A Pokémon caught with it before keeps its Ball.
    EXPECT_EQ(ItemIdToBallId(ITEM_GS_BALL), BALL_GS);
}

TEST("An item left in the pocket it had before moves to its own")
{
    struct BagPocket *balls = &gBagPockets[POCKET_POKE_BALLS];
    bool32 inPyramid = FALSE;
    PARAMETRIZE { inPyramid = FALSE; }
    PARAMETRIZE { inPyramid = TRUE; }

    ClearBag();
    BagPocket_SetSlotData(balls, 0, (struct ItemSlot) {ITEM_GS_BALL, 1});
    BagPocket_SetSlotData(balls, 1, (struct ItemSlot) {ITEM_GREAT_BALL, 5});
    BagPocket_SetSlotData(balls, 2, (struct ItemSlot) {ITEM_GS_BALL, 2});
    if (inPyramid)
        FlagSet(FLAG_STORING_ITEMS_IN_PYRAMID_BAG);
    MoveBagItemFromOldPocket(ITEM_GS_BALL, POCKET_POKE_BALLS);
    MoveBagItemFromOldPocket(ITEM_GS_BALL, POCKET_POKE_BALLS); // nothing left to move
    FlagClear(FLAG_STORING_ITEMS_IN_PYRAMID_BAG);

    EXPECT_EQ(GetBagItemId(POCKET_KEY_ITEMS, 0), ITEM_GS_BALL);
    EXPECT_EQ(GetBagItemQuantity(POCKET_KEY_ITEMS, 0), 3);
    EXPECT_EQ(GetBagItemId(POCKET_POKE_BALLS, 0), ITEM_GREAT_BALL);
    EXPECT_EQ(GetBagItemQuantity(POCKET_POKE_BALLS, 0), 5);
    EXPECT_EQ(GetBagItemId(POCKET_POKE_BALLS, 1), ITEM_NONE);
}

// The bar of the bag and of the shop is BAG_DESC_WIDTH wide and two lines tall.
static void ExpectDescriptionFitsTheBar(const u8 *description)
{
    u8 buffer[256];
    u32 font = BagScreen_FormatDescription(buffer, description);
    u32 lines = 1, i;

    for (i = 0; buffer[i] != EOS; i++)
    {
        if (buffer[i] == CHAR_NEWLINE || buffer[i] == CHAR_PROMPT_SCROLL || buffer[i] == CHAR_PROMPT_CLEAR)
            lines++;
    }
    EXPECT_LE(lines, 2);
    EXPECT_LE(GetStringWidth(font, buffer, 0), BAG_DESC_WIDTH);
}

TEST("Bag screen: every item's description fits the two lines of the bar")
{
    u32 item;

    for (item = ITEM_NONE + 1; item < ITEMS_COUNT; item++)
        ExpectDescriptionFitsTheBar(GetItemDescription(item));
}

TEST("Bag screen: every decoration's description fits the two lines of the shop's bar")
{
    u32 decor;

    for (decor = DECOR_NONE + 1; decor <= NUM_DECORATIONS; decor++)
        ExpectDescriptionFitsTheBar(gDecorations[decor].description);
}

TEST("Bag screen: a word the source broke over two lines is put back together")
{
    u8 buffer[256];
    static const u8 broken[] = _("Switches a Poké-\nmon's ability.");
    static const u8 compound[] = _("Powers up Psychic-\ntype moves.");
    static const u8 whole[] = _("Switches a Pokémon's ability.");
    static const u8 hyphenated[] = _("Powers up Psychic-type moves.");

    BagScreen_FormatDescription(buffer, broken);
    StripLineBreaks(buffer);
    EXPECT_EQ(StringCompare(buffer, whole), 0);
    BagScreen_FormatDescription(buffer, compound);
    StripLineBreaks(buffer);
    EXPECT_EQ(StringCompare(buffer, hyphenated), 0);
}

TEST("Bag screen: the buttons of the bar fit the screen")
{
    u32 hints;

    for (hints = 0; hints < BAG_HINTS_COUNT; hints++)
        EXPECT_LE(GetStringWidth(FONT_SMALL_NARROWER, gBagHintTexts[hints], 0), DISPLAY_WIDTH - 4);
}

TEST("Bag screen: a long name in the shop is painted again in the font of the list, clear of the price")
{
    struct ListMenuTemplate template = {.fontId = FONT_NARROW, .textNarrowWidth = 88};
    static const u8 shortName[] = _("POTION");
    static const u8 longName[] = _("BALLOON OF THE LONG NAME");
    u32 font = BagScreen_GetRowFont(&template, longName);

    EXPECT_EQ(BagScreen_GetRowFont(&template, shortName), FONT_NARROW);
    EXPECT_GT(GetStringWidth(FONT_NARROW, longName, 0), 88);
    EXPECT_NE(font, FONT_NARROW);
    template.textNarrowWidth = 0; // the Bag narrows its names itself
    EXPECT_EQ(BagScreen_GetRowFont(&template, longName), FONT_NARROW);
}

static u32 Luminance(u16 color)
{
    return ((color & 31) * 299 + ((color >> 5) & 31) * 587 + ((color >> 10) & 31) * 114) / 310;
}

TEST("Bag screen: a TM's numbers can be read on the bar in every color and mode")
{
    u32 theme = 0, dark = 0;
    u16 kit[UI_KIT_COLOR_COUNT];

    for (u32 i = 0; i < UI_THEME_COUNT * 2; i++)
        PARAMETRIZE { theme = i / 2; dark = i % 2; }

    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
    UiKit_GetPalette(kit);
    ListMenuLoadStdPalAt(BG_PLTT_ID(12), 1);
    EXPECT_GE(Luminance(gPlttBufferUnfaded[BG_PLTT_ID(12) + gBagMoveDataColors[1]]), Luminance(kit[UI_KIT_BASE]) + 45);
}

static void CB2_BagClosed(void)
{
}

// Runs the real screen with a key pressed on the first frame.
static void PressInBag(u32 key, u32 frames)
{
    gMain.newKeys = gMain.newAndRepeatedKeys = key;
    for (u32 i = 0; i < frames && gMain.callback2 != CB2_BagClosed; i++)
    {
        gMain.callback2();
        gMain.newKeys = gMain.newAndRepeatedKeys = 0;
        VBlankIntrWait(); // a fade waits for the palettes to be copied
    }
}

static u32 CountListPixels(u32 color)
{
    const struct Window *window = &gWindows[0]; // WIN_ITEM_LIST
    u32 count = 0;

    for (u32 i = 0; i < window->window.width * window->window.height * TILE_SIZE_4BPP; i++)
        count += ((window->tileData[i] & 0xF) == color) + ((window->tileData[i] >> 4) == color);
    return count;
}

TEST("Bag screen: the Key Item being moved is still marked after its row scrolls away and back")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    u32 testState = gMain.state, added = 0, away, back, cancelled;
    bool32 closed;

    ClearBag();
    for (u32 item = ITEM_NONE + 1; item < ITEMS_COUNT && added < 9; item++)
    {
        if (GetItemPocket(item) == POCKET_KEY_ITEMS && AddBagItem(item, 1))
            added++;
    }
    gBagPosition.cursorPosition[POCKET_KEY_ITEMS] = gBagPosition.scrollPosition[POCKET_KEY_ITEMS] = 0;
    gMain.state = 0;
    ResetPaletteFade();
    GoToBagMenu(ITEMMENULOCATION_FIELD, POCKET_KEY_ITEMS, CB2_BagClosed);
    PressInBag(0, 90);
    PressInBag(SELECT_BUTTON, 5);
    for (u32 i = 0; i < 8; i++)
        PressInBag(DPAD_DOWN, 5);
    away = CountListPixels(UI_KIT_ACCENT);
    for (u32 i = 0; i < 7; i++) // to the row under it
        PressInBag(DPAD_UP, 5);
    back = CountListPixels(UI_KIT_ACCENT);
    PressInBag(B_BUTTON, 10);
    cancelled = CountListPixels(UI_KIT_ACCENT);
    PressInBag(B_BUTTON, 90);
    closed = gMain.callback2 == CB2_BagClosed;

    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.state = testState;
    gMain.newKeys = gMain.newAndRepeatedKeys = 0;

    EXPECT(closed);
    EXPECT_EQ(added, 9);
    EXPECT_EQ(away, 0); // the row did leave the screen
    EXPECT_GT(back, 40);
    EXPECT_EQ(cancelled, 0);
}
