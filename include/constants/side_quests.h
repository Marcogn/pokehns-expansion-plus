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

// ---- B: Ninja School (Janine's student, Fuchsia Gym) ----
//
// VAR_SQ_NINJA, from bit 0:
//   0-2 battles started by touching a Pokémon that had not noticed the player (0-5)
//   3   accepted: the count runs from here
//   4   the Focus Sash handed over: the quest is done
#define NINJA_GOAL 5

// What the student's script does next (Ninja_GetScriptState, VAR_RESULT).
#define NINJA_STATE_NEW    0
#define NINJA_STATE_ACTIVE 1
#define NINJA_STATE_REWARD 2 // the count is reached, the Focus Sash is due
#define NINJA_STATE_DONE   3

// ---- C: Eevee in the Sun (old lady, Celadon Mansion) ----
// Flags FLAG_SQ_EEVEE_ACCEPTED / _DONE. The quest starts once Red's Path is complete.
#define EEVEE_STATE_NOT_READY 0 // Red's Path is not complete: she is just the manager
#define EEVEE_STATE_NEW       1
#define EEVEE_STATE_ACTIVE    2
#define EEVEE_STATE_DONE      3

// Friendship of the Eevee she gives. FRIENDSHIP_EVO_THRESHOLD is 220 here and a
// level-up adds 2 from 200 on (sFriendshipEventDeltas), so this is not "one level
// from Espeon": it is what the user asked for (28/11).
#define EEVEE_GIFT_FRIENDSHIP 200

// ---- J: Hyper Training (black belt outside the Saffron Dojo) ----
// Flags FLAG_SQ_HYPER_ACCEPTED / _DONE. Only with PLAYER IVs normal (plan D8).
#define HYPER_STATE_REFUSED 0 // PLAYER IVs is not "normal"
#define HYPER_STATE_NEW     1
#define HYPER_STATE_ACTIVE  2
#define HYPER_STATE_DONE    3

// ---- D: Oak's Starters (Professor Oak, Pallet Town lab) ----
//
// VAR_SQ_OAK_STARTERS, from bit 0:
//   0-2 the part's starter handed over (Bulbasaur, Squirtle, Charmander)
//   3-5 the part's story told (the first one makes the quest visible)
// Part N is offered once N-th threshold of Red's Path challenges are won.
#define OAK_PART_COUNT 3
#define OAK_PART_BULBASAUR  0
#define OAK_PART_SQUIRTLE   1
#define OAK_PART_CHARMANDER 2

// Challenges won that unlock each part (plan D, new_quests.md section 2).
#define OAK_PART_0_CHALLENGES 3
#define OAK_PART_1_CHALLENGES 5
#define OAK_PART_2_CHALLENGES 7

#define OAK_STARTER_ID 15196 // shown as the 5-digit ID in the summary (plan D7)

// Oak_GetScriptState (VAR_RESULT); VAR_0x8004 = the part in question.
#define OAK_STATE_NOT_READY 0 // too few challenges won, nothing told yet
#define OAK_STATE_NEW       1 // first part ready, story never told
#define OAK_STATE_WAITING   2 // quest open, next part not reached yet
#define OAK_STATE_READY     3 // a part is waiting for the player
#define OAK_STATE_DONE      4

#endif // GUARD_CONSTANTS_SIDE_QUESTS_H
