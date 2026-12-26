#ifndef GUARD_BATTLE_BG_H
#define GUARD_BATTLE_BG_H

// BG palettes in a battle: 0 the bottom panel, 1 the player's window frame,
// 2..4 the environment, 5 and 13 the PP and type box (battle_panel.h), 6 the
// VS frame, 7 Oak's messages (FRLG), 8..11 the battlers' BG effects. 12, 14 and
// 15 are free.

struct BattleBackground
{
    const void *tileset;
    const void *tilemap;
};

struct BattleBackgroundEntry
{
    const void *tileset;
    const void *tilemap;
};

void BattleInitBgsAndWindows(void);
void InitBattleBgsVideo(void);
void LoadBattleMenuWindowGfx(void);
void DrawMainBattleBackground(void);
bool32 IsPlusBattleSceneDrawn(void);
void LoadBattleTextboxAndBackground(void);
void InitLinkBattleVsScreen(u8 taskId);
void DrawBattleEntryBackground(void);
bool8 LoadChosenBattleElement(u8 caseId);
void DrawTerrainTypeBattleBackground(void);

#endif // GUARD_BATTLE_BG_H
