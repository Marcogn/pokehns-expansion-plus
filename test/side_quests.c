#include "global.h"
#include "event_data.h"
#include "item.h"
#include "main.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "quest_log.h"
#include "side_quests.h"
#include "string_util.h"
#include "text.h"
#include "battle_setup.h"
#include "test/test.h"
#include "constants/items.h"
#include "constants/characters.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/quests.h"
#include "constants/side_quests.h"

// Specials: only the scripts call them, so side_quests.h does not list them.
void ThrowMaster_Accept(void);
void ThrowMaster_GetScriptState(void);
void ThrowMaster_MarkRewardGiven(void);
void Ninja_Accept(void);
void Ninja_MarkRewardGiven(void);
void SideQuests_NoteWildContact(void);
void SideQuests_ClearWildContact(void);
void KurtBalls_Accept(void);
void KurtBalls_GetScriptState(void);
void KurtBalls_MarkStepGiven(void);
void KurtBalls_BufferMissing(void);
void UnownReport_GetScriptState(void);
void UnownReport_MarkTold(void);
void UnownReport_MarkStepGiven(void);
void EggSurvey_Accept(void);
void EggSurvey_GetScriptState(void);
void EggSurvey_MarkStepGiven(void);
void SafariWarden_Accept(void);
void SafariWarden_MarkPrizeGiven(void);
void AlphaHunt_Meet(void);
void AlphaHunt_GetScriptState(void);
void AlphaHunt_MarkStepGiven(void);
void JohtoDex_GetScriptState(void);
void JohtoDex_MarkStepGiven(void);
void TypeCollector_MarkTold(void);
void TypeCollector_GetScriptState(void);
void TypeCollector_MarkTypeGiven(void);
void TypeCollector_MarkDone(void);
void Census_SelectRegion(void);
void Census_Accept(void);
void Census_Claim(void);
void SideQuests_NextClaimedItem(void);
void SideQuests_BufferClaimedItems(void);
void Census_GiveFinal(void);
void Census_BufferCalledRoutes(void);
void Census_SelectKanto(void);
void AceTrainers_Accept(void);
void AceTrainers_Claim(void);
void AceTrainers_GiveFinal(void);
void AceTrainers_BufferCalledRoutes(void);
void Hyper_Accept(void);
void Hyper_MarkPaid(void);
void Hyper_TryUnlockIvs(void);
void Hyper_CanEditAnything(void);
void Hyper_PrepareEditor(void);
void Hyper_TrainAll(void);
void Hyper_CanTrainAny(void);
void Hyper_MarkDone(void);
void Oak_MarkStoryTold(void);
void Oak_GiveStarter(void);
void Eevee_Accept(void);
void Eevee_IsUmbreonChosen(void);
void Eevee_Give(void);

static void SetCaught(u32 species)
{
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_CAUGHT);
}

static void Catch(struct SideQuestCatch caught)
{
    SideQuests_OnCatch(&caught);
}

static void SetOverworldCatch(bool32 enabled)
{
    gSaveBlock3Ptr->challengeSettings.noOverworldCatch = !enabled;
}

static void EmptyPartyAndBoxes(void)
{
    ZeroPlayerPartyMons();
    CalculatePlayerPartyCount();
    ResetPokemonStorageSystem();
}

TEST("Throw Master: which catches count, and the prizes")
{
    static const u16 sPrizes[THROW_MASTER_TASK_COUNT] = { ITEM_QUICK_BALL, ITEM_ULTRA_BALL, ITEM_DIVE_BALL };
    const struct SideQuestCatch sneaky = { .species = SPECIES_RATTATA, .overworld = TRUE, .unnoticed = TRUE, .distance = 4 };
    const struct SideQuestCatch far = { .species = SPECIES_RATTATA, .overworld = TRUE, .distance = 5 };
    const struct SideQuestCatch water = { .species = SPECIES_MARILL, .overworld = TRUE, .targetOnWater = TRUE, .distance = 1 };

    SetOverworldCatch(TRUE);
    Catch(sneaky);
    EXPECT_EQ(ThrowMaster_GetState(), THROW_MASTER_STATE_NEW);
    ThrowMaster_Accept();
    EXPECT_EQ(ThrowMaster_GetCount(THROW_MASTER_TASK_UNNOTICED), 0); // before the yes
    EXPECT_EQ(ThrowMaster_GetState(), THROW_MASTER_STATE_ACTIVE);

    for (u32 i = 0; i < 9; i++)
        Catch(sneaky);
    EXPECT(!ThrowMaster_IsTaskDone(THROW_MASTER_TASK_UNNOTICED));
    EXPECT_EQ(ThrowMaster_GetCount(THROW_MASTER_TASK_FAR), 0); // 4 tiles are not far
    Catch(sneaky);
    Catch(sneaky); // the count stops at the goal
    EXPECT_EQ(ThrowMaster_GetCount(THROW_MASTER_TASK_UNNOTICED), 10);
    for (u32 i = 0; i < 5; i++)
        Catch(far);
    for (u32 i = 0; i < 3; i++)
        Catch(water);

    for (u32 task = 0; task < THROW_MASTER_TASK_COUNT; task++)
    {
        EXPECT(ThrowMaster_IsTaskDone(task));
        ThrowMaster_GetScriptState();
        EXPECT_EQ(gSpecialVar_Result, THROW_MASTER_STATE_REWARD);
        EXPECT_EQ(gSpecialVar_0x8004, task);
        EXPECT_EQ(gSpecialVar_0x8005, sPrizes[task]);
        EXPECT_EQ(gSpecialVar_0x8006, 10);
        ThrowMaster_MarkRewardGiven();
    }
    EXPECT_EQ(ThrowMaster_GetState(), THROW_MASTER_STATE_CHARM);
    gSpecialVar_0x8004 = THROW_MASTER_CHARM;
    ThrowMaster_MarkRewardGiven();
    EXPECT_EQ(ThrowMaster_GetState(), THROW_MASTER_STATE_DONE);
}

