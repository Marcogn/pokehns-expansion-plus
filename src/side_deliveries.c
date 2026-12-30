#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "item.h"
#include "kanto_quests.h"
#include "nuzlocke.h"
#include "pokemon.h"
#include "quest_log.h"
#include "randomizer.h"
#include "script_movement.h"
#include "script_pokemon_util.h"
#include "side_deliveries.h"
#include "string_util.h"
#include "wild_encounter_ow.h"
#include "text.h"
#include "constants/region_map_sections.h"
#include "battle_main.h"
#include "challenge_menu.h"
#include "field_effect.h"
#include "follower_helper.h"
#include "heal_location.h"
#include "overworld.h"
#include "pokemon_storage_system.h"
#include "constants/contest.h"
#include "constants/field_effects.h"
#include "constants/heal_locations.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"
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
    {QUEST_MAGIKARP,      SPECIES_MAGIKARP},  // at a level: CheckShownMon
    {QUEST_GUIDING_LIGHT, SPECIES_AMPHAROS},  // raised: CheckShownMon
    {QUEST_HELP_WANTED,   SPECIES_CHANSEY}, // this one is given away: HelpWanted_*, below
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

// ---- A Shining Memory ----

// Every shiny the game hands out for certain is met at Lv. 5, in a town where
// nothing wild is that low, but for the last three of the TcloneR's (Lv. 50).
static const metloc_u8_t sShinyGiftPlaces[] =
{
    MAPSEC_NEW_BARK_TOWN,    // the starter
    MAPSEC_CHERRYGROVE_CITY, // Cody's Larvitar
    MAPSEC_VERMILION_CITY,   // Cara's Dratini
    MAPSEC_AZALEA_TOWN,      // from here on the TcloneR's scientists
    MAPSEC_MAHOGANY_TOWN,
    MAPSEC_ROCKET_HIDEOUT_HNS,
    MAPSEC_GOLDENROD_CITY,
    MAPSEC_CERULEAN_CITY,
    MAPSEC_SAFFRON_CITY,
    MAPSEC_PALLET_TOWN,
};

// Only what the player caught counts (plan, D10): the Eggs of the old Elite
// Four and Blaine's are shiny for certain, and would make the quest a gift.
static bool32 WasCaughtByPlayer(struct Pokemon *mon)
{
    u32 metLevel = GetMonData(mon, MON_DATA_MET_LEVEL);
    u32 metLocation = GetMonData(mon, MON_DATA_MET_LOCATION);
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    u8 otName[PLAYER_NAME_LENGTH + 1];

    if (metLevel == 0 || metLocation == METLOC_IN_GAME_TRADE)
        return FALSE;
    GetMonData(mon, MON_DATA_OT_NAME, otName);
    if (IsOtherTrainer(GetMonData(mon, MON_DATA_OT_ID), otName))
        return FALSE;
    if (metLevel != 5 && !(metLevel == 50 && (species == SPECIES_WEEZING || species == SPECIES_ARBOK
                                           || species == SPECIES_MEOWTH || species == SPECIES_PERSIAN)))
        return TRUE;
    for (u32 i = 0; i < ARRAY_COUNT(sShinyGiftPlaces); i++)
    {
        if (metLocation == sShinyGiftPlaces[i])
            return FALSE;
    }
    return TRUE;
}

static u32 CheckShinyMon(struct Pokemon *mon)
{
    if (GetMonData(mon, MON_DATA_SPECIES_OR_EGG) == SPECIES_EGG)
        return SIDE_SHOW_NOT_CAUGHT;
    if (!IsMonShiny(mon))
        return SIDE_SHOW_WRONG;
    // Any Gyarados: with level scaling on nothing tells the Lake's red one.
    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_GYARADOS)
        return SIDE_SHOW_GYARADOS;
    return WasCaughtByPlayer(mon) ? SIDE_SHOW_OK : SIDE_SHOW_NOT_CAUGHT;
}

// ---- Contest Star ----

