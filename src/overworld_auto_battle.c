#include "global.h"
#include "overworld_auto_battle.h"
#include "battle_script_commands.h"
#include "battle_util.h"
#include "caps.h"
#include "event_data.h"
#include "pokemon.h"
#include "random.h"

// Hasep: the battle on the map between the following Pokémon and a wild one,
// after Scarlet and Violet's Let's Go mode. This file only works out how it
// ends and what it is worth; nothing here is drawn, and no battle is running
// (no gBattleMons). The numbers D.. and P.. are the decisions of
// docs/plans/overworld-auto-battle.md.

#define AUTO_BATTLE_POWER           40
#define AUTO_BATTLE_POWER_IMMUNE    30  // the type has no effect on the defender
#define AUTO_BATTLE_ROLL_MIN        85
#define AUTO_BATTLE_ROLL_MAX        100
#define AUTO_BATTLE_EXP_DIVISOR     3   // D6: a third of the real battle's

// Power times effectiveness (4.12). A dual-type Pokémon counts as its first
// type only, on both sides (D13). Never 0, or the simulation might not end:
// "no effect" counts half like "not very effective", with a lower power.
static u32 GetTypePower(u32 attackerSpecies, u32 defenderSpecies)
{
    u32 modifier = GetTypeModifier(GetSpeciesType(attackerSpecies, 0), GetSpeciesType(defenderSpecies, 0));

    if (modifier == 0)
        return AUTO_BATTLE_POWER_IMMUNE * UQ_4_12(0.5);
    return AUTO_BATTLE_POWER * modifier;
}

// Scarlet and Violet's formula, with the +2 in the denominator as published:
// (2 * level / 5 + 2) * A * power / (50 * D + 2) * roll * 1.5 * type.
// roll is 85 to 100. Truncated once, at the end: at low levels every step
// counts. ARCEUS FORMULAS only comes in through the stats (D8).
u32 AutoBattle_GetDamage(struct Pokemon *attacker, struct Pokemon *defender, u32 roll)
{
    u32 attack = GetMonData(attacker, MON_DATA_ATK);
    u32 spAttack = GetMonData(attacker, MON_DATA_SPATK);
    u32 defense = GetMonData(defender, MON_DATA_DEF);
    u64 damage;

    if (spAttack > attack)
    {
        attack = spAttack;
        defense = GetMonData(defender, MON_DATA_SPDEF);
    }

    damage = (2 * GetMonData(attacker, MON_DATA_LEVEL) + 10) * attack;  // over 5
    damage *= GetTypePower(GetMonData(attacker, MON_DATA_SPECIES), GetMonData(defender, MON_DATA_SPECIES)); // over 4096
    damage *= roll * 3; // over 100 and over 2
    damage /= (u64)(50 * defense + 2) * 5 * 4096 * 100 * 2;

    return max(1, (u32)damage);
}

// What a fight costs, in percent of the max HP, from the HP left in the
// simulation. 0 left is a defeat.
u32 AutoBattle_GetHpLossPercent(u32 hpLeft, u32 maxHp)
{
    u32 percentLeft = hpLeft * 100;

    if (hpLeft == 0)
        return 50;
    if (percentLeft >= maxHp * 75)
        return 0;
    if (percentLeft >= maxHp * 50)
        return 5;
    if (percentLeft >= maxHp * 25)
        return 10;
    return 25;
}

// P3: with 1 HP it has nothing to lose and stays, unless 1 is all it can have.
bool32 AutoBattle_CanMonFight(struct Pokemon *mon)
{
    u32 hp = GetMonData(mon, MON_DATA_HP);

    return GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE
        && !GetMonData(mon, MON_DATA_IS_EGG)
        && hp != 0
        && (hp > 1 || GetMonData(mon, MON_DATA_MAX_HP) == 1);
}

