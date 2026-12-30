#include "global.h"
#include "event_data.h"
#include "heal_location.h"
#include "overworld.h"
#include "item.h"
#include "pokemon.h"
#include "quest_log.h"
#include "side_deliveries.h"
#include "string_util.h"
#include "test/test.h"
#include "constants/heal_locations.h"
#include "constants/items.h"
#include "constants/quests.h"
#include "constants/region_map_sections.h"
#include "constants/side_quests.h"

// Specials: only the scripts call them.
void SideDelivery_HandOver(void);
void SideShow_CheckChosen(void);
void HelpWanted_CheckChosen(void);
void HelpWanted_IsCenterClosed(void);
void HelpWanted_FixLastHealLocation(void);
void HelpWanted_FindOnlyOne(void);
void HelpWanted_TakeMon(void);
void FromZero_CheckChosen(void);
void Fossils_ShowNext(void);

static void MakeMon(u32 slot, u32 species, u32 level)
{
    CreateMonWithIVs(&gPlayerParty[slot], species, level, 0x12345678, OTID_STRUCT_PLAYER_ID, 0);
    SetMonData(&gPlayerParty[slot], MON_DATA_OT_NAME, gSaveBlock2Ptr->playerName);
    SetMonData(&gPlayerParty[slot], MON_DATA_OT_GENDER, &gSaveBlock2Ptr->playerGender);
    CalculatePlayerPartyCount();
}

static u32 Show(u32 quest, u32 slot)
{
    gSpecialVar_0x8004 = slot;
    gSpecialVar_0x8005 = quest;
    SideShow_CheckChosen();
    return gSpecialVar_Result;
}

TEST("Deliveries: the items asked for are taken, all of them or none")
{
    static const struct { u16 quest, item, count; } sDeliveries[] =
    {
        { QUEST_FOREST_FRIENDS, ITEM_REPEL, 3 },
        { QUEST_SEA_OF_MILK, ITEM_MOOMOO_MILK, 6 },
        { QUEST_FAMOUS_SOUP, ITEM_TINY_MUSHROOM, 5 },
    };

    for (u32 i = 0; i < ARRAY_COUNT(sDeliveries); i++)
    {
        u32 quest = sDeliveries[i].quest, item = sDeliveries[i].item, count = sDeliveries[i].count;

        EXPECT_EQ(SideDelivery_GetState(quest), DELIVERY_STATE_NEW);
        QuestLog_SetState(quest, QUEST_STATE_ACTIVE);
        AddBagItem(item, count - 1);
        EXPECT_EQ(SideDelivery_GetState(quest), DELIVERY_STATE_ACTIVE);
        gSpecialVar_0x8004 = quest;
        SideDelivery_HandOver();
        EXPECT(CheckBagHasItem(item, count - 1));
        AddBagItem(item, 2);
        EXPECT_EQ(SideDelivery_GetState(quest), DELIVERY_STATE_READY);
        SideDelivery_HandOver();
        EXPECT(CheckBagHasItem(item, 1));
        EXPECT(!CheckBagHasItem(item, 2));
        EXPECT_EQ(SideDelivery_GetState(quest), DELIVERY_STATE_REWARD);
        QuestLog_SetState(quest, QUEST_STATE_COMPLETED);
        EXPECT_EQ(SideDelivery_GetState(quest), DELIVERY_STATE_DONE);
    }
}