// By Contest category, as the Contests themselves reward them (contest.c).
static const u16 sContestScarves[CONTEST_CATEGORIES_COUNT] =
{
    [CONTEST_CATEGORY_COOL]   = ITEM_RED_SCARF,
    [CONTEST_CATEGORY_BEAUTY] = ITEM_BLUE_SCARF,
    [CONTEST_CATEGORY_CUTE]   = ITEM_PINK_SCARF,
    [CONTEST_CATEGORY_SMART]  = ITEM_GREEN_SCARF,
    [CONTEST_CATEGORY_TOUGH]  = ITEM_YELLOW_SCARF,
};

// The scarf of the category where it went furthest; ITEM_NONE without a ribbon.
static u32 GetContestScarf(struct Pokemon *mon)
{
    u32 best = 0, scarf = ITEM_NONE;

    for (u32 i = 0; i < CONTEST_CATEGORIES_COUNT; i++)
    {
        u32 rank = GetMonData(mon, MON_DATA_COOL_RIBBON + i);

        if (rank > best)
        {
            best = rank;
            scarf = sContestScarves[i];
        }
    }
    return scarf;
}

// ---- A Mighty Flash ----

// Met as a Mareep or a Flaaffy. The level alone does not tell: level scaling,
// alphas and the DexNav take the Flaaffy of Route 43 well past Lv. 30. Where
// the two are wild there is no Ampharos, not even a Trainer's for the TcloneR.
static bool32 WasRaisedToAmpharos(struct Pokemon *mon)
{
    if (GetMonData(mon, MON_DATA_MET_LEVEL) < GUIDING_LIGHT_MET_BELOW)
        return TRUE;
    switch (GetMonData(mon, MON_DATA_MET_LOCATION))
    {
    case MAPSEC_ROUTE_31:
    case MAPSEC_ROUTE_32:
    case MAPSEC_ROUTE_43:
        return TRUE;
    }
    return FALSE;
}

// SIDE_SHOW_* of a party slot for a "show me" quest.
static u32 CheckShownMon(u32 quest, struct Pokemon *mon)
{
    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
        return SIDE_SHOW_WRONG;
    switch (quest)
    {
    case QUEST_SHINING_MEMORY:
        return CheckShinyMon(mon);
    case QUEST_CONTEST_STAR:
        return GetContestScarf(mon) != ITEM_NONE ? SIDE_SHOW_OK : SIDE_SHOW_WRONG;
    }
    if (!IsRightMon(mon, GetShowSpecies(quest)))
        return SIDE_SHOW_WRONG;
    if (quest == QUEST_MAGIKARP && GetMonData(mon, MON_DATA_LEVEL) < MAGIKARP_QUEST_LEVEL)
        return SIDE_SHOW_LOW_LEVEL;
    if (quest == QUEST_GUIDING_LIGHT && !WasRaisedToAmpharos(mon))
        return SIDE_SHOW_NOT_RAISED;
    return SIDE_SHOW_OK;
}

static bool32 IsRightMonInParty(u32 quest)
{
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (CheckShownMon(quest, &gPlayerParty[i]) == SIDE_SHOW_OK)
            return TRUE;
    }
    return FALSE;
}

