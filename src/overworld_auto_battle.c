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
// ends and what it is worth (overworld_auto_battle_field.c shows it), and no
// battle is running (no gBattleMons). The numbers D.. and P.. are the decisions of
// docs/plans/overworld-auto-battle.md.

#define AUTO_BATTLE_POWER           40
#define AUTO_BATTLE_POWER_IMMUNE    30  // the type has no effect on the defender
#define AUTO_BATTLE_ROLL_MIN        85
#define AUTO_BATTLE_ROLL_MAX        100
#define AUTO_BATTLE_EXP_DIVISOR     3   // D6: a third of the real battle's

struct AutoBattleHit
{
    u64 numerator;
    u64 denominator;
};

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
// Truncated once, at the end: at low levels every step counts. ARCEUS FORMULAS
// only comes in through the stats (D8).
// This is everything but the roll, worked out once per side and per fight:
// with the randomizer's CHAOS the types change every time they are read.
static struct AutoBattleHit GetHit(struct Pokemon *attacker, struct Pokemon *defender)
{
    u32 attack = GetMonData(attacker, MON_DATA_ATK);
    u32 spAttack = GetMonData(attacker, MON_DATA_SPATK);
    u32 defense = GetMonData(defender, MON_DATA_DEF);
    struct AutoBattleHit hit;

    if (spAttack > attack)
    {
        attack = spAttack;
        defense = GetMonData(defender, MON_DATA_SPDEF);
    }

    hit.numerator = (2 * GetMonData(attacker, MON_DATA_LEVEL) + 10) * attack;  // over 5
    hit.numerator *= GetTypePower(GetMonData(attacker, MON_DATA_SPECIES), GetMonData(defender, MON_DATA_SPECIES)); // over 4096
    hit.numerator *= 3; // over 2
    hit.denominator = (u64)(50 * defense + 2) * 5 * 4096 * 100 * 2; // 100 is the roll's
    return hit;
}

static u32 RollDamage(const struct AutoBattleHit *hit, u32 roll)
{
    u32 damage = hit->numerator * roll / hit->denominator;

    return max(1, damage);
}

// One hit with a given roll, 85 to 100.
u32 AutoBattle_GetDamage(struct Pokemon *attacker, struct Pokemon *defender, u32 roll)
{
    struct AutoBattleHit hit = GetHit(attacker, defender);

    return RollDamage(&hit, roll);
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
// the same split, multipliers and limits (Cmd_getexp). The rest of the party
// gets nothing, Exp. Share or not.
u32 AutoBattle_GetExp(struct Pokemon *mon, u32 foeSpecies, u32 foeLevel)
{
    s32 exp;

    if (FlagGet(FLAG_DISABLE_EXP_GAIN) || GetMonData(mon, MON_DATA_LEVEL) >= MAX_LEVEL)
        return 0;

    exp = GetLoneParticipantExp(mon, GetDefeatedMonExp(foeSpecies, foeLevel));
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
    struct AutoBattleHit hit = GetHit(mon, foe);
    struct AutoBattleHit foeHit = GetHit(foe, mon);
    u32 percent;
    bool32 monStrikes;

    outcome->monStruckFirst = (speed != foeSpeed) ? (speed > foeSpeed) : RandomPercentage(RNG_AUTO_BATTLE_FIRST_STRIKE, 50);

    // RollDamage is never 0, so this ends.
    for (monStrikes = outcome->monStruckFirst; hp != 0 && foeHp != 0; monStrikes = !monStrikes)
    {
        u32 roll = RandomUniform(RNG_AUTO_BATTLE_ROLL, AUTO_BATTLE_ROLL_MIN, AUTO_BATTLE_ROLL_MAX);

        u32 damage = RollDamage(monStrikes ? &hit : &foeHit, roll);

        if (monStrikes)
            foeHp -= min(foeHp, damage);
        else
            hp -= min(hp, damage);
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
    AdjustFriendship(mon, FRIENDSHIP_EVENT_GROW_LEVEL); // once, however many levels, as in Cmd_getexp
    return levelsGained;
}

// P7: the fight is cut short by a real battle, done hops out of total. Each
// has lost its share of what the whole fight would have cost it, at least 1 HP
// if it cost anything, and has at least 1 left. foe is at full HP.
void AutoBattle_ApplyPartial(struct Pokemon *mon, struct Pokemon *foe, const struct AutoBattleOutcome *outcome, u32 done, u32 total)
{
    u32 hp = GetMonData(mon, MON_DATA_HP);
    u32 foeHp = GetMonData(foe, MON_DATA_HP);
    u32 lost = DIV_ROUND_UP(outcome->hpLost * done, total);
    u32 foeLost = DIV_ROUND_UP(GetMonData(foe, MON_DATA_MAX_HP) * outcome->foeHpLost * done, 100 * total);

    if (hp != 0 && lost != 0)
    {
        hp = (hp > lost) ? hp - lost : 1;
        SetMonData(mon, MON_DATA_HP, &hp);
    }
    if (foeLost != 0)
    {
        foeHp = (foeHp > foeLost) ? foeHp - foeLost : 1;
        SetMonData(foe, MON_DATA_HP, &foeHp);
    }
}

// The first move of the learnset reached between oldLevel and the level the
// Pokémon has now and not known: the banner names it, the relearner teaches
// it (D4). MOVE_NONE if none. Level 0 entries are the evolution moves.
enum Move AutoBattle_GetNewMove(struct Pokemon *mon, u32 oldLevel)
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(GetMonData(mon, MON_DATA_SPECIES));
    u32 level = GetMonData(mon, MON_DATA_LEVEL);

    for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        u32 j;

        if (learnset[i].level <= oldLevel || learnset[i].level > level)
            continue;
        for (j = 0; j < MAX_MON_MOVES; j++)
        {
            if (GetMonData(mon, MON_DATA_MOVE1 + j) == learnset[i].move)
                break;
        }
        if (j == MAX_MON_MOVES)
            return learnset[i].move;
    }
    return MOVE_NONE;
}
