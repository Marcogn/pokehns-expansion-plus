#ifndef GUARD_ELITE_FOUR_QUESTS_H
#define GUARD_ELITE_FOUR_QUESTS_H

#include "constants/elite_four_quests.h"
#include "constants/opponents.h"

// The four battles of the old Elite Four (docs/plans/elite-four-quests.md).
// The TcloneR does not work there (plan D7).
static inline bool32 IsEliteFourQuestTrainer(u16 trainerId)
{
#if IS_HNS
    return trainerId >= TRAINER_LORELEI_QUEST_HNS && trainerId <= TRAINER_LANCE_QUEST_HNS;
#else
    return FALSE;
#endif
}

u32 EliteFour_GetState(u32 quest);
void EliteFour_GetScriptState(void);
void EliteFour_UpdateNpc(void);
void EliteFour_GiveEgg(void);

#endif // GUARD_ELITE_FOUR_QUESTS_H