// What has to happen before somebody asks.
static bool32 IsOpen(u32 quest)
{
    switch (quest)
    {
    case QUEST_REAL_CLEFAIRY:
        return VarGet(VAR_FAN_CLUB_CLEFAIRY) >= 2;
    case QUEST_ORIGINAL_COPY:
        return VarGet(VAR_FAN_CLUB_CLEFAIRY) >= 3;
    case QUEST_HELP_WANTED:
        // One Type without Normal can't have a Chansey in the party: the Center
        // would stay closed for the whole game. The same with a party of one:
        // she never takes the last Pokémon that can battle.
        return DoesSpeciesPassOneTypeChallenge(SPECIES_CHANSEY) && GetMaxPartySize() > 1;
    case QUEST_TOWER_SHADOW:
        // The Elder too: the monks hide while the shadow is there, and he gives Flash.
        return FlagGet(FLAG_BADGE01_GET) && FlagGet(FLAG_RECEIVED_HM_FLASH) && VarGet(VAR_SPROUT_TOWER) >= 1;
    case QUEST_FLICKERING_LIGHTS:
        // No Gen 3 species before the title (plan, D1).
        return FlagGet(FLAG_IS_CHAMPION) && VarGet(VAR_KANTO_ROCKET_STORY_STATE) >= 7;
    case QUEST_RAGING_BULL:
        // The farm's own Miltank first: until she is well there is no milk to miss.
        // Then Jasmine: between the two the farm sells its milk (#335).
        return VarGet(VAR_ROUTE39_BARN) >= 5 && FlagGet(FLAG_BADGE06_GET);
    case QUEST_GUIDING_LIGHT:
        // Amphy is well again: before that the sailor only talks of the Trainers.
        return VarGet(VAR_OLIVINE_CITY_STATE) >= 5;
    case QUEST_FOG_SHADOW:
        // His own quest first, and the cape free: Misty's date and Suicune's
        // battle happen on the same tiles.
        return VarGet(VAR_BILLS_GRANDPA) >= 6 && VarGet(VAR_SUICUNE_ENCOUNTERS) >= 8
            && VarGet(VAR_CERULEAN_CITY_STATE) >= 3;
    case QUEST_LIVING_FOSSILS:
        return FlagGet(FLAG_DEFEATED_PEWTER_GYM);
    case QUEST_GARBAGE:
        return CountKantoGymsBeaten() >= GARBAGE_BADGES;
    case QUEST_CAT_BURGLARS:
        // The Underground Path too: the chase ends in it.
        return FlagGet(FLAG_DEFEATED_CERULEAN_GYM) && FlagGet(FLAG_RETURNED_MACHINE_PART);
    case QUEST_MAROWAK:
        // The machine part too: until then the director of the radio only despairs.
        return CountKantoGymsBeaten() >= MAROWAK_BADGES && FlagGet(FLAG_RETURNED_MACHINE_PART);
    case QUEST_HOT_TRACKS:
        return CountKantoGymsBeaten() >= HOT_TRACKS_BADGES;
    case QUEST_BLUE_TEA:
        return CountKantoGymsBeaten() >= BLUE_TEA_BADGES;
    case QUEST_CONTEST_STAR:
        // One request at a time in the same lobby. A One Type challenge that
        // can't have what the lady asks for must not close the judge's too. In a
        // Nuzlocke the areas where it lives may be used up: having said yes is enough.
        return QuestLog_GetState(QUEST_CONTESTANT) == QUEST_STATE_COMPLETED
            || !DoesSpeciesPassOneTypeChallenge(GetShowSpecies(QUEST_CONTESTANT))
            || (IsNuzlockeActive() && QuestLog_GetState(QUEST_CONTESTANT) >= QUEST_STATE_ACTIVE);
    }
    return TRUE;
}

// ---- Living Fossils ----

struct Fossil
{
    u16 species;
    u16 evolution;
};

// FOSSIL_* order; the quest book's subquests follow it.
static const struct Fossil sFossils[QUEST_FOSSILS_SUBQUEST_COUNT] =
{
    [FOSSIL_OMANYTE]    = {SPECIES_OMANYTE, SPECIES_OMASTAR},
    [FOSSIL_KABUTO]     = {SPECIES_KABUTO, SPECIES_KABUTOPS},
    [FOSSIL_AERODACTYL] = {SPECIES_AERODACTYL, SPECIES_NONE},
    [FOSSIL_LILEEP]     = {SPECIES_LILEEP, SPECIES_CRADILY},
    [FOSSIL_ANORITH]    = {SPECIES_ANORITH, SPECIES_ARMALDO},
};

// With the gift randomizer on a fossil revives as anything: whatever shares the
// type that is not Rock will do (plan, D2).
static bool32 IsFossilMon(struct Pokemon *mon, u32 fossil)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

    if (species == SPECIES_NONE || species == SPECIES_EGG)
        return FALSE;
    if (species == sFossils[fossil].species || species == sFossils[fossil].evolution)
        return TRUE;
    if (RandomizerFeatureEnabled(RANDOMIZE_FIXED_MON))
    {
        enum Type type = gSpeciesInfo[sFossils[fossil].species].types[1];
        return gSpeciesInfo[species].types[0] == type || gSpeciesInfo[species].types[1] == type;
    }
    return FALSE;
}