TEST("Throw Master: a catch in battle counts only with OVERWORLD CATCH off")
{
    struct SideQuestCatch caught = { .species = SPECIES_RATTATA, .firstTurn = TRUE, .ball = ITEM_POKE_BALL };
    bool32 overworldCatch = FALSE;
    u32 expected = 0;

    PARAMETRIZE { expected = 1; }
    PARAMETRIZE { overworldCatch = TRUE; }
    PARAMETRIZE { caught.ball = ITEM_QUICK_BALL; }
    PARAMETRIZE { caught.firstTurn = FALSE; }
    PARAMETRIZE { caught.trainerMon = TRUE; }

    SetOverworldCatch(overworldCatch);
    ThrowMaster_Accept();
    Catch(caught);
    EXPECT_EQ(ThrowMaster_GetCount(THROW_MASTER_TASK_UNNOTICED), expected);
}

TEST("Ninja School: only a touch the Pokémon did not notice counts")
{
    EXPECT_EQ(Ninja_GetState(), NINJA_STATE_LOCKED);
    EXPECT_EQ(QuestLog_GetState(QUEST_NINJA), QUEST_STATE_LOCKED); // the book does not take it for one started
    FlagSet(FLAG_DEFEATED_FUCHSIA_GYM);
    EXPECT_EQ(Ninja_GetState(), NINJA_STATE_NEW);
    FlagClear(FLAG_DEFEATED_FUCHSIA_GYM);
    Ninja_Accept(); // as in a save where it was accepted before the Badge: it goes on
    SideQuests_OnWildBattleStart(); // no touch before it
    EXPECT_EQ(Ninja_GetCount(), 0);

    gObjectEvents[1].active = TRUE;
    gObjectEvents[1].localId = 1;
    VarSet(VAR_LAST_TALKED, 1);
    SideQuests_NoteOWEMovedIntoPlayer(TRUE); // it walked into the player
    SideQuests_NoteWildContact();
    SideQuests_OnWildBattleStart();
    EXPECT_EQ(Ninja_GetCount(), 0);
    SideQuests_NoteWildContact(); // a Pokémon sent at it is no touch
    SideQuests_ClearWildContact();
    SideQuests_OnWildBattleStart();
    EXPECT_EQ(Ninja_GetCount(), 0);
    for (u32 i = 0; i < NINJA_GOAL; i++)
    {
        EXPECT_EQ(Ninja_GetState(), NINJA_STATE_ACTIVE);
        SideQuests_NoteWildContact();
        SideQuests_OnWildBattleStart();
        SideQuests_OnWildBattleStart(); // one touch, one battle
        EXPECT_EQ(Ninja_GetCount(), i + 1);
    }
    gObjectEvents[1].active = FALSE;
    EXPECT_EQ(Ninja_GetState(), NINJA_STATE_REWARD);
    Ninja_MarkRewardGiven();
    EXPECT_EQ(Ninja_GetState(), NINJA_STATE_DONE);
}

TEST("Kurt's Balls: one prize for each Ball used, from Kurt's yes on")
{
    static const u16 sBalls[KURT_BALL_COUNT] =
        { ITEM_LOVE_BALL, ITEM_LURE_BALL, ITEM_FRIEND_BALL, ITEM_HEAVY_BALL, ITEM_MOON_BALL, ITEM_FAST_BALL, ITEM_LEVEL_BALL };
    static const u16 sPrizes[KURT_BALL_COUNT][2] =
        { { ITEM_BOTTLE_CAP, 1 }, { ITEM_QUICK_BALL, 5 }, { ITEM_BOTTLE_CAP, 1 }, { ITEM_BOTTLE_CAP, 1 },
          { ITEM_PREMIER_BALL, 5 }, { ITEM_BOTTLE_CAP, 1 }, { ITEM_DREAM_BALL, 5 } };

    EXPECT_EQ(KurtBalls_GetState(), KURT_BALLS_STATE_NOT_READY);
    VarSet(VAR_AZALEA_TOWN_STATE, KURT_AZALEA_STATE_OPEN);
    EXPECT_EQ(KurtBalls_GetState(), KURT_BALLS_STATE_NEW);
    Catch((struct SideQuestCatch){ .species = SPECIES_RATTATA, .ball = ITEM_LOVE_BALL });
    KurtBalls_Accept();
    EXPECT_EQ(KurtBalls_CountDone(), 0);
    Catch((struct SideQuestCatch){ .species = SPECIES_RATTATA, .ball = ITEM_POKE_BALL });
    EXPECT_EQ(KurtBalls_GetState(), KURT_BALLS_STATE_ACTIVE);

    for (u32 i = 0; i < KURT_BALL_COUNT; i++)
    {
        Catch((struct SideQuestCatch){ .species = SPECIES_RATTATA, .ball = sBalls[i] });
        Catch((struct SideQuestCatch){ .species = SPECIES_RATTATA, .ball = sBalls[i] });
        EXPECT_EQ(KurtBalls_CountDone(), i + 1);
        KurtBalls_GetScriptState();
        EXPECT_EQ(gSpecialVar_Result, i == KURT_BALL_COUNT - 1 ? KURT_BALLS_STATE_FINAL : KURT_BALLS_STATE_REWARD);
        EXPECT_EQ(gSpecialVar_0x8005, sPrizes[i][0]);
        EXPECT_EQ(gSpecialVar_0x8006, sPrizes[i][1]);
        KurtBalls_MarkStepGiven();
        KurtBalls_MarkStepGiven(); // a stale step does not skip the next prize
        EXPECT_EQ(KurtBalls_GetStepsGiven(), i + 1);
    }
    EXPECT_EQ(KurtBalls_GetState(), KURT_BALLS_STATE_DONE);
}

