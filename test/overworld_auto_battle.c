#include "global.h"
#include "event_data.h"
#include "item.h"
#include "overworld_auto_battle.h"
#include "pokemon.h"
#include "test/test.h"
#include "constants/flags.h"

static void SetStats(struct Pokemon *mon, u32 hp, u32 attack, u32 defense, u32 speed, u32 spAttack, u32 spDefense)
{
    SetMonData(mon, MON_DATA_MAX_HP, &hp);
    SetMonData(mon, MON_DATA_HP, &hp);
    SetMonData(mon, MON_DATA_ATK, &attack);
    SetMonData(mon, MON_DATA_DEF, &defense);
    SetMonData(mon, MON_DATA_SPEED, &speed);
    SetMonData(mon, MON_DATA_SPATK, &spAttack);
    SetMonData(mon, MON_DATA_SPDEF, &spDefense);
}

static void CreatePlayerMon(struct Pokemon *mon, u32 species, u32 level)
{
    CreateMon(mon, species, level, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(mon);
}

TEST("Auto battle damage: formula, roll and types")
{
    // Level 10, A 20, D 20, roll 100: 6 * 20 * 40 / 1002 * 1.5 = 7.19 before the type
    struct Pokemon attacker, defender;
    u32 attackerSpecies = 0, defenderSpecies = 0, roll = 100, damage = 0;

    PARAMETRIZE { attackerSpecies = SPECIES_RATTATA;   defenderSpecies = SPECIES_RATTATA;    damage = 7; }
    PARAMETRIZE { attackerSpecies = SPECIES_RATTATA;   defenderSpecies = SPECIES_RATTATA;    damage = 6; roll = 85; }
    PARAMETRIZE { attackerSpecies = SPECIES_SQUIRTLE;  defenderSpecies = SPECIES_CHARMANDER; damage = 14; } // x2
    PARAMETRIZE { attackerSpecies = SPECIES_SQUIRTLE;  defenderSpecies = SPECIES_ODDISH;     damage = 3; }  // x0.5
    PARAMETRIZE { attackerSpecies = SPECIES_RATTATA;   defenderSpecies = SPECIES_DUSKULL;    damage = 2; }  // no effect: power 30, x0.5
    PARAMETRIZE { attackerSpecies = SPECIES_SQUIRTLE;  defenderSpecies = SPECIES_GEODUDE;    damage = 14; } // Rock only: x2, not x4
    PARAMETRIZE { attackerSpecies = SPECIES_GEODUDE;   defenderSpecies = SPECIES_PIKACHU;    damage = 7; }  // Rock, not Ground

    CreatePlayerMon(&attacker, attackerSpecies, 10);
    CreatePlayerMon(&defender, defenderSpecies, 10);
    SetStats(&attacker, 30, 20, 20, 20, 20, 20);
    SetStats(&defender, 30, 20, 20, 20, 20, 20);
    EXPECT_EQ(AutoBattle_GetDamage(&attacker, &defender, roll), damage);
}

TEST("Auto battle damage uses the higher attack against its own defense, and is never 0")
{
    struct Pokemon attacker, defender;

    CreatePlayerMon(&attacker, SPECIES_RATTATA, 10);
    CreatePlayerMon(&defender, SPECIES_RATTATA, 10);
    SetStats(&attacker, 30, 20, 1, 1, 10, 1);
    SetStats(&defender, 30, 1, 20, 1, 1, 200);
    EXPECT_EQ(AutoBattle_GetDamage(&attacker, &defender, 100), 7);
    SetStats(&attacker, 30, 10, 1, 1, 20, 1);
    SetStats(&defender, 30, 1, 200, 1, 1, 20);
    EXPECT_EQ(AutoBattle_GetDamage(&attacker, &defender, 100), 7);
    SetStats(&defender, 30, 1, 900, 1, 1, 900);
    EXPECT_EQ(AutoBattle_GetDamage(&attacker, &defender, 85), 1);
}

TEST("Auto battle HP loss bands")
{
    EXPECT_EQ(AutoBattle_GetHpLossPercent(200, 200), 0);
    EXPECT_EQ(AutoBattle_GetHpLossPercent(150, 200), 0);
    EXPECT_EQ(AutoBattle_GetHpLossPercent(149, 200), 5);
    EXPECT_EQ(AutoBattle_GetHpLossPercent(100, 200), 5);
    EXPECT_EQ(AutoBattle_GetHpLossPercent(99, 200), 10);
    EXPECT_EQ(AutoBattle_GetHpLossPercent(50, 200), 10);
    EXPECT_EQ(AutoBattle_GetHpLossPercent(49, 200), 25);
    EXPECT_EQ(AutoBattle_GetHpLossPercent(1, 200), 25);
    EXPECT_EQ(AutoBattle_GetHpLossPercent(0, 200), 50);
}

TEST("Auto battle: a stronger Pokemon wins unhurt, a weaker one loses half its HP and no Exp. comes")
{
    struct Pokemon strong, weak;
    struct AutoBattleOutcome outcome;

    CreatePlayerMon(&strong, SPECIES_TYPHLOSION, 60);
    CreatePlayerMon(&weak, SPECIES_SENTRET, 3);

    AutoBattle_Decide(&strong, &weak, &outcome);
    EXPECT(outcome.won);
    EXPECT(outcome.monStruckFirst);
    EXPECT_EQ(outcome.hpLost, 0);
    EXPECT_EQ(outcome.foeHpLost, 100);
    EXPECT_EQ(outcome.exp, AutoBattle_GetExp(&strong, SPECIES_SENTRET, 3));
    EXPECT_GT(outcome.exp, 0);

    AutoBattle_Decide(&weak, &strong, &outcome);
    EXPECT(!outcome.won);
    EXPECT(!outcome.monStruckFirst);
    EXPECT_EQ(outcome.hpLost, GetMonData(&weak, MON_DATA_MAX_HP) / 2);
    EXPECT_EQ(outcome.exp, 0);
}

TEST("Auto battle: both sides start from full HP")
{
    struct Pokemon mon, foe;
    struct AutoBattleOutcome outcome;
    u32 hp = 2;

    CreatePlayerMon(&mon, SPECIES_RATTATA, 10);
    CreatePlayerMon(&foe, SPECIES_RATTATA, 10);
    // The roll defaults to 100 in the tests: hits of 7, so two hits given and,
    // the foe being faster, two taken: 16 HP left of 30
    SetStats(&mon, 30, 20, 20, 10, 20, 20);
    SetStats(&foe, 12, 20, 20, 20, 20, 20);
    SetMonData(&mon, MON_DATA_HP, &hp);
    AutoBattle_Decide(&mon, &foe, &outcome);
    EXPECT(outcome.won);
    EXPECT(!outcome.monStruckFirst);
    EXPECT_EQ(outcome.hpLost, 1);           // 5% of 30
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP), 2);
}