TEST("Deliveries: two items at once (MOON DANCE), three rounds (CINNABAR)")
{
    static const u16 sRounds[][2] = { { ITEM_FRESH_WATER, 7 }, { ITEM_MAX_POTION, 6 }, { ITEM_ESCAPE_ROPE, 5 } };

    QuestLog_SetState(QUEST_MOON_DANCE, QUEST_STATE_ACTIVE);
    AddBagItem(ITEM_POKE_DOLL, 1);
    EXPECT_EQ(SideDelivery_GetState(QUEST_MOON_DANCE), DELIVERY_STATE_ACTIVE);
    AddBagItem(ITEM_LEMONADE, 3);
    EXPECT_EQ(SideDelivery_GetState(QUEST_MOON_DANCE), DELIVERY_STATE_READY);

    QuestLog_SetState(QUEST_CINNABAR, QUEST_STATE_ACTIVE);
    gSpecialVar_0x8004 = QUEST_CINNABAR;
    for (u32 i = 0; i < ARRAY_COUNT(sRounds); i++)
    {
        EXPECT_EQ(SideDelivery_GetState(QUEST_CINNABAR), DELIVERY_STATE_ACTIVE);
        AddBagItem(sRounds[i][0], sRounds[i][1]);
        EXPECT_EQ(SideDelivery_GetState(QUEST_CINNABAR), DELIVERY_STATE_READY);
        SideDelivery_HandOver();
    }
    EXPECT_EQ(SideDelivery_GetState(QUEST_CINNABAR), DELIVERY_STATE_REWARD);
}

TEST("Show a Pokémon: the species asked for, and any of its type with the wild randomizer")
{
    ZeroPlayerPartyMons();
    MakeMon(0, SPECIES_RATTATA, 10);
    MakeMon(1, SPECIES_CLEFABLE, 10);
    QuestLog_SetState(QUEST_REAL_CLEFAIRY, QUEST_STATE_ACTIVE);
    EXPECT_EQ(SideDelivery_GetState(QUEST_REAL_CLEFAIRY), DELIVERY_STATE_ACTIVE);
    EXPECT_EQ(Show(QUEST_REAL_CLEFAIRY, 1), SIDE_SHOW_WRONG);
    EXPECT_EQ(Show(QUEST_REAL_CLEFAIRY, PARTY_SIZE), SIDE_SHOW_CANCELED);
    gSaveBlock3Ptr->challengeSettings.tx_Random_WildPokemon = TRUE;
    EXPECT_EQ(Show(QUEST_REAL_CLEFAIRY, 0), SIDE_SHOW_WRONG);
    EXPECT_EQ(SideDelivery_GetState(QUEST_REAL_CLEFAIRY), DELIVERY_STATE_READY);
    gSaveBlock3Ptr->challengeSettings.tx_Random_WildPokemon = FALSE;
    MakeMon(1, SPECIES_CLEFAIRY, 10);
    EXPECT_EQ(Show(QUEST_REAL_CLEFAIRY, 1), SIDE_SHOW_OK);
    EXPECT_EQ(SideDelivery_GetState(QUEST_REAL_CLEFAIRY), DELIVERY_STATE_REWARD);
}

TEST("Show a Pokémon: Magikarp at Lv. 50, an Ampharos raised from a Mareep")
{
    u32 metLevel, metLocation;

    MakeMon(0, SPECIES_MAGIKARP, 49);
    EXPECT_EQ(Show(QUEST_MAGIKARP, 0), SIDE_SHOW_LOW_LEVEL);
    MakeMon(0, SPECIES_MAGIKARP, 50);
    EXPECT_EQ(Show(QUEST_MAGIKARP, 0), SIDE_SHOW_OK);

    MakeMon(0, SPECIES_AMPHAROS, 60);
    metLevel = 40;
    metLocation = MAPSEC_ROUTE_29;
    SetMonData(&gPlayerParty[0], MON_DATA_MET_LEVEL, &metLevel);
    SetMonData(&gPlayerParty[0], MON_DATA_MET_LOCATION, &metLocation);
    EXPECT_EQ(Show(QUEST_GUIDING_LIGHT, 0), SIDE_SHOW_NOT_RAISED);
    metLocation = MAPSEC_ROUTE_43; // a Flaaffy of level scaling
    SetMonData(&gPlayerParty[0], MON_DATA_MET_LOCATION, &metLocation);
    EXPECT_EQ(Show(QUEST_GUIDING_LIGHT, 0), SIDE_SHOW_OK);
}

