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
#define NINJA_STATE_LOCKED 4 // before the Soul Badge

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

// ---- J: Hyper Training, then the stat editor (docs/plans/ev-editor.md) ----
// Flags FLAG_SQ_HYPER_*. The state is read on every talk: PLAYER IVs can change
// at any moment (D6).
#define HYPER_STATE_NEW       1 // not accepted, PLAYER IVs normal
#define HYPER_STATE_ACTIVE    2 // accepted, a Lv. 100 Pokémon is due
#define HYPER_STATE_DONE      3 // Gold Bottle Cap given, not paid: Hyper Training or buy the editor
#define HYPER_STATE_PAY       4 // PLAYER IVs active, not paid: the editor is offered at once
#define HYPER_STATE_EDITOR    5 // paid: full editor
#define HYPER_STATE_EDITOR_EV 6 // paid, PLAYER IVs active: EVs only
#define HYPER_STATE_LATE      7 // paid, PLAYER IVs normal again, IVs still locked: Lv. 100 needed
#define HYPER_EDITOR_PRICE    100000
// Hyper_PrepareEditor's VAR_RESULT
#define HYPER_EDITOR_EGG      0
#define HYPER_EDITOR_OK       1
#define HYPER_EDITOR_LOCKED   2 // IVs and EVs both locked by the challenge options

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

// ---- F: The Johto Pokédex (Professor Elm, New Bark Town lab) ----
//
// VAR_SQ_JOHTO_DEX, bits 0-2: the steps whose prize Elm has handed over (0-6).
// The count is the Johto Pokédex's caught entries (GetJohtoPokedexCount), which
// only grows, so nothing else needs saving. The quest opens once the player has
// the Pokédex and is back at the lab with the egg (VAR_NEWBARKTOWN_LABSTATE 6).
#define JOHTO_DEX_STEP_COUNT  6 // 50, 100, 150, 200, 250, 282 (sJohtoDexSteps)
#define JOHTO_DEX_LAB_STATE   6

// JohtoDex_GetScriptState (VAR_RESULT); for a prize VAR_0x8004 = step,
// VAR_0x8005 = item, VAR_0x8006 = how many.
#define JOHTO_DEX_STATE_NOT_READY 0 // no Pokédex yet, or the lab's story is not there
#define JOHTO_DEX_STATE_ACTIVE    1 // next step not reached
#define JOHTO_DEX_STATE_REWARD    2 // a step before the last is reached
#define JOHTO_DEX_STATE_CHARM     3 // the whole Johto Pokédex: the Shiny Charm
#define JOHTO_DEX_STATE_DONE      4

// ---- G: Type Collector (Elm's new aide, New Bark Town lab) ----
//
// One prize per type with at least TYPE_COLLECTOR_GOAL caught species in the
// Pokédex (a dual type counts for both; the species' base types, plan 5.5).
// Prize given per type: VAR_SQ_TYPE_COLLECTOR bits 0-15 for the first 16
// types of sTypeCollectorTypes, FLAG_SQ_TYPES_PRIZE_16/17 for the last two.
// FLAG_SQ_TYPES_TOLD: the aide has explained the research (the quest shows in
// the book). FLAG_SQ_TYPES_DONE: the final prize is handed over.
#define TYPE_COLLECTOR_TYPE_COUNT 18
#define TYPE_COLLECTOR_GOAL       5

// TypeCollector_GetScriptState (VAR_RESULT); VAR_0x8005 = item, VAR_0x8006 =
// how many; for a type's prize VAR_0x8004 = its index in sTypeCollectorTypes
// and gStringVar1 = its name.
#define TYPE_COLLECTOR_STATE_NEW    0 // never talked about the research
#define TYPE_COLLECTOR_STATE_ACTIVE 1 // no type to reward
#define TYPE_COLLECTOR_STATE_REWARD 2 // a type has reached the goal
#define TYPE_COLLECTOR_STATE_FINAL  3 // every type rewarded: the Gold Bottle Caps
#define TYPE_COLLECTOR_STATE_DONE   4
#define TYPE_COLLECTOR_STATE_NO_DEX 5 // no Pokédex yet: the research waits for it (user, 29/11)

