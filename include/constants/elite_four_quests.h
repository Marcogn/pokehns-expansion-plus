#ifndef GUARD_CONSTANTS_ELITE_FOUR_QUESTS_H
#define GUARD_CONSTANTS_ELITE_FOUR_QUESTS_H

// The quests of the old Elite Four (docs/plans/elite-four-quests.md). Shared by
// C and the event scripts. The order is the one of the trainer ids, the flags
// and the quest ids.
#define E4_LORELEI 0
#define E4_AGATHA  1
#define E4_BRUNO   2
#define E4_LANCE   3
#define E4_COUNT   4

// EliteFour_GetState, in the order the quest goes through them.
#define E4_STATE_LOCKED    0 // before the 16th Badge
#define E4_STATE_NEW       1 // somebody has a story to tell
#define E4_STATE_STARTED   2 // told: look for who has the keepsake
#define E4_STATE_ASKED     3 // Agatha only: Mr. Fuji has told about the tag
#define E4_STATE_ITEM      4 // the keepsake is in the Bag, its owner is waiting
#define E4_STATE_DELIVERED 5 // handed over, the battle is still to be won
#define E4_STATE_WON       6 // won, the Egg is still to be given (no room)
#define E4_STATE_DONE      7

#endif // GUARD_CONSTANTS_ELITE_FOUR_QUESTS_H
