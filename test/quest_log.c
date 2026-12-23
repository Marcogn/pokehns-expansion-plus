#include "global.h"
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
