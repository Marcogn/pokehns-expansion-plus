#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "item.h"
#include "pokemon.h"
#include "quest_log.h"
#include "randomizer.h"
#include "script_pokemon_util.h"
#include "side_deliveries.h"
#include "string_util.h"
#include "text.h"
#include "battle_main.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/map_event_ids.h"
#include "constants/side_quests.h"

// Side quests that ask for some items or to see a Pokémon (docs/plans/
// side-quests-2.md). A new one is a line here, an own slot in the quest book and
// the NPC's script (data/scripts/side_deliveries.inc, side_shows.inc). The prize
// is the script's: the state stays on REWARD until there was room for it.

#define DELIVERY_MAX_ITEMS 2

struct DeliveryItem
{
    u16 item;
    u16 count;
};

struct Delivery
{
    u16 quest;
    u16 doneFlag; // one round of more: handing it over sets this and the next line is asked for
    struct DeliveryItem items[DELIVERY_MAX_ITEMS];
};

static const struct Delivery sDeliveries[] =
{
    {QUEST_FOREST_FRIENDS, 0, {{ITEM_REPEL, 3}}},
    {QUEST_SEA_OF_MILK,    0, {{ITEM_MOOMOO_MILK, 6}}},
    {QUEST_FAMOUS_SOUP,    0, {{ITEM_TINY_MUSHROOM, 5}}},
    {QUEST_MOON_DANCE,     0, {{ITEM_POKE_DOLL, 1}, {ITEM_LEMONADE, 3}}},
    {QUEST_CINNABAR,       FLAG_SQ_CINNABAR_WATER,   {{ITEM_FRESH_WATER, 7}}},
    {QUEST_CINNABAR,       FLAG_SQ_CINNABAR_POTIONS, {{ITEM_MAX_POTION, 6}}},
    {QUEST_CINNABAR,       0, {{ITEM_ESCAPE_ROPE, 5}}},
};

struct SideShow
{
    u16 quest;
    u16 species;
};

static const struct SideShow sShows[] =
{
    {QUEST_CONTESTANT,    SPECIES_SNUBBULL},
    {QUEST_REAL_CLEFAIRY, SPECIES_CLEFAIRY},
    {QUEST_ORIGINAL_COPY, SPECIES_DITTO},
    {QUEST_PRESENTS,      SPECIES_DELIBIRD},
};

// The quest's current round.
static const struct Delivery *GetDelivery(u32 quest)
{
    for (u32 i = 0; i < ARRAY_COUNT(sDeliveries); i++)
    {
        if (sDeliveries[i].quest == quest && (sDeliveries[i].doneFlag == 0 || !FlagGet(sDeliveries[i].doneFlag)))
            return &sDeliveries[i];
    }
    return NULL;
}

static u32 GetShowSpecies(u32 quest)
{
    for (u32 i = 0; i < ARRAY_COUNT(sShows); i++)
    {
        if (sShows[i].quest == quest)
            return sShows[i].species;
    }
    return SPECIES_NONE;
}

static bool32 HasAllItems(const struct Delivery *delivery)
{
    for (u32 i = 0; i < DELIVERY_MAX_ITEMS; i++)
    {
        if (delivery->items[i].count != 0 && !CheckBagHasItem(delivery->items[i].item, delivery->items[i].count))
            return FALSE;
    }
    return TRUE;
}

// With the wild randomizer on the species may live nowhere: any Pokémon of its
// (first) type will do (plan, D2).
static bool32 IsRightMon(struct Pokemon *mon, u32 species)
{
    u32 monSpecies = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

    if (monSpecies == SPECIES_NONE || monSpecies == SPECIES_EGG)
        return FALSE;
    if (monSpecies == species)
        return TRUE;
    if (RandomizerFeatureEnabled(RANDOMIZE_WILD_MON))
    {
        enum Type type = gSpeciesInfo[species].types[0];
        return gSpeciesInfo[monSpecies].types[0] == type || gSpeciesInfo[monSpecies].types[1] == type;
    }
    return FALSE;
}

static bool32 IsRightMonInParty(u32 species)
{
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (IsRightMon(&gPlayerParty[i], species))
            return TRUE;
    }
    return FALSE;
}

