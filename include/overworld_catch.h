#ifndef GUARD_OVERWORLD_CATCH_H
#define GUARD_OVERWORLD_CATCH_H

// Hasep: throwing a Ball (or a party Pokémon) at a visible wild Pokémon in the
// overworld. Plan and decisions: docs/plans/overworld-catch.md.

#define CAPTURE_GUARANTEED -1

#define THROW_RANGE 5   // tiles, straight ahead (P2)

// What the capture formula needs to know. In battle it is filled from the
// battlers (ComputeCaptureOdds, battle_script_commands.c), in the overworld
// from the object and the party (overworld_catch.c).
struct CaptureParams
{
    u16 species;
    u16 hp;
    u16 maxHP;
    u8 level;
    u8 gender;
    u32 status1;
    enum Type types[3];
    bool8 comatose;         // Dream Ball
    u16 playerSpecies;      // Love Ball
    u8 playerLevel;         // Level Ball, missing badge malus
    u8 playerGender;        // Love Ball
    u16 ballItem;
    u16 turnCounter;        // Timer and Quick Ball
    bool8 quickBallSpent;   // overworld only: no Quick Ball bonus although no turn has passed
    bool8 fishing;          // Lure and Dive Ball
    bool8 surfing;          // Dive Ball
    bool8 useSafariFactor;
    u8 safariCatchFactor;
    bool8 isAlpha;          // ARCEUS FORMULAS: the Pokémon's rank + 4 (overworld catch plan, phase 13)
};

u32 ComputeCaptureOddsFromParams(const struct CaptureParams *p);
u32 ComputeArceusCaptureOddsFromParams(const struct CaptureParams *p, bool32 noticed, bool32 backstrike);
u32 ComputeBallShakeOdds(u32 odds);
// The battle's critical capture roll (battle_script_commands.c): TRUE gives a
// single shake that decides the catch.
bool32 CriticalCapture(u32 odds);

// Two elevations a throw cannot cross (water and ground count as one level).
bool32 OverworldCatch_AreLevelsApart(u32 a, u32 b);
u32 OverworldCatch_GetSelectedBall(void); // ITEM_NONE if there is none to throw
void OverworldCatch_UpdatePanel(void);
void OverworldCatch_Update(void);
bool32 OverworldCatch_HandleLButton(u16 newKeys, u16 heldKeys);
bool32 OverworldCatch_TryThrow(void);
bool32 OverworldCatch_TryStartResults(void);
bool32 OverworldCatch_IsBallOut(void);
void OverworldCatch_OnBattleStart(void);
bool32 OverworldCatch_IsOWEInBall(const struct ObjectEvent *owe);
bool32 OverworldCatch_IsBallOnGroundAt(s16 x, s16 y);
void OverworldCatch_DismissBanners(void);
void OverworldCatch_AddFightBanner(struct Pokemon *mon, bool32 won, u32 exp, u32 level, enum Move move);
void OverworldCatch_ClearScreenForMenu(void);

#endif // GUARD_OVERWORLD_CATCH_H