// ---- E: Kurt's Balls (Kurt, Azalea Town) ----
//
// VAR_SQ_KURT_BALLS, from bit 0:
//   0-6  one bit per Kurt Ball caught with since the yes (sKurtBalls order)
//   7    accepted: the catches run from here
//   8-10 prizes handed over (0-7): the N-th prize is due at N Balls caught
// Opens once the Slowpoke Well is done (Kurt is back home, VAR_AZALEA_TOWN_STATE >= 3).
#define KURT_BALL_COUNT        7
#define KURT_AZALEA_STATE_OPEN 3

// KurtBalls_GetScriptState (VAR_RESULT); for a prize VAR_0x8004 = step, VAR_0x8005 =
// item, VAR_0x8006 = how many.
#define KURT_BALLS_STATE_NOT_READY 0 // the well is not done
#define KURT_BALLS_STATE_NEW       1
#define KURT_BALLS_STATE_ACTIVE    2 // no prize due
#define KURT_BALLS_STATE_REWARD    3 // a prize before the last is due
#define KURT_BALLS_STATE_FINAL     4 // all seven Balls: the Dream Balls
#define KURT_BALLS_STATE_DONE      5

// ---- H: Unown Report (scientist, Ruins of Alph lab) ----
//
// VAR_SQ_UNOWN_REPORT, from bit 0:
//   0-2 steps handed over (0-4): the N-th prize is due at 7 x N letters caught
//   3   told: the scientist has explained the survey (the quest shows in the book)
//   4   the last step's Gold Bottle Cap is in the bag (the Choice Scarf may not be yet)
// The letters are the mask of SideQuests_CountUnownLetters, which only grows,
// so the count is retroactive. Opens with the Zephyr Badge (Violet City, user 29/11).
#define UNOWN_REPORT_STEP_COUNT   4
#define UNOWN_REPORT_STEP_LETTERS 7

// UnownReport_GetScriptState (VAR_RESULT); for a prize VAR_0x8004 = step,
// VAR_0x8005 = item, VAR_0x8006 = how many; gStringVar1 = letters caught (giveitem
// overwrites 0x8006 and 0x8007, so the Choice Scarf is a literal in the script).
#define UNOWN_REPORT_STATE_NOT_READY 0 // no Zephyr Badge yet
#define UNOWN_REPORT_STATE_NEW       1
#define UNOWN_REPORT_STATE_ACTIVE    2
#define UNOWN_REPORT_STATE_REWARD    3
#define UNOWN_REPORT_STATE_FINAL     4 // 28 letters: Gold Bottle Cap and Choice Scarf
#define UNOWN_REPORT_STATE_DONE      5

// ---- I: Egg Survey (the Day Care grandson, Route 34 Day Care) ----
//
// VAR_SQ_EGG_SURVEY, from bit 0:
//   0-3 Eggs hatched since the yes (stops at the last goal)
//   4-6 steps handed over (0-5): the N-th prize is due at sEggSurveyGoals[N] Eggs
//   7   accepted: the hatches count from here (SideQuests_OnEggHatched)
// A counter of its own and not GAME_STAT_HATCHED_EGGS minus a saved base: the
// var has room for both and there is no base to overflow. Open from the first
// time the player walks into the Day Care (user, 29/11).
#define EGG_SURVEY_STEP_COUNT 5
#define EGG_SURVEY_GOAL       10 // Eggs for the last prize (sEggSurveyPrizes' last entry)

// EggSurvey_GetScriptState (VAR_RESULT); for a prize VAR_0x8004 = step,
// VAR_0x8005 = item, VAR_0x8006 = how many; gStringVar1 = Eggs still to hatch.
#define EGG_SURVEY_STATE_NEW    0
#define EGG_SURVEY_STATE_ACTIVE 1
#define EGG_SURVEY_STATE_REWARD 2 // a prize before the last is due
#define EGG_SURVEY_STATE_FINAL  3 // ten Eggs: the Oval Charm
#define EGG_SURVEY_STATE_DONE   4