TEST("Unown Report: the letters caught, and a prize every 7")
{
    u32 letter = 0;

    EXPECT_EQ(UnownReport_GetState(), UNOWN_REPORT_STATE_NOT_READY);
    FlagSet(FLAG_BADGE01_GET);
    EXPECT_EQ(UnownReport_GetState(), UNOWN_REPORT_STATE_NEW);
    UnownReport_MarkTold();

    EXPECT_EQ(SideQuests_GetUnownLetter(SPECIES_UNOWN, 0), 0); // A
    EXPECT_EQ(SideQuests_GetUnownLetter(SPECIES_UNOWN_B, 0), 1);
    EXPECT_EQ(SideQuests_GetUnownLetter(SPECIES_UNOWN_QUESTION, 0), 27);
    Catch((struct SideQuestCatch){ .species = SPECIES_RATTATA });
    EXPECT_EQ(SideQuests_CountUnownLetters(), 0);

    for (u32 step = 0; step < UNOWN_REPORT_STEP_COUNT; step++)
    {
        EXPECT_EQ(UnownReport_GetGoal(), (step + 1) * 7);
        for (u32 i = 0; i < 7; i++, letter++)
        {
            EXPECT_EQ(UnownReport_GetState(), UNOWN_REPORT_STATE_ACTIVE);
            Catch((struct SideQuestCatch){ .species = letter == 0 ? SPECIES_UNOWN : SPECIES_UNOWN_B + letter - 1 });
            EXPECT(SideQuests_IsUnownLetterCaught(letter));
        }
        UnownReport_GetScriptState();
        EXPECT_EQ(gSpecialVar_Result, step == 3 ? UNOWN_REPORT_STATE_FINAL : UNOWN_REPORT_STATE_REWARD);
        EXPECT_EQ(gSpecialVar_0x8005, step == 3 ? ITEM_GOLD_BOTTLE_CAP : ITEM_BOTTLE_CAP);
        UnownReport_MarkStepGiven();
    }
    EXPECT_EQ(UnownReport_GetState(), UNOWN_REPORT_STATE_DONE);
}

TEST("Unown Report: an old save starts from the Unown in the party and the PC, not from Eggs")
{
    struct Pokemon mon;
    u32 isEgg = TRUE;

    EmptyPartyAndBoxes();
    CreateMonWithIVs(&gPlayerParty[0], SPECIES_UNOWN_B, 5, 0, OTID_STRUCT_PRESET(0), 0);
    CreateMonWithIVs(&gPlayerParty[1], SPECIES_UNOWN_C, 5, 0, OTID_STRUCT_PRESET(0), 0);
    SetMonData(&gPlayerParty[1], MON_DATA_IS_EGG, &isEgg);
    CreateMonWithIVs(&mon, SPECIES_UNOWN_D, 5, 0, OTID_STRUCT_PRESET(0), 0);
    SetBoxMonAt(TOTAL_BOXES_COUNT - 1, IN_BOX_COUNT - 1, &mon.box);
    SideQuests_SeedUnownLetters();
    EXPECT(SideQuests_IsUnownLetterCaught(1));
    EXPECT(!SideQuests_IsUnownLetterCaught(2));
    EXPECT(SideQuests_IsUnownLetterCaught(3));
    EXPECT_EQ(SideQuests_CountUnownLetters(), 2);
}

TEST("Egg Survey: a prize at 1, 3, 5, 7 and 10 Eggs")
{
    static const u8 sGoals[EGG_SURVEY_STEP_COUNT] = { 1, 3, 5, 7, 10 };
    u32 eggs = 0;

    SideQuests_OnEggHatched();
    EXPECT_EQ(EggSurvey_GetState(), EGG_SURVEY_STATE_NEW);
    EggSurvey_Accept();
    EXPECT_EQ(EggSurvey_GetCount(), 0);
    for (u32 step = 0; step < EGG_SURVEY_STEP_COUNT; step++)
    {
        for (; eggs < sGoals[step]; eggs++)
        {
            EXPECT_EQ(EggSurvey_GetState(), EGG_SURVEY_STATE_ACTIVE);
            SideQuests_OnEggHatched();
        }
        EggSurvey_GetScriptState();
        EXPECT_EQ(gSpecialVar_Result, step == 4 ? EGG_SURVEY_STATE_FINAL : EGG_SURVEY_STATE_REWARD);
        EXPECT_EQ(gSpecialVar_0x8005, step == 4 ? ITEM_OVAL_CHARM : ITEM_BOTTLE_CAP);
        EggSurvey_MarkStepGiven();
    }
    SideQuests_OnEggHatched();
    EXPECT_EQ(EggSurvey_GetCount(), 10);
    EXPECT_EQ(EggSurvey_GetState(), EGG_SURVEY_STATE_DONE);
}

TEST("Alpha Hunter: every alpha counts, and a prize at 1, 5, 10 and 30")
{
    static const u16 sPrizes[ALPHA_HUNT_STEP_COUNT][3] = // alphas, item, how many
        { { 1, ITEM_ULTRA_BALL, 10 }, { 5, ITEM_GOLD_BOTTLE_CAP, 1 }, { 10, ITEM_BIG_NUGGET, 2 }, { 30, ITEM_MASTER_BALL, 1 } };
    const struct SideQuestCatch alpha = { .species = SPECIES_RATTATA, .alpha = TRUE };
    u32 count = 1;

    Catch(alpha); // before the camper: it counts
    Catch((struct SideQuestCatch){ .species = SPECIES_RATTATA });
    EXPECT_EQ(AlphaHunt_GetCount(), 1);
    EXPECT_EQ(AlphaHunt_GetState(), ALPHA_HUNT_STATE_NEW);
    AlphaHunt_Meet();
    for (u32 step = 0; step < ALPHA_HUNT_STEP_COUNT; step++)
    {
        EXPECT_EQ(AlphaHunt_GetNextGoal(), sPrizes[step][0]);
        for (; count < sPrizes[step][0]; count++)
        {
            EXPECT_EQ(AlphaHunt_GetState(), ALPHA_HUNT_STATE_ACTIVE);
            Catch(alpha);
        }
        AlphaHunt_GetScriptState();
        EXPECT_EQ(gSpecialVar_Result, step == 3 ? ALPHA_HUNT_STATE_FINAL : ALPHA_HUNT_STATE_REWARD);
        EXPECT_EQ(gSpecialVar_0x8005, sPrizes[step][1]);
        EXPECT_EQ(gSpecialVar_0x8006, sPrizes[step][2]);
        AlphaHunt_MarkStepGiven();
        EXPECT_EQ(AlphaHunt_GetStepsGiven(), step + 1);
    }
    EXPECT_EQ(AlphaHunt_GetState(), ALPHA_HUNT_STATE_DONE);
    for (u32 i = 0; i < 100; i++) // the count must not run into the other bits
        Catch(alpha);
    EXPECT_EQ(AlphaHunt_GetCount(), ALPHA_HUNT_COUNT_MAX);
    EXPECT_EQ(AlphaHunt_GetState(), ALPHA_HUNT_STATE_DONE);
}

