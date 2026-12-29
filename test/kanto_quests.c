#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "kanto_quests.h"
#include "load_save.h"
#include "new_game.h"
#include "quest_log.h"
#include "save.h"
#include "side_deliveries.h"
#include "test/test.h"
#include "constants/opponents.h"
#include "constants/quests.h"
#include "constants/side_quests.h"

// Garbage Disposal and The Cat Burglars (src/kanto_quests.c).

TEST("Garbage Disposal opens with two Badges of Kanto, not with those of Johto")
{
    FlagSet(FLAG_BADGE01_GET);
    FlagSet(FLAG_BADGE02_GET);
    FlagSet(FLAG_BADGE03_GET);
    EXPECT_EQ(SideDelivery_GetState(QUEST_GARBAGE), DELIVERY_STATE_LOCKED);
    FlagSet(FLAG_DEFEATED_PEWTER_GYM); // the first and the last of the run
    EXPECT_EQ(CountKantoGymsBeaten(), 1);
    EXPECT_EQ(SideDelivery_GetState(QUEST_GARBAGE), DELIVERY_STATE_LOCKED);
    FlagSet(FLAG_DEFEATED_VIRIDIAN_GYM);
    EXPECT_EQ(CountKantoGymsBeaten(), 2);
    EXPECT_EQ(SideDelivery_GetState(QUEST_GARBAGE), DELIVERY_STATE_NEW);
}

TEST("Garbage Disposal: the scene of the lawn is for one visit")
{
    gSpecialVar_0x8004 = GARBAGE_SCENE_NIGHT;
    Garbage_ArmScene();
    EXPECT_EQ(Garbage_TakeScene(), GARBAGE_SCENE_NIGHT);
    EXPECT_EQ(Garbage_TakeScene(), GARBAGE_SCENE_NONE);
}

TEST("Garbage Disposal: it is night only while the quest is on and the grunt is there")
{
    FlagClear(FLAG_TEMP_6);
    EXPECT(!Garbage_IsNight()); // a game saved in Celadon City before the quest existed
    QuestLog_SetState(QUEST_GARBAGE, QUEST_STATE_ACTIVE);
    EXPECT(Garbage_IsNight());
    FlagSet(FLAG_TEMP_6);
    EXPECT(!Garbage_IsNight());
    FlagClear(FLAG_TEMP_6);
    QuestLog_SetState(QUEST_GARBAGE, QUEST_STATE_REWARD);
    EXPECT(!Garbage_IsNight());
}

static u32 GetScriptStage(void)
{
    CatBurglars_GetScriptStage();
    return gSpecialVar_Result;
}

static bool32 Hear(u32 witness)
{
    gSpecialVar_0x8004 = witness;
    CatBurglars_HearWitness();
    return gSpecialVar_Result;
}

static u32 GetBookStep(void)
{
    struct QuestProgress progress;

    QuestLog_GetProgress(QUEST_CAT_BURGLARS, &progress);
    return progress.step;
}

TEST("The Cat Burglars: from the three who were robbed to the loot, in the scripts and in the book")
{
    EXPECT(!Hear(BURGLARS_WITNESS_HIKER)); // not accepted: they talk of something else
    EXPECT_EQ(GetScriptStage(), BURGLARS_STAGE_NONE);

    QuestLog_SetState(QUEST_CAT_BURGLARS, QUEST_STATE_ACTIVE);
    EXPECT_EQ(QuestLog_CountSubquestsDone(QUEST_CAT_BURGLARS), 0);
    EXPECT(Hear(BURGLARS_WITNESS_HIKER)); // in any order, more than once
    EXPECT(Hear(BURGLARS_WITNESS_HIKER));
    EXPECT(Hear(BURGLARS_WITNESS_WOMAN));
    EXPECT_EQ(GetScriptStage(), BURGLARS_STAGE_WITNESSES);
    EXPECT_EQ(GetBookStep(), BURGLARS_BOOK_WITNESSES);
    EXPECT(Hear(BURGLARS_WITNESS_GRANNY));
    EXPECT_EQ(GetScriptStage(), BURGLARS_STAGE_CHASE);
    EXPECT_EQ(GetBookStep(), BURGLARS_BOOK_CHASE);

    SetTrainerFlag(TRAINER_CAT_BURGLAR_1_HNS); // lost to the other one: the first does not fight again
    EXPECT_EQ(GetScriptStage(), BURGLARS_STAGE_BOSS);
    EXPECT_EQ(GetBookStep(), BURGLARS_BOOK_CHASE);
    SetTrainerFlag(TRAINER_CAT_BURGLAR_2_HNS);
    EXPECT_EQ(GetScriptStage(), BURGLARS_STAGE_LOOT);
    EXPECT_EQ(GetBookStep(), BURGLARS_BOOK_LOOT);

    QuestLog_SetState(QUEST_CAT_BURGLARS, QUEST_STATE_REWARD); // picked up
    EXPECT_EQ(GetScriptStage(), BURGLARS_STAGE_NONE);
    EXPECT(!Hear(BURGLARS_WITNESS_WOMAN));
    EXPECT_EQ(GetBookStep(), BURGLARS_BOOK_REWARD);
}

TEST("Quest book: the own slots past the 22nd are in a var, saved, and leave the others alone")
{
    CheckForFlashMemory();
    ASSUME(gFlashMemoryPresent == TRUE);
    ClearSaveData();
    Sav2_ClearSetDefault();
    NewGameInitData();

    ASSUME(QUEST_OWN_SLOT_GARBAGE == QUEST_SAVE_MAX_OWN_SLOTS - 1); // the last of the struct
    ASSUME(QUEST_OWN_SLOT_CAT_BURGLARS == QUEST_SAVE_MAX_OWN_SLOTS); // the first of the var
    EXPECT_EQ(QuestLog_GetState(QUEST_CAT_BURGLARS), QUEST_STATE_LOCKED);
    QuestLog_SetState(QUEST_GARBAGE, QUEST_STATE_ACTIVE);
    QuestLog_SetState(QUEST_CAT_BURGLARS, QUEST_STATE_REWARD);
    EXPECT_EQ(VarGet(VAR_SQ_OWN_STATES), QUEST_STATE_REWARD);
    EXPECT_EQ(QuestLog_GetState(QUEST_GARBAGE), QUEST_STATE_ACTIVE);

    ASSUME(TrySavingData(SAVE_NORMAL) == SAVE_STATUS_OK);
    ClearSav1();
    ClearSav2();
    ClearSav3();
    EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);
    EXPECT_EQ(QuestLog_GetState(QUEST_CAT_BURGLARS), QUEST_STATE_REWARD);
    EXPECT_EQ(QuestLog_GetState(QUEST_GARBAGE), QUEST_STATE_ACTIVE);
}
