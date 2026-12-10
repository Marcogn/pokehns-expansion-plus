#ifndef GUARD_ROCKET_INFILTRATORS_H
#define GUARD_ROCKET_INFILTRATORS_H

#include "constants/opponents.h"

// Looker's mission in Kanto (docs/plans/rocket-infiltrators.md).
#define ROCKET_INFILTRATOR_COUNT 15
// The report Looker quotes speaks of fifty agents: he catches the rest himself
// (sLookerCaught in rocket_infiltrators.c), and the player's fifteenth is the
// fiftieth, the last one.
#define ROCKET_AGENTS_TOTAL 50

// The fifteen hidden grunts, TRAINER_ROCKET_INFILTRATOR_1_HNS onwards. Their
// Pokemon are not the TcloneR's to clone: Looker takes the grunt away.
static inline bool32 IsRocketInfiltratorTrainer(u16 trainerId)
{
#if IS_HNS
    return trainerId >= TRAINER_ROCKET_INFILTRATOR_1_HNS && trainerId <= TRAINER_ROCKET_INFILTRATOR_15_HNS;
#else
    return FALSE;
#endif
}

#if IS_HNS
STATIC_ASSERT(TRAINER_ROCKET_INFILTRATOR_15_HNS - TRAINER_ROCKET_INFILTRATOR_1_HNS + 1 == ROCKET_INFILTRATOR_COUNT, RocketInfiltratorIdsContiguous);
#endif

// Quest book (src/data/quests.h).
bool32 RocketInfiltrator_IsBeaten(u32 index);
u32 RocketInfiltrator_GetBeaten(void);
bool32 RocketInfiltrator_IsAccepted(void);
bool32 RocketInfiltrator_IsPrizeWaiting(void);
u32 RocketInfiltrator_GetLookerCaught(void);

#endif // GUARD_ROCKET_INFILTRATORS_H