TEST("Safari Challenge: each Pokémon counts only in its own area")
{
    static const struct { u16 species, map; } sTargets[SAFARI_TARGET_COUNT] =
    {
        { SPECIES_BELDUM,   MAP_FUCHSIA_CITY_SAFARI_ZONE_BEACH_HNS },
        { SPECIES_CASTFORM, MAP_FUCHSIA_CITY_SAFARI_ZONE_BRUSH_HNS },
        { SPECIES_BAGON,    MAP_FUCHSIA_CITY_SAFARI_ZONE_CAVE_HNS },
        { SPECIES_ABSOL,    MAP_FUCHSIA_CITY_SAFARI_ZONE_MOUNTAIN_HNS },
    };

    EXPECT_EQ(SafariWarden_GetState(), SAFARI_STATE_NOT_READY);
    FlagSet(FLAG_DEFEATED_FUCHSIA_GYM);
    EXPECT_EQ(SafariWarden_GetState(), SAFARI_STATE_NEW);
    SafariWarden_Accept();
    for (u32 i = 0; i < SAFARI_TARGET_COUNT; i++)
    {
        const u32 wrong = sTargets[(i + 1) % SAFARI_TARGET_COUNT].map, right = sTargets[i].map;

        EXPECT_EQ(SafariWarden_GetTargetSpecies(i), sTargets[i].species);
        gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(wrong);
        gSaveBlock1Ptr->location.mapNum = MAP_NUM(wrong);
        Catch((struct SideQuestCatch){ .species = sTargets[i].species });
        EXPECT(!SafariWarden_IsTargetDone(i));
        EXPECT_EQ(SafariWarden_GetState(), SAFARI_STATE_ACTIVE);
        gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(right);
        gSaveBlock1Ptr->location.mapNum = MAP_NUM(right);
        Catch((struct SideQuestCatch){ .species = sTargets[i].species });
        EXPECT(SafariWarden_IsTargetDone(i));
    }
    EXPECT_EQ(SafariWarden_GetState(), SAFARI_STATE_FINAL);
    SafariWarden_MarkPrizeGiven();
    EXPECT_EQ(SafariWarden_GetState(), SAFARI_STATE_DONE);
}

TEST("Johto Pokédex: the prizes at 50, 100, 150, 200, 250 and all")
{
    static const u16 sSteps[JOHTO_DEX_STEP_COUNT][3] = // caught, item, how many
        { { 50, ITEM_ULTRA_BALL, 10 }, { 100, ITEM_BOTTLE_CAP, 1 }, { 150, ITEM_EXP_CANDY_XL, 2 },
          { 200, ITEM_BOTTLE_CAP, 2 }, { 250, ITEM_RARE_CANDY, 3 }, { JOHTO_DEX_COUNT - 1, ITEM_SHINY_CHARM, 1 } };
    u32 caught = 0;

    EXPECT_EQ(JohtoDex_GetState(), JOHTO_DEX_STATE_NOT_READY);
    FlagSet(FLAG_SYS_POKEDEX_GET);
    VarSet(VAR_NEWBARKTOWN_LABSTATE, JOHTO_DEX_LAB_STATE);
    for (u32 step = 0; step < JOHTO_DEX_STEP_COUNT; step++)
    {
        EXPECT_EQ(JohtoDex_GetGoal(), sSteps[step][0]);
        for (; caught < sSteps[step][0]; caught++)
            GetSetPokedexFlag(JohtoToNationalOrder(caught + 1), FLAG_SET_CAUGHT);
        JohtoDex_GetScriptState();
        EXPECT_EQ(gSpecialVar_Result, step == 5 ? JOHTO_DEX_STATE_CHARM : JOHTO_DEX_STATE_REWARD);
        EXPECT_EQ(gSpecialVar_0x8005, sSteps[step][1]);
        EXPECT_EQ(gSpecialVar_0x8006, sSteps[step][2]);
        JohtoDex_MarkStepGiven();
        EXPECT_EQ(JohtoDex_GetState(), step == 5 ? JOHTO_DEX_STATE_DONE : JOHTO_DEX_STATE_ACTIVE);
    }
}

TEST("Type Collector: five species of a type, a dual type counting for both")
{
    static const u16 sWater[] = { SPECIES_SQUIRTLE, SPECIES_PSYDUCK, SPECIES_GOLDEEN, SPECIES_MAGIKARP };
    u8 counts[TYPE_COLLECTOR_TYPE_COUNT];
    u32 water;

    EXPECT_EQ(TypeCollector_GetState(), TYPE_COLLECTOR_STATE_NO_DEX);
    FlagSet(FLAG_SYS_POKEDEX_GET);
    EXPECT_EQ(TypeCollector_GetState(), TYPE_COLLECTOR_STATE_NEW);
    TypeCollector_MarkTold();
    for (water = 0; TypeCollector_GetType(water) != TYPE_WATER; water++)
        ;
    for (u32 i = 0; i < ARRAY_COUNT(sWater); i++)
        SetCaught(sWater[i]);
    gMain.vblankCounter1++; // the counts are kept for the frame
    EXPECT_EQ(TypeCollector_GetState(), TYPE_COLLECTOR_STATE_ACTIVE);
    SetCaught(SPECIES_GYARADOS); // Water and Flying
    gMain.vblankCounter1++;
    TypeCollector_CountCaught(counts);
    EXPECT_EQ(counts[water], 5);
    EXPECT_EQ(counts[2], 1); // Flying
    TypeCollector_GetScriptState();
    EXPECT_EQ(gSpecialVar_Result, TYPE_COLLECTOR_STATE_REWARD);
    EXPECT_EQ(gSpecialVar_0x8004, water);
    EXPECT_EQ(gSpecialVar_0x8005, ITEM_BOTTLE_CAP);
    TypeCollector_MarkTypeGiven();
    EXPECT_EQ(TypeCollector_GetState(), TYPE_COLLECTOR_STATE_ACTIVE);

    for (gSpecialVar_0x8004 = 0; gSpecialVar_0x8004 < TYPE_COLLECTOR_TYPE_COUNT - 1; gSpecialVar_0x8004++)
        TypeCollector_MarkTypeGiven();
    EXPECT_EQ(TypeCollector_GetState(), TYPE_COLLECTOR_STATE_ACTIVE); // the 18th is a flag
    TypeCollector_MarkTypeGiven();
    TypeCollector_GetScriptState();
    EXPECT_EQ(gSpecialVar_Result, TYPE_COLLECTOR_STATE_FINAL);
    EXPECT_EQ(gSpecialVar_0x8005, ITEM_GOLD_BOTTLE_CAP);
    EXPECT_EQ(gSpecialVar_0x8006, 4);
    TypeCollector_MarkDone();
    EXPECT_EQ(TypeCollector_GetState(), TYPE_COLLECTOR_STATE_DONE);
}

