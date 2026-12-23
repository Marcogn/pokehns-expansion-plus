#ifndef GUARD_SIDE_DELIVERIES_H
#define GUARD_SIDE_DELIVERIES_H

// DELIVERY_STATE_* (constants/side_quests.h) of a delivery quest (QUEST_*).
u32 SideDelivery_GetState(u32 quest);
void SideDelivery_BufferCount(u32 quest);
void SideDelivery_BufferItems(u32 quest);
void SideShow_BufferTarget(u32 quest);

#endif // GUARD_SIDE_DELIVERIES_H