TEST("Auto battle never takes the last HP")
{
    struct Pokemon mon;
    struct AutoBattleOutcome outcome = {.hpLost = 15};
    u32 hp = 0, left = 0;

    PARAMETRIZE { hp = 30; left = 15; }
    PARAMETRIZE { hp = 16; left = 1; }
    PARAMETRIZE { hp = 15; left = 1; }
    PARAMETRIZE { hp = 1; left = 1; }

    CreatePlayerMon(&mon, SPECIES_RATTATA, 10);
    SetStats(&mon, 30, 20, 20, 20, 20, 20);
    SetMonData(&mon, MON_DATA_HP, &hp);
    EXPECT_EQ(AutoBattle_Apply(&mon, &outcome), 0);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP), left);
}

TEST("Auto battle: who can be sent")
{
    struct Pokemon mon;
    u32 value;

    ZeroMonData(&mon);
    EXPECT(!AutoBattle_CanMonFight(&mon));
    CreatePlayerMon(&mon, SPECIES_RATTATA, 10);
    EXPECT(AutoBattle_CanMonFight(&mon));
    value = 1;
    SetMonData(&mon, MON_DATA_HP, &value);
    EXPECT(!AutoBattle_CanMonFight(&mon));
    value = 0;
    SetMonData(&mon, MON_DATA_HP, &value);
    EXPECT(!AutoBattle_CanMonFight(&mon));
    CreatePlayerMon(&mon, SPECIES_SHEDINJA, 30);
    EXPECT(AutoBattle_CanMonFight(&mon));
    value = TRUE;
    CreatePlayerMon(&mon, SPECIES_RATTATA, 10);
    SetMonData(&mon, MON_DATA_IS_EGG, &value);
    EXPECT(!AutoBattle_CanMonFight(&mon));
}