#define CENSUS_ROUTE_29 2 // third row of CENSUS_JOHTO_AREAS

TEST("DexNav Census: an area is done with its last species, and AL calls about it")
{
    FlagSet(FLAG_SYS_POKEDEX_GET);
    VarSet(VAR_NEWBARKTOWN_LABSTATE, JOHTO_DEX_LAB_STATE);
    EXPECT_EQ(Census_GetState(CENSUS_JOHTO), CENSUS_STATE_NEW);
    EXPECT_EQ(Census_GetState(CENSUS_KANTO), CENSUS_STATE_NOT_READY); // for a Champion
    Census_SelectRegion();
    Census_Accept();

    SetCaught(SPECIES_HOOTHOOT);
    SetCaught(SPECIES_HOPPIP);
    SetCaught(SPECIES_PIDGEY);
    SetCaught(SPECIES_RATTATA);
    EXPECT(!Census_IsAreaDone(CENSUS_JOHTO, CENSUS_ROUTE_29));
    Catch((struct SideQuestCatch){ .species = SPECIES_RATTATA, .newDexEntry = TRUE });
    EXPECT(!Census_ShouldCall());
    SetCaught(SPECIES_SENTRET); // not the Rock Smash ones: the DexNav does not list them
    EXPECT(Census_IsAreaDone(CENSUS_JOHTO, CENSUS_ROUTE_29));
    Catch((struct SideQuestCatch){ .species = SPECIES_SENTRET });
    EXPECT(!Census_ShouldCall()); // only a new Pokédex entry can finish an area
    Catch((struct SideQuestCatch){ .species = SPECIES_SENTRET, .newDexEntry = TRUE });
    EXPECT(Census_ShouldCall());
    Census_BufferCalledRoutes();
    EXPECT_EQ(gSpecialVar_Result, 1);
    EXPECT_EQ(StringCompare(gStringVar1, COMPOUND_STRING("Route 29")), 0);
    EXPECT(!Census_ShouldCall());
}

// Al's messages: each item once, with as many as there are in a bag that was empty.
static u32 ExpectClaimedItemsTold(void)
{
    u16 told[24];
    u32 count = 0;

    for (SideQuests_NextClaimedItem(); gSpecialVar_Result; SideQuests_NextClaimedItem())
    {
        EXPECT_LT(count, ARRAY_COUNT(told));
        for (u32 i = 0; i < count; i++)
            EXPECT_NE(told[i], gSpecialVar_0x8000);
        EXPECT_EQ(gSpecialVar_0x8001, CountTotalItemQuantityInBag(gSpecialVar_0x8000));
        EXPECT_EQ(gSpecialVar_0x8006, gSpecialVar_0x8000); // the description box
        EXPECT_EQ(gSpecialVar_0x8007, TRUE);
        told[count++] = gSpecialVar_0x8000;
    }
    return count;
}

TEST("DexNav Census: every area can be completed, and collected at once, with a Gold Bottle Cap every sixth")
{
    u32 candies;
    static const u16 sFinals[] = { SPECIES_TOTODILE, SPECIES_PIKACHU_STARTER };

    EmptyPartyAndBoxes();
    FlagSet(FLAG_SYS_POKEDEX_GET);
    FlagSet(FLAG_IS_CHAMPION);
    VarSet(VAR_NEWBARKTOWN_LABSTATE, JOHTO_DEX_LAB_STATE);
    VarSet(VAR_STARTER_MON, 0); // Chikorita: Totodile stays with Elm
    for (u32 dexNum = 1; dexNum <= NATIONAL_DEX_COUNT; dexNum++)
        GetSetPokedexFlag(dexNum, FLAG_SET_CAUGHT);
    for (u32 region = 0; region < CENSUS_REGION_COUNT; region++)
    {
        Census_SelectRegion();
        Census_Accept();
        EXPECT_EQ(Census_GetState(region), CENSUS_STATE_REWARDS);
        for (u32 i = 0; i < Census_GetAreaCount(region); i++)
            EXPECT(Census_IsAreaDone(region, i));
        ClearBag();
        Census_Claim();
        EXPECT_EQ(gSpecialVar_Result, CENSUS_CLAIM_OK);
        EXPECT_EQ(Census_CountCollected(region), Census_GetAreaCount(region));
        // What an area at a time gave: a candy and a cap each, a gold one every six.
        candies = 0;
        for (u32 item = ITEM_EXP_CANDY_XS; item <= ITEM_EXP_CANDY_XL; item++)
            candies += CountTotalItemQuantityInBag(item);
        EXPECT_EQ(candies, Census_GetAreaCount(region));
        EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_BOTTLE_CAP), Census_GetAreaCount(region));
        EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_GOLD_BOTTLE_CAP), Census_GetAreaCount(region) / CENSUS_GOLD_EVERY);
        EXPECT_LE(ExpectClaimedItemsTold(), 7); // five candies, two caps
        Census_Claim();
        EXPECT_EQ(gSpecialVar_Result, CENSUS_CLAIM_NONE);
        EXPECT_EQ(Census_GetState(region), CENSUS_STATE_FINAL);
        Census_GiveFinal();
        EXPECT_EQ(gSpecialVar_Result, MON_GIVEN_TO_PARTY);
        EXPECT_EQ(GetMonData(&gPlayerParty[region], MON_DATA_SPECIES), sFinals[region]);
        EXPECT_EQ(Census_GetState(region), CENSUS_STATE_DONE);
    }
    EXPECT(FlagGet(FLAG_HIDE_TOTODILEBALL));
}

