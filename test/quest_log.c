#include "global.h"
#include "event_data.h"
#include "item.h"
#include "load_save.h"
#include "new_game.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "quest_log.h"
#include "save.h"
#include "string_util.h"
#include "tcloner.h"
#include "constants/items.h"
#include "constants/quests.h"
#include "constants/species.h"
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

static const u8 sSaffron[] = _("Saffron City");
static const u8 sPallet[] = _("Pallet Town");

TEST("Quest book: the TcloneR's scientist is at Silph Co. between Cerulean and Oak's lab")
{
    static const struct { u8 stage; bool8 metSilph; const u8 *place; } sStops[] =
    {
        { 4, FALSE, sSaffron },
        { 4, TRUE,  sPallet },
        { 5, FALSE, sPallet }, // a save from before Silph Co.
        { 5, TRUE,  sPallet },
    };

    for (u32 i = 0; i < 2 * ARRAY_COUNT(sStops); i++)
    {
        u32 stop = i / 2;
        struct QuestProgress progress;
        const struct QuestInfo *info = QuestLog_GetInfo(QUEST_TCLONER);

        VarSet(VAR_TCLONER_STAGE, sStops[stop].stage);
        if (sStops[stop].metSilph)
            FlagSet(FLAG_TCLONER_MET_SILPH);
        else
            FlagClear(FLAG_TCLONER_MET_SILPH);
        VarSet(VAR_TCLONER_COUNT, i % 2 == 0 ? 0 : 10); // without and with a prize waiting
        info->getProgress(&progress);
        EXPECT_EQ(progress.state, i % 2 == 0 ? QUEST_STATE_ACTIVE : QUEST_STATE_REWARD);
        EXPECT_EQ(StringCompare(info->steps[progress.step].map, sStops[stop].place), 0);
        EXPECT_EQ(TClonerIsAtSilph(), stop == 0);
    }
    for (u32 stage = 0; stage < 4; stage++)
    {
        FlagClear(FLAG_TCLONER_MET_SILPH);
        VarSet(VAR_TCLONER_STAGE, stage);
        EXPECT(!TClonerIsAtSilph());
    }
}

enum { STORY_START, STORY_CHAMPION, STORY_KANTO_BADGES, STORY_RED };

// Every value written: another test may have left some.
static void SetStory(u32 story)
{
    FlagClear(FLAG_DEFEATED_RED);
    FlagClear(FLAG_IS_CHAMPION);
    if (story >= STORY_CHAMPION)
        FlagSet(FLAG_IS_CHAMPION);
    for (u32 i = 0; i < 8; i++)
    {
        FlagClear(FLAG_BADGE09_GET + i);
        if (story >= STORY_KANTO_BADGES)
            FlagSet(FLAG_BADGE09_GET + i);
    }
    if (story >= STORY_RED)
        FlagSet(FLAG_DEFEATED_RED);
}

static u32 FindLegend(u32 species)
{
    const struct QuestInfo *info = QuestLog_GetInfo(QUEST_LEGENDS);

    for (u32 i = 0; i < info->numSubquests; i++)
    {
        if (info->subquestInfo[i].sprite == species)
            return i;
    }
    return 0xFF;
}

TEST("Quest book: a legend's name is a secret until it is caught, its place shows by region")
{
    static const struct { u16 species; u8 story; } sLegends[] =
    {
        { SPECIES_LUGIA,    STORY_CHAMPION },
        { SPECIES_HO_OH,    STORY_CHAMPION },
        { SPECIES_RAYQUAZA, STORY_CHAMPION },
        { SPECIES_MEWTWO,   STORY_KANTO_BADGES },
        { SPECIES_SUICUNE,  STORY_KANTO_BADGES },
        { SPECIES_KYOGRE,   STORY_KANTO_BADGES },
        { SPECIES_MEW,      STORY_RED },
        { SPECIES_ARCEUS,   STORY_RED },
        { SPECIES_TAPU_KOKO, STORY_RED },
    };
    const struct QuestInfo *info = QuestLog_GetInfo(QUEST_LEGENDS);

    for (u32 story = STORY_START; story <= STORY_RED; story++)
    {
        SetStory(story);
        for (u32 i = 0; i < ARRAY_COUNT(sLegends); i++)
        {
            u32 line = FindLegend(sLegends[i].species);

            ASSUME(line != 0xFF);
            EXPECT_EQ(info->getSubquestMap(line) != NULL, story >= sLegends[i].story);
            EXPECT(QuestLog_GetSubquestName(QUEST_LEGENDS, line) == NULL);
        }
        for (u32 i = 0; i < info->numSubquests; i++)
            EXPECT(QuestLog_GetSubquestName(QUEST_LEGENDS, i) == NULL);
    }
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_LUGIA), FLAG_SET_CAUGHT);
    EXPECT(QuestLog_GetSubquestName(QUEST_LEGENDS, FindLegend(SPECIES_LUGIA)) != NULL);
    // Only the legends: the Rocket infiltrators' places are named from the start.
    EXPECT(QuestLog_GetSubquestName(QUEST_ROCKET_INFILTRATORS, 0) != NULL);
}

