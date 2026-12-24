#include "global.h"
#include "battle.h"
#include "caps.h"
#include "event_data.h"
#include "level_scaling.h"
#include "pokemon.h"
#include "random.h"
#include "test/test.h"
#include "constants/opponents.h"

#define ORDINARY_TRAINER 100
#define LEVEL_CAP_OFF    0
#define LEVEL_CAP_NORMAL 1
#define LEVEL_CAP_HARD   2

static void SetJohtoBadges(u32 count)
{
    for (u32 i = 0; i < 8; i++)
    {
        if (i < count)
            FlagSet(FLAG_BADGE01_GET + i);
        else
            FlagClear(FLAG_BADGE01_GET + i);
    }
}

static void SetLevelScaling(bool32 enabled)
{
    gSaveBlock3Ptr->soundAndFieldOptions.levelScaling = enabled;
}

// Averages 39: the level 5 one is too far below to count, the Egg never does.
static void MakeParty(void)
{
    static const u8 sLevels[] = { 41, 40, 40, 39, 5 };
    u32 isEgg = TRUE;

    for (u32 i = 0; i < ARRAY_COUNT(sLevels); i++)
        CreateMonWithIVs(&gPlayerParty[i], SPECIES_WOBBUFFET, sLevels[i], 0, OTID_STRUCT_PRESET(0), 0);
    CreateMonWithIVs(&gPlayerParty[5], SPECIES_TOGEPI, 36, 0, OTID_STRUCT_PRESET(0), 0);
    SetMonData(&gPlayerParty[5], MON_DATA_IS_EGG, &isEgg);
}
#define PARTY_AVERAGE 40 // (41 + 40 + 40 + 39) / 4

TEST("LEVEL CAP: every badge, then the two Champions")
{
    static const u8 sNormal[] = { 11, 16, 21, 25, 31, 36, 38, 45, 56 };
    static const u8 sHard[]   = {  8, 15, 20, 23, 29, 33, 37, 42, 54 };

    for (u32 badges = 0; badges <= 8; badges++)
    {
        SetJohtoBadges(badges);
        gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap = LEVEL_CAP_NORMAL;
        EXPECT_EQ(GetCurrentLevelCap(), sNormal[badges]);
        gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap = LEVEL_CAP_HARD;
        EXPECT_EQ(GetCurrentLevelCap(), sHard[badges]);
        EXPECT_EQ(GetLevelScalingCap(), sHard[badges]);
        // Off: no cap, but level scaling still follows the NORMAL one.
        gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap = LEVEL_CAP_OFF;
        EXPECT_EQ(GetCurrentLevelCap(), MAX_LEVEL);
        EXPECT_EQ(GetLevelScalingCap(), sNormal[badges]);
    }

    gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap = LEVEL_CAP_NORMAL;
    FlagSet(FLAG_BADGE09_GET); // a ninth badge must not read past the table
    EXPECT_EQ(GetCurrentLevelCap(), 56);
    FlagSet(FLAG_IS_CHAMPION);
    EXPECT_EQ(GetCurrentLevelCap(), 70);
    FlagSet(FLAG_IS_KANTO_CHAMPION);
    EXPECT_EQ(GetCurrentLevelCap(), MAX_LEVEL);
}

// Average + 1, minus 0 or 1 that is fixed for each Trainer.
TEST("LEVEL SCALING: a Trainer's ace follows the party's average")
{
    u32 low = 0, high = 0;

    MakeParty();
    SetLevelScaling(TRUE);
    for (u32 trainer = ORDINARY_TRAINER; trainer < ORDINARY_TRAINER + 40; trainer++)
    {
        u32 level = GetTrainerScaledAceLevel(trainer, gEnemyParty, BATTLE_TYPE_TRAINER, 20);

        EXPECT_EQ(level, GetTrainerScaledAceLevel(trainer, gEnemyParty, BATTLE_TYPE_TRAINER, 20));
        if (level == PARTY_AVERAGE)
            low++;
        else if (level == PARTY_AVERAGE + 1)
            high++;
    }
    EXPECT_EQ(low + high, 40);
    EXPECT_GT(low, 0);
    EXPECT_GT(high, 0);
}