TEST("DexNav Census: with random field items, AL tells what he really gave")
{
    u32 chaos;

    PARAMETRIZE { chaos = FALSE; }
    PARAMETRIZE { chaos = TRUE; }

    FlagSet(FLAG_SYS_POKEDEX_GET);
    FlagSet(FLAG_RECEIVED_FIRST_BALLS);
    VarSet(VAR_NEWBARKTOWN_LABSTATE, JOHTO_DEX_LAB_STATE);
    gSaveBlock3Ptr->challengeSettings.tx_Random_Items = TRUE;
    gSaveBlock3Ptr->challengeSettings.tx_Random_Chaos = chaos;
    for (u32 dexNum = 1; dexNum <= NATIONAL_DEX_COUNT; dexNum++)
        GetSetPokedexFlag(dexNum, FLAG_SET_CAUGHT);
    Census_SelectRegion();
    Census_Accept();
    // Under CHAOS more different items than one claim can tell: it takes several.
    for (u32 i = 0; i < Census_GetAreaCount(CENSUS_JOHTO); i++)
    {
        ClearBag();
        Census_Claim();
        if (gSpecialVar_Result != CENSUS_CLAIM_OK)
            break;
        EXPECT_GT(ExpectClaimedItemsTold(), 0);
    }
    EXPECT_EQ(gSpecialVar_Result, CENSUS_CLAIM_NONE);
    EXPECT_EQ(Census_CountCollected(CENSUS_JOHTO), Census_GetAreaCount(CENSUS_JOHTO));
}

TEST("DexNav Census: no census with the wild randomizer without MAP SEEDED")
{
    FlagSet(FLAG_SYS_POKEDEX_GET);
    VarSet(VAR_NEWBARKTOWN_LABSTATE, JOHTO_DEX_LAB_STATE);
    gSaveBlock3Ptr->challengeSettings.tx_Random_WildPokemon = TRUE;
    gSaveBlock3Ptr->challengeSettings.tx_Random_Chaos = FALSE;
    gSaveBlock3Ptr->challengeSettings.tx_Random_MapBased = FALSE;
    EXPECT_EQ(Census_GetState(CENSUS_JOHTO), CENSUS_STATE_RANDOM);
    gSaveBlock3Ptr->challengeSettings.tx_Random_MapBased = TRUE;
    EXPECT_EQ(Census_GetState(CENSUS_JOHTO), CENSUS_STATE_NEW);
}

TEST("Ace Trainers: a route's last Trainer brings the call and the prize")
{
    FlagSet(FLAG_SYS_POKENAV_GET);
    gSpecialVar_0x800A = ACE_JOHTO;
    SetTrainerFlag(TRAINER_JOEY_HNS);
    AceTrainers_Accept();
    EXPECT_EQ(AceTrainers_GetState(ACE_JOHTO), ACE_STATE_ACTIVE);
    SetTrainerFlag(TRAINER_DON_HNS);
    SideQuests_OnTrainerDefeated(TRAINER_DON_HNS, TRAINER_NONE);
    EXPECT(!AceTrainers_ShouldCall());
    SetTrainerFlag(TRAINER_MIKEY_HNS); // Route 30: Joey, Don, Mikey
    SideQuests_OnTrainerDefeated(TRAINER_MIKEY_HNS, TRAINER_NONE);
    SetTrainerFlag(TRAINER_WADE_HNS); // Route 31: the call waits for both
    SideQuests_OnTrainerDefeated(TRAINER_WADE_HNS, TRAINER_NONE);
    EXPECT(AceTrainers_ShouldCall());
    AceTrainers_BufferCalledRoutes();
    EXPECT_EQ(gSpecialVar_Result, 2);
    EXPECT_EQ(gSpecialVar_0x8004, ACE_JOHTO);
    EXPECT_EQ(StringCompare(gStringVar1, COMPOUND_STRING("Route 30 and Route 31")), 0);
    EXPECT(!AceTrainers_ShouldCall());

    EXPECT_EQ(AceTrainers_GetState(ACE_JOHTO), ACE_STATE_REWARD);
    EXPECT_EQ(AceTrainers_CountPending(ACE_JOHTO), 2);
    ClearBag();
    AceTrainers_Claim();
    EXPECT_EQ(gSpecialVar_Result, ACE_CLAIM_OK);
    EXPECT_EQ(AceTrainers_CountPending(ACE_JOHTO), 0);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_MUSCLE_BAND), 1);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_WIDE_LENS), 1);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_BOTTLE_CAP), 0);
    SideQuests_BufferClaimedItems();
    EXPECT_EQ(StringCompare(gStringVar4, COMPOUND_STRING("Obtained MUSCLE BAND and WIDE LENS!")), 0);
}

// No line wider than the text box, a new page every two.
static void ExpectClaimedMessageFits(void)
{
    u32 breaks = 0, start = 0;

    SideQuests_BufferClaimedItems();
    for (u32 i = 0; ; i++)
    {
        u8 c = gStringVar4[i];

        if (c != CHAR_NEWLINE && c != CHAR_PROMPT_CLEAR && c != EOS)
            continue;
        gStringVar4[i] = EOS;
        EXPECT_LE(GetStringWidth(FONT_NORMAL, &gStringVar4[start], 0), 208);
        if (c == EOS)
            break;
        EXPECT_EQ(c, breaks % 2 == 0 ? CHAR_NEWLINE : CHAR_PROMPT_CLEAR);
        breaks++;
        start = i + 1;
    }
    EXPECT_GT(breaks, 2);
}

static void BeatEveryAceTrainer(void)
{
    for (u32 trainer = 1; trainer <= 660; trainer++)
        SetTrainerFlag(trainer);
}