TEST("Auto battle Exp. is a third of the battle's, with its multipliers")
{
    struct Pokemon mon;
    u32 full = gSpeciesInfo[SPECIES_SENTRET].expYield * 20 / 7;
    u32 item = ITEM_LUCKY_EGG;
    u32 multiplier = 0, expected = 0;

    PARAMETRIZE { multiplier = OPTIONS_EXP_MULTIPLIER_1X;   expected = full * 3 / 2 / 3; }
    PARAMETRIZE { multiplier = OPTIONS_EXP_MULTIPLIER_1_5X; expected = (full * 3 / 2) * 3 / 2 / 3; }
    PARAMETRIZE { multiplier = OPTIONS_EXP_MULTIPLIER_2X;   expected = (full * 3 / 2) * 2 / 3; }
    PARAMETRIZE { multiplier = OPTIONS_EXP_MULTIPLIER_0X;   expected = 0; }

    CreatePlayerMon(&mon, SPECIES_RATTATA, 20);
    SetMonData(&mon, MON_DATA_HELD_ITEM, &item);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_ExpMultiplier = multiplier;
    EXPECT_EQ(AutoBattle_GetExp(&mon, SPECIES_SENTRET, 20), expected);
}

TEST("Auto battle gives no Exp. with the gain off, at level 100, or at the level cap")
{
    struct Pokemon mon;

    CreatePlayerMon(&mon, SPECIES_RATTATA, 100);
    EXPECT_EQ(AutoBattle_GetExp(&mon, SPECIES_SENTRET, 50), 0);

    CreatePlayerMon(&mon, SPECIES_RATTATA, 11);
    EXPECT_GT(AutoBattle_GetExp(&mon, SPECIES_SENTRET, 50), 0);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap = 1; // 11 with no badges
    EXPECT_EQ(AutoBattle_GetExp(&mon, SPECIES_SENTRET, 50), 0);
    CreatePlayerMon(&mon, SPECIES_RATTATA, 20); // above it
    EXPECT_EQ(AutoBattle_GetExp(&mon, SPECIES_SENTRET, 50), 0);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap = 0;

    FlagSet(FLAG_DISABLE_EXP_GAIN);
    EXPECT_EQ(AutoBattle_GetExp(&mon, SPECIES_SENTRET, 50), 0);
    FlagClear(FLAG_DISABLE_EXP_GAIN);
}

TEST("Auto battle Exp. stops at the level cap and at level 100")
{
    struct Pokemon mon;
    struct AutoBattleOutcome outcome = {0};
    u32 level = 0, cap = 0, limit = 0;

    PARAMETRIZE { level = 10; cap = 1; limit = 11; }
    PARAMETRIZE { level = 99; cap = 0; limit = 100; }

    CreatePlayerMon(&mon, SPECIES_RATTATA, level);
    u32 exp = gExperienceTables[gSpeciesInfo[SPECIES_RATTATA].growthRate][limit] - 1;
    SetMonData(&mon, MON_DATA_EXP, &exp);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap = cap;
    outcome.exp = AutoBattle_GetExp(&mon, SPECIES_BLISSEY, 100);
    EXPECT_EQ(outcome.exp, 1);
    EXPECT_EQ(AutoBattle_Apply(&mon, &outcome), 1);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), limit);
    EXPECT_EQ(AutoBattle_GetExp(&mon, SPECIES_BLISSEY, 100), 0);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap = 0;
}