TEST("LEVEL SCALING: when a Trainer's levels stay as written")
{
    MakeParty();
    SetLevelScaling(TRUE);
    // Never below the authored level.
    EXPECT_EQ(GetTrainerScaledAceLevel(ORDINARY_TRAINER, gEnemyParty, BATTLE_TYPE_TRAINER, 60), 60);
    // 0 = leave the party alone.
    EXPECT_EQ(GetTrainerScaledAceLevel(TRAINER_RIVAL_CHIKORITA_1_HNS, gEnemyParty, BATTLE_TYPE_TRAINER, 5), 0);
    EXPECT_EQ(GetTrainerScaledAceLevel(TRAINER_LANCE_QUEST_HNS, gEnemyParty, BATTLE_TYPE_TRAINER, 20), 0);
    EXPECT_EQ(GetTrainerScaledAceLevel(ORDINARY_TRAINER, &gPlayerParty[3], BATTLE_TYPE_TRAINER, 20), 0);
    EXPECT_EQ(GetTrainerScaledAceLevel(ORDINARY_TRAINER, gEnemyParty, BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK, 20), 0);
    SetLevelScaling(FALSE);
    EXPECT_EQ(GetTrainerScaledAceLevel(ORDINARY_TRAINER, gEnemyParty, BATTLE_TYPE_TRAINER, 20), 0);
}

TEST("LEVEL SCALING: the rest of the team keeps its distance from the ace, 2 levels at most")
{
    EXPECT_EQ(GetTrainerScaledMonLevel(40, 30, 30), 40);
    EXPECT_EQ(GetTrainerScaledMonLevel(40, 30, 29), 39);
    EXPECT_EQ(GetTrainerScaledMonLevel(40, 30, 20), 38);
    EXPECT_EQ(GetTrainerScaledMonLevel(0, 30, 20), 20); // not scaled
}

TEST("LEVEL SCALING: a Trainer's Pokémon evolve only where there is one way to go")
{
    EXPECT_EQ(EvolveSpeciesForLevel(SPECIES_PIDGEY, 17), SPECIES_PIDGEY);
    EXPECT_EQ(EvolveSpeciesForLevel(SPECIES_PIDGEY, 18), SPECIES_PIDGEOTTO);
    EXPECT_EQ(EvolveSpeciesForLevel(SPECIES_PIDGEY, 40), SPECIES_PIDGEOT);
    EXPECT_EQ(EvolveSpeciesForLevel(SPECIES_SLOWPOKE, 60), SPECIES_SLOWPOKE);
    EXPECT_EQ(EvolveSpeciesForLevel(SPECIES_EEVEE, 60), SPECIES_EEVEE);
    EXPECT_EQ(EvolveSpeciesForLevel(SPECIES_KIRLIA, 60), SPECIES_KIRLIA);
}

TEST("LEVEL SCALING: the prize money bonus grows with the cap")
{
    SetLevelScaling(TRUE);
    EXPECT_EQ(GetTrainerScalingMoneyBonusPercent(), 2); // 11 / 5
    SetJohtoBadges(8);
    EXPECT_EQ(GetTrainerScalingMoneyBonusPercent(), 11); // 56 / 5
    SetLevelScaling(FALSE);
    EXPECT_EQ(GetTrainerScalingMoneyBonusPercent(), 0);
}

// The party's average, or the cap if lower, minus 2 to 4.
TEST("LEVEL SCALING: wild levels")
{
    u32 badges = 0, table = 0, lowest = 0, highest = 0;
    bool32 enabled = TRUE;

    PARAMETRIZE { badges = 8; table = 30; lowest = PARTY_AVERAGE - 4; highest = PARTY_AVERAGE - 2; }
    PARAMETRIZE { badges = 0; table = 3;  lowest = 7;  highest = 9; }   // the cap is 11
    PARAMETRIZE { badges = 8; table = 5;  lowest = 20; highest = 20; }  // 15 above the table at most
    PARAMETRIZE { badges = 8; table = 50; lowest = 50; highest = 50; }  // never below it
    PARAMETRIZE { badges = 8; table = 30; lowest = 30; highest = 30; enabled = FALSE; }

    MakeParty();
    SetJohtoBadges(badges);
    SetLevelScaling(enabled);
    for (u32 i = 0; i < 50; i++)
    {
        u32 level = GetWildScaledLevel(table);
        EXPECT_GE(level, lowest);
        EXPECT_LE(level, highest);
    }
}

TEST("LEVEL SCALING: scripted wild Pokémon rise to the cap, legendary ones do not")
{
    SetLevelScaling(TRUE);
    SetJohtoBadges(8);
    EXPECT_EQ(GetScriptedWildScaledLevel(SPECIES_GYARADOS, 30), 56);
    EXPECT_EQ(GetScriptedWildScaledLevel(SPECIES_GYARADOS, 60), 60);
    EXPECT_EQ(GetScriptedWildScaledLevel(SPECIES_LUGIA, 45), 45);
    FlagSet(FLAG_NO_WILD_CATCHING); // the Dojo's level 1 Pokémon
    EXPECT_EQ(GetScriptedWildScaledLevel(SPECIES_GYARADOS, 30), 30);
    FlagClear(FLAG_NO_WILD_CATCHING);
    SetLevelScaling(FALSE);
    EXPECT_EQ(GetScriptedWildScaledLevel(SPECIES_GYARADOS, 30), 30);
}
