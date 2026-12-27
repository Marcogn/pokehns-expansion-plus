#include "global.h"
#include "contest_effect.h"
#include "line_break.h"
#include "main.h"
#include "move.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "ui_kit.h"
#include "ui_theme.h"
#include "test/test.h"
#include "constants/abilities.h"
#include "constants/moves.h"
#include "contrast.h"

TEST("Summary: in every color and mode the text can be read on what is behind it")
{
    static const struct { u8 text, behind, atLeast; } sPairs[] =
    {
        { UI_KIT_TEXT,             PSS_COLOR_PAPER,      45 },
        { UI_KIT_TEXT,             PSS_COLOR_PAPER_LINE, 35 },
        { UI_KIT_ACCENT,           PSS_COLOR_PAPER,      30 },
        { SUMMARY_TEXT_RED,        PSS_COLOR_PAPER,      40 },
        { SUMMARY_TEXT_BLUE,       PSS_COLOR_PAPER,      40 },
        { UI_KIT_WHITE,            PSS_COLOR_PANEL,      45 },
        { UI_KIT_WHITE,            PSS_COLOR_HEADER,     45 },
        { SUMMARY_TEXT_PP_HALF,    PSS_COLOR_PANEL,      40 },
        { SUMMARY_TEXT_PP_FEW,     PSS_COLOR_PANEL,      30 },
        { SUMMARY_TEXT_PP_NONE,    PSS_COLOR_PANEL,      30 },
    };
    u32 theme = 0, dark = 0;
    u16 page[16], text[UI_KIT_COLOR_COUNT];

    for (u32 i = 0; i < UI_THEME_COUNT * 2; i++)
        PARAMETRIZE { theme = i / 2; dark = i % 2; }

    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
    SummaryScreen_GetPalettes(page, text);
    for (u32 i = 0; i < ARRAY_COUNT(sPairs); i++)
        EXPECT_GE(Contrast(text[sPairs[i].text], page[sPairs[i].behind]), sPairs[i].atLeast);
    // The labels are drawn in the page.
    EXPECT_GE(Contrast(page[PSS_COLOR_LABEL], page[PSS_COLOR_PILL_DARK]), 30);
    EXPECT_EQ(Luminance(page[PSS_COLOR_PAPER]) < Luminance(text[UI_KIT_TEXT]), dark);
}

static bool32 TextFits(const u8 *text, u32 width, u32 lines)
{
    if (StringLength(text) >= 256)
        return FALSE;
    StringCopy(gStringVar4, text);
    SummaryScreen_BreakText(gStringVar4, width);
    return CountLineBreaks(gStringVar4) < lines && GetStringWidth(FONT_SMALL, gStringVar4, 0) <= width;
}

TEST("Summary: the description of every move, contest effect and ability fits its place")
{
    u32 lastMove = MOVE_NONE, lastEffect = 0, lastAbility = ABILITY_NONE, bad = 0;

    for (u32 move = MOVE_POUND; move < MOVES_COUNT; move++)
    {
        if (!TextFits(GetMoveDescription(move), SUMMARY_MOVE_TEXT_WIDTH, SUMMARY_MOVE_TEXT_LINES))
            lastMove = move, bad++;
        if (!TextFits(gContestEffects[GetMoveContestEffect(move)].description, SUMMARY_MOVE_TEXT_WIDTH, SUMMARY_MOVE_TEXT_LINES))
            lastEffect = move, bad++;
    }
    for (u32 ability = ABILITY_NONE + 1; ability < ABILITIES_COUNT; ability++)
    {
        if (!TextFits(gAbilitiesInfo[ability].description, SUMMARY_ABILITY_TEXT_WIDTH, SUMMARY_ABILITY_TEXT_LINES))
            lastAbility = ability, bad++;
    }
    EXPECT_EQ(lastMove, MOVE_NONE);
    EXPECT_EQ(lastEffect, 0);
    EXPECT_EQ(lastAbility, ABILITY_NONE);
    EXPECT_EQ(bad, 0);
    EXPECT(TextFits(gText_HMMovesCantBeForgotten2, SUMMARY_MOVE_TEXT_WIDTH, SUMMARY_MOVE_TEXT_LINES));
}

