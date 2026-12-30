#ifndef GUARD_CONSTANTS_QUESTS_H
#define GUARD_CONSTANTS_QUESTS_H

// Quest book (docs/plans/quest-log.md). Shared by C and the event scripts, so
// only #defines here.

// Quest ids. They index the saved favourite and seen bits, so a new quest is
// appended, never inserted: inserting one moves every later quest's bits onto
// the wrong quest in existing saves.
//
// QUEST_BOOK_TEST_QUESTS adds two throwaway quests (src/data/quests.h) that
// exercise every path of the screen: a var quest with sprites of the three
// kinds, and a function quest with function subquests. Off in every build
// that ships; build with -DQUEST_BOOK_TEST_QUESTS=1 to look at the screen
// before the real quests exist.
#ifndef QUEST_BOOK_TEST_QUESTS
#define QUEST_BOOK_TEST_QUESTS 0
#endif

#define QUEST_JOHTO_BADGES 0 // hidden: The Journey has the Gyms (story-quests.md, D6)
#define QUEST_KANTO_BADGES 1 // hidden, as above
#define QUEST_TCLONER      2
#define QUEST_REDS_PATH    3
#define QUEST_THROW_MASTER 4 // side quest A (docs/plans/side-quests.md)
#define QUEST_NINJA        5 // side quest B
#define QUEST_EEVEE        6 // side quest C
#define QUEST_HYPER        7 // side quest J
#define QUEST_OAK_STARTERS 8 // side quest D
#define QUEST_JOHTO_DEX       9  // side quest F
#define QUEST_TYPE_COLLECTOR 10 // side quest G
#define QUEST_KURT_BALLS     11 // side quest E
#define QUEST_UNOWN_REPORT   12 // side quest H
#define QUEST_EGG_SURVEY     13 // side quest I
#define QUEST_SAFARI         14 // side quest M
#define QUEST_DEXNAV_CENSUS  15 // side quest L
#define QUEST_ACE_TRAINERS   16 // side quest K
#define QUEST_ALPHA_HUNT     17 // side quest N (docs/plans/overworld-catch.md, phase 14)
#define QUEST_ROCKET_INFILTRATORS 18 // docs/plans/rocket-infiltrators.md, phase 6
#define QUEST_JOURNEY        19 // the main story (docs/plans/story-quests.md)
#define QUEST_DEXNAV_KANTO   20 // side quest L, Kanto (docs/plans/dexnav-census.md)
#define QUEST_ACE_KANTO     21 // side quest K, Kanto: Cara (QUEST_ACE_TRAINERS is Cody's, Johto)

#define QUEST_DOJO_LEADERS  22 // the Gym Leaders' rematches (docs/plans/polish-1.md)

// The old Elite Four (docs/plans/elite-four-quests.md), in E4_* order.
#define QUEST_E4_LORELEI    23
#define QUEST_E4_AGATHA     24
#define QUEST_E4_BRUNO      25
#define QUEST_E4_LANCE      26

#define QUEST_LEGENDS       27 // every legendary and mythical Pokémon to catch, no NPC

// Side stories the game already had: they open at the first talk, nothing to accept.
#define QUEST_FOREST        28 // the GS Ball, Celebi and the Spiky-eared Pichu
#define QUEST_SINJOH        29 // Meara, the Plates and Arceus
#define QUEST_ALOLA         30 // the Alola isles, Samson Oak's research
#define QUEST_BAOBA         31 // the exotic Pokémon for Baoba
#define QUEST_BILLS_GRANDPA 32 // the Pokémon Bill's grandpa wants to see

// docs/plans/side-quests-2.md. Deliveries: src/side_deliveries.c.
#define QUEST_FOREST_FRIENDS 33
#define QUEST_SEA_OF_MILK    34
#define QUEST_FAMOUS_SOUP    35
#define QUEST_MOON_DANCE     36
#define QUEST_CINNABAR       37
#define QUEST_CONTESTANT     38
#define QUEST_REAL_CLEFAIRY  39
#define QUEST_ORIGINAL_COPY  40
#define QUEST_PRESENTS       41
#define QUEST_HELP_WANTED    42
#define QUEST_TOWER_SHADOW   43
#define QUEST_FLICKERING_LIGHTS 44
#define QUEST_LIVING_FOSSILS 45
#define QUEST_RAGING_BULL    46
#define QUEST_DEADLY_BUZZ    47
#define QUEST_FROM_ZERO      48
#define QUEST_SHINING_MEMORY 49
#define QUEST_MAGIKARP       50
#define QUEST_GUIDING_LIGHT  51
#define QUEST_CONTEST_STAR   52
#define QUEST_FOG_SHADOW     53

// docs/plans/side-quests-3.md (src/kanto_quests.c).
#define QUEST_GARBAGE        54
#define QUEST_CAT_BURGLARS   55
#define QUEST_MAROWAK        56
#define QUEST_HOT_TRACKS     57
#define QUEST_BLUE_TEA       58

#if QUEST_BOOK_TEST_QUESTS
#define QUEST_TEST_STEPS  59
#define QUEST_TEST_BADGES 60
#define QUEST_COUNT       61
#else
#define QUEST_COUNT       59
#endif