// The two quests that follow the Copycat's lost doll.
static bool32 IsOpen(u32 quest)
{
    switch (quest)
    {
    case QUEST_REAL_CLEFAIRY:
        return VarGet(VAR_FAN_CLUB_CLEFAIRY) >= 2;
    case QUEST_ORIGINAL_COPY:
        return VarGet(VAR_FAN_CLUB_CLEFAIRY) >= 3;
    }
    return TRUE;
}

u32 SideDelivery_GetState(u32 quest)
{
    const struct Delivery *delivery;
    u32 species;

    switch (QuestLog_GetState(quest))
    {
    case QUEST_STATE_LOCKED:
        return IsOpen(quest) ? DELIVERY_STATE_NEW : DELIVERY_STATE_LOCKED;
    case QUEST_STATE_REWARD:
        return DELIVERY_STATE_REWARD;
    case QUEST_STATE_COMPLETED:
        return DELIVERY_STATE_DONE;
    }
    species = GetShowSpecies(quest);
    if (species != SPECIES_NONE)
        return IsRightMonInParty(species) ? DELIVERY_STATE_READY : DELIVERY_STATE_ACTIVE;
    delivery = GetDelivery(quest);
    return delivery != NULL && HasAllItems(delivery) ? DELIVERY_STATE_READY : DELIVERY_STATE_ACTIVE;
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
    ConvertIntToDecimalStringN(gStringVar1, min(CountTotalItemQuantityInBag(delivery->items[0].item), delivery->items[0].count), STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar3, delivery->items[0].count, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// The same with the names, for a quest that asks for more than one thing:
// {STR_VAR_1} is "POKé DOLL 0/1, LEMONADE 2/3".
void SideDelivery_BufferItems(u32 quest)
{
    const struct Delivery *delivery = GetDelivery(quest);
    u8 *str = gStringVar1;

    *str = EOS;
    if (delivery == NULL)
        return;
    for (u32 i = 0; i < DELIVERY_MAX_ITEMS && delivery->items[i].count != 0; i++)
    {
        const struct DeliveryItem *item = &delivery->items[i];

        if (i != 0)
            str = StringCopy(str, COMPOUND_STRING(", "));
        str = StringCopy(str, GetItemName(item->item));
        str = StringCopy(str, COMPOUND_STRING(" "));
        str = ConvertIntToDecimalStringN(str, min(CountTotalItemQuantityInBag(item->item), item->count), STR_CONV_MODE_LEFT_ALIGN, 2);
        str = StringCopy(str, COMPOUND_STRING("/"));
        str = ConvertIntToDecimalStringN(str, item->count, STR_CONV_MODE_LEFT_ALIGN, 2);
    }
}

// VAR_0x8004: the quest, READY. Takes the items and moves the quest on to its
// next round or to its prize; {STR_VAR_1} is what was handed over.
void SideDelivery_HandOver(void)
{
    const struct Delivery *delivery = GetDelivery(gSpecialVar_0x8004);
    u8 *str = gStringVar1;

    if (delivery == NULL || !HasAllItems(delivery))
        return;
    for (u32 i = 0; i < DELIVERY_MAX_ITEMS && delivery->items[i].count != 0; i++)
    {
        const struct DeliveryItem *item = &delivery->items[i];

        RemoveBagItem(item->item, item->count);
        if (i != 0)
            str = StringCopy(str, COMPOUND_STRING(" and "));
        str = ConvertIntToDecimalStringN(str, item->count, STR_CONV_MODE_LEFT_ALIGN, 2);
        str = StringCopy(str, COMPOUND_STRING(" "));
        CopyItemNameHandlePlural(item->item, str, item->count);
        str += StringLength(str);
    }
    if (delivery->doneFlag != 0)
        FlagSet(delivery->doneFlag);
    else
        QuestLog_SetState(delivery->quest, QUEST_STATE_REWARD);
}

// VAR_0x8005: the species. VAR_RESULT: MON_GIVEN_TO_PARTY, _TO_PC or MON_CANT_GIVE.
void SideQuest_GiveStoryEgg(void)
{
    gSpecialVar_Result = ScriptGiveStoryEgg(gSpecialVar_0x8005);
}

// VAR_0x8005: the species, VAR_0x8006: the level. VAR_RESULT as above.
void SideQuest_GiveStoryMon(void)
{
    gSpecialVar_Result = ScriptGiveStoryMon(gSpecialVar_0x8005, gSpecialVar_0x8006);
}

// ---- Show a Pokémon ----

// After ChoosePartyMon. VAR_0x8004: the party slot, VAR_0x8005: the quest.
// VAR_RESULT: SIDE_SHOW_*; VAR_0x8006: the species, for its cry.
void SideShow_CheckChosen(void)
{
    u32 slot = gSpecialVar_0x8004;

    if (slot >= PARTY_SIZE)
    {
        gSpecialVar_Result = SIDE_SHOW_CANCELED;
        return;
    }
    if (!IsRightMon(&gPlayerParty[slot], GetShowSpecies(gSpecialVar_0x8005)))
    {
        gSpecialVar_Result = SIDE_SHOW_WRONG;
        return;
    }
    gSpecialVar_0x8006 = GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES);
    gSpecialVar_Result = SIDE_SHOW_OK;
    QuestLog_SetState(gSpecialVar_0x8005, QUEST_STATE_REWARD);
}

// VAR_0x8005: the quest. VAR_RESULT: TRUE with the wild randomizer on, and then
// {STR_VAR_1} is the type that will do.
void SideShow_GetRandomizerType(void)
{
    gSpecialVar_Result = RandomizerFeatureEnabled(RANDOMIZE_WILD_MON) != 0;
    if (gSpecialVar_Result)
        StringCopy(gStringVar1, gTypesInfo[gSpeciesInfo[GetShowSpecies(gSpecialVar_0x8005)].types[0]].name);
}

// The quest book's text: {STR_VAR_1} is what to show.
void SideShow_BufferTarget(u32 quest)
{
    u32 species = GetShowSpecies(quest);

    if (RandomizerFeatureEnabled(RANDOMIZE_WILD_MON))
        StringCopy(StringCopy(gStringVar1, gTypesInfo[gSpeciesInfo[species].types[0]].name), COMPOUND_STRING("-type Pokémon"));
    else
        StringCopy(gStringVar1, GetSpeciesName(species));
}

static bool32 IsTileFree(s32 x, s32 y)
{
    if (MapGridGetCollisionAt(x, y))
        return FALSE;
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        const struct ObjectEvent *object = &gObjectEvents[i];

        if (object->active && !object->invisible && object->currentCoords.x == x && object->currentCoords.y == y)
            return FALSE;
    }
    return TRUE;
}

