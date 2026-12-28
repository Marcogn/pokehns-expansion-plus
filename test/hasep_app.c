#include "global.h"
#include "event_data.h"
#include "hasep_app.h"
#include "item.h"
#include "main.h"
#include "pokedex.h"
#include "pokemon.h"
#include "quest_log.h"
#include "side_quests.h"
#include "string_util.h"
#include "text.h"
#include "test/test.h"
#include "constants/items.h"
#include "constants/reds_path.h"
#include "constants/tcloner.h"

// The companion app's copy of the quest book and its use of an item
// (src/hasep_app.c). The addresses and the layouts are checked by the build:
// tools/hasep_symbols.py and the STATIC_ASSERTs of src/hasep_symbols.c.

// A pass over the whole book, as the field makes it: a quest a frame.
static void ReadBook(void)
{
    SideQuestMarks_SetDirty();
    for (u32 i = 0; i < QUEST_COUNT; i++)
        HasepQuests_Update();
}

TEST("Companion app: the copy says of every quest what the quest book shows")
{
    PARAMETRIZE { FlagClear(FLAG_SYS_GAME_CLEAR); }
    PARAMETRIZE { FlagSet(FLAG_SYS_GAME_CLEAR); FlagSet(FLAG_DEFEATED_RED); for (u32 i = 0; i < 16; i++) FlagSet(FLAG_BADGE01_GET + i); }

    u32 rows = 0;

    ReadBook();
    EXPECT(gHasepQuestsReady);
    for (u32 quest = 0; quest < QUEST_COUNT; quest++)
    {
        const struct HasepQuest *copy = &gHasepQuests[quest];
        const struct QuestInfo *info = QuestLog_GetInfo(quest);
        struct QuestProgress progress;
        const u8 *map, *desc;

        QuestLog_GetProgress(quest, &progress);
        EXPECT_EQ(copy->state, progress.state);
        EXPECT_EQ(copy->step, progress.step);
        EXPECT_EQ(copy->storyRank, QuestLog_GetStoryRank(quest));
        EXPECT_EQ(!!(copy->flags & HASEP_QUEST_LISTED), QuestLog_IsListed(quest));
        QuestLog_GetText(quest, &progress, &map, &desc);
        EXPECT(copy->map == map);
        EXPECT(copy->desc == desc);
        // Room for everything: a quest without its own is one the copy cut.
        EXPECT_EQ(copy->text != HASEP_QUEST_NO_TEXT, info->bufferText != NULL);
        EXPECT_EQ(copy->firstRow, rows);
        EXPECT_LE(rows + info->numSubquests, HASEP_QUEST_ROWS);
        rows += info->numSubquests;
        if (info->numSubquests != 0)
            EXPECT_EQ(copy->firstPlace != HASEP_QUEST_NO_PLACES, info->getSubquestMap != NULL);
        EXPECT_EQ(!!(copy->flags & HASEP_QUEST_LIST), info->numSubquests != 0 && progress.state >= QUEST_STATE_ACTIVE);

        for (u32 i = 0; i < info->numSubquests; i++)
        {
            u32 row = gHasepQuestRows[copy->firstRow + i];

            if (progress.state < QUEST_STATE_ACTIVE)
            {
                EXPECT_EQ(row, 0); // the list cannot be opened yet
                continue;
            }
            EXPECT_EQ((row & HASEP_QUEST_ROW_SHOWN) == SUBQUEST_SHOWN_DONE, QuestLog_IsSubquestDone(quest, i));
            EXPECT_EQ(!!(row & HASEP_QUEST_ROW_NAMED), QuestLog_GetSubquestName(quest, i) != NULL);
            if ((row & HASEP_QUEST_ROW_SHOWN) == SUBQUEST_SHOWN_NOTHING)
                EXPECT_EQ(row, 0);
        }
    }
}

TEST("Companion app: a locked quest gives nothing away, and its place only when the book does")
{
    u32 locked = 0, shown = 0;

    ReadBook();
    for (u32 quest = 0; quest < QUEST_COUNT; quest++)
    {
        const struct HasepQuest *copy = &gHasepQuests[quest];

        if (copy->state != QUEST_STATE_LOCKED)
            continue;
        locked++;
        EXPECT(copy->desc == NULL);
        EXPECT(copy->map == QuestLog_GetStartPlace(quest));
        EXPECT_EQ(copy->flags & (HASEP_QUEST_NEW | HASEP_QUEST_LIST), 0);
        if (copy->text != HASEP_QUEST_NO_TEXT)
            EXPECT_EQ(gHasepQuestTexts[copy->text][0], EOS);
        if (copy->map != NULL)
            shown++;
    }
    EXPECT_GT(locked, 0);
    EXPECT_LT(shown, locked);
}

TEST("Companion app: the names Legends & Mysteries keeps back stay back until the catch")
{
    const struct HasepQuest *copy = &gHasepQuests[QUEST_LEGENDS];

    ReadBook();
    ASSUME(copy->state == QUEST_STATE_ACTIVE);
    EXPECT_EQ(gHasepQuestRows[copy->firstRow], SUBQUEST_SHOWN_HINT);
    EXPECT(gHasepQuestPlaces[copy->firstPlace] == NULL); // before the League nobody says where

    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_ARTICUNO), FLAG_SET_CAUGHT);
    ReadBook();
    EXPECT_EQ(gHasepQuestRows[copy->firstRow], SUBQUEST_SHOWN_DONE | HASEP_QUEST_ROW_NAMED);
    EXPECT_EQ(gHasepQuestRows[copy->firstRow + 1], SUBQUEST_SHOWN_HINT);
}