// A third of what a real battle gives a Pokémon that fought it alone, with
// the same multipliers and limits (Cmd_getexp).
u32 AutoBattle_GetExp(struct Pokemon *mon, u32 foeSpecies, u32 foeLevel)
{
    s32 exp;

    if (FlagGet(FLAG_DISABLE_EXP_GAIN) || GetMonData(mon, MON_DATA_LEVEL) >= MAX_LEVEL)
        return 0;

    exp = max(1, GetDefeatedMonExp(foeSpecies, foeLevel));
    exp = GetSoftLevelCapExpValue(GetMonData(mon, MON_DATA_LEVEL), exp);
    ApplyExperienceMultipliers(&exp, mon, foeLevel);
    if (exp == 0) // EXP MULTIPLIER 0X
        return 0;
    return LimitExpToLevelCap(mon, max(1, exp / AUTO_BATTLE_EXP_DIVISOR));
}

// The whole fight. Both start from full HP (P2), the faster strikes first and
// a tie is a coin toss (P1). Changes neither Pokémon.
void AutoBattle_Decide(struct Pokemon *mon, struct Pokemon *foe, struct AutoBattleOutcome *outcome)
{
    u32 speed = GetMonData(mon, MON_DATA_SPEED);
    u32 foeSpeed = GetMonData(foe, MON_DATA_SPEED);
    u32 maxHp = GetMonData(mon, MON_DATA_MAX_HP);
    u32 foeMaxHp = GetMonData(foe, MON_DATA_MAX_HP);
    u32 hp = maxHp;
    u32 foeHp = foeMaxHp;
    u32 percent;
    bool32 monStrikes;

    outcome->monStruckFirst = (speed != foeSpeed) ? (speed > foeSpeed) : RandomPercentage(RNG_NONE, 50);

    // GetDamage is never 0, so this ends.
    for (monStrikes = outcome->monStruckFirst; hp != 0 && foeHp != 0; monStrikes = !monStrikes)
    {
        u32 roll = RandomUniform(RNG_NONE, AUTO_BATTLE_ROLL_MIN, AUTO_BATTLE_ROLL_MAX);

        if (monStrikes)
            foeHp -= min(foeHp, AutoBattle_GetDamage(mon, foe, roll));
        else
            hp -= min(hp, AutoBattle_GetDamage(foe, mon, roll));
    }

    outcome->won = (foeHp == 0);
    outcome->foeHpLost = (foeMaxHp - foeHp) * 100 / foeMaxHp;

    // A loss is never rounded down to nothing: 5% of 19 HP is 1.
    percent = AutoBattle_GetHpLossPercent(hp, maxHp);
    outcome->hpLost = (percent == 0) ? 0 : max(1, maxHp * percent / 100);

    outcome->exp = 0;
    if (outcome->won)
        outcome->exp = AutoBattle_GetExp(mon, GetMonData(foe, MON_DATA_SPECIES), GetMonData(foe, MON_DATA_LEVEL));
}

// Gives mon the outcome: the HP first, then the Exp. with its levels, as in a
// battle (a new level adds its HP to what is left). No EVs, no evolution, no
// moves (D3, D4, D6). Returns the levels gained.
u32 AutoBattle_Apply(struct Pokemon *mon, const struct AutoBattleOutcome *outcome)
{
    u32 hp = GetMonData(mon, MON_DATA_HP);
    u32 level = GetMonData(mon, MON_DATA_LEVEL);
    u32 levelsGained;

    if (hp == 0)
        return 0;

    if (outcome->hpLost != 0)
    {
        hp = (hp > outcome->hpLost) ? hp - outcome->hpLost : 1;
        SetMonData(mon, MON_DATA_HP, &hp);
    }

    if (outcome->exp == 0)
        return 0;

    u32 exp = GetMonData(mon, MON_DATA_EXP) + outcome->exp;
    SetMonData(mon, MON_DATA_EXP, &exp);
    if (GetLevelFromMonExp(mon) <= level)
        return 0;

    CalculateMonStats(mon); // takes the level from the Exp.
    levelsGained = GetMonData(mon, MON_DATA_LEVEL) - level;
    for (u32 i = 0; i < levelsGained; i++)
        AdjustFriendship(mon, FRIENDSHIP_EVENT_GROW_LEVEL);
    return levelsGained;
}