TEST("Auto battle: several levels at once recompute the stats and keep the damage taken")
{
    struct Pokemon mon, reference;
    struct AutoBattleOutcome outcome = {.hpLost = 4};
    u32 maxHp, friendship;

    CreatePlayerMon(&mon, SPECIES_RATTATA, 5);
    friendship = GetMonData(&mon, MON_DATA_FRIENDSHIP);
    CreatePlayerMon(&reference, SPECIES_RATTATA, 8);
    outcome.exp = GetMonData(&reference, MON_DATA_EXP) - GetMonData(&mon, MON_DATA_EXP);
    EXPECT_EQ(AutoBattle_Apply(&mon, &outcome), 3);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), 8);
    maxHp = GetMonData(&reference, MON_DATA_MAX_HP);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_MAX_HP), maxHp);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP), maxHp - 4);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ATK), GetMonData(&reference, MON_DATA_ATK));
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPEED), GetMonData(&reference, MON_DATA_SPEED));
    EXPECT_EQ(GetMonEVCount(&mon), 0);
    // Once for all three levels, as in a battle: 5, and 1 more on the map it was met
    EXPECT_GT(GetMonData(&mon, MON_DATA_FRIENDSHIP), friendship);
    EXPECT_LE(GetMonData(&mon, MON_DATA_FRIENDSHIP), friendship + 6);
}

TEST("Auto battle ends well when the randomizer changes the types at every read")
{
    struct Pokemon mon, foe;
    struct AutoBattleOutcome outcome;

    // Rock has many weaknesses and resistances: hits of 3, 7 or 14 on 10 HP,
    // so a hit read twice takes the HP below 0
    CreatePlayerMon(&mon, SPECIES_GEODUDE, 10);
    CreatePlayerMon(&foe, SPECIES_GEODUDE, 10);
    SetStats(&mon, 10, 20, 20, 20, 20, 20);
    SetStats(&foe, 10, 20, 20, 20, 20, 20);
    gSaveBlock3Ptr->challengeSettings.tx_Random_Chaos = 1;
    gSaveBlock3Ptr->challengeSettings.tx_Random_TypeEffectiveness = 1;
    for (u32 i = 0; i < 100; i++)
    {
        AutoBattle_Decide(&mon, &foe, &outcome);
        EXPECT(outcome.won ? outcome.foeHpLost == 100 : outcome.foeHpLost < 100);
        EXPECT(outcome.hpLost <= 5);
    }
    gSaveBlock3Ptr->challengeSettings.tx_Random_Chaos = 0;
    gSaveBlock3Ptr->challengeSettings.tx_Random_TypeEffectiveness = 0;
}

TEST("Auto battle Exp. follows the Exp. Share of a real battle")
{
    // Measured in real battles: Typhlosion against a level 20 Chansey, 1128 alone
    u32 partySize = 1, flag = FALSE, holders = 0, expected = 0;
    u32 item = ITEM_EXP_SHARE_SMALL;

    PARAMETRIZE { partySize = 1; flag = FALSE; holders = 0; expected = 1128; }
    PARAMETRIZE { partySize = 1; flag = TRUE;  holders = 0; expected = 1128; }
    PARAMETRIZE { partySize = 2; flag = TRUE;  holders = 0; expected = 752; }
    PARAMETRIZE { partySize = 3; flag = TRUE;  holders = 0; expected = 752; }
    PARAMETRIZE { partySize = 2; flag = FALSE; holders = 2; expected = 564; }
    PARAMETRIZE { partySize = 2; flag = FALSE; holders = 1; expected = 1128; }
    PARAMETRIZE { partySize = 2; flag = FALSE; holders = 3; expected = 846; }

    ZeroPlayerPartyMons();
    for (u32 i = 0; i < partySize; i++)
    {
        CreatePlayerMon(&gPlayerParty[i], SPECIES_TYPHLOSION, 60);
        if (holders & (1 << i))
            SetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM, &item);
    }
    if (flag)
        FlagSet(I_EXP_SHARE_FLAG);
    EXPECT_EQ(AutoBattle_GetExp(&gPlayerParty[0], SPECIES_CHANSEY, 20), expected / 3);
    FlagClear(I_EXP_SHARE_FLAG);
    ZeroPlayerPartyMons();
}