// The first Pokémon able to walk behind the player that is not a Ditto and
// whose sprite is no bigger than a person: a sheet of 64x64 frames may find no
// room in VRAM next to everything else in the Copycat's room.
static u32 GetCopyGraphicsId(void)
{
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gPlayerParty[i];
        u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
        bool32 shiny, female;

        if (species == SPECIES_NONE || species == SPECIES_EGG || species == SPECIES_DITTO
         || species == SPECIES_UNOWN || GetMonData(mon, MON_DATA_HP) == 0)
            continue;
        shiny = IsMonShiny(mon);
        female = GetMonGender(mon) == MON_FEMALE;
        if (SpeciesToGraphicsInfo(species, shiny, female)->oam->size <= ST_OAM_SIZE_2)
            return GetGraphicsIdForMon(species, shiny, female);
    }
    return OBJ_EVENT_GFX_SPECIES(DITTO);
}

// The Copycat's scene: a free tile next to her for the player's Ditto
// (VAR_0x8008, VAR_0x8009) and what it turns into (OBJ_EVENT_GFX_VAR_0).
void SideShow_PrepareCopycat(void)
{
    static const s8 sOffsets[][2] = {{1, 0}, {-1, 0}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};
    const struct ObjectEvent *copycat = &gObjectEvents[GetObjectEventIdByLocalId(LOCALID_COPYCAT)];
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sOffsets) - 1; i++)
    {
        if (IsTileFree(copycat->currentCoords.x + sOffsets[i][0], copycat->currentCoords.y + sOffsets[i][1]))
            break;
    }
    gSpecialVar_0x8008 = copycat->currentCoords.x + sOffsets[i][0] - MAP_OFFSET;
    gSpecialVar_0x8009 = copycat->currentCoords.y + sOffsets[i][1] - MAP_OFFSET;
    VarSet(VAR_OBJ_GFX_ID_0, GetCopyGraphicsId());
}
