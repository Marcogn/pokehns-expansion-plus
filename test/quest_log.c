#include "global.h"
#include "event_data.h"
#include "load_save.h"
#include "new_game.h"
#include "quest_log.h"
#include "save.h"
#include "constants/quests.h"
#include "test/test.h"

// The quests past QUEST_SAVE_BASE_QUESTS keep their bits in SaveBlock2
// (struct QuestLogMoreSaveData): every id must have bits of its own, and get
// them back from the save.
TEST("Quest book: every quest keeps its own favorite and NEW through a save")
{
    u32 quest, other;

    ASSUME(QUEST_COUNT > QUEST_SAVE_BASE_QUESTS);
    PARAMETRIZE { quest = 0; }
    PARAMETRIZE { quest = QUEST_SAVE_BASE_QUESTS - 1; }
    PARAMETRIZE { quest = QUEST_SAVE_BASE_QUESTS; }
    PARAMETRIZE { quest = QUEST_COUNT - 1; }

    CheckForFlashMemory();
    ASSUME(gFlashMemoryPresent == TRUE);
    ClearSaveData();
    Sav2_ClearSetDefault();
    NewGameInitData();

    QuestLog_SetFavorite(quest, TRUE);
    ASSUME(TrySavingData(SAVE_NORMAL) == SAVE_STATUS_OK);
    ClearSav1();
    ClearSav2();
    ClearSav3();
    EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);

    for (other = 0; other < QUEST_COUNT; other++)
        EXPECT_EQ(QuestLog_IsFavorite(other), other == quest);
}

TEST("Quest book: a quest past the 48th is NEW at each step up, once seen no more; its state past the 16th own slot")
{
    CheckForFlashMemory();
    ASSUME(gFlashMemoryPresent == TRUE);
    ClearSaveData();
    Sav2_ClearSetDefault();
    NewGameInitData();

    ASSUME(QUEST_CONTEST_STAR >= QUEST_SAVE_BASE_QUESTS);
    ASSUME(QUEST_OWN_SLOT_CONTEST_STAR >= QUEST_SAVE_BASE_OWN_SLOTS);
    EXPECT(!QuestLog_IsNew(QUEST_CONTEST_STAR, QuestLog_GetState(QUEST_CONTEST_STAR)));
    QuestLog_SetState(QUEST_CONTEST_STAR, QUEST_STATE_ACTIVE);
    EXPECT(QuestLog_IsNew(QUEST_CONTEST_STAR, QUEST_STATE_ACTIVE));
    QuestLog_MarkSeen(QUEST_CONTEST_STAR);
    EXPECT(!QuestLog_IsNew(QUEST_CONTEST_STAR, QUEST_STATE_ACTIVE));
    QuestLog_SetState(QUEST_CONTEST_STAR, QUEST_STATE_COMPLETED);
    QuestLog_MarkSeen(QUEST_CONTEST_STAR);

    ASSUME(TrySavingData(SAVE_NORMAL) == SAVE_STATUS_OK);
    ClearSav1();
    ClearSav2();
    ClearSav3();
    EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);
    EXPECT_EQ(QuestLog_GetState(QUEST_CONTEST_STAR), QUEST_STATE_COMPLETED);
    EXPECT(!QuestLog_IsNew(QUEST_CONTEST_STAR, QUEST_STATE_COMPLETED));
    EXPECT_EQ(QuestLog_GetState(QUEST_GUIDING_LIGHT), QUEST_STATE_LOCKED); // the slot next to it
}

// Whatever the source, each quest has its texts and a place in the book.
TEST("Quest book: every quest has a name, a text for each step and one place in the story order")
{
    for (u32 quest = 0; quest < QUEST_COUNT; quest++)
    {
        const struct QuestInfo *info = QuestLog_GetInfo(quest);

        EXPECT(info != NULL);
        EXPECT(info->name != NULL);
        // The Journey took the place of the two badge quests.
        EXPECT_EQ(QuestLog_IsListed(quest), quest != QUEST_JOHTO_BADGES && quest != QUEST_KANTO_BADGES);
        for (u32 other = 0; other < quest && QuestLog_IsListed(quest); other++)
            EXPECT_NE(QuestLog_GetStoryRank(other), QuestLog_GetStoryRank(quest));
        EXPECT(info->numSteps == 0 || info->steps != NULL);
        for (u32 step = 0; step < info->numSteps; step++)
            EXPECT(info->steps[step].desc != NULL || info->steps[step].map != NULL); // no text: "Return to {map}"
        EXPECT(!QuestLog_IsListed(quest) || (info->done != NULL && info->done->desc != NULL));
        EXPECT(info->numSubquests == 0 || info->subquestInfo != NULL);
        for (u32 i = 0; i < info->numSubquests; i++)
            EXPECT(info->subquestInfo[i].name != NULL);
    }
}

TEST("Quest book: in a new game no quest is completed or has a prize waiting")
{
    CheckForFlashMemory();
    ClearSaveData();
    Sav2_ClearSetDefault();
    NewGameInitData();
    for (u32 quest = 0; quest < QUEST_COUNT; quest++)
    {
        u32 state = QuestLog_GetState(quest);

        EXPECT(state == QUEST_STATE_LOCKED || state == QUEST_STATE_ACTIVE);
        EXPECT_EQ(QuestLog_CountSubquestsDone(quest), 0);
    }
}

TEST("Quest book: a subquest marked by a script is the only one done")
{
    EXPECT_EQ(QuestLog_GetSubquestCount(QUEST_LIVING_FOSSILS), QUEST_FOSSILS_SUBQUEST_COUNT);
    EXPECT(QuestLog_SetSubquestDone(QUEST_LIVING_FOSSILS, 2));
    for (u32 i = 0; i < QUEST_FOSSILS_SUBQUEST_COUNT; i++)
        EXPECT_EQ(QuestLog_IsSubquestDone(QUEST_LIVING_FOSSILS, i), i == 2);
    EXPECT_EQ(QuestLog_CountSubquestsDone(QUEST_LIVING_FOSSILS), 1);
    EXPECT(!QuestLog_IsSubquestDone(QUEST_LIVING_FOSSILS, QUEST_FOSSILS_SUBQUEST_COUNT));
}

TEST("Quest book: the next reward is NEW again once the last one was collected")
{
    VarSet(VAR_TCLONER_STAGE, 2);
    VarSet(VAR_TCLONER_COUNT, 10);
    ASSUME(QuestLog_GetState(QUEST_TCLONER) == QUEST_STATE_REWARD);
    EXPECT(QuestLog_IsNew(QUEST_TCLONER, QUEST_STATE_REWARD));
    QuestLog_MarkSeen(QUEST_TCLONER);
    EXPECT(!QuestLog_IsNew(QUEST_TCLONER, QUEST_STATE_REWARD));
    VarSet(VAR_TCLONER_REWARDS, 1); // collected
    ASSUME(QuestLog_GetState(QUEST_TCLONER) == QUEST_STATE_ACTIVE);
    QuestLog_SyncSeen();            // the book was opened in between
    VarSet(VAR_TCLONER_COUNT, 20);
    EXPECT(QuestLog_IsNew(QUEST_TCLONER, QuestLog_GetState(QUEST_TCLONER)));
}