TEST("A Shining Memory: a shiny the player caught, not a gift, an Egg's or a Gyarados")
{
    u32 species = SPECIES_RATTATA, metLevel = 12, metLocation = MAPSEC_ROUTE_29, expected = SIDE_SHOW_OK;
    bool32 shiny = TRUE, ownOt = TRUE;

    PARAMETRIZE { expected = SIDE_SHOW_OK; }
    PARAMETRIZE { shiny = FALSE; expected = SIDE_SHOW_WRONG; }
    PARAMETRIZE { species = SPECIES_GYARADOS; expected = SIDE_SHOW_GYARADOS; }
    PARAMETRIZE { metLevel = 0; expected = SIDE_SHOW_NOT_CAUGHT; }                                   // hatched
    PARAMETRIZE { metLevel = 5; metLocation = MAPSEC_NEW_BARK_TOWN; expected = SIDE_SHOW_NOT_CAUGHT; } // the starter
    PARAMETRIZE { metLevel = 5; metLocation = MAPSEC_SAFFRON_CITY; expected = SIDE_SHOW_NOT_CAUGHT; }  // the TcloneR's, at Silph Co.
    PARAMETRIZE { species = SPECIES_MEOWTH; metLevel = 50; metLocation = MAPSEC_SAFFRON_CITY; expected = SIDE_SHOW_NOT_CAUGHT; }
    PARAMETRIZE { metLevel = 5; expected = SIDE_SHOW_OK; }
    PARAMETRIZE { ownOt = FALSE; expected = SIDE_SHOW_NOT_CAUGHT; }

    MakeMon(0, species, 20);
    SetMonData(&gPlayerParty[0], MON_DATA_IS_SHINY, &shiny);
    SetMonData(&gPlayerParty[0], MON_DATA_MET_LEVEL, &metLevel);
    SetMonData(&gPlayerParty[0], MON_DATA_MET_LOCATION, &metLocation);
    if (!ownOt)
        SetMonData(&gPlayerParty[0], MON_DATA_OT_NAME, COMPOUND_STRING("MIKEY"));
    EXPECT_EQ(Show(QUEST_SHINING_MEMORY, 0), expected);
}

TEST("Contest Star: the scarf of the best ribbon")
{
    u32 one = 1, two = 2;

    MakeMon(0, SPECIES_RATTATA, 20);
    EXPECT_EQ(Show(QUEST_CONTEST_STAR, 0), SIDE_SHOW_WRONG);
    SetMonData(&gPlayerParty[0], MON_DATA_COOL_RIBBON, &one);
    EXPECT_EQ(Show(QUEST_CONTEST_STAR, 0), SIDE_SHOW_OK);
    EXPECT_EQ(gSpecialVar_0x8008, ITEM_RED_SCARF);
    SetMonData(&gPlayerParty[0], MON_DATA_TOUGH_RIBBON, &two);
    EXPECT_EQ(Show(QUEST_CONTEST_STAR, 0), SIDE_SHOW_OK);
    EXPECT_EQ(gSpecialVar_0x8008, ITEM_YELLOW_SCARF);
}

TEST("Living Fossils: all five, each once, evolved ones too")
{
    static const u16 sShown[] = { SPECIES_OMASTAR, SPECIES_KABUTO, SPECIES_AERODACTYL, SPECIES_CRADILY, SPECIES_ANORITH };

    ZeroPlayerPartyMons();
    QuestLog_SetState(QUEST_LIVING_FOSSILS, QUEST_STATE_ACTIVE);
    for (u32 i = 0; i < ARRAY_COUNT(sShown); i++)
    {
        EXPECT_EQ(Fossils_CountMissing(), 5 - i);
        EXPECT_EQ(SideDelivery_GetState(QUEST_LIVING_FOSSILS), DELIVERY_STATE_ACTIVE);
        MakeMon(0, sShown[i], 30);
        EXPECT_EQ(SideDelivery_GetState(QUEST_LIVING_FOSSILS), DELIVERY_STATE_READY);
        Fossils_ShowNext();
        EXPECT_EQ(gSpecialVar_Result, i);
        EXPECT_EQ(gSpecialVar_0x8006, sShown[i]);
        Fossils_ShowNext();
        EXPECT_EQ(gSpecialVar_Result, FOSSIL_NONE);
    }
    EXPECT_EQ(SideDelivery_GetState(QUEST_LIVING_FOSSILS), DELIVERY_STATE_REWARD);
}