// ---- M: Safari Challenge (a warden in the Safari Zone entrance, Fuchsia City) ----
//
// VAR_SQ_SAFARI_WARDEN, from bit 0:
//   0-3 one bit per area, in sSafariTargets order: its Pokémon caught there since the yes
//   4   accepted: the catches run from here
//   5   Gold Bottle Cap handed over
// Opens with the Soul Badge (FLAG_DEFEATED_FUCHSIA_GYM). The Pokémon are caught
// in the Safari's battles (the Safari Zone turns the throw into a Ball thrown
// in battle; the field throw is off there, plan D2).
#define SAFARI_TARGET_COUNT 4

// SafariWarden_GetScriptState (VAR_RESULT); gStringVar1/2/3 hold nothing.
#define SAFARI_STATE_NOT_READY 0 // no Soul Badge yet
#define SAFARI_STATE_NEW       1
#define SAFARI_STATE_ACTIVE    2
#define SAFARI_STATE_FINAL     3 // all four: the Gold Bottle Cap
#define SAFARI_STATE_DONE      4

// ---- L: DexNav Census (Elm's aide Al, New Bark Town) ----
//
// Two censuses, Johto's and, for a Champion, Kanto's. One prize per area (a
// route, a city with water, a cave with all its floors: data/census_areas.h):
// every species the DexNav lists there, grass and water, any time of day,
// caught in the Pokédex (retroactive). Prize collected, by the area's prize
// id: 0-15 VAR_SQ_DEXNAV_CENSUS, 16-17 FLAG_SQ_CENSUS_PRIZE_16/17 (the 18
// routes of the first census), 18 and up gSaveBlock2Ptr->pokedex.censusPrizes.
// The last starter and a Gold Bottle Cap close Johto's.
#define CENSUS_JOHTO        0
#define CENSUS_KANTO        1
#define CENSUS_REGION_COUNT 2

#define CENSUS_VAR_BITS          16
#define CENSUS_FIRST_SAVED_PRIZE 18
#define CENSUS_PRIZE_BYTES       9 // growing it needs no migration (SAVE_VERSION 19 cleared the bytes after)

#define CENSUS_GOLD_EVERY      6 // a Gold Bottle Cap with every sixth prize collected

// Census_GetScriptState (VAR_RESULT); VAR_0x8004 = prizes waiting.
#define CENSUS_STATE_NOT_READY 0 // no Pokédex yet, or Elm has not given it out
#define CENSUS_STATE_NEW       1
#define CENSUS_STATE_ACTIVE    2 // nothing to collect
#define CENSUS_STATE_REWARD    3 // one area's prize waiting
#define CENSUS_STATE_REWARDS   4 // more than one
#define CENSUS_STATE_FINAL     5 // every prize collected: the final prize
#define CENSUS_STATE_DONE      6
#define CENSUS_STATE_RANDOM    7 // wild randomizer on without MAP BASED: no fixed list, Al cannot work

// Census_Claim (VAR_RESULT)
#define CENSUS_CLAIM_NONE    0
#define CENSUS_CLAIM_OK      1 // given: tell it (SideQuests_NextClaimedItem), then claim again for what is left
#define CENSUS_CLAIM_NO_ROOM 2 // nothing given: the bag does not take the next prize

// ---- K: Ace Trainers (Cherrygrove City and Vermilion City) ----
//
// One prize per route with trainers (38: Johto then Kanto, the order of
// tools/gen_ace_trainer_routes.py): every trainer of the route beaten
// (retroactive). Prize collected: FLAG_SQ_ACE_PRIZE_START + route index.
// Two challenges since dexnav-census phase 3: Cody's on Johto's routes (the
// first ACE_JOHTO_COUNT) and Cara's on Kanto's, each with its own acceptance,
// caps, final Pokemon and Pokegear number.
#define ACE_ROUTE_COUNT  38
#define ACE_JOHTO_COUNT  20
#define ACE_JOHTO        0
#define ACE_KANTO        1
#define ACE_REGION_COUNT 2
// A Bottle Cap with every N-th prize collected in the region; both counts
// divide the region's routes, so the last prize always brings one.
#define ACE_JOHTO_CAP_EVERY 5
#define ACE_KANTO_CAP_EVERY 3

