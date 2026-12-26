#ifndef GUARD_CHALLENGE_MENU_H
#define GUARD_CHALLENGE_MENU_H

struct ScriptContext;

// tx_Challenges_OneTypeChallenge holds a TYPE_*, or this. Not zero.
#define ONE_TYPE_OFF 31

void CB2_InitChallengeMenu(void);
const u8 *ChallengeMenu_GetOneTypeName(u32 sel);
void ChallengeMenu_SetInitialSetup(bool8 isInitial);
void Script_OpenChallengeMenu(struct ScriptContext *ctx);
bool32 HMsOverwriteOptionActive(void);
u8 GetMaxPartySize(void);
bool8 IsPartyLimitChallengeActive(void);
u8 GetCurrentTrainerIVs(void);
u8 GetCurrentTrainerEVs(void);
bool8 IsPokecenterChallengeActivated(void);
bool8 IsOneTypeChallengeActive(void);
bool8 DoesSpeciesPassOneTypeChallenge(u16 species);
u32 GetBaseStatEqualizerValue(void);

#endif // GUARD_CHALLENGE_MENU_H