// Quests that keep their state in the quest book because the game has it
// nowhere else take one of these slots (QUEST_SOURCE_OWN). Same rule: append.
#define QUEST_OWN_SLOT_FOREST_FRIENDS 0
#define QUEST_OWN_SLOT_SEA_OF_MILK    1
#define QUEST_OWN_SLOT_FAMOUS_SOUP    2
#define QUEST_OWN_SLOT_MOON_DANCE     3
#define QUEST_OWN_SLOT_CINNABAR       4
#define QUEST_OWN_SLOT_CONTESTANT     5
#define QUEST_OWN_SLOT_REAL_CLEFAIRY  6
#define QUEST_OWN_SLOT_ORIGINAL_COPY  7
#define QUEST_OWN_SLOT_PRESENTS       8
#define QUEST_OWN_SLOT_HELP_WANTED    9
#define QUEST_OWN_SLOT_TOWER_SHADOW   10
#define QUEST_OWN_SLOT_FLICKERING_LIGHTS 11
#define QUEST_OWN_SLOT_LIVING_FOSSILS 12
#define QUEST_OWN_SLOT_RAGING_BULL    13
#define QUEST_OWN_SLOT_DEADLY_BUZZ    14
#define QUEST_OWN_SLOT_FROM_ZERO      15
#define QUEST_OWN_SLOT_SHINING_MEMORY 16
#define QUEST_OWN_SLOT_MAGIKARP       17
#define QUEST_OWN_SLOT_GUIDING_LIGHT  18
#define QUEST_OWN_SLOT_CONTEST_STAR   19
#define QUEST_OWN_SLOT_FOG_SHADOW     20
#define QUEST_OWN_SLOT_GARBAGE        21
#define QUEST_OWN_SLOT_CAT_BURGLARS   22 // from here on in VAR_SQ_OWN_STATES
#define QUEST_OWN_SLOT_MAROWAK        23
#define QUEST_OWN_SLOT_HOT_TRACKS     24
#define QUEST_OWN_SLOT_BLUE_TEA       25
#define QUEST_OWN_SLOT_COUNT          26

// Subquests that keep their own done bit (QUEST_SOURCE_OWN subquests): each
// quest that has them takes a run of bits starting at its subquestBitStart.
// Same rule: append.
#define QUEST_FOSSILS_SUBQUEST_START 0
#define QUEST_FOSSILS_SUBQUEST_COUNT 5 // Living Fossils: seen, in sFossils' order (side_deliveries.c)
#define QUEST_BURGLARS_SUBQUEST_START 5
#define QUEST_BURGLARS_SUBQUEST_COUNT 3 // The Cat Burglars: heard, BURGLARS_WITNESS_*
#define QUEST_OWN_SUBQUEST_COUNT     8

// What the save has room for. The BASE part is struct QuestLogSaveData, in
// SaveBlock3, which is full; what goes past it is struct QuestLogMoreSaveData,
// in SaveBlock2 (include/global.h). Raising a MAX grows the second one, which
// needs a new save migration for the bytes it adds; a BASE never changes.
#define QUEST_SAVE_BASE_QUESTS    48
#define QUEST_SAVE_MAX_QUESTS     72
#define QUEST_SAVE_BASE_OWN_SLOTS 16
#define QUEST_SAVE_MAX_OWN_SLOTS  22
// The four own slots past MAX are the nibbles of VAR_SQ_OWN_STATES, a var no
// build ever wrote: zero in every save, so no migration.
#define QUEST_SAVE_VAR_OWN_SLOTS  4
#define QUEST_SAVE_MAX_SUBQUESTS  32

// Where a quest reads its progress from.
#define QUEST_SOURCE_VAR  0 // a script var the game already has (TcloneR)
#define QUEST_SOURCE_FUNC 1 // a function over state the game already has (badges, Pokedex, legendaries, Red's Path)
#define QUEST_SOURCE_OWN  2 // a state of its own, saved in the quest book, set by script

// Quest states. 0 is LOCKED, which is what an own slot reads in a save written
// before the quest existed.
#define QUEST_STATE_LOCKED    0 // shown as ????
#define QUEST_STATE_UNLOCKED  1 // known, nothing to do yet (PSF's "inactive")
#define QUEST_STATE_ACTIVE    2
#define QUEST_STATE_REWARD    3 // done, the reward is still to be collected
#define QUEST_STATE_COMPLETED 4
#define QUEST_STATE_COUNT     5

// questlog script command (asm/macros/event.inc). Every query writes VAR_RESULT.
#define QUEST_LOG_GET_STATE     0 // questlog QUEST_LOG_GET_STATE, quest
#define QUEST_LOG_SET_STATE     1 // questlog QUEST_LOG_SET_STATE, quest, state (own quests only)
#define QUEST_LOG_GET_STEP      2 // questlog QUEST_LOG_GET_STEP, quest
#define QUEST_LOG_GET_SUBQUEST  3 // questlog QUEST_LOG_GET_SUBQUEST, quest, subquest
#define QUEST_LOG_SET_SUBQUEST  4 // questlog QUEST_LOG_SET_SUBQUEST, quest, subquest (own subquests only)
#define QUEST_LOG_BUFFER_NAME   5 // questlog QUEST_LOG_BUFFER_NAME, quest: name into gStringVar1
#define QUEST_LOG_OPEN          6 // questlog QUEST_LOG_OPEN: opens the quest book; follow it with waitstate

// The picture shown beside a quest's text (struct QuestStep, QuestSubquestInfo).
#define QUEST_SPRITE_NONE   0
#define QUEST_SPRITE_OBJECT 1 // sprite = OBJ_EVENT_GFX_*
#define QUEST_SPRITE_ITEM   2 // sprite = ITEM_*
#define QUEST_SPRITE_MON    3 // sprite = SPECIES_*

#endif // GUARD_CONSTANTS_QUESTS_H