TEST("Summary: the two texts of an Egg fit one above the other")
{
    static const u8 *const sTexts[] =
    {
        gText_PeculiarEggNicePlace, gText_PeculiarEggTrade, gText_OddEggFromDaycare, gText_OddEggFoundByCouple,
        gText_EggWillTakeALongTime, gText_EggReadyToHatch_Nuzlocke, gText_EggAboutToHatch, gText_EggWillHatchSoon,
        gText_EggWillTakeSomeTime,
    };

    for (u32 i = 0; i < ARRAY_COUNT(sTexts); i++)
        EXPECT(TextFits(sTexts[i], SUMMARY_EGG_TEXT_WIDTH, SUMMARY_EGG_TEXT_LINES));
}

TEST("Summary: a bar is empty only at zero and full only at the top")
{
    EXPECT_EQ(SummaryScreen_GetBarPixels(0, 714), 0);
    EXPECT_EQ(SummaryScreen_GetBarPixels(1, 714), 1);
    EXPECT_EQ(SummaryScreen_GetBarPixels(357, 714), 32);
    EXPECT_EQ(SummaryScreen_GetBarPixels(713, 714), 63);
    EXPECT_EQ(SummaryScreen_GetBarPixels(714, 714), 64);
    EXPECT_EQ(SummaryScreen_GetBarPixels(5, 0), 0); // a Bad Egg has no maximum
}

static void CB2_SummaryClosed(void)
{
}

// Runs the real screen until it takes keys again, then presses one.
static void PressOnSummary(u32 key, u32 frames)
{
    gMain.newKeys = key;
    for (u32 i = 0; i < frames && gMain.callback2 != CB2_SummaryClosed; i++)
    {
        gMain.callback2();
        gMain.newKeys = 0;
        VBlankIntrWait(); // a fade waits for the palettes to be copied
    }
}

