#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "item.h"
#include "kanto_quests.h"
#include "load_save.h"
#include "new_game.h"
#include "quest_log.h"
#include "save.h"
#include "side_deliveries.h"
#include "test/test.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/quests.h"
#include "constants/side_quests.h"

// Garbage Disposal, The Cat Burglars, Mourning Marowak, Hot Tracks and Blue Tea
// (src/kanto_quests.c).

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
    KantoQuest_ArmScene();
    EXPECT_EQ(KantoQuest_TakeScene(), GARBAGE_SCENE_NIGHT);
    EXPECT_EQ(KantoQuest_TakeScene(), KANTO_SCENE_NONE);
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

static u32 GetBookStepOf(u32 quest)
{
    struct QuestProgress progress;

    QuestLog_GetProgress(quest, &progress);
    return progress.step;
}

static u32 GetBookStep(void)
{
    return GetBookStepOf(QUEST_CAT_BURGLARS);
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

TEST("Mourning Marowak opens with four Badges of Kanto and the machine part")
{
    FlagSet(FLAG_RETURNED_MACHINE_PART);
    for (u32 i = 0; i < MAROWAK_BADGES; i++)
    {
        EXPECT_EQ(SideDelivery_GetState(QUEST_MAROWAK), DELIVERY_STATE_LOCKED);
        FlagSet(FLAG_DEFEATED_PEWTER_GYM + i);
    }
    EXPECT_EQ(SideDelivery_GetState(QUEST_MAROWAK), DELIVERY_STATE_NEW);
    FlagClear(FLAG_RETURNED_MACHINE_PART);
    EXPECT_EQ(SideDelivery_GetState(QUEST_MAROWAK), DELIVERY_STATE_LOCKED);
}

static u32 GetMarowakScriptStage(void)
{
    Marowak_GetScriptStage();
    return gSpecialVar_Result;
}

TEST("Mourning Marowak: the box, the story and the bone, in the scripts and in the book")
{
    EXPECT_EQ(GetMarowakScriptStage(), MAROWAK_STAGE_NONE);
    QuestLog_SetState(QUEST_MAROWAK, QUEST_STATE_ACTIVE);
    EXPECT_EQ(GetMarowakScriptStage(), MAROWAK_STAGE_BOX);
    EXPECT_EQ(GetBookStepOf(QUEST_MAROWAK), MAROWAK_BOOK_BOX);
    EXPECT(AddBagItem(ITEM_GREEN_BOX, 1));
    EXPECT_EQ(GetMarowakScriptStage(), MAROWAK_STAGE_FUJI);
    EXPECT_EQ(GetBookStepOf(QUEST_MAROWAK), MAROWAK_BOOK_FUJI);
    FlagSet(FLAG_SQ_MAROWAK_STORY);
    EXPECT_EQ(GetMarowakScriptStage(), MAROWAK_STAGE_SHOW);
    EXPECT_EQ(GetBookStepOf(QUEST_MAROWAK), MAROWAK_BOOK_SHOW);

    RemoveBagItem(ITEM_GREEN_BOX, 1); // the choice is made, the prize did not fit in the Bag
    QuestLog_SetState(QUEST_MAROWAK, QUEST_STATE_REWARD);
    EXPECT_EQ(GetMarowakScriptStage(), MAROWAK_STAGE_NONE);
    EXPECT_EQ(GetBookStepOf(QUEST_MAROWAK), MAROWAK_BOOK_REWARD);
}

TEST("Hot Tracks opens with five Badges of Kanto, Blue Tea with six")
{
    for (u32 i = 0; i < HOT_TRACKS_BADGES; i++)
    {
        EXPECT_EQ(SideDelivery_GetState(QUEST_HOT_TRACKS), DELIVERY_STATE_LOCKED);
        FlagSet(FLAG_DEFEATED_PEWTER_GYM + i);
    }
    EXPECT_EQ(SideDelivery_GetState(QUEST_HOT_TRACKS), DELIVERY_STATE_NEW);
    EXPECT_EQ(SideDelivery_GetState(QUEST_BLUE_TEA), DELIVERY_STATE_LOCKED);
    FlagSet(FLAG_DEFEATED_PEWTER_GYM + HOT_TRACKS_BADGES);
    EXPECT_EQ(CountKantoGymsBeaten(), BLUE_TEA_BADGES);
    EXPECT_EQ(SideDelivery_GetState(QUEST_BLUE_TEA), DELIVERY_STATE_NEW);
}

static u32 GetHotTracksScriptStage(void)
{
    HotTracks_GetScriptStage();
    return gSpecialVar_Result;
}

TEST("Hot Tracks: up the volcano a stretch at a time, for the triggers and for the book")
{
    EXPECT_EQ(GetHotTracksScriptStage(), HOT_TRACKS_STAGE_NONE); // nobody on the volcano
    QuestLog_SetState(QUEST_HOT_TRACKS, QUEST_STATE_ACTIVE);
    EXPECT_EQ(GetHotTracksScriptStage(), HOT_TRACKS_STAGE_STAIRS);
    FlagSet(FLAG_SQ_HOT_TRACKS_STAIRS);
    EXPECT_EQ(GetHotTracksScriptStage(), HOT_TRACKS_STAGE_GRASS);
    FlagSet(FLAG_SQ_HOT_TRACKS_GRASS);
    EXPECT_EQ(GetHotTracksScriptStage(), HOT_TRACKS_STAGE_RIM);
    EXPECT_EQ(GetBookStepOf(QUEST_HOT_TRACKS), HOT_TRACKS_BOOK_CLIMB);
    FlagSet(FLAG_SQ_HOT_TRACKS_RIM);
    EXPECT_EQ(GetHotTracksScriptStage(), HOT_TRACKS_STAGE_EGG);
    EXPECT_EQ(GetBookStepOf(QUEST_HOT_TRACKS), HOT_TRACKS_BOOK_EGG);

    QuestLog_SetState(QUEST_HOT_TRACKS, QUEST_STATE_REWARD); // hatched: they are not there any more
    EXPECT_EQ(GetHotTracksScriptStage(), HOT_TRACKS_STAGE_NONE);
    EXPECT_EQ(GetBookStepOf(QUEST_HOT_TRACKS), HOT_TRACKS_BOOK_REWARD);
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
    QuestLog_SetState(QUEST_MAROWAK, QUEST_STATE_ACTIVE); // the other half of the same byte
    QuestLog_SetState(QUEST_HOT_TRACKS, QUEST_STATE_REWARD);
    QuestLog_SetState(QUEST_BLUE_TEA, QUEST_STATE_ACTIVE); // the last of the var
    EXPECT_EQ(QuestLog_GetState(QUEST_CAT_BURGLARS), QUEST_STATE_REWARD);
    EXPECT_EQ(QuestLog_GetState(QUEST_GARBAGE), QUEST_STATE_ACTIVE);

    ASSUME(TrySavingData(SAVE_NORMAL) == SAVE_STATUS_OK);
    ClearSav1();
    ClearSav2();
    ClearSav3();
    EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);
    EXPECT_EQ(QuestLog_GetState(QUEST_CAT_BURGLARS), QUEST_STATE_REWARD);
    EXPECT_EQ(QuestLog_GetState(QUEST_MAROWAK), QUEST_STATE_ACTIVE);
    EXPECT_EQ(QuestLog_GetState(QUEST_GARBAGE), QUEST_STATE_ACTIVE);
    EXPECT_EQ(QuestLog_GetState(QUEST_HOT_TRACKS), QUEST_STATE_REWARD);
    EXPECT_EQ(QuestLog_GetState(QUEST_BLUE_TEA), QUEST_STATE_ACTIVE);
}
