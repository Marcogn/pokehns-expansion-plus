#ifndef GUARD_SIDE_DELIVERIES_H
#define GUARD_SIDE_DELIVERIES_H

// DELIVERY_STATE_* (constants/side_quests.h) of a delivery quest (QUEST_*).
u32 SideDelivery_GetState(u32 quest);
void SideDelivery_BufferCount(u32 quest);
void SideDelivery_BufferItems(u32 quest);
void SideShow_BufferTarget(u32 quest);
u32 Fossils_CountMissing(void);
// A Pokémon of a quest's scene drawn at an alpha's size (wild_encounter_ow.c).
bool32 SideBattle_IsAlphaObject(const struct ObjectEvent *objectEvent);
// The alpha a quest's script is fighting: any level can be caught (item_use.c).
bool32 SideBattle_IsQuestAlpha(struct Pokemon *mon);
// On Continue: nobody may wake up at a Pokémon Center that is closed.
void HelpWanted_FixLastHealLocation(void);

#endif // GUARD_SIDE_DELIVERIES_H