TEST("Summary: R and L show IVs and EVs, START the stats, and the HP bar stays the HP's")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    u32 testState = gMain.state;
    struct SummaryScreenTestState stats = {0}, ivs = {0}, evs = {0}, again = {0}, next = {0}, moves = {0}, chosen = {0};
    struct Pokemon *mon = &gPlayerParty[0];
    u32 value, hp, maxHP;
    bool32 open, closed;

    // The runner's player has no name, not even an empty one.
    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("TEST"));
    ZeroPlayerPartyMons();
    CreateMonWithIVs(mon, SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID, 7);
    value = TRUE;
    SetMonData(mon, MON_DATA_HYPER_TRAINED_SPEED, &value);
    for (u32 i = 0; i < NUM_STATS; i++)
    {
        value = 10 + i;
        SetMonData(mon, MON_DATA_HP_EV + i, &value);
    }
    CalculateMonStats(mon);
    maxHP = GetMonData(mon, MON_DATA_MAX_HP);
    hp = maxHP / 2;
    SetMonData(mon, MON_DATA_HP, &hp);
    CreateMonWithIVs(&gPlayerParty[1], SPECIES_WYNAUT, 50, 0, OTID_STRUCT_PLAYER_ID, 7);
    CalculateMonStats(&gPlayerParty[1]);
    HealPokemon(&gPlayerParty[1]);
    CalculatePlayerPartyCount();

    ShowPokemonSummaryScreen(SUMMARY_MODE_NORMAL, gPlayerParty, 0, 1, CB2_SummaryClosed);
    PressOnSummary(0, 60);
    PressOnSummary(DPAD_RIGHT, 25);
    open = SummaryScreen_TestGetState(&stats);
    PressOnSummary(R_BUTTON, 5);
    SummaryScreen_TestGetState(&ivs);
    PressOnSummary(L_BUTTON, 5);
    SummaryScreen_TestGetState(&evs);
    PressOnSummary(START_BUTTON, 5);
    SummaryScreen_TestGetState(&again);
    PressOnSummary(R_BUTTON, 5);
    PressOnSummary(DPAD_DOWN, 60);
    SummaryScreen_TestGetState(&next);
    PressOnSummary(DPAD_RIGHT, 25);
    PressOnSummary(DPAD_RIGHT, 25);
    SummaryScreen_TestGetState(&moves);
    PressOnSummary(A_BUTTON, 20);
    SummaryScreen_TestGetState(&chosen);
    PressOnSummary(B_BUTTON, 20);
    PressOnSummary(B_BUTTON, 60);
    closed = gMain.callback2 == CB2_SummaryClosed;

    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.state = testState;
    gMain.newKeys = 0;

    EXPECT(open);
    EXPECT(closed);
    EXPECT_EQ(stats.page, PSS_PAGE_SKILLS);
    EXPECT_EQ(stats.skills[STAT_HP], hp);
    EXPECT_EQ(stats.skills[STAT_SPEED], GetMonData(mon, MON_DATA_SPEED));
    EXPECT_EQ(stats.hpBarPixels, SummaryScreen_GetBarPixels(hp, maxHP));
    for (u32 i = 0; i < NUM_STATS; i++)
    {
        EXPECT_EQ(ivs.skills[i], i == STAT_SPEED ? MAX_PER_STAT_IVS : 7); // hyper trained
        EXPECT_EQ(evs.skills[i], 10 + i);
        EXPECT_EQ(again.skills[i], stats.skills[i]);
    }
    EXPECT_EQ(ivs.hpBarPixels, stats.hpBarPixels);
    EXPECT_EQ(evs.hpBarPixels, stats.hpBarPixels);
    // The next Pokémon comes with its stats, whatever was on screen.
    EXPECT_EQ(next.skills[STAT_HP], GetMonData(&gPlayerParty[1], MON_DATA_MAX_HP));
    EXPECT_EQ(next.hpBarPixels, 64);
    // The header names a button that does something: here A only once it chooses.
    EXPECT_EQ(moves.page, PSS_PAGE_CONTEST_MOVES);
    EXPECT(moves.hint == NULL);
    EXPECT(chosen.hint != NULL);
}

TEST("Summary: the cursor of the move to forget follows from one moves page to the other")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    u32 testState = gMain.state;
    struct SummaryScreenTestState battle = {0}, contest = {0};
    u32 slot;
    bool32 closed;

    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("TEST"));
    ZeroPlayerPartyMons();
    CreateMonWithIVs(&gPlayerParty[0], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID, 7);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        u32 move = MOVE_POUND + i;
        SetMonData(&gPlayerParty[0], MON_DATA_MOVE1 + i, &move);
    }
    CalculateMonStats(&gPlayerParty[0]);
    CalculatePlayerPartyCount();

    ShowSelectMovePokemonSummaryScreen(gPlayerParty, 0, CB2_SummaryClosed, MOVE_SURF);
    PressOnSummary(0, 60);
    PressOnSummary(DPAD_DOWN, 10);
    PressOnSummary(DPAD_DOWN, 10);
    SummaryScreen_TestGetState(&battle);
    PressOnSummary(DPAD_RIGHT, 25);
    SummaryScreen_TestGetState(&contest);
    PressOnSummary(A_BUTTON, 60);
    closed = gMain.callback2 == CB2_SummaryClosed;
    slot = GetMoveSlotToReplace();

    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.state = testState;
    gMain.newKeys = 0;

    EXPECT_EQ(battle.page, PSS_PAGE_BATTLE_MOVES);
    EXPECT_EQ(battle.cursorRow, 2);
    EXPECT_EQ(contest.page, PSS_PAGE_CONTEST_MOVES);
    EXPECT_EQ(contest.cursorRow, 2);
    EXPECT(closed);
    EXPECT_EQ(slot, 2);
}

