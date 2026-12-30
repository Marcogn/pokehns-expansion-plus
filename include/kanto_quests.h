#ifndef GUARD_KANTO_QUESTS_H
#define GUARD_KANTO_QUESTS_H

#include "constants/opponents.h"

// Garbage Disposal, The Cat Burglars, Mourning Marowak, Hot Tracks and Blue Tea (docs/plans/side-quests-3.md).

// The steps of The Cat Burglars in the quest book.
enum
{
    BURGLARS_BOOK_WITNESSES,
    BURGLARS_BOOK_CHASE,
    BURGLARS_BOOK_LOOT,
    BURGLARS_BOOK_REWARD, // the last: the one an own quest shows with its prize waiting
};

// The same for Mourning Marowak.
enum
{
    MAROWAK_BOOK_BOX,
    MAROWAK_BOOK_FUJI,
    MAROWAK_BOOK_SHOW,
    MAROWAK_BOOK_REWARD,
};

// And for Hot Tracks.
enum
{
    HOT_TRACKS_BOOK_CLIMB,
    HOT_TRACKS_BOOK_EGG,
    HOT_TRACKS_BOOK_REWARD, // the last, as above
};

// The TcloneR does not work on them: its save field has no bit left.
static inline bool32 IsKantoQuestTrainer(u16 trainerId)
{
#if IS_HNS
    return trainerId >= TRAINER_POND_GRUNT_HNS && trainerId <= TRAINER_CAT_BURGLAR_2_HNS;
#else
    return FALSE;
#endif
}

u32 CountKantoGymsBeaten(void);
u32 CatBurglars_GetStage(void);
u32 Marowak_GetStage(void);
u32 HotTracks_GetStage(void);

// Specials (data/scripts/kanto_quests.inc).
void KantoQuest_ArmScene(void);
u16 KantoQuest_TakeScene(void);
bool8 Garbage_IsNight(void);
void Garbage_ResumeNight(void);
void Garbage_ThrowSack(void);
void CatBurglars_GetScriptStage(void);
void CatBurglars_HearWitness(void);
void CatBurglars_ShowGlint(void);
void Marowak_GetScriptStage(void);
void HotTracks_GetScriptStage(void);

#endif // GUARD_KANTO_QUESTS_H