TEST("Ace Trainers: with no room for all, what does not fit waits, and nothing is given twice")
{
    struct BagPocket *pocket = &gBagPockets[GetItemPocket(ITEM_TERRAIN_EXTENDER)];
    static const u16 sFirst[] = { ITEM_TERRAIN_EXTENDER, ITEM_PUNCHING_GLOVE, ITEM_MUSCLE_BAND, ITEM_WIDE_LENS, ITEM_METRONOME, ITEM_BOTTLE_CAP };
    u32 used = 0;

    ASSUME(GetItemPocket(ITEM_METRONOME) == pocket->id && GetItemPocket(ITEM_BOTTLE_CAP) == pocket->id);
    ClearBag();
    FlagSet(FLAG_SYS_POKENAV_GET);
    gSpecialVar_0x800A = ACE_JOHTO;
    AceTrainers_Accept();
    BeatEveryAceTrainer();
    // Five slots left: four routes, and the fifth's item but not its Bottle Cap.
    for (u32 item = 1; item < ITEMS_COUNT && used < pocket->capacity - 5; item++)
    {
        bool32 isPrize = FALSE;

        for (u32 i = 0; i < ARRAY_COUNT(sFirst); i++)
            isPrize |= sFirst[i] == item;
        if (!isPrize && GetItemPocket(item) == pocket->id && AddBagItem(item, 1))
            used++;
    }
    ASSUME(used == pocket->capacity - 5);
    AceTrainers_Claim();
    EXPECT_EQ(gSpecialVar_Result, ACE_CLAIM_OK);
    EXPECT_EQ(AceTrainers_CountCollected(ACE_JOHTO), 4);
    for (u32 i = 0; i < 4; i++)
        EXPECT_EQ(CountTotalItemQuantityInBag(sFirst[i]), 1);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_METRONOME), 0); // all of a route or nothing
    AceTrainers_Claim();
    EXPECT_EQ(gSpecialVar_Result, ACE_CLAIM_NO_ROOM);
    EXPECT_EQ(AceTrainers_CountCollected(ACE_JOHTO), 4);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_WIDE_LENS), 1);

    ClearBag();
    AceTrainers_Claim();
    EXPECT_EQ(gSpecialVar_Result, ACE_CLAIM_OK);
    EXPECT_EQ(AceTrainers_CountPending(ACE_JOHTO), 0);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_WIDE_LENS), 0);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_METRONOME), 1);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_BOTTLE_CAP), 4);
}

TEST("Ace Trainers: all the routes, the Bottle Caps and the shiny at the end")
{
    static const u8 sCounts[] = { 20, 18 }, sCapEvery[] = { 5, 3 };
    static const u16 sFinals[] = { SPECIES_LARVITAR, SPECIES_DRATINI };

    EmptyPartyAndBoxes();
    FlagSet(FLAG_SYS_POKENAV_GET);
    BeatEveryAceTrainer();
    for (u32 region = 0; region < ACE_REGION_COUNT; region++)
    {
        EXPECT_EQ(AceTrainers_GetState(region), ACE_STATE_NEW);
        gSpecialVar_0x800A = region;
        AceTrainers_Accept();
        EXPECT_EQ(AceTrainers_CountTrainersLeft(region), 0);
        EXPECT_EQ(AceTrainers_GetState(region), ACE_STATE_REWARD);
        ClearBag();
        AceTrainers_Claim();
        EXPECT_EQ(gSpecialVar_Result, ACE_CLAIM_OK);
        EXPECT_EQ(AceTrainers_CountCollected(region), sCounts[region]);
        EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_BOTTLE_CAP), sCounts[region] / sCapEvery[region]);
        ExpectClaimedMessageFits();
        EXPECT_EQ(ExpectClaimedItemsTold(), sCounts[region] + 1); // no two routes give the same
        EXPECT_EQ(AceTrainers_GetState(region), ACE_STATE_FINAL);
        AceTrainers_GiveFinal();
        EXPECT_EQ(GetMonData(&gPlayerParty[region], MON_DATA_SPECIES), sFinals[region]);
        EXPECT(GetMonData(&gPlayerParty[region], MON_DATA_IS_SHINY));
        EXPECT_EQ(AceTrainers_GetState(region), ACE_STATE_DONE);
    }
}

TEST("Hyper Training: the quest, the stat editor and the challenge options")
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;

    cs->tx_Challenges_MaxPartyIVs = 0;
    cs->tx_Challenges_NoEVs = 0;
    CreateMonWithIVs(&gPlayerParty[0], SPECIES_RATTATA, 100, 0, OTID_STRUCT_PRESET(0), 10);
    CreateMonWithIVs(&gPlayerParty[1], SPECIES_RATTATA, 99, 0, OTID_STRUCT_PRESET(0), 10);
    EXPECT_EQ(Hyper_GetState(), HYPER_STATE_NEW);
    Hyper_Accept();
    EXPECT_EQ(Hyper_GetState(), HYPER_STATE_ACTIVE);
    gSpecialVar_0x8004 = 1;
    Hyper_IsLevel100Chosen();
    EXPECT(!gSpecialVar_Result);
    gSpecialVar_0x8004 = 0;
    Hyper_IsLevel100Chosen();
    EXPECT(gSpecialVar_Result);

    cs->tx_Challenges_MaxPartyIVs = 1;
    EXPECT_EQ(Hyper_GetState(), HYPER_STATE_PAY);
    Hyper_MarkPaid();
    EXPECT_EQ(Hyper_GetState(), HYPER_STATE_EDITOR_EV);
    Hyper_PrepareEditor();
    EXPECT_EQ(gSpecialVar_Result, HYPER_EDITOR_OK);
    cs->tx_Challenges_NoEVs = 1; // nothing left to edit
    Hyper_PrepareEditor();
    EXPECT_EQ(gSpecialVar_Result, HYPER_EDITOR_LOCKED);
    Hyper_CanEditAnything();
    EXPECT(!gSpecialVar_Result);
    FlagSet(FLAG_DEFEATED_RED);
    EXPECT(!Hyper_EvsLocked());

    cs->tx_Challenges_MaxPartyIVs = 0;
    EXPECT_EQ(Hyper_GetState(), HYPER_STATE_LATE);
    gSpecialVar_0x8004 = 1;
    Hyper_TryUnlockIvs();
    EXPECT_EQ(Hyper_GetState(), HYPER_STATE_LATE);
    gSpecialVar_0x8004 = 0;
    Hyper_TryUnlockIvs();
    EXPECT_EQ(Hyper_GetState(), HYPER_STATE_EDITOR);
}

TEST("Hyper Training: raises the stats below the top, once")
{
    u32 before;

    CreateMonWithIVs(&gPlayerParty[0], SPECIES_RATTATA, 100, 0, OTID_STRUCT_PRESET(0), 0);
    CalculateMonStats(&gPlayerParty[0]);
    before = GetMonData(&gPlayerParty[0], MON_DATA_SPDEF);
    gSpecialVar_0x8004 = 0;
    Hyper_CanTrainAny();
    EXPECT(gSpecialVar_Result);
    Hyper_TrainAll();
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPDEF), before + 31); // Hardy, Lv. 100: one point each IV
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPDEF_IV), 0);
    Hyper_CanTrainAny();
    EXPECT(!gSpecialVar_Result);
}