TEST("Auto battle: the bands come from the hits taken")
{
    struct Pokemon mon, foe;
    struct AutoBattleOutcome outcome;
    u32 foeHp = 0, hpLost = 0, foeHpLost = 100;

    // Hits of 7 on both sides, the foe strikes first
    PARAMETRIZE { foeHp = 7;  hpLost = 0; }                   // one taken: 33 of 40 left
    PARAMETRIZE { foeHp = 14; hpLost = 2; }                   // two: 26
    PARAMETRIZE { foeHp = 21; hpLost = 4; }                   // three: 19
    PARAMETRIZE { foeHp = 35; hpLost = 10; }                  // five: 5
    PARAMETRIZE { foeHp = 70; hpLost = 20; foeHpLost = 50; }  // six are too many

    CreatePlayerMon(&mon, SPECIES_RATTATA, 10);
    CreatePlayerMon(&foe, SPECIES_RATTATA, 10);
    SetStats(&mon, 40, 20, 20, 10, 20, 20);
    SetStats(&foe, foeHp, 20, 20, 20, 20, 20);
    AutoBattle_Decide(&mon, &foe, &outcome);
    EXPECT_EQ(outcome.won, foeHpLost == 100);
    EXPECT_EQ(outcome.foeHpLost, foeHpLost);
    EXPECT_EQ(outcome.hpLost, hpLost);
}

TEST("Auto battle: the move to relearn is the first one reached and not known")
{
    struct Pokemon mon;
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(SPECIES_RATTATA);
    u32 i = 0, level, move = MOVE_NONE;

    while (learnset[i].level <= 1)
        i++;
    level = learnset[i].level;

    CreatePlayerMon(&mon, SPECIES_RATTATA, level);
    for (u32 j = 0; j < MAX_MON_MOVES; j++)
        SetMonData(&mon, MON_DATA_MOVE1 + j, &move);
    EXPECT_EQ(AutoBattle_GetNewMove(&mon, level - 1), learnset[i].move);
    // Reached before this time.
    EXPECT_EQ(AutoBattle_GetNewMove(&mon, level), MOVE_NONE);
    move = learnset[i].move;
    SetMonData(&mon, MON_DATA_MOVE1, &move);
    if (learnset[i + 1].level != level)
        EXPECT_EQ(AutoBattle_GetNewMove(&mon, level - 1), MOVE_NONE);
}

TEST("Auto battle: cut short, each has lost its share of the HP")
{
    struct Pokemon mon, foe;
    struct AutoBattleOutcome outcome = {0};
    u32 hp = 0, hpLost = 0, foeHpLost = 0, hops = 0, left = 0, foeLeft = 0;

    PARAMETRIZE { hp = 40; hpLost = 20; foeHpLost = 60;  hops = 0; left = 40; foeLeft = 50; }
    PARAMETRIZE { hp = 40; hpLost = 20; foeHpLost = 60;  hops = 2; left = 30; foeLeft = 35; }
    PARAMETRIZE { hp = 40; hpLost = 20; foeHpLost = 60;  hops = 4; left = 20; foeLeft = 20; }
    PARAMETRIZE { hp = 40; hpLost = 1;  foeHpLost = 100; hops = 1; left = 39; foeLeft = 37; } // never rounded down to nothing
    PARAMETRIZE { hp = 5;  hpLost = 20; foeHpLost = 100; hops = 4; left = 1;  foeLeft = 1; }
    PARAMETRIZE { hp = 40; hpLost = 0;  foeHpLost = 100; hops = 4; left = 40; foeLeft = 1; }

    CreatePlayerMon(&mon, SPECIES_RATTATA, 10);
    CreatePlayerMon(&foe, SPECIES_RATTATA, 10);
    SetStats(&mon, 40, 20, 20, 10, 20, 20);
    SetStats(&foe, 50, 20, 20, 20, 20, 20);
    SetMonData(&mon, MON_DATA_HP, &hp);
    outcome.hpLost = hpLost;
    outcome.foeHpLost = foeHpLost;
    AutoBattle_ApplyPartial(&mon, &foe, &outcome, hops, 4);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP), left);
    EXPECT_EQ(GetMonData(&foe, MON_DATA_HP), foeLeft);
}
