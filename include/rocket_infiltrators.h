#ifndef GUARD_ROCKET_INFILTRATORS_H
#define GUARD_ROCKET_INFILTRATORS_H

#include "constants/opponents.h"

// Looker's mission in Kanto (docs/plans/rocket-infiltrators.md).
#define ROCKET_INFILTRATOR_COUNT 15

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

#endif // GUARD_ROCKET_INFILTRATORS_H