// The first one in the party the scientist has not seen yet.
static u32 FindNewFossil(u32 *slot)
{
    for (u32 fossil = 0; fossil < ARRAY_COUNT(sFossils); fossil++)
    {
        if (QuestLog_IsSubquestDone(QUEST_LIVING_FOSSILS, fossil))
            continue;
        for (u32 i = 0; i < PARTY_SIZE; i++)
        {
            if (!IsFossilMon(&gPlayerParty[i], fossil))
                continue;
            if (slot != NULL)
                *slot = i;
            return fossil;
        }
    }
    return FOSSIL_NONE;
}

u32 Fossils_CountMissing(void)
{
    return ARRAY_COUNT(sFossils) - QuestLog_CountSubquestsDone(QUEST_LIVING_FOSSILS);
}

// VAR_RESULT: FOSSIL_*, now seen; VAR_0x8006 its species, for the cry. The last
// one moves the quest on to its prize.
void Fossils_ShowNext(void)
{
    u32 slot = 0;
    u32 fossil = FindNewFossil(&slot);

    gSpecialVar_Result = fossil;
    if (fossil == FOSSIL_NONE)
        return;
    gSpecialVar_0x8006 = GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES);
    QuestLog_SetSubquestDone(QUEST_LIVING_FOSSILS, fossil);
    if (Fossils_CountMissing() == 0)
        QuestLog_SetState(QUEST_LIVING_FOSSILS, QUEST_STATE_REWARD);
}

// {STR_VAR_1}: how many are left. VAR_RESULT: TRUE if any type will do.
void Fossils_BufferMissing(void)
{
    ConvertIntToDecimalStringN(gStringVar1, Fossils_CountMissing(), STR_CONV_MODE_LEFT_ALIGN, 1);
    gSpecialVar_Result = RandomizerFeatureEnabled(RANDOMIZE_FIXED_MON) != 0;
}

// ---- From Zero to 68 ----

// An Egg hatches at a met level of 0: raised from the start, so it counts.
static u32 CheckFromZeroMon(struct Pokemon *mon)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

    if (species == SPECIES_NONE || species == SPECIES_EGG || GetMonData(mon, MON_DATA_MET_LEVEL) > FROM_ZERO_MAX_MET_LEVEL)
        return SIDE_SHOW_WRONG;
    return GetMonData(mon, MON_DATA_LEVEL) >= FROM_ZERO_LEVEL ? SIDE_SHOW_OK : SIDE_SHOW_LOW_LEVEL;
}

static bool32 IsFromZeroMonInParty(void)
{
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (CheckFromZeroMon(&gPlayerParty[i]) == SIDE_SHOW_OK)
            return TRUE;
    }
    return FALSE;
}

// After ChoosePartyMon. VAR_0x8004: the party slot. VAR_RESULT: SIDE_SHOW_*;
// VAR_0x8006: the species, for its cry.
void FromZero_CheckChosen(void)
{
    u32 slot = gSpecialVar_0x8004;

    if (slot >= PARTY_SIZE)
    {
        gSpecialVar_Result = SIDE_SHOW_CANCELED;
        return;
    }
    gSpecialVar_0x8006 = GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES);
    gSpecialVar_Result = CheckFromZeroMon(&gPlayerParty[slot]);
    if (gSpecialVar_Result == SIDE_SHOW_OK)
        QuestLog_SetState(QUEST_FROM_ZERO, QUEST_STATE_REWARD);
}