TEST("Oak's Starters: one after 3, 5 and 7 of Red's challenges, from OAK")
{
    static const u16 sStarters[OAK_PART_COUNT][3] = // challenges, species, level
        { { 3, SPECIES_BULBASAUR, 5 }, { 5, SPECIES_SQUIRTLE, 10 }, { 7, SPECIES_CHARMANDER, 5 } };
    u32 won = 0;

    EmptyPartyAndBoxes();
    EXPECT_EQ(Oak_GetState(), OAK_STATE_NOT_READY);
    for (u32 part = 0; part < OAK_PART_COUNT; part++)
    {
        struct Pokemon *mon = &gPlayerParty[part];

        for (; won < sStarters[part][0]; won++)
        {
            EXPECT_EQ(Oak_GetState(), part == 0 ? OAK_STATE_NOT_READY : OAK_STATE_WAITING);
            SetTrainerFlag(TRAINER_REDS_PATH_BROCK_HNS + won);
        }
        EXPECT_EQ(Oak_GetPart(), part);
        EXPECT_EQ(Oak_GetState(), part == 0 ? OAK_STATE_NEW : OAK_STATE_READY);
        Oak_MarkStoryTold();
        Oak_GiveStarter();
        EXPECT_EQ(gSpecialVar_Result, MON_GIVEN_TO_PARTY);
        EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), sStarters[part][1]);
        EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), sStarters[part][2]);
        EXPECT_EQ(GetMonData(mon, MON_DATA_OT_ID) & 0xFFFF, OAK_STARTER_ID);
    }
    EXPECT_EQ(Oak_GetState(), OAK_STATE_DONE);
}

TEST("Eevee in the Sun: an Umbreon for a friendly Eevee")
{
    EmptyPartyAndBoxes();
    EXPECT_EQ(Eevee_GetState(), EEVEE_STATE_NOT_READY); // Red's Path first
    Eevee_Accept();
    EXPECT_EQ(Eevee_GetState(), EEVEE_STATE_ACTIVE);
    CreateMonWithIVs(&gPlayerParty[0], SPECIES_ESPEON, 30, 0, OTID_STRUCT_PRESET(0), 0);
    CreateMonWithIVs(&gPlayerParty[1], SPECIES_UMBREON, 30, 0, OTID_STRUCT_PRESET(0), 0);
    CalculatePlayerPartyCount();
    gSpecialVar_0x8004 = 0;
    Eevee_IsUmbreonChosen();
    EXPECT(!gSpecialVar_Result);
    gSpecialVar_0x8004 = 1;
    Eevee_IsUmbreonChosen();
    EXPECT(gSpecialVar_Result);
    Eevee_Give();
    EXPECT_EQ(GetMonData(&gPlayerParty[2], MON_DATA_SPECIES), SPECIES_EEVEE);
    EXPECT_EQ(GetMonData(&gPlayerParty[2], MON_DATA_FRIENDSHIP), EEVEE_GIFT_FRIENDSHIP);
    EXPECT_EQ(Eevee_GetState(), EEVEE_STATE_DONE);
}

TEST("Ace Trainers and DexNav Census: the Match Call flag follows the prizes waiting")
{
    FlagSet(FLAG_SYS_POKENAV_GET);
    gSpecialVar_0x800A = ACE_JOHTO;
    AceTrainers_Accept();
    AceTrainers_RefreshDueFlag(ACE_JOHTO);
    EXPECT(!FlagGet(FLAG_SQ_ACE_DUE));
    SetTrainerFlag(TRAINER_JOEY_HNS);
    SetTrainerFlag(TRAINER_DON_HNS);
    SetTrainerFlag(TRAINER_MIKEY_HNS); // all of Route 30
    AceTrainers_RefreshDueFlag(ACE_JOHTO);
    EXPECT(FlagGet(FLAG_SQ_ACE_DUE));
    AceTrainers_Claim();
    AceTrainers_RefreshDueFlag(ACE_JOHTO);
    EXPECT(!FlagGet(FLAG_SQ_ACE_DUE));

    Census_SelectRegion();
    Census_Accept();
    Census_RefreshDueFlag();
    EXPECT(!FlagGet(FLAG_SQ_CENSUS_DUE));
    for (u32 species = 1; species <= NATIONAL_DEX_COUNT; species++)
        GetSetPokedexFlag(species, FLAG_SET_CAUGHT);
    Census_RefreshDueFlag();
    EXPECT(FlagGet(FLAG_SQ_CENSUS_DUE));
    EXPECT(!FlagGet(FLAG_SQ_CENSUS_ALL_DONE));
}

TEST("Kurt's Balls: the list of the missing ones")
{
    KurtBalls_Accept();
    KurtBalls_BufferMissing();
    EXPECT_EQ(gSpecialVar_Result, 0);
    EXPECT_NE(StringLength(gStringVar1), 0);
    EXPECT_EQ(gStringVar1[StringLength(gStringVar1) - 1], CHAR_PERIOD);
}

TEST("Side quests: the migration of an old save clears every var and flag of theirs")
{
    for (u32 i = 0; i < SIDE_QUEST_FLAGS_COUNT; i++)
        FlagSet(SIDE_QUEST_FLAGS_START + i);
    VarSet(VAR_SQ_THROW_MASTER, 5);
    VarSet(VAR_SQ_DEXNAV_CALL, 5);
    SideQuests_ClearVarsAndFlags();
    for (u32 i = 0; i < SIDE_QUEST_FLAGS_COUNT; i++)
        EXPECT(!FlagGet(SIDE_QUEST_FLAGS_START + i));
    EXPECT_EQ(VarGet(VAR_SQ_THROW_MASTER), 0);
    EXPECT_EQ(VarGet(VAR_SQ_DEXNAV_CALL), 0);

    FlagSet(FLAG_SQ_ACE_ACCEPTED);
    FlagSet(ACE_TRAINER_FLAGS_END);
    VarSet(VAR_SQ_ACE_CALL, 5);
    SideQuests_ClearAceTrainerState();
    EXPECT(!FlagGet(FLAG_SQ_ACE_ACCEPTED));
    EXPECT(!FlagGet(ACE_TRAINER_FLAGS_END));
    EXPECT_EQ(VarGet(VAR_SQ_ACE_CALL), 0);
}