TEST("Quest book: the one of Latias and Latios that roams Kanto shows with Kanto's")
{
    const struct QuestInfo *info = QuestLog_GetInfo(QUEST_LEGENDS);
    u32 latias = FindLegend(SPECIES_LATIAS), latios = FindLegend(SPECIES_LATIOS);

    FlagSet(FLAG_LATIOS_OR_LATIAS_ROAMING);
    VarSet(VAR_ROAMER_POKEMON_HNS, 0); // Latias
    SetStory(STORY_CHAMPION);
    EXPECT(info->getSubquestMap(latias) == NULL);
    SetStory(STORY_KANTO_BADGES);
    EXPECT(info->getSubquestMap(latias) != NULL);
    EXPECT(info->getSubquestMap(latios) == NULL);
    SetStory(STORY_RED);
    EXPECT(info->getSubquestMap(latios) != NULL);
}

TEST("Quest book: where a locked quest starts shows by region, and only while it is locked")
{
    // Those that open by themselves, and the hidden two.
    static const u8 sNoPlace[] = { QUEST_JOURNEY, QUEST_DOJO_LEADERS, QUEST_LEGENDS, QUEST_JOHTO_BADGES, QUEST_KANTO_BADGES };

    for (u32 quest = 0; quest < QUEST_COUNT; quest++)
    {
        bool32 hasPlace = TRUE;

        for (u32 i = 0; i < ARRAY_COUNT(sNoPlace); i++)
            hasPlace &= quest != sNoPlace[i];
        EXPECT_EQ(QuestLog_GetInfo(quest)->startPlace != NULL, hasPlace);
        EXPECT(!hasPlace || QuestLog_GetInfo(quest)->startTier != STORY_START);
    }

    SetStory(STORY_START);
    for (u32 quest = 0; quest < QUEST_COUNT; quest++)
        EXPECT(QuestLog_GetStartPlace(quest) == NULL);
    SetStory(STORY_CHAMPION);
    EXPECT(QuestLog_GetStartPlace(QUEST_THROW_MASTER) != NULL);
    EXPECT(QuestLog_GetStartPlace(QUEST_NINJA) == NULL);
    EXPECT(QuestLog_GetStartPlace(QUEST_E4_LANCE) == NULL);
    SetStory(STORY_KANTO_BADGES);
    EXPECT(QuestLog_GetStartPlace(QUEST_NINJA) != NULL);
    EXPECT(QuestLog_GetStartPlace(QUEST_E4_LANCE) == NULL);
    SetStory(STORY_RED);
    EXPECT(QuestLog_GetStartPlace(QUEST_E4_LANCE) != NULL);

    QuestLog_SetState(QUEST_CONTEST_STAR, QUEST_STATE_LOCKED);
    EXPECT(QuestLog_GetStartPlace(QUEST_CONTEST_STAR) != NULL);
    QuestLog_SetState(QUEST_CONTEST_STAR, QUEST_STATE_ACTIVE);
    EXPECT(QuestLog_GetStartPlace(QUEST_CONTEST_STAR) == NULL);
    QuestLog_SetState(QUEST_CONTEST_STAR, QUEST_STATE_LOCKED);
}