TEST("From Zero to 68: met at Lv. 10 or less, raised to 68")
{
    u32 level = 68, metLevel = 10, expected = SIDE_SHOW_OK;
    PARAMETRIZE { expected = SIDE_SHOW_OK; }
    PARAMETRIZE { metLevel = 0; expected = SIDE_SHOW_OK; }
    PARAMETRIZE { metLevel = 11; expected = SIDE_SHOW_WRONG; }
    PARAMETRIZE { level = 67; expected = SIDE_SHOW_LOW_LEVEL; }

    MakeMon(0, SPECIES_RATTATA, level);
    SetMonData(&gPlayerParty[0], MON_DATA_MET_LEVEL, &metLevel);
    gSpecialVar_0x8004 = 0;
    FromZero_CheckChosen();
    EXPECT_EQ(gSpecialVar_Result, expected);
}

TEST("Help Wanted: a Chansey is given away, never the last Pokémon able to battle or one holding an item")
{
    u32 hp = 0, item = ITEM_NUGGET;

    ZeroPlayerPartyMons();
    MakeMon(0, SPECIES_CHANSEY, 20);
    MakeMon(1, SPECIES_RATTATA, 20);
    SetMonData(&gPlayerParty[1], MON_DATA_HP, &hp);
    gSpecialVar_0x8004 = 1;
    HelpWanted_CheckChosen();
    EXPECT_EQ(gSpecialVar_Result, SIDE_SHOW_WRONG);
    HelpWanted_FindOnlyOne();
    EXPECT(gSpecialVar_Result);
    EXPECT_EQ(gSpecialVar_0x8004, 0);
    HelpWanted_CheckChosen();
    EXPECT_EQ(gSpecialVar_Result, SIDE_SHOW_LAST_ABLE);
    hp = 1;
    SetMonData(&gPlayerParty[1], MON_DATA_HP, &hp);
    HelpWanted_CheckChosen();
    EXPECT_EQ(gSpecialVar_Result, SIDE_SHOW_OK);
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &item);
    HelpWanted_CheckChosen();
    EXPECT_EQ(gSpecialVar_Result, SIDE_SHOW_HAS_ITEM);
}

TEST("Side quests that wait for the story")
{
    EXPECT_EQ(SideDelivery_GetState(QUEST_REAL_CLEFAIRY), DELIVERY_STATE_LOCKED);
    VarSet(VAR_FAN_CLUB_CLEFAIRY, 2);
    EXPECT_EQ(SideDelivery_GetState(QUEST_REAL_CLEFAIRY), DELIVERY_STATE_NEW);
    EXPECT_EQ(SideDelivery_GetState(QUEST_ORIGINAL_COPY), DELIVERY_STATE_LOCKED);
    VarSet(VAR_FAN_CLUB_CLEFAIRY, 3);
    EXPECT_EQ(SideDelivery_GetState(QUEST_ORIGINAL_COPY), DELIVERY_STATE_NEW);

    VarSet(VAR_KANTO_ROCKET_STORY_STATE, 7);
    EXPECT_EQ(SideDelivery_GetState(QUEST_FLICKERING_LIGHTS), DELIVERY_STATE_LOCKED);
    FlagSet(FLAG_IS_CHAMPION);
    EXPECT_EQ(SideDelivery_GetState(QUEST_FLICKERING_LIGHTS), DELIVERY_STATE_NEW);

    EXPECT_EQ(SideDelivery_GetState(QUEST_HELP_WANTED), DELIVERY_STATE_NEW);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = TYPE_WATER; // no Chansey possible
    EXPECT_EQ(SideDelivery_GetState(QUEST_HELP_WANTED), DELIVERY_STATE_LOCKED);
}

