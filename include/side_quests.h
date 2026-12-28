#ifndef GUARD_SIDE_QUESTS_H
#define GUARD_SIDE_QUESTS_H

// Side quests (docs/plans/side-quests.md). What every catch tells them, in a
// battle and with a Ball thrown in the field: the quests count from here, so
// both ways of catching agree on what a catch is.

struct SideQuestCatch
{
    u16 species;          // as stored: SPECIES_UNOWN for every wild Unown letter
    u16 ball;             // ITEM_*
    u32 personality;
    u8 overworld:1;       // a Ball thrown in the field (overworld_catch.c)
    u8 unnoticed:1;       // field: the Pokémon was not aware of the player
    u8 firstTurn:1;       // battle: thrown on the first turn
    u8 trainerMon:1;      // battle: a Trainer's Pokémon taken with the TcloneR
    u8 thrownFromLand:1;  // field: the player was not surfing
    u8 targetOnWater:1;   // field: the Pokémon was on a water tile
    u8 newDexEntry:1;     // the species was not caught in the Pokédex before this catch
    u8 alpha:1;           // an alpha (MON_DATA_IS_ALPHA), quest N
    u8 distance;          // field: tiles from the player to the Pokémon (1-5); battle: 0
};

void SideQuests_OnCatch(const struct SideQuestCatch *caught);

// Unown letters caught (quest H): one bit per letter, A = bit 0.
u32 SideQuests_GetUnownLetter(u32 species, u32 personality);
bool32 SideQuests_IsUnownLetterCaught(u32 letter);
u32 SideQuests_CountUnownLetters(void);
void SideQuests_SeedUnownLetters(void);

// A: Throw Master (constants/side_quests.h). The quest book reads these.
u32 ThrowMaster_GetState(void);
u32 ThrowMaster_GetCount(u32 task);
bool32 ThrowMaster_IsTaskDone(u32 task);
bool32 ThrowMaster_IsAccepted(void);
bool32 ThrowMaster_IsCharmGiven(void);

// B: Ninja School. Counted when a battle starts with a wild Pokémon the
// player touched, and the Pokémon had not noticed the player (wild_encounter_ow.c).
u32 Ninja_GetState(void);
u32 Ninja_GetCount(void);
void SideQuests_OnWildBattleStart(void);
void SideQuests_NoteOWEMovedIntoPlayer(bool32 movedIntoPlayer);

// C: Eevee in the Sun, J: Hyper Training. The quest book reads these.
u32 Eevee_GetState(void);
u32 Hyper_GetState(void);
bool32 Hyper_IvsUnlocked(void);
bool32 Hyper_EvsLocked(void);
void Hyper_IsLevel100Chosen(void);

// D: Oak's Starters. The quest book reads these.
u32 Oak_GetState(void);
u32 Oak_GetPart(void);
u32 Oak_GetChallengesWon(void);
u32 Oak_GetChallengesNeeded(u32 part);

// F: The Johto Pokédex, G: Type Collector. The quest book reads these.
u32 JohtoDex_GetState(void);
u32 JohtoDex_GetCaught(void);
u32 JohtoDex_GetGoal(void);
u32 JohtoDex_GetStepsGiven(void);
u32 TypeCollector_GetState(void);
u32 TypeCollector_GetType(u32 index);
bool32 SideQuests_PreparePiece(u32 quest, u32 piece);
void SideQuests_UsePrepared(bool32 use);
u32 TypeCollector_CountTypesDone(void);
void TypeCollector_CountCaught(u8 *counts); // TYPE_COLLECTOR_TYPE_COUNT entries

// E: Kurt's Balls, H: Unown Report. The quest book reads these.
u32 KurtBalls_GetState(void);
bool32 KurtBalls_IsBallDone(u32 index);
u32 KurtBalls_CountDone(void);
u32 KurtBalls_GetStepsGiven(void);
u32 UnownReport_GetState(void);
u32 UnownReport_GetStepsGiven(void);
u32 UnownReport_GetGoal(void);

// I: Egg Survey, M: Safari Challenge. The quest book reads these.
void SideQuests_OnEggHatched(void);
u32 EggSurvey_GetState(void);
u32 EggSurvey_GetCount(void);
u32 EggSurvey_GetStepsGiven(void);

// N: Alpha Hunter (constants/side_quests.h). The quest book reads these.
u32 AlphaHunt_GetState(void);
u32 AlphaHunt_GetCount(void);
u32 AlphaHunt_GetStepsGiven(void);
u32 AlphaHunt_GetNextGoal(void);
u32 SafariWarden_GetState(void);

// L: DexNav Census. The quest book reads these, the field calls Census_ShouldCall.
// region: CENSUS_JOHTO / CENSUS_KANTO; index: a row of its list in data/census_areas.h.
u32 Census_GetState(u32 region);
u32 Census_GetAreaCount(u32 region);
bool32 Census_IsAreaDone(u32 region, u32 index);
bool32 Census_IsAreaCollected(u32 region, u32 index);
u32 Census_CountPending(u32 region);
u32 Census_CountCollected(u32 region);
bool32 Census_ShouldCall(void);
void Census_RefreshDueFlag(void); // before the Pokégear reads FLAG_SQ_CENSUS_DUE
bool32 SafariWarden_IsTargetDone(u32 index);
u32 SafariWarden_CountDone(void);
u16 SafariWarden_GetTargetSpecies(u32 index);

// K: Ace Trainers. The quest book reads these, the field calls
// AceTrainers_ShouldCall, a won trainer battle SideQuests_OnTrainerDefeated.
u32 AceTrainers_GetState(u32 region); // ACE_JOHTO / ACE_KANTO, here and below
bool32 AceTrainers_IsRouteDone(u32 index);
bool32 AceTrainers_IsRouteCollected(u32 index);
u32 AceTrainers_CountTrainersLeft(u32 region);
u32 AceTrainers_CountCollected(u32 region);
u32 AceTrainers_CountPending(u32 region);
bool32 AceTrainers_ShouldCall(void);
void AceTrainers_RefreshDueFlag(u32 region); // before the Pokégear reads that DUE flag
void SideQuests_OnTrainerDefeated(u16 trainerA, u16 trainerB);

// The SAVE_VERSION 16 migration: the vars and flags the quests took.
void SideQuests_ClearVarsAndFlags(void);
// The SAVE_VERSION 17 migration: K's flags (0x4A7-0x4FF) and VAR_SQ_ACE_CALL.
void SideQuests_ClearAceTrainerState(void);

// Quest marks over the NPCs (src/side_quest_marks.c).
void SideQuestMarks_Update(void);
void SideQuestMarks_SetDirty(void);
void SideQuestMarks_Hide(void);

#endif // GUARD_SIDE_QUESTS_H