TEST("Companion app: the counts in a text, and the game's own strings left as they were")
{
    const struct HasepQuest *copy = &gHasepQuests[QUEST_TCLONER];
    const u8 *text;

    VarSet(VAR_TCLONER_STAGE, 1);
    VarSet(VAR_TCLONER_COUNT, 3);
    StringCopy(gStringVar1, COMPOUND_STRING("Eevee"));
    StringCopy(gStringVar3, COMPOUND_STRING("a dialogue"));
    ReadBook();
    ASSUME(copy->state != QUEST_STATE_LOCKED);
    text = gHasepQuestTexts[copy->text];
    EXPECT_EQ(StringCompare(text, COMPOUND_STRING("3")), 0);
    EXPECT_EQ(StringCompare(text + 2, COMPOUND_STRING("10")), 0); // the next prize
    EXPECT_EQ(StringCompare(gStringVar1, COMPOUND_STRING("Eevee")), 0);
    EXPECT_EQ(StringCompare(gStringVar3, COMPOUND_STRING("a dialogue")), 0);
}

TEST("Companion app: every text's counts fit their room")
{
    u32 quest = 0;
    for (u32 i = 0; i < QUEST_COUNT; i++)
        PARAMETRIZE { quest = i; }
    const struct QuestInfo *info = QuestLog_GetInfo(quest);

    gStringVar1[0] = gStringVar3[0] = EOS;
    if (info->bufferText != NULL)
        info->bufferText();
    EXPECT_LE(StringLength(gStringVar1) + StringLength(gStringVar3) + 2, HASEP_QUEST_TEXT_SIZE);
}

TEST("Companion app: a favorite follows, and a pass in progress starts over")
{
    ReadBook();
    EXPECT_EQ(gHasepQuests[QUEST_TCLONER].flags & HASEP_QUEST_FAVORITE, 0);
    QuestLog_SetFavorite(QUEST_TCLONER, TRUE);
    SideQuestMarks_SetDirty();
    for (u32 i = 0; i < QUEST_COUNT / 2; i++)
        HasepQuests_Update();
    ReadBook();
    EXPECT_NE(gHasepQuests[QUEST_TCLONER].flags & HASEP_QUEST_FAVORITE, 0);
    EXPECT_EQ(gHasepQuests[0].firstRow, 0);
}

TEST("Companion app: no quest of the copy costs the field a frame")
{
    u32 worst = 0, worstQuest = 0;

    ZeroPlayerPartyMons();
    SideQuestMarks_SetDirty();
    for (u32 i = 0; i < QUEST_COUNT; i++)
    {
        u32 cycles;

        CycleCountStart();
        HasepQuests_Update();
        cycles = CycleCountEnd();
        if (cycles > worst)
        {
            worst = cycles;
            worstQuest = i;
        }
    }
    Test_MgbaPrintf("worst quest %d: %d cycles", worstQuest, worst);
    EXPECT_LT(worst, 280896 / 4); // a quarter of a frame
}

TEST("Companion app: the base stat challenge, for the stats in the boxes")
{
    ReadBook();
    EXPECT_EQ(gHasepEqualizedBaseStat, 0);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_BaseStatEqualizer = 2;
    ReadBook();
    EXPECT_EQ(gHasepEqualizedBaseStat, 255);
}

TEST("Companion app: an item used from the app keeps the party menu's rules")
{
    struct Pokemon *mon = &gPlayerParty[0];
    u32 hp = 1;

    ZeroPlayerPartyMons();
    CreateMonWithIVs(mon, SPECIES_RATTATA, 50, 0, OTID_STRUCT_PRESET(0), 0);
    SetMonData(mon, MON_DATA_HP, &hp);
    EXPECT_EQ(HasepApp_UseItemOnMon(mon, ITEM_POTION, 0, 0), FALSE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HP), 21);
    EXPECT_EQ(HasepApp_UseItemOnMon(mon, ITEM_ANTIDOTE, 0, 0), TRUE); // it would have no effect

    // PLAYER EVs = NO, until Red is beaten.
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_NoEVs = TRUE;
    EXPECT_EQ(HasepApp_UseItemOnMon(mon, ITEM_PROTEIN, 0, 0), TRUE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_ATK_EV), 0);
    FlagSet(FLAG_DEFEATED_RED);
    EXPECT_EQ(HasepApp_UseItemOnMon(mon, ITEM_PROTEIN, 0, 0), FALSE);
    EXPECT_GT(GetMonData(mon, MON_DATA_ATK_EV), 0);

    CreateMonWithIVs(mon, SPECIES_SHEDINJA, 50, 0, OTID_STRUCT_PRESET(0), 0);
    EXPECT_EQ(HasepApp_UseItemOnMon(mon, ITEM_HP_UP, 0, 0), TRUE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HP_EV), 0);
}

TEST("Companion app: an Ether from the app restores the move chosen")
{
    struct Pokemon *mon = &gPlayerParty[0];
    u32 pp = 0;

    ZeroPlayerPartyMons();
    CreateMonWithIVs(mon, SPECIES_RATTATA, 50, 0, OTID_STRUCT_PRESET(0), 0);
    SetMonMoveSlot(mon, MOVE_TACKLE, 0);
    SetMonMoveSlot(mon, MOVE_GROWL, 1);
    SetMonData(mon, MON_DATA_PP1, &pp);
    SetMonData(mon, MON_DATA_PP2, &pp);
    EXPECT_EQ(HasepApp_UseItemOnMon(mon, ITEM_ETHER, 0, 1), FALSE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_PP1), 0);
    EXPECT_EQ(GetMonData(mon, MON_DATA_PP2), 10);
}