static void SetForest(u32 azalea, u32 pichu)
{
    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    memset(&gSaveBlock1Ptr->daycare, 0, sizeof(gSaveBlock1Ptr->daycare));
    FlagSet(FLAG_QUEST_FOREST_OPEN);
    FlagClear(FLAG_CAUGHT_SPIKY_EARED_PICHU);
    FlagClear(FLAG_CAUGHT_CELEBI);
    VarSet(VAR_AZALEA_TOWN_STATE, azalea);
    VarSet(VAR_VIRIDIAN_FOREST_PICHU, pichu);
}

TEST("Quest book: Forest Creatures is completed with the Pichu at the Day Care too")
{
    u32 species, state;

    PARAMETRIZE { species = SPECIES_PICHU; state = QUEST_STATE_ACTIVE; }
    PARAMETRIZE { species = SPECIES_PICHU_SPIKY_EARED; state = QUEST_STATE_COMPLETED; }

    SetForest(0, 4);
    CreateRandomMon(&gPlayerParty[0], species, 30);
    gSaveBlock1Ptr->daycare.mons[1].mon = gPlayerParty[0].box;
    ZeroPlayerPartyMons();
    EXPECT_EQ(QuestLog_GetState(QUEST_FOREST), state);
}

TEST("Quest book: Forest Creatures does not send to Kurt without the GS Ball")
{
    const struct QuestInfo *info = QuestLog_GetInfo(QUEST_FOREST);
    const u8 *kurt, *league, *there;

    SetForest(0, 0);
    ClearBag();
    AddBagItem(ITEM_GS_BALL, 1);
    kurt = info->steps[QuestLog_GetStep(QUEST_FOREST)].desc;
    ClearBag();
    FlagSet(FLAG_ITEM_GS_BALL); // picked up: the next League win brings another
    league = info->steps[QuestLog_GetStep(QUEST_FOREST)].desc;
    FlagClear(FLAG_ITEM_GS_BALL);
    there = info->steps[QuestLog_GetStep(QUEST_FOREST)].desc;
    EXPECT(kurt != league);
    EXPECT(kurt != there);
    EXPECT(league != there);
}

TEST("Quest book: Dojo Leaders gives away one Leader at a time, the first still to be found")
{
    static const u16 sFlags[] =
    {
        FLAG_HIDE_DOJO_FALKNER, FLAG_HIDE_DOJO_BUGSY, FLAG_HIDE_DOJO_WHITNEY, FLAG_HIDE_DOJO_MORTY,
        FLAG_HIDE_DOJO_CHUCK, FLAG_HIDE_DOJO_JASMINE, FLAG_HIDE_DOJO_PRYCE, FLAG_HIDE_DOJO_CLAIR,
        FLAG_HIDE_DOJO_BROCK, FLAG_HIDE_DOJO_MISTY, FLAG_HIDE_DOJO_SURGE, FLAG_HIDE_DOJO_ERIKA,
        FLAG_HIDE_DOJO_JANINE, FLAG_HIDE_DOJO_SABRINA, FLAG_HIDE_DOJO_BLAINE, FLAG_HIDE_DOJO_BLUE,
    };
    u32 last = ARRAY_COUNT(sFlags) - 1;

    EXPECT_EQ(QuestLog_GetSubquestCount(QUEST_DOJO_LEADERS), ARRAY_COUNT(sFlags));
    for (u32 i = 0; i <= last; i++)
        FlagSet(sFlags[i]);
    // The last one is found out of order: named, and it does not count as the next.
    FlagClear(sFlags[last]);
    for (u32 found = 0; found < last; found++)
    {
        for (u32 i = 0; i < last; i++)
        {
            EXPECT_EQ(QuestLog_GetSubquestName(QUEST_DOJO_LEADERS, i) != NULL, i <= found);
            if (i >= found)
                EXPECT_EQ(QuestLog_IsSubquestHintShown(QUEST_DOJO_LEADERS, i), i == found);
        }
        EXPECT(QuestLog_GetSubquestName(QUEST_DOJO_LEADERS, last) != NULL);
        FlagClear(sFlags[found]);
    }
    // The others with a hint still show it from the start.
    EXPECT(QuestLog_IsSubquestHintShown(QUEST_ROCKET_INFILTRATORS, 14));
}