TEST("Summary: at the Move Deleter CANCEL has no move details, on the other page too")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    u32 testState = gMain.state;
    struct SummaryScreenTestState move = {0}, cancel = {0};
    bool32 closed, freed;

    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("TEST"));
    ZeroPlayerPartyMons();
    CreateMonWithIVs(&gPlayerParty[0], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID, 7);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        u32 id = MOVE_POUND + i;
        SetMonData(&gPlayerParty[0], MON_DATA_MOVE1 + i, &id);
    }
    CalculateMonStats(&gPlayerParty[0]);
    CalculatePlayerPartyCount();

    ShowPokemonSummaryScreen(SUMMARY_MODE_SELECT_MOVE, gPlayerParty, 0, 0, CB2_SummaryClosed);
    PressOnSummary(0, 60);
    for (u32 i = 0; i < MAX_MON_MOVES - 1; i++)
        PressOnSummary(DPAD_DOWN, 10);
    SummaryScreen_TestGetState(&move);
    PressOnSummary(DPAD_DOWN, 10);
    PressOnSummary(DPAD_RIGHT, 25);
    SummaryScreen_TestGetState(&cancel);
    PressOnSummary(B_BUTTON, 60);
    closed = gMain.callback2 == CB2_SummaryClosed;
    // The frame that closes the screen goes on after its memory is gone.
    freed = SummaryScreen_TestIsFreed();

    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.state = testState;
    gMain.newKeys = 0;

    EXPECT_EQ(move.cursorRow, MAX_MON_MOVES - 1);
    EXPECT(move.detailsInVram);
    EXPECT_EQ(cancel.page, PSS_PAGE_CONTEST_MOVES);
    EXPECT_EQ(cancel.cursorRow, MAX_MON_MOVES);
    EXPECT(!cancel.detailsInVram);
    EXPECT(closed);
    EXPECT(freed);
}

TEST("Summary: a word broken by a hyphen at the end of a line is one word again")
{
    StringCopy(gStringVar4, COMPOUND_STRING("Charges with a full-\nbody tackle.\nIt hurts."));
    SummaryScreen_BreakText(gStringVar4, 200);
    StripLineBreaks(gStringVar4);
    EXPECT_EQ(StringCompare(gStringVar4, COMPOUND_STRING("Charges with a full-body tackle. It hurts.")), 0);
}

TEST("Summary: the markings show on INFO only, on every frame of a change of Pokémon too")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    u32 testState = gMain.state;
    struct SummaryScreenTestState state = {0};
    bool32 onInfo, closed;
    u32 shown[PSS_PAGE_COUNT] = {0};

    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("TEST"));
    ZeroPlayerPartyMons();
    for (u32 i = 0; i < 2; i++)
    {
        CreateMonWithIVs(&gPlayerParty[i], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID, 7);
        CalculateMonStats(&gPlayerParty[i]);
    }
    CalculatePlayerPartyCount();

    ShowPokemonSummaryScreen(SUMMARY_MODE_NORMAL, gPlayerParty, 0, 1, CB2_SummaryClosed);
    PressOnSummary(0, 60);
    PressOnSummary(DPAD_DOWN, 60);
    SummaryScreen_TestGetState(&state);
    onInfo = state.markingsShown;
    for (u32 page = PSS_PAGE_SKILLS; page < PSS_PAGE_COUNT; page++)
    {
        PressOnSummary(DPAD_RIGHT, 25);
        for (u32 frame = 0; frame < 60; frame++)
        {
            PressOnSummary(frame == 0 ? (page % 2 ? DPAD_UP : DPAD_DOWN) : 0, 1);
            SummaryScreen_TestGetState(&state);
            shown[state.page] += state.markingsShown;
        }
    }
    PressOnSummary(B_BUTTON, 60);
    closed = gMain.callback2 == CB2_SummaryClosed;

    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.state = testState;
    gMain.newKeys = 0;

    EXPECT(closed);
    EXPECT(onInfo);
    EXPECT_EQ(state.page, PSS_PAGE_CONTEST_MOVES);
    for (u32 page = PSS_PAGE_SKILLS; page < PSS_PAGE_COUNT; page++)
        EXPECT_EQ(shown[page], 0);
}