u32 SideDelivery_GetState(u32 quest)
{
    const struct Delivery *delivery;

    switch (QuestLog_GetState(quest))
    {
    case QUEST_STATE_LOCKED:
        return IsOpen(quest) ? DELIVERY_STATE_NEW : DELIVERY_STATE_LOCKED;
    case QUEST_STATE_REWARD:
        return DELIVERY_STATE_REWARD;
    case QUEST_STATE_COMPLETED:
        return DELIVERY_STATE_DONE;
    }
    if (quest == QUEST_LIVING_FOSSILS)
        return FindNewFossil(NULL) != FOSSIL_NONE ? DELIVERY_STATE_READY : DELIVERY_STATE_ACTIVE;
    if (quest == QUEST_FROM_ZERO)
        return IsFromZeroMonInParty() ? DELIVERY_STATE_READY : DELIVERY_STATE_ACTIVE;
    if (quest == QUEST_SHINING_MEMORY || quest == QUEST_CONTEST_STAR || GetShowSpecies(quest) != SPECIES_NONE)
        return IsRightMonInParty(quest) ? DELIVERY_STATE_READY : DELIVERY_STATE_ACTIVE;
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
// VAR_RESULT: SIDE_SHOW_*; VAR_0x8006: the species, for its cry; VAR_0x8008:
// Contest Star's scarf.
void SideShow_CheckChosen(void)
{
    u32 slot = gSpecialVar_0x8004;
    u32 quest = gSpecialVar_0x8005;

    if (slot >= PARTY_SIZE)
    {
        gSpecialVar_Result = SIDE_SHOW_CANCELED;
        return;
    }
    gSpecialVar_Result = CheckShownMon(quest, &gPlayerParty[slot]);
    if (gSpecialVar_Result != SIDE_SHOW_OK)
        return;
    gSpecialVar_0x8006 = GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES);
    // No REWARD state for Contest Star: the prize depends on the Pokémon, so
    // with a full Bag it has to be shown again.
    if (quest == QUEST_CONTEST_STAR)
        gSpecialVar_0x8008 = GetContestScarf(&gPlayerParty[slot]);
    else
        QuestLog_SetState(quest, QUEST_STATE_REWARD);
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

// A free tile next to somebody: VAR_0x8008, VAR_0x8009.
static void FindFreeTileNextTo(u32 localId)
{
    static const s8 sOffsets[][2] = {{1, 0}, {-1, 0}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};
    const struct ObjectEvent *npc = &gObjectEvents[GetObjectEventIdByLocalId(localId)];
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sOffsets) - 1; i++)
    {
        if (IsTileFree(npc->currentCoords.x + sOffsets[i][0], npc->currentCoords.y + sOffsets[i][1]))
            break;
    }
    gSpecialVar_0x8008 = npc->currentCoords.x + sOffsets[i][0] - MAP_OFFSET;
    gSpecialVar_0x8009 = npc->currentCoords.y + sOffsets[i][1] - MAP_OFFSET;
}

// The Copycat's scene: a tile for the player's Ditto and what it turns into
// (OBJ_EVENT_GFX_VAR_0).
void SideShow_PrepareCopycat(void)
{
    FindFreeTileNextTo(LOCALID_COPYCAT);
    VarSet(VAR_OBJ_GFX_ID_0, GetCopyGraphicsId());
}

// The same for the Ampharos of A Mighty Flash. VAR_0x8004: its party slot.
void SideShow_PrepareFlash(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];

    FindFreeTileNextTo(LOCALID_LIGHTHOUSE_SAILOR);
    VarSet(VAR_OBJ_GFX_ID_0, GetGraphicsIdForMon(GetMonData(mon, MON_DATA_SPECIES), IsMonShiny(mon), GetMonGender(mon) == MON_FEMALE));
}

// VAR_0x8005: a local id, VAR_0x8006: SIDE_EMOTE_*. The balloon of the
// Pokémon that walks behind the player; wait with waitfieldeffect FLDEFF_EMOTE.
void SideQuest_Emote(void)
{
    static const u8 sEmotes[] =
    {
        [SIDE_EMOTE_THINKING] = FOLLOWER_EMOTION_PENSIVE,
        [SIDE_EMOTE_LOVE]     = FOLLOWER_EMOTION_LOVE,
        [SIDE_EMOTE_SAD]      = FOLLOWER_EMOTION_SAD,
        [SIDE_EMOTE_HAPPY]    = FOLLOWER_EMOTION_HAPPY,
        [SIDE_EMOTE_ANGRY]    = FOLLOWER_EMOTION_ANGRY,
    };

    gFieldEffectArguments[0] = gSpecialVar_0x8005;
    gFieldEffectArguments[1] = gSaveBlock1Ptr->location.mapNum;
    gFieldEffectArguments[2] = gSaveBlock1Ptr->location.mapGroup;
    gFieldEffectArguments[7] = sEmotes[gSpecialVar_0x8006];
    FieldEffectStart(FLDEFF_EMOTE);
}

// ---- Help Wanted: the Fuchsia City Pokémon Center ----

