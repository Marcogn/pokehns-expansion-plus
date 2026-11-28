#ifndef GUARD_CONSTANTS_SIDE_QUESTS_H
#define GUARD_CONSTANTS_SIDE_QUESTS_H

// Side quests (docs/plans/side-quests.md). Shared by C and the event scripts,
// so only #defines here.

// ---- A: Throw Master (Camper, Route 36) ----
//
// VAR_SQ_THROW_MASTER, from bit 0:
//   0-3   catches of a Pokémon that had not noticed the player (0-10)
//   4-6   catches with a Ball thrown from 5 tiles (0-5)
//   7-8   catches of a Pokémon on the water, from the shore or from Surf (0-3)
//   9     accepted: the counts run from here
//   10-12 each task's reward handed over
//   13    the Catching Charm handed over: the quest is done
#define THROW_MASTER_TASK_UNNOTICED 0
#define THROW_MASTER_TASK_FAR       1
#define THROW_MASTER_TASK_WATER     2
#define THROW_MASTER_TASK_COUNT     3
#define THROW_MASTER_CHARM          THROW_MASTER_TASK_COUNT // ThrowMaster_MarkRewardGiven: the final prize

#define THROW_MASTER_UNNOTICED_GOAL 10
#define THROW_MASTER_FAR_GOAL       5
#define THROW_MASTER_WATER_GOAL     3
#define THROW_MASTER_FAR_DISTANCE   5 // tiles, the throw's whole reach

// What the Camper's script does next (ThrowMaster_GetScriptState, VAR_RESULT).
#define THROW_MASTER_STATE_NEW    0 // not accepted yet
#define THROW_MASTER_STATE_ACTIVE 1 // nothing to hand over
#define THROW_MASTER_STATE_REWARD 2 // a task is done: VAR_0x8004 = task, VAR_0x8005 = item
#define THROW_MASTER_STATE_CHARM  3 // every task done: the Catching Charm
#define THROW_MASTER_STATE_DONE   4

#endif // GUARD_CONSTANTS_SIDE_QUESTS_H
