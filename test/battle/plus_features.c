#include "global.h"
#include "event_data.h"
#include "item.h"
#include "overworld_catch.h"
#include "wild_encounter_ow.h"
#include "test/battle.h"

// Only Balls thrown on the map use the formula of Arceus (FAQ, plan of ARCEUS
// FORMULAS): the option must not touch a battle.
WILD_BATTLE_TEST("ARCEUS FORMULAS catch: a Ball thrown in battle keeps the usual formula", u32 odds)
{
    bool32 arceus = FALSE;
    PARAMETRIZE { arceus = FALSE; }
    PARAMETRIZE { arceus = TRUE; }

    GIVEN {
        gSaveBlock3Ptr->extraOptions.arceusFormulas = arceus;
        PLAYER(SPECIES_WOBBUFFET) { Level(35); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(35); }
    } WHEN {
        TURN { USE_ITEM(player, ITEM_POKE_BALL); }
    } SCENE {
        CATCHING_CHANCE(&results[i].odds);
    } FINALLY {
        EXPECT_EQ(results[0].odds, results[1].odds);
    }
}

// The chance itself: a throw is critical when the roll, 0 to 99, is below it.
WILD_BATTLE_TEST("Critical captures: 1% of the throws, 10% with the Catching Charm, none on a hopeless one")
{
    u32 roll = 0, odds = 100;
    bool32 charm = FALSE, critical = FALSE;
    PARAMETRIZE { roll = 0; critical = TRUE; }
    PARAMETRIZE { roll = 1; }
    PARAMETRIZE { roll = 9; charm = TRUE; critical = TRUE; }
    PARAMETRIZE { roll = 10; charm = TRUE; }
    PARAMETRIZE { roll = 0; charm = TRUE; odds = 0; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, WITH_RNG(RNG_BALLTHROW_CRITICAL, roll)); }
    } THEN {
        // WITH_RNG answers during its battler's action only: back to it.
        gCurrentTurnActionNumber = 0;
        gBattleResults.battleTurnCounter = 0;
        gBattlerByTurnOrder[0] = B_BATTLER_0;
        if (charm)
            AddBagItem(ITEM_CATCHING_CHARM, 1);
        else
            RemoveBagItem(ITEM_CATCHING_CHARM, 1);
        EXPECT_EQ(CriticalCapture(odds), critical);
    }
}

SINGLE_BATTLE_TEST("FAST WEATHER: only the reminder of each turn goes, not the end of the weather")
{
    bool32 fast = FALSE;
    PARAMETRIZE { fast = FALSE; }
    PARAMETRIZE { fast = TRUE; }

    GIVEN {
        gSaveBlock3Ptr->extraOptions.fastWeather = fast;
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_RAIN_DANCE); }
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        MESSAGE("It started to rain!");
        if (fast)
            NOT MESSAGE("Rain continues to fall.");
        else
            MESSAGE("Rain continues to fall.");
        MESSAGE("The rain stopped.");
    }
}

WILD_BATTLE_TEST("Alphas: their battle starts with every stat but accuracy and evasion raised")
{
    GIVEN {
        QueueAlphaStatBoost();
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } THEN {
        for (enum Stat stat = STAT_ATK; stat <= STAT_SPDEF; stat++)
        {
            EXPECT_EQ(opponent->statStages[stat], DEFAULT_STAT_STAGE + 1);
            EXPECT_EQ(player->statStages[stat], DEFAULT_STAT_STAGE);
        }
        EXPECT_EQ(opponent->statStages[STAT_ACC], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponent->statStages[STAT_EVASION], DEFAULT_STAT_STAGE);
    }
}

// EXP MULTIPLIER of the challenge menu.
WILD_BATTLE_TEST("EXP MULTIPLIER: half as much again, double, none", s32 exp)
{
    u32 multiplier = 0;
    PARAMETRIZE { multiplier = OPTIONS_EXP_MULTIPLIER_1X; }
    PARAMETRIZE { multiplier = OPTIONS_EXP_MULTIPLIER_1_5X; }
    PARAMETRIZE { multiplier = OPTIONS_EXP_MULTIPLIER_2X; }
    PARAMETRIZE { multiplier = OPTIONS_EXP_MULTIPLIER_0X; }

    GIVEN {
        gSaveBlock3Ptr->challengeSettings.tx_Challenges_ExpMultiplier = multiplier;
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("The wild Caterpie fainted!");
    } THEN {
        results[i].exp = GetMonData(&gPlayerParty[0], MON_DATA_EXP) - gExperienceTables[gSpeciesInfo[SPECIES_WOBBUFFET].growthRate][20];
    } FINALLY {
        EXPECT_GT(results[0].exp, 0);
        EXPECT_EQ(results[1].exp, results[0].exp * 3 / 2);
        EXPECT_EQ(results[2].exp, results[0].exp * 2);
        EXPECT_EQ(results[3].exp, 0);
    }
}