// The specials take the region from VAR_0x800A (ACE_JOHTO / ACE_KANTO).
// AceTrainers_GetScriptState (VAR_RESULT); VAR_0x8004 = prizes waiting, VAR_0x8005 and
// STR_VAR_1 = trainers left to beat.
#define ACE_STATE_NOT_READY 0 // no Pokégear yet
#define ACE_STATE_NEW       1
#define ACE_STATE_ACTIVE    2 // nothing to collect
#define ACE_STATE_REWARD    3 // one route's prize waiting or more
#define ACE_STATE_DONE      4 // every prize collected and the final Pokemon given
#define ACE_STATE_FINAL     5 // every prize collected, the final Pokemon waiting

// AceTrainers_Claim (VAR_RESULT)
#define ACE_CLAIM_NONE    0
#define ACE_CLAIM_OK      1 // given: tell it (SideQuests_BufferClaimedItems), then claim again for what is left
#define ACE_CLAIM_NO_ROOM 2 // nothing given: the bag does not take the next prize

// ---- N: Alpha Hunter (Violet City; plan overworld-catch, phase 14) ----
//
// VAR_SQ_ALPHA_HUNT, from bit 0:
//   0-5 alphas caught (capped at ALPHA_HUNT_COUNT_MAX), counted from any
//       catch, before meeting the camper too (alphas are there from Route 29)
//   6-8 prizes handed over (0-4): the N-th is due at sAlphaHuntPrizes[N]
//   9   the camper has told the player about alphas: the quest is open
#define ALPHA_HUNT_STEP_COUNT 4  // 1, 5, 10, 30 alphas (plan D13, P17)
#define ALPHA_HUNT_GOAL       30 // alphas for the last prize
#define ALPHA_HUNT_COUNT_MAX  63

// AlphaHunt_GetScriptState (VAR_RESULT); for a prize VAR_0x8004 = step,
// VAR_0x8005 = item, VAR_0x8006 = count. VAR_0x8007 = OVERWORLD CATCH on.
// STR_VAR_1 = alphas caught, STR_VAR_2 = alphas for the next prize.
#define ALPHA_HUNT_STATE_NEW    0 // never talked to the camper
#define ALPHA_HUNT_STATE_ACTIVE 1 // no prize due
#define ALPHA_HUNT_STATE_REWARD 2 // a prize before the last is due
#define ALPHA_HUNT_STATE_FINAL  3 // thirty alphas: the Master Ball
#define ALPHA_HUNT_STATE_DONE   4

// Deliveries (src/side_deliveries.c): bring some items, get a prize. The quest's
// own slot in the quest book keeps the state; READY is ACTIVE with the items in
// the Bag, REWARD is items handed over and the prize still to be given.
#define DELIVERY_STATE_NEW    0
#define DELIVERY_STATE_ACTIVE 1
#define DELIVERY_STATE_READY  2
#define DELIVERY_STATE_REWARD 3
#define DELIVERY_STATE_DONE   4
#define DELIVERY_STATE_LOCKED 5 // something else has to happen first

// "Show me a Pokémon" quests (same file, same states): READY is a right one in
// the party. SideShow_CheckChosen's VAR_RESULT:
#define SIDE_SHOW_CANCELED 0
#define SIDE_SHOW_WRONG    1
#define SIDE_SHOW_OK       2 // the quest is on REWARD now
// HelpWanted_CheckChosen only: the right one, but it cannot be taken.
#define SIDE_SHOW_LAST_ABLE 3
#define SIDE_SHOW_HAS_ITEM  4
// Met young (From Zero to 68) or the right one, not yet at the level.
#define SIDE_SHOW_LOW_LEVEL 5
#define SIDE_SHOW_GYARADOS   6 // A Shining Memory: shiny, but he has that one
#define SIDE_SHOW_NOT_CAUGHT 7 // A Shining Memory: shiny, but an Egg's or a gift
#define SIDE_SHOW_NOT_RAISED 8 // Guiding Light: met as an Ampharos