TEST("Help Wanted: while FUCHSIA's Pokémon Center is closed a blackout goes elsewhere")
{
    const struct HealLocation *center;

    VarSet(VAR_KANTO_ROCKET_STORY_STATE, 7);
    FlagSet(FLAG_IS_CHAMPION);
    HelpWanted_IsCenterClosed();
    EXPECT(gSpecialVar_Result);
    SetLastHealLocationWarp(HEAL_LOCATION_FUCHSIA_CITY_HNS);
    HelpWanted_FixLastHealLocation();
    center = GetHealLocation(HEAL_LOCATION_VERMILION_CITY_HNS);
    EXPECT_EQ(gSaveBlock1Ptr->lastHealLocation.mapNum, center->mapNum);
    FlagSet(FLAG_VISITED_CELADON_CITY);
    SetLastHealLocationWarp(HEAL_LOCATION_FUCHSIA_CITY_HNS);
    HelpWanted_FixLastHealLocation();
    center = GetHealLocation(HEAL_LOCATION_CELADON_CITY_HNS);
    EXPECT_EQ(gSaveBlock1Ptr->lastHealLocation.mapNum, center->mapNum);

    SetLastHealLocationWarp(HEAL_LOCATION_FUCHSIA_CITY_HNS);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = TYPE_WATER; // no quest, open
    HelpWanted_IsCenterClosed();
    EXPECT(!gSpecialVar_Result);
    HelpWanted_FixLastHealLocation();
    center = GetHealLocation(HEAL_LOCATION_FUCHSIA_CITY_HNS);
    EXPECT_EQ(gSaveBlock1Ptr->lastHealLocation.mapNum, center->mapNum);
}

TEST("Side quests that wait for more than one thing open with the last of them")
{
    static const struct { u16 quest; u16 flags[2]; struct { u16 var, value; } vars[3]; } sGates[] =
    {
        { QUEST_TOWER_SHADOW,  { FLAG_BADGE01_GET, FLAG_RECEIVED_HM_FLASH }, { { VAR_SPROUT_TOWER, 1 } } },
        { QUEST_RAGING_BULL,   { FLAG_BADGE06_GET }, { { VAR_ROUTE39_BARN, 5 } } },
        { QUEST_GUIDING_LIGHT, { 0 }, { { VAR_OLIVINE_CITY_STATE, 5 } } },
        { QUEST_LIVING_FOSSILS, { FLAG_DEFEATED_PEWTER_GYM } },
        { QUEST_CAT_BURGLARS,  { FLAG_DEFEATED_CERULEAN_GYM, FLAG_RETURNED_MACHINE_PART } },
        { QUEST_FOG_SHADOW,    { 0 }, { { VAR_BILLS_GRANDPA, 6 }, { VAR_SUICUNE_ENCOUNTERS, 8 }, { VAR_CERULEAN_CITY_STATE, 3 } } },
    };

    for (u32 i = 0; i < ARRAY_COUNT(sGates); i++)
    {
        u32 quest = sGates[i].quest;

        for (u32 j = 0; j < 2 && sGates[i].flags[j] != 0; j++)
            FlagSet(sGates[i].flags[j]);
        for (u32 j = 0; j < 3 && sGates[i].vars[j].var != 0; j++)
            VarSet(sGates[i].vars[j].var, sGates[i].vars[j].value);
        EXPECT_EQ(SideDelivery_GetState(quest), DELIVERY_STATE_NEW);
        for (u32 j = 0; j < 2 && sGates[i].flags[j] != 0; j++) // each one alone keeps it closed
        {
            FlagClear(sGates[i].flags[j]);
            EXPECT_EQ(SideDelivery_GetState(quest), DELIVERY_STATE_LOCKED);
            FlagSet(sGates[i].flags[j]);
        }
        for (u32 j = 0; j < 3 && sGates[i].vars[j].var != 0; j++)
        {
            VarSet(sGates[i].vars[j].var, sGates[i].vars[j].value - 1);
            EXPECT_EQ(SideDelivery_GetState(quest), DELIVERY_STATE_LOCKED);
            VarSet(sGates[i].vars[j].var, sGates[i].vars[j].value);
        }
    }
}

