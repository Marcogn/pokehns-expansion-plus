#ifndef GUARD_OVERWORLD_AUTO_BATTLE_H
#define GUARD_OVERWORLD_AUTO_BATTLE_H

#include "pokemon.h"

struct AutoBattleOutcome
{
    u32 exp;            // what the banner says, already within the level cap; 0 on a defeat
    u16 hpLost;         // to take from the real HP, which never goes below 1
    u8 foeHpLost;       // percent of its max HP the wild Pokémon lost in the simulation
    bool8 won;
    bool8 monStruckFirst;
};

bool32 AutoBattle_CanMonFight(struct Pokemon *mon);
u32 AutoBattle_GetDamage(struct Pokemon *attacker, struct Pokemon *defender, u32 roll);
u32 AutoBattle_GetHpLossPercent(u32 hpLeft, u32 maxHp);
u32 AutoBattle_GetExp(struct Pokemon *mon, u32 foeSpecies, u32 foeLevel);
void AutoBattle_Decide(struct Pokemon *mon, struct Pokemon *foe, struct AutoBattleOutcome *outcome);
u32 AutoBattle_Apply(struct Pokemon *mon, const struct AutoBattleOutcome *outcome);

#endif // GUARD_OVERWORLD_AUTO_BATTLE_H