// Closed for old saves too (plan, D11).
static bool32 IsFuchsiaCenterClosed(void)
{
    switch (SideDelivery_GetState(QUEST_HELP_WANTED))
    {
    case DELIVERY_STATE_LOCKED:
    case DELIVERY_STATE_REWARD:
    case DELIVERY_STATE_DONE:
        return FALSE;
    }
    return TRUE;
}

void HelpWanted_IsCenterClosed(void)
{
    gSpecialVar_Result = IsFuchsiaCenterClosed();
}

// The Center sets no respawn while it is closed, but a save from before the
// quest may have it already: move it to Celadon, or to the harbour if the
// player never saw Celadon.
void HelpWanted_FixLastHealLocation(void)
{
    const struct HealLocation *fuchsia = GetHealLocation(HEAL_LOCATION_FUCHSIA_CITY_HNS);
    const struct WarpData *last = &gSaveBlock1Ptr->lastHealLocation;

    if (last->mapGroup != fuchsia->mapGroup || last->mapNum != fuchsia->mapNum || !IsFuchsiaCenterClosed())
        return;
    SetLastHealLocationWarp(FlagGet(FLAG_VISITED_CELADON_CITY) ? HEAL_LOCATION_CELADON_CITY_HNS : HEAL_LOCATION_VERMILION_CITY_HNS);
}

// VAR_RESULT: TRUE if only one Pokémon in the party will do; VAR_0x8004: its slot.
// With random wild Pokémon it may be one the player never meant to give away:
// she only names a Chansey, so the player always picks it.
void HelpWanted_FindOnlyOne(void)
{
    u32 count = 0;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (IsRightMon(&gPlayerParty[i], SPECIES_CHANSEY))
        {
            gSpecialVar_0x8004 = i;
            count++;
        }
    }
    gSpecialVar_Result = count == 1 && !RandomizerFeatureEnabled(RANDOMIZE_WILD_MON);
}

// VAR_0x8004: the party slot. VAR_RESULT: SIDE_SHOW_*. Changes nothing.
void HelpWanted_CheckChosen(void)
{
    u32 slot = gSpecialVar_0x8004;

    gSpecialVar_Result = SIDE_SHOW_LAST_ABLE;
    if (slot >= PARTY_SIZE)
    {
        gSpecialVar_Result = SIDE_SHOW_CANCELED;
        return;
    }
    if (!IsRightMon(&gPlayerParty[slot], SPECIES_CHANSEY))
    {
        gSpecialVar_Result = SIDE_SHOW_WRONG;
        return;
    }
    if (GetMonData(&gPlayerParty[slot], MON_DATA_HELD_ITEM) != ITEM_NONE)
    {
        gSpecialVar_Result = SIDE_SHOW_HAS_ITEM;
        return;
    }
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        u32 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);

        if (i != slot && species != SPECIES_NONE && species != SPECIES_EGG && GetMonData(&gPlayerParty[i], MON_DATA_HP) != 0)
            gSpecialVar_Result = SIDE_SHOW_OK;
    }
}

// VAR_0x8004: the party slot, checked. {STR_VAR_1}: its name.
void HelpWanted_TakeMon(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];

    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    ZeroMonData(mon);
    CompactPartySlots();
    CalculatePlayerPartyCount();
    QuestLog_SetState(QUEST_HELP_WANTED, QUEST_STATE_REWARD);
    UpdateFollowingPokemon();
}

// ---- Battles with one Pokémon ----

// After setwildbattle, which the randomizer may have changed: VAR_0x8006 is the
// species that will really be fought, for its cry.
void SideBattle_GetEnemy(void)
{
    gSpecialVar_0x8006 = GetMonData(&gEnemyParty[0], MON_DATA_SPECIES);
}

// {STR_VAR_1}: what the engineer calls it.
void SideBattle_BufferManectric(void)
{
    if (RandomizerFeatureEnabled(RANDOMIZE_FIXED_MON))
        StringCopy(gStringVar1, COMPOUND_STRING("wild POKéMON"));
    else
        StringCopy(gStringVar1, GetSpeciesName(SPECIES_MANECTRIC));
}

// ---- Alphas of a quest ----

static EWRAM_DATA u32 sQuestAlphaPersonality = 0;