TEST("Contest Star waits for A New Contestant, unless ONE TYPE rules that out")
{
    EXPECT_EQ(SideDelivery_GetState(QUEST_CONTEST_STAR), DELIVERY_STATE_LOCKED);
    QuestLog_SetState(QUEST_CONTESTANT, QUEST_STATE_REWARD);
    EXPECT_EQ(SideDelivery_GetState(QUEST_CONTEST_STAR), DELIVERY_STATE_LOCKED);
    QuestLog_SetState(QUEST_CONTESTANT, QUEST_STATE_COMPLETED);
    EXPECT_EQ(SideDelivery_GetState(QUEST_CONTEST_STAR), DELIVERY_STATE_NEW);

    QuestLog_SetState(QUEST_CONTESTANT, QUEST_STATE_ACTIVE);
    EXPECT_EQ(SideDelivery_GetState(QUEST_CONTEST_STAR), DELIVERY_STATE_LOCKED);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = TYPE_WATER; // no Snubbull possible
    EXPECT_EQ(SideDelivery_GetState(QUEST_CONTEST_STAR), DELIVERY_STATE_NEW);
}

TEST("Contest Star: in a Nuzlocke it is enough to have accepted A New Contestant")
{
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_START_NUZLOCKE);
    FlagClear(FLAG_END_NUZLOCKE);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke = 1;
    EXPECT_EQ(SideDelivery_GetState(QUEST_CONTEST_STAR), DELIVERY_STATE_LOCKED);
    QuestLog_SetState(QUEST_CONTESTANT, QUEST_STATE_ACTIVE);
    EXPECT_EQ(SideDelivery_GetState(QUEST_CONTEST_STAR), DELIVERY_STATE_NEW);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke = 0;
    EXPECT_EQ(SideDelivery_GetState(QUEST_CONTEST_STAR), DELIVERY_STATE_LOCKED);
}

TEST("Quests accepted before they had something to wait for go on")
{
    QuestLog_SetState(QUEST_LIVING_FOSSILS, QUEST_STATE_ACTIVE);
    EXPECT_EQ(SideDelivery_GetState(QUEST_LIVING_FOSSILS), DELIVERY_STATE_ACTIVE);
    QuestLog_SetState(QUEST_CONTEST_STAR, QUEST_STATE_ACTIVE);
    EXPECT_EQ(SideDelivery_GetState(QUEST_CONTEST_STAR), DELIVERY_STATE_ACTIVE);
}

TEST("Show a Pokémon: each quest wants its own")
{
    u32 quest = 0, species = SPECIES_NONE;
    PARAMETRIZE { quest = QUEST_CONTESTANT;    species = SPECIES_SNUBBULL; }
    PARAMETRIZE { quest = QUEST_ORIGINAL_COPY; species = SPECIES_DITTO; }
    PARAMETRIZE { quest = QUEST_PRESENTS;      species = SPECIES_DELIBIRD; }

    gSaveBlock3Ptr->challengeSettings.tx_Random_WildPokemon = FALSE;
    ZeroPlayerPartyMons();
    MakeMon(0, SPECIES_RATTATA, 20);
    MakeMon(1, species, 20);
    QuestLog_SetState(quest, QUEST_STATE_ACTIVE);
    EXPECT_EQ(Show(quest, 0), SIDE_SHOW_WRONG);
    EXPECT_EQ(SideDelivery_GetState(quest), DELIVERY_STATE_READY);
    EXPECT_EQ(Show(quest, 1), SIDE_SHOW_OK);
    EXPECT_EQ(SideDelivery_GetState(quest), DELIVERY_STATE_REWARD);
}