// SideQuest_Emote (FOLLOWER_EMOTION_* is an enum scripts cannot see).
#define SIDE_EMOTE_THINKING 0
#define SIDE_EMOTE_LOVE     1
#define SIDE_EMOTE_SAD      2
#define SIDE_EMOTE_HAPPY    3
#define SIDE_EMOTE_ANGRY    4

// Fossils_ShowNext: which one is seen now, or that there is no new one.
#define FOSSIL_OMANYTE    0
#define FOSSIL_KABUTO     1
#define FOSSIL_AERODACTYL 2
#define FOSSIL_LILEEP     3
#define FOSSIL_ANORITH    4
#define FOSSIL_NONE       5

#define FROM_ZERO_MAX_MET_LEVEL 10
#define FROM_ZERO_LEVEL         68

#define MAGIKARP_QUEST_LEVEL       50
#define GUIDING_LIGHT_MET_BELOW    30 // Flaaffy evolves here; from here up the place decides (WasRaisedToAmpharos)

// KantoQuest_ArmScene, KantoQuest_TakeScene (src/kanto_quests.c): why a warp of these
// quests lands the player on a map.
#define KANTO_SCENE_NONE     0
#define GARBAGE_SCENE_NIGHT  1 // Celadon City, the old man's lawn
#define GARBAGE_SCENE_THANKS 2
#define MAROWAK_SCENE_GRAVE  3 // the Soul House

// Garbage Disposal
#define GARBAGE_BADGES 2 // of Kanto

// The Cat Burglars: who was robbed, in the order of the book.
#define BURGLARS_WITNESS_WOMAN  0
#define BURGLARS_WITNESS_GRANNY 1
#define BURGLARS_WITNESS_HIKER  2

// CatBurglars_GetScriptStage (VAR_RESULT)
#define BURGLARS_STAGE_NONE      0 // not accepted, or the loot is already in the player's hands
#define BURGLARS_STAGE_WITNESSES 1
#define BURGLARS_STAGE_CHASE     2 // everybody heard: the Meowth, then the hideout
#define BURGLARS_STAGE_BOSS      3 // the accomplice is beaten
#define BURGLARS_STAGE_LOOT      4 // both are: what they left behind

// Mourning Marowak
#define MAROWAK_BADGES 4 // of Kanto

// Marowak_GetScriptStage (VAR_RESULT)
#define MAROWAK_STAGE_NONE 0 // not accepted, or the bone is already where it belongs
#define MAROWAK_STAGE_BOX  1 // something about the Radio Tower
#define MAROWAK_STAGE_FUJI 2 // the box is in the Bag: who knows what it is?
#define MAROWAK_STAGE_SHOW 3 // Mr. Fuji told the story

// Hot Tracks
#define HOT_TRACKS_BADGES 5 // of Kanto

// HotTracks_GetScriptStage (VAR_RESULT): where the Slugma is seen next. It is the value
// of VAR_TEMP_7 on the triggers of Cinnabar Island, so the order is that of the climb.
#define HOT_TRACKS_STAGE_NONE   0 // not accepted, or the egg has hatched
#define HOT_TRACKS_STAGE_STAIRS 1
#define HOT_TRACKS_STAGE_GRASS  2
#define HOT_TRACKS_STAGE_RIM    3
#define HOT_TRACKS_STAGE_EGG    4 // all around it, with the Magmar

// Blue Tea
#define BLUE_TEA_BADGES 6 // of Kanto

#endif // GUARD_CONSTANTS_SIDE_QUESTS_H