// After setwildbattle, last before dowildbattle: the Pokémon is an alpha, in
// all that one on the map would be (bit, Hidden Ability, move, raised stats).
void SideBattle_MakeAlpha(void)
{
    MakeMonAlpha(&gEnemyParty[0]);
    QueueAlphaStatBoost();
    sQuestAlphaPersonality = GetMonData(&gEnemyParty[0], MON_DATA_PERSONALITY);
}

bool32 SideBattle_IsQuestAlpha(struct Pokemon *mon)
{
    return sQuestAlphaPersonality != 0 && GetMonData(mon, MON_DATA_PERSONALITY) == sQuestAlphaPersonality;
}

bool32 SideBattle_IsAlphaObject(const struct ObjectEvent *objectEvent)
{
    if (!objectEvent->active)
        return FALSE;
    switch ((objectEvent->mapGroup << 8) | objectEvent->mapNum)
    {
    case MAP_ROUTE39_HNS:
        return objectEvent->localId == LOCALID_R39_TAUROS;
    case MAP_NATIONAL_PARK_NORMAL_HNS:
        return objectEvent->localId == LOCALID_PARK_ALPHA_BEEDRILL;
    case MAP_ROUTE25_HNS:
        return objectEvent->localId == LOCALID_ROUTE25_DRAGONITE;
    }
    return FALSE;
}

// ---- A Pokémon that charges at the player ----

#define CHARGE_MAX_STEPS 32

static EWRAM_DATA u8 sChargeMovement[CHARGE_MAX_STEPS + 1] = {0};

static struct ObjectEvent *GetPlayerObject(void)
{
    return &gObjectEvents[gPlayerAvatar.objectEventId];
}

static enum Direction GetDirectionTowards(const struct ObjectEvent *from, const struct ObjectEvent *to)
{
    s32 dx = to->currentCoords.x - from->currentCoords.x;
    s32 dy = to->currentCoords.y - from->currentCoords.y;

    if (abs(dx) > abs(dy))
        return dx > 0 ? DIR_EAST : DIR_WEST;
    return dy > 0 ? DIR_SOUTH : DIR_NORTH;
}

static void StartChargeMovement(u32 localId, u32 count)
{
    sChargeMovement[count] = MOVEMENT_ACTION_STEP_END;
    ScriptMovement_StartObjectMovementScript(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, sChargeMovement);
}

// VAR_0x8005: a local id. It and the player look at each other, and it paws the
// ground. Wait with waitmovement and the local id, as for the two below.
void SideBattle_Paw(void)
{
    u32 id = GetObjectEventIdByLocalId(gSpecialVar_0x8005);
    u32 i;

    if (id >= OBJECT_EVENTS_COUNT)
        return;
    ObjectEventTurn(GetPlayerObject(), GetDirectionTowards(GetPlayerObject(), &gObjectEvents[id]));
    for (i = 0; i < 6; i++)
        sChargeMovement[i] = GetWalkInPlaceFastMovementAction(GetDirectionTowards(&gObjectEvents[id], GetPlayerObject()));
    StartChargeMovement(gSpecialVar_0x8005, i);
}

// Along one axis, then the other, to a tile. Returns how many steps, and
// through how many blocked tiles.
static u32 PlanPath(const struct ObjectEvent *object, s16 toX, s16 toY, bool32 verticalFirst, u32 *blocked)
{
    s16 x = object->currentCoords.x;
    s16 y = object->currentCoords.y;
    u32 count = 0;

    *blocked = 0;
    while ((x != toX || y != toY) && count < CHARGE_MAX_STEPS - 1)
    {
        enum Direction direction;

        if (x == toX || (verticalFirst && y != toY))
            direction = toY > y ? DIR_SOUTH : DIR_NORTH;
        else
            direction = toX > x ? DIR_EAST : DIR_WEST;
        sChargeMovement[count++] = GetWalkFasterMovementAction(direction);
        MoveCoords(direction, &x, &y);
        if (MapGridGetCollisionAt(x, y))
            (*blocked)++;
        if (GetObjectEventIdByXY(x, y) != OBJECT_EVENTS_COUNT)
            *blocked += CHARGE_MAX_STEPS; // not through the player or anybody else
    }
    return count;
}

