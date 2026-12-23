#include "global.h"
#include "event_data.h"
#include "item.h"
#include "quest_log.h"
#include "side_deliveries.h"
#include "string_util.h"
#include "constants/items.h"
#include "constants/side_quests.h"

// Side quests that ask for some items (docs/plans/side-quests-2.md). A new one
// is a line here, an own slot in the quest book and the NPC's script
// (data/scripts/side_deliveries.inc). The prize is the script's: the state
// stays on REWARD until giveitem has found room for it.

struct Delivery
{
    u16 quest;
    u16 item;
    u16 count;
};

static const struct Delivery sDeliveries[] =
{
    {QUEST_FOREST_FRIENDS, ITEM_REPEL,         3},
    {QUEST_SEA_OF_MILK,    ITEM_MOOMOO_MILK,   6},
    {QUEST_FAMOUS_SOUP,    ITEM_TINY_MUSHROOM, 5},
};

static const struct Delivery *GetDelivery(u32 quest)
{
    for (u32 i = 0; i < ARRAY_COUNT(sDeliveries); i++)
    {
        if (sDeliveries[i].quest == quest)
            return &sDeliveries[i];
    }
    return NULL;
}

u32 SideDelivery_GetState(u32 quest)
{
    const struct Delivery *delivery = GetDelivery(quest);

    if (delivery == NULL)
        return DELIVERY_STATE_DONE;
    switch (QuestLog_GetState(quest))
    {
    case QUEST_STATE_LOCKED:
        return DELIVERY_STATE_NEW;
    case QUEST_STATE_REWARD:
        return DELIVERY_STATE_REWARD;
    case QUEST_STATE_COMPLETED:
        return DELIVERY_STATE_DONE;
    default:
        return CheckBagHasItem(delivery->item, delivery->count) ? DELIVERY_STATE_READY : DELIVERY_STATE_ACTIVE;
    }
}

// VAR_0x8004: the quest. VAR_RESULT: DELIVERY_STATE_*.
void SideDelivery_GetScriptState(void)
{
    gSpecialVar_Result = SideDelivery_GetState(gSpecialVar_0x8004);
}

// The quest book's text: {STR_VAR_1} of {STR_VAR_3} in the Bag.
void SideDelivery_BufferCount(u32 quest)
{
    const struct Delivery *delivery = GetDelivery(quest);

    if (delivery == NULL)
        return;
    ConvertIntToDecimalStringN(gStringVar1, min(CountTotalItemQuantityInBag(delivery->item), delivery->count), STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar3, delivery->count, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// VAR_0x8004: the quest, READY. Takes the items and moves the quest on to its
// prize; {STR_VAR_1} is how many, {STR_VAR_2} what.
void SideDelivery_HandOver(void)
{
    const struct Delivery *delivery = GetDelivery(gSpecialVar_0x8004);

    if (delivery == NULL || !RemoveBagItem(delivery->item, delivery->count))
        return;
    ConvertIntToDecimalStringN(gStringVar1, delivery->count, STR_CONV_MODE_LEFT_ALIGN, 2);
    CopyItemNameHandlePlural(delivery->item, gStringVar2, delivery->count);
    QuestLog_SetState(delivery->quest, QUEST_STATE_REWARD);
}
