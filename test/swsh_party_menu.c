#include "global.h"
#include "item.h"
#include "item_menu.h"
#include "load_save.h"
#include "main.h"
#include "malloc.h"
#include "party_menu.h"
#include "pokemon.h"
#include "string_util.h"
#include "swsh_party_menu.h"
#include "ui_theme.h"
#include "window.h"
#include "test/test.h"
#include "constants/characters.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/party_menu.h"
#include "contrast.h"

// Whether one string is inside another.
static bool32 Contains(const u8 *text, const u8 *part)
{
    for (; *text != EOS; text++)
    {
        if (StringCompareN(text, part, StringLength(part)) == 0)
            return TRUE;
    }
    return FALSE;
}

static void MakeParty(u32 count)
{
    ZeroPlayerPartyMons();
    for (u32 i = 0; i < count; i++)
    {
        CreateMon(&gPlayerParty[i], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
        CalculateMonStats(&gPlayerParty[i]);
        HealPokemon(&gPlayerParty[i]);
    }
    CalculatePlayerPartyCount();
}

TEST("SwSh party: in every color and mode a slot can be read, whatever its state")
{
    u32 theme = 0, dark = 0;
    u16 palette[SLOT_COLOR_COUNT];

    for (u32 i = 0; i < UI_THEME_COUNT * 2; i++)
        PARAMETRIZE { theme = i / 2; dark = i % 2; }

    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
    for (u32 state = 0; state < SLOT_EMPTY; state++)
    {
        SwShPartyMenu_TestGetSlotPalette(palette, state);
        // The name is on the left part, the numbers and the gender on the right.
        // Fainted ones are dimmed on purpose, the picked one is Gold's 4.2.
        u32 text = state == SLOT_FAINTED || state == SLOT_SELECTED || state == SLOT_FAINTED_SELECTED ? 30 : 40;
        EXPECT_GE(Contrast(palette[SLOT_COLOR_TEXT], palette[SLOT_COLOR_LEFT]), text);
        EXPECT_GE(Contrast(palette[SLOT_COLOR_TEXT], palette[SLOT_COLOR_RIGHT]), text);
        EXPECT_GE(Contrast(palette[SLOT_COLOR_MALE], palette[SLOT_COLOR_RIGHT]), 20);
        EXPECT_GE(Contrast(palette[SLOT_COLOR_FEMALE], palette[SLOT_COLOR_RIGHT]), 20);
        EXPECT_GE(Contrast(palette[SLOT_COLOR_HP_GREEN], palette[SLOT_COLOR_TROUGH]), 30);
        EXPECT_GE(Contrast(palette[SLOT_COLOR_HP_YELLOW], palette[SLOT_COLOR_TROUGH]), 30);
        EXPECT_GE(Contrast(palette[SLOT_COLOR_HP_RED], palette[SLOT_COLOR_TROUGH]), 20);
    }
}

TEST("SwSh party: every state of a slot has its own look")
{
    u32 theme = 0, dark = 0;
    u16 a[SLOT_COLOR_COUNT], b[SLOT_COLOR_COUNT];

    for (u32 i = 0; i < UI_THEME_COUNT * 2; i++)
        PARAMETRIZE { theme = i / 2; dark = i % 2; }

    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
    // An empty slot has nothing written on it.
    for (u32 i = 0; i < SLOT_EMPTY; i++)
    {
        SwShPartyMenu_TestGetSlotPalette(a, i);
        for (u32 j = i + 1; j < SLOT_EMPTY; j++)
        {
            SwShPartyMenu_TestGetSlotPalette(b, j);
            EXPECT(a[SLOT_COLOR_LEFT] != b[SLOT_COLOR_LEFT] || a[SLOT_COLOR_RIGHT] != b[SLOT_COLOR_RIGHT]);
        }
    }
}

TEST("SwSh party: a slot shows fainted, picked and selected, and an egg is never fainted")
{
    u32 hp = 0;
    bool32 isEgg = TRUE;
    struct PartyMenu before = gPartyMenu;

    MakeParty(3);
    memset(&gPartyMenu, 0, sizeof(gPartyMenu));
    SetMonData(&gPlayerParty[1], MON_DATA_HP, &hp);
    SetMonData(&gPlayerParty[2], MON_DATA_HP, &hp);
    SetMonData(&gPlayerParty[2], MON_DATA_IS_EGG, &isEgg);
    gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
    EXPECT_EQ(SwShPartyMenu_TestGetSlotState(0, TRUE), SLOT_SELECTED);
    EXPECT_EQ(SwShPartyMenu_TestGetSlotState(0, FALSE), SLOT_NORMAL);
    EXPECT_EQ(SwShPartyMenu_TestGetSlotState(1, FALSE), SLOT_FAINTED);
    EXPECT_EQ(SwShPartyMenu_TestGetSlotState(1, TRUE), SLOT_FAINTED_SELECTED);
    EXPECT_EQ(SwShPartyMenu_TestGetSlotState(2, FALSE), SLOT_NORMAL);

    // Switch: slot 1 was picked, the cursor is on slot 0.
    gPartyMenu.action = PARTY_ACTION_SWITCH;
    gPartyMenu.slotId = 1;
    gPartyMenu.slotId2 = 0;
    EXPECT_EQ(SwShPartyMenu_TestGetSlotState(1, FALSE), SLOT_PICKED);
    EXPECT_EQ(SwShPartyMenu_TestGetSlotState(0, TRUE), SLOT_SELECTED);
    gPartyMenu = before;
}

TEST("SwSh party: the hints name only the buttons that do something")
{
    static const u8 sBack[] = _("Back"), sSwitch[] = _("Switch"), sOK[] = _("OK"), sUse[] = _("Use"), sMove[] = _("Move");
    struct PartyMenu before = gPartyMenu;
    u8 text[48];

    memset(&gPartyMenu, 0, sizeof(gPartyMenu));
    MakeParty(2);
    gSaveBlock2Ptr->optionsButtonMode = OPTIONS_BUTTON_MODE_NORMAL;
    gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
    SwShPartyMenu_TestGetButtonHints(text, FALSE);
    EXPECT(Contains(text, sSwitch));
    EXPECT(Contains(text, sBack));
    EXPECT(!Contains(text, sOK));

    // L is A
    gSaveBlock2Ptr->optionsButtonMode = OPTIONS_BUTTON_MODE_L_EQUALS_A;
    SwShPartyMenu_TestGetButtonHints(text, FALSE);
    EXPECT(!Contains(text, sSwitch));
    gSaveBlock2Ptr->optionsButtonMode = OPTIONS_BUTTON_MODE_NORMAL;

    // Nobody to switch with
    MakeParty(1);
    SwShPartyMenu_TestGetButtonHints(text, FALSE);
    EXPECT(!Contains(text, sSwitch));

    SwShPartyMenu_TestGetButtonHints(text, TRUE);
    EXPECT(Contains(text, sOK));

    gPartyMenu.action = PARTY_ACTION_USE_ITEM;
    SwShPartyMenu_TestGetButtonHints(text, FALSE);
    EXPECT(Contains(text, sUse));
    gPartyMenu.action = PARTY_ACTION_SWITCH;
    SwShPartyMenu_TestGetButtonHints(text, FALSE);
    EXPECT(Contains(text, sMove));

    // A fainted Pokémon must be replaced: B is refused.
    gPartyMenu.action = PARTY_ACTION_SEND_OUT;
    SwShPartyMenu_TestGetButtonHints(text, FALSE);
    EXPECT(!Contains(text, sBack));
    gPartyMenu = before;
}

TEST("SwSh party: new HP over old ones look as if the slot was drawn again")
{
    static const u16 sHP[][3] = { {99, 100, 107}, {1, 714, 714}, {714, 1, 714}, {88, 8, 888}, {1, 1428, 1428}, {1000, 999, 1428} };
    const u32 windowId = 0, size = 18 * 3 * TILE_SIZE_4BPP;
    struct Window before = gWindows[windowId];
    u8 *tiles = AllocZeroed(size);
    u8 *whole = Alloc(size);

    gWindows[windowId] = (struct Window){ .window = { .width = 18, .height = 3 }, .tileData = tiles };
    for (u32 i = 0; i < ARRAY_COUNT(sHP); i++)
    {
        SwShPartyMenu_TestDrawNumbers(windowId, sHP[i][0], sHP[i][1], sHP[i][2], TRUE);
        memcpy(whole, tiles, size);
        SwShPartyMenu_TestDrawNumbers(windowId, sHP[i][0], sHP[i][1], sHP[i][2], FALSE);
        EXPECT_EQ(memcmp(tiles, whole, size), 0);
    }
    gWindows[windowId] = before;
    Free(whole);
    Free(tiles);
}

// The real screen, opened and run to its end with A held down.
TEST("SwSh party: Sacred Ash shows each Pokémon while it recovers")
{
    static const u16 sSpecies[] = {SPECIES_WOBBUFFET, SPECIES_WYNAUT, SPECIES_PIKACHU, SPECIES_AMPHAROS};
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback, open = NULL;
    u32 testState = gMain.state, style = gSaveblock3.challengeSettings.partyMenuStyle;
    u32 frames, hp, seen = 0, wrong = 0;
    u32 before[ARRAY_COUNT(sSpecies)] = {0};

    ZeroPlayerPartyMons();
    for (u32 i = 0; i < ARRAY_COUNT(sSpecies); i++)
    {
        hp = (i == 1 || i == 3) ? 0 : 1;
        CreateMon(&gPlayerParty[i], sSpecies[i], 50, 0, OTID_STRUCT_PLAYER_ID);
        CalculateMonStats(&gPlayerParty[i]);
        SetMonData(&gPlayerParty[i], MON_DATA_HP, &hp);
        before[i] = hp;
    }
    CalculatePlayerPartyCount();
    gSaveblock3.challengeSettings.partyMenuStyle = PARTY_MENU_OPTION_SWSH;
    gSpecialVar_ItemId = ITEM_SACRED_ASH;
    gItemUseCB = ItemUseCB_SacredAsh;
    AddBagItem(ITEM_SACRED_ASH, 1);

    CB2_ShowPartyMenuForItemUse();
    for (frames = 0; frames < 3000 && (open == NULL || gMain.callback2 == open); frames++)
    {
        gMain.newKeys = A_BUTTON;
        gMain.callback2();
        if (open == NULL && SwShPartyMenu_TestGetPortraitSpecies() != SPECIES_NONE && gMain.state == 0)
            open = gMain.callback2;
        for (u32 i = 0; i < ARRAY_COUNT(sSpecies); i++)
        {
            hp = GetMonData(&gPlayerParty[i], MON_DATA_HP);
            if (hp != before[i])
            {
                before[i] = hp;
                seen |= 1 << i;
                if (SwShPartyMenu_TestGetPortraitSpecies() != sSpecies[i])
                    wrong |= 1 << i;
            }
        }
    }
    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.state = testState;
    gMain.newKeys = 0;
    gSaveblock3.challengeSettings.partyMenuStyle = style;

    EXPECT_LT(frames, 3000);
    EXPECT_EQ(seen, (1 << 1) | (1 << 3));
    EXPECT_EQ(wrong, 0);
}

TEST("SwSh party: a list goes round only where the Menu module's did")
{
    EXPECT_EQ(SwShPartyMenu_TestGetNextPopupRow(0, 3, TRUE, TRUE), 1);
    EXPECT_EQ(SwShPartyMenu_TestGetNextPopupRow(2, 3, TRUE, TRUE), 0);
    EXPECT_EQ(SwShPartyMenu_TestGetNextPopupRow(0, 3, FALSE, TRUE), 2);
    EXPECT_EQ(SwShPartyMenu_TestGetNextPopupRow(2, 3, TRUE, FALSE), 2);
    EXPECT_EQ(SwShPartyMenu_TestGetNextPopupRow(0, 3, FALSE, FALSE), 0);
}

TEST("SwSh party: the longest list of actions fits the screen")
{
    static const enum Move sFieldMoves[] = { MOVE_CUT, MOVE_DIG, MOVE_TELEPORT, MOVE_SOFT_BOILED };
    bool32 fit;
    u32 count;

    MakeParty(2);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        SetMonData(&gPlayerParty[0], MON_DATA_MOVE1 + i, &sFieldMoves[i]);
    count = SwShPartyMenu_TestCountFieldActions(0, &fit);
    EXPECT_GE(count, 9);
    EXPECT(fit);
    for (; count <= 11; count++)
        EXPECT_LE(count * SwShPartyMenu_TestGetPopupRowHeight(count), DISPLAY_HEIGHT);
    // A row holds a line of FONT_NORMAL, 13 pixels and its shadow.
    EXPECT_GE(SwShPartyMenu_TestGetPopupRowHeight(11), 14);
    EXPECT_EQ(SwShPartyMenu_TestGetPopupRowHeight(4), 16);
}