static void MoveToSide(enum Direction side, u32 distance, s16 *x, s16 *y)
{
    *x = GetPlayerObject()->currentCoords.x;
    *y = GetPlayerObject()->currentCoords.y;
    for (u32 i = 0; i < distance; i++)
        MoveCoords(side, x, y);
}

// Up to the player's side, or straight down on them. An alpha stops one tile
// short, and never comes from below: its sprite is big enough to hide the player.
static void ChargeAtPlayer(u32 localId, bool32 flies)
{
    static const enum Direction sSides[] = {DIR_NORTH, DIR_WEST, DIR_EAST};
    struct ObjectEvent *object = &gObjectEvents[GetObjectEventIdByLocalId(localId)];
    struct ObjectEvent *player = GetPlayerObject();
    u32 distance = SideBattle_IsAlphaObject(object) ? 2 : 1;
    enum Direction bestSide = DIR_NONE;
    bool32 bestVertical = FALSE;
    u32 bestCost = UINT32_MAX;
    u32 count;
    u32 blocked;
    s16 x, y;

    for (u32 i = 0; i < ARRAY_COUNT(sSides) * 2; i++)
    {
        u32 cost;

        // From above only when already in line, or it would look like a detour.
        if (sSides[i / 2] == DIR_NORTH && object->currentCoords.x != player->currentCoords.x)
            continue;
        MoveToSide(sSides[i / 2], distance, &x, &y);
        cost = PlanPath(object, x, y, i % 2 == 0, &blocked);
        if (flies)
            blocked = blocked / CHARGE_MAX_STEPS * CHARGE_MAX_STEPS;
        cost += blocked * CHARGE_MAX_STEPS;
        if (cost < bestCost)
        {
            bestCost = cost;
            bestSide = sSides[i / 2];
            bestVertical = i % 2 == 0;
        }
    }
    MoveToSide(bestSide, distance, &x, &y);
    count = PlanPath(object, x, y, bestVertical, &blocked);
    sChargeMovement[count++] = GetFaceDirectionMovementAction(GetOppositeDirection(bestSide));
    ObjectEventTurn(player, bestSide);
    StartChargeMovement(localId, count);
}

// VAR_0x8005: a local id, on the screen.
void SideBattle_Charge(void)
{
    if (GetObjectEventIdByLocalId(gSpecialVar_0x8005) < OBJECT_EVENTS_COUNT)
        ChargeAtPlayer(gSpecialVar_0x8005, FALSE);
}

// VAR_0x8005: a local id with no object yet. It comes flying from past the edge
// of the screen, over anything, and the player turns to it. VAR_0x8006, 0 to 2:
// which of the sides the player is not facing (somebody is talking there).
void SideBattle_FlyIn(void)
{
    static const u8 sSides[][3] =
    {
        [DIR_NONE]  = {DIR_EAST, DIR_WEST, DIR_NORTH},
        [DIR_SOUTH] = {DIR_EAST, DIR_WEST, DIR_NORTH},
        [DIR_NORTH] = {DIR_WEST, DIR_EAST, DIR_SOUTH},
        [DIR_WEST]  = {DIR_NORTH, DIR_SOUTH, DIR_EAST},
        [DIR_EAST]  = {DIR_SOUTH, DIR_NORTH, DIR_WEST},
    };
    // As the scene starts: later the player looks at the last one that came.
    static EWRAM_DATA u8 sNpcSide = 0;
    struct ObjectEvent *player = GetPlayerObject();
    enum Direction side;
    s16 x = player->currentCoords.x;
    s16 y = player->currentCoords.y;

    if (gSpecialVar_0x8006 == 0)
        sNpcSide = player->facingDirection;
    side = sSides[sNpcSide <= DIR_EAST ? sNpcSide : DIR_NONE][min(gSpecialVar_0x8006, 2)];
    for (u32 i = 0; i < (side == DIR_NORTH || side == DIR_SOUTH ? 7 : 9); i++)
        MoveCoords(side, &x, &y);
    SetObjEventTemplateCoords(gSpecialVar_0x8005, x - MAP_OFFSET, y - MAP_OFFSET);
    if (TrySpawnObjectEvent(gSpecialVar_0x8005, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup) >= OBJECT_EVENTS_COUNT)
        return; // no room: the battle comes all the same
    ChargeAtPlayer(gSpecialVar_0x8005, TRUE);
}
