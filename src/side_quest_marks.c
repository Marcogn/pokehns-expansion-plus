#include "global.h"
#include "elite_four_quests.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_weather.h"
#include "hasep_app.h"
#include "main.h"
#include "palette.h"
#include "pokemon.h"
#include "side_deliveries.h"
#include "side_quests.h"
#include "sprite.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"
#include "constants/quests.h"
#include "constants/side_quests.h"
#include "constants/species.h"

// Quest marks (docs/plans/side-quests.md 5.7): a red "!" above an NPC who has a
// side quest to offer, a blue one above an NPC with a prize to hand over. Both
// go away once the quest is accepted or closed. The mark is read from the
// quest's own state, the one its script reads, so it cannot disagree with
// what the NPC says.
//
// The state is read again only when it can have changed: on a new map, when
// the field comes back from a battle or a menu, and when a script ends (a
// dialogue, an Egg hatching, a call). Some states are costly (G scans the
// whole Pokédex, L every Johto route), so never every frame.

enum
{
    MARK_NONE,
    MARK_NEW,    // red: a quest to accept
    MARK_REWARD, // blue: something to collect
};

struct QuestMarkNpc
{
    u16 map;
    u8 localId;
    u8 (*getMark)(void);
};

#define MAX_MARKS_ON_MAP 4 // the lab in New Bark Town has two
#define TAG_QUEST_MARK   0x5E51
#define MARK_Y_OFFSET    (-16) // from the object's centre: just above a 32 px tall NPC's head

// The trainers' "!" bubble (emotion_exclamation.png, same shape, its black and
// white from may.pal 15 and 14), filled red (frame 0) or blue (frame 1) with
// a white "!": owner's choice, 30/11. One palette for both frames.
static const u8 sQuestMarkGfx[] = INCBIN_U8("graphics/field_effects/pics/quest_mark.4bpp");
static const u16 sQuestMarkPal[] = INCBIN_U16("graphics/field_effects/pics/quest_mark.gbapal");

static void SpriteCB_QuestMark(struct Sprite *sprite);

static const struct OamData sOamData_QuestMark =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 1,
};

static const struct SpriteFrameImage sPicTable_QuestMark[] =
{
    {sQuestMarkGfx, 16 * 16 / 2},
    {sQuestMarkGfx + 16 * 16 / 2, 16 * 16 / 2},
};

static const union AnimCmd sAnim_QuestMarkNew[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd sAnim_QuestMarkReward[] = {ANIMCMD_FRAME(1, 1), ANIMCMD_END};
static const union AnimCmd *const sAnims_QuestMark[] =
{
    [MARK_NEW - 1] = sAnim_QuestMarkNew,
    [MARK_REWARD - 1] = sAnim_QuestMarkReward,
};

static const struct SpriteTemplate sSpriteTemplate_QuestMark =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_QUEST_MARK,
    .oam = &sOamData_QuestMark,
    .anims = sAnims_QuestMark,
    .images = sPicTable_QuestMark,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_QuestMark,
};

static const struct SpritePalette sSpritePalette_QuestMark = {sQuestMarkPal, TAG_QUEST_MARK};

// ---- Each NPC's mark, from the state its script reads ----

static bool32 IsSpeciesInParty(u32 species)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG)
         && GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) == species)
            return TRUE;
    }
    return FALSE;
}

static bool32 IsLevel100InParty(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE
         && !GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG)
         && GetMonData(&gPlayerParty[i], MON_DATA_LEVEL) == MAX_LEVEL)
            return TRUE;
    }
    return FALSE;
}

static u8 GetMark_ThrowMaster(void)
{
    switch (ThrowMaster_GetState())
    {
    case THROW_MASTER_STATE_NEW:    return MARK_NEW;
    case THROW_MASTER_STATE_REWARD:
    case THROW_MASTER_STATE_CHARM:  return MARK_REWARD;
    }
    return MARK_NONE;
}

static u8 GetMark_Ninja(void)
{
    switch (Ninja_GetState())
    {
    case NINJA_STATE_NEW:    return MARK_NEW;
    case NINJA_STATE_REWARD: return MARK_REWARD;
    }
    return MARK_NONE;
}

// The quest ends when she sees an Umbreon: one in the party is the prize waiting.
static u8 GetMark_Eevee(void)
{
    switch (Eevee_GetState())
    {
    case EEVEE_STATE_NEW:    return MARK_NEW;
    case EEVEE_STATE_ACTIVE: return IsSpeciesInParty(SPECIES_UMBREON) ? MARK_REWARD : MARK_NONE;
    }
    return MARK_NONE;
}

static u8 GetMark_Hyper(void)
{
    switch (Hyper_GetState())
    {
    case HYPER_STATE_NEW:    return MARK_NEW;
    case HYPER_STATE_ACTIVE: return IsLevel100InParty() ? MARK_REWARD : MARK_NONE;
    // Not while PLAYER EVs = NO locks the EV-only editor: he would not sell it.
    case HYPER_STATE_PAY:    return FlagGet(FLAG_SQ_HYPER_ACCEPTED) || Hyper_EvsLocked() ? MARK_NONE : MARK_NEW;
    }
    return MARK_NONE;
}

static u8 GetMark_Oak(void)
{
    switch (Oak_GetState())
    {
    case OAK_STATE_NEW:   return MARK_NEW;
    case OAK_STATE_READY: return MARK_REWARD;
    }
    return EliteFour_GetState(E4_AGATHA) == E4_STATE_NEW ? MARK_NEW : MARK_NONE;
}

static u8 GetMark_KurtBalls(void)
{
    switch (KurtBalls_GetState())
    {
    case KURT_BALLS_STATE_NEW:    return MARK_NEW;
    case KURT_BALLS_STATE_REWARD:
    case KURT_BALLS_STATE_FINAL:  return MARK_REWARD;
    }
    return MARK_NONE;
}

// F has nothing to accept: Elm only ever has prizes.
static u8 GetMark_JohtoDex(void)
{
    switch (JohtoDex_GetState())
    {
    case JOHTO_DEX_STATE_REWARD:
    case JOHTO_DEX_STATE_CHARM: return MARK_REWARD;
    }
    return MARK_NONE;
}

static u8 GetMark_TypeCollector(void)
{
    switch (TypeCollector_GetState())
    {
    case TYPE_COLLECTOR_STATE_NEW:    return MARK_NEW;
    case TYPE_COLLECTOR_STATE_REWARD:
    case TYPE_COLLECTOR_STATE_FINAL:  return MARK_REWARD;
    }
    return MARK_NONE;
}

static u8 GetMark_UnownReport(void)
{
    switch (UnownReport_GetState())
    {
    case UNOWN_REPORT_STATE_NEW:    return MARK_NEW;
    case UNOWN_REPORT_STATE_REWARD:
    case UNOWN_REPORT_STATE_FINAL:  return MARK_REWARD;
    }
    return MARK_NONE;
}

static u8 GetMark_EggSurvey(void)
{
    switch (EggSurvey_GetState())
    {
    case EGG_SURVEY_STATE_NEW:    return MARK_NEW;
    case EGG_SURVEY_STATE_REWARD:
    case EGG_SURVEY_STATE_FINAL:  return MARK_REWARD;
    }
    return MARK_NONE;
}

static u8 GetMark_AlphaHunt(void)
{
    switch (AlphaHunt_GetState())
    {
    case ALPHA_HUNT_STATE_NEW:    return MARK_NEW;
    case ALPHA_HUNT_STATE_REWARD:
    case ALPHA_HUNT_STATE_FINAL:  return MARK_REWARD;
    }
    return MARK_NONE;
}

static u8 GetMark_SafariWarden(void)
{
    switch (SafariWarden_GetState())
    {
    case SAFARI_STATE_NEW:   return MARK_NEW;
    case SAFARI_STATE_FINAL: return MARK_REWARD;
    }
    return MARK_NONE;
}

// CENSUS_STATE_RANDOM: Al only explains why he cannot start, no mark.
// Either census: a prize waiting comes before an offer.
static u8 GetMark_Census(void)
{
    u8 mark = MARK_NONE;

    for (u32 region = 0; region < CENSUS_REGION_COUNT; region++)
    {
        switch (Census_GetState(region))
        {
        case CENSUS_STATE_NEW:
            mark = MARK_NEW;
            break;
        case CENSUS_STATE_REWARD:
        case CENSUS_STATE_REWARDS:
        case CENSUS_STATE_FINAL:
            return MARK_REWARD;
        }
    }
    return mark;
}

static u8 GetAceMark(u32 region)
{
    switch (AceTrainers_GetState(region))
    {
    case ACE_STATE_NEW:    return MARK_NEW;
    case ACE_STATE_REWARD:
    case ACE_STATE_FINAL:  return MARK_REWARD;
    }
    return MARK_NONE;
}

static u8 GetMark_Cody(void)
{
    return GetAceMark(ACE_JOHTO);
}

static u8 GetMark_Cara(void)
{
    return GetAceMark(ACE_KANTO);
}

// The one who tells the story, and its owner while the Egg is still to be given.
static u8 GetMark_EliteFourStory(u32 quest)
{
    return EliteFour_GetState(quest) == E4_STATE_NEW ? MARK_NEW : MARK_NONE;
}

static u8 GetMark_EliteFourEgg(u32 quest)
{
    return EliteFour_GetState(quest) == E4_STATE_WON ? MARK_REWARD : MARK_NONE;
}

static u8 GetMark_LoreleiStory(void) { return GetMark_EliteFourStory(E4_LORELEI); }
static u8 GetMark_BrunoStory(void)   { return GetMark_EliteFourStory(E4_BRUNO); }
static u8 GetMark_LanceStory(void)   { return GetMark_EliteFourStory(E4_LANCE); }
static u8 GetMark_LoreleiEgg(void)   { return GetMark_EliteFourEgg(E4_LORELEI); }
static u8 GetMark_AgathaEgg(void)    { return GetMark_EliteFourEgg(E4_AGATHA); }
static u8 GetMark_BrunoEgg(void)     { return GetMark_EliteFourEgg(E4_BRUNO); }
static u8 GetMark_LanceEgg(void)     { return GetMark_EliteFourEgg(E4_LANCE); }

static u8 GetDeliveryMark(u32 quest)
{
    switch (SideDelivery_GetState(quest))
    {
    case DELIVERY_STATE_NEW:    return MARK_NEW;
    case DELIVERY_STATE_READY:
    case DELIVERY_STATE_REWARD: return MARK_REWARD;
    }
    return MARK_NONE;
}

static u8 GetMark_ForestFriends(void) { return GetDeliveryMark(QUEST_FOREST_FRIENDS); }
static u8 GetMark_SeaOfMilk(void)     { return GetDeliveryMark(QUEST_SEA_OF_MILK); }
static u8 GetMark_FamousSoup(void)    { return GetDeliveryMark(QUEST_FAMOUS_SOUP); }
static u8 GetMark_MoonDance(void)     { return GetDeliveryMark(QUEST_MOON_DANCE); }
static u8 GetMark_Cinnabar(void)      { return GetDeliveryMark(QUEST_CINNABAR); }
static u8 GetMark_Contestant(void)    { return GetDeliveryMark(QUEST_CONTESTANT); }
static u8 GetMark_RealClefairy(void)  { return GetDeliveryMark(QUEST_REAL_CLEFAIRY); }
static u8 GetMark_OriginalCopy(void)  { return GetDeliveryMark(QUEST_ORIGINAL_COPY); }
static u8 GetMark_Presents(void)      { return GetDeliveryMark(QUEST_PRESENTS); }
static u8 GetMark_HelpWanted(void)    { return GetDeliveryMark(QUEST_HELP_WANTED); }
static u8 GetMark_TowerShadow(void)   { return GetDeliveryMark(QUEST_TOWER_SHADOW); }
static u8 GetMark_Flickering(void)    { return GetDeliveryMark(QUEST_FLICKERING_LIGHTS); }

static u8 GetMark_LivingFossils(void) { return GetDeliveryMark(QUEST_LIVING_FOSSILS); }
static u8 GetMark_RagingBull(void)    { return GetDeliveryMark(QUEST_RAGING_BULL); }
static u8 GetMark_FromZero(void)      { return GetDeliveryMark(QUEST_FROM_ZERO); }
static u8 GetMark_ShiningMemory(void) { return GetDeliveryMark(QUEST_SHINING_MEMORY); }
static u8 GetMark_Magikarp(void)      { return GetDeliveryMark(QUEST_MAGIKARP); }
static u8 GetMark_GuidingLight(void)  { return GetDeliveryMark(QUEST_GUIDING_LIGHT); }
static u8 GetMark_FogShadow(void)     { return GetDeliveryMark(QUEST_FOG_SHADOW); }
static u8 GetMark_ContestStar(void)   { return GetDeliveryMark(QUEST_CONTEST_STAR); }

static u8 GetMark_Garbage(void)       { return GetDeliveryMark(QUEST_GARBAGE); }
static u8 GetMark_CatBurglars(void)   { return GetDeliveryMark(QUEST_CAT_BURGLARS); }
static u8 GetMark_Marowak(void)       { return GetDeliveryMark(QUEST_MAROWAK); }
static u8 GetMark_HotTracks(void)     { return GetDeliveryMark(QUEST_HOT_TRACKS); }
static u8 GetMark_BlueTea(void)       { return GetDeliveryMark(QUEST_BLUE_TEA); }

// He runs with the "!" over his head until the swarm is gone (owner's choice).
static u8 GetMark_DeadlyBuzz(void)
{
    if (SideDelivery_GetState(QUEST_DEADLY_BUZZ) == DELIVERY_STATE_ACTIVE)
        return MARK_NEW;
    return GetDeliveryMark(QUEST_DEADLY_BUZZ);
}

// Every NPC who starts a quest of the plan. An NPC hidden by its flag has no
// object, so no mark either.
static const struct QuestMarkNpc sQuestMarkNpcs[] =
{
    {MAP_ROUTE36_HNS,                           LOCALID_ROUTE36_THROW_MASTER,       GetMark_ThrowMaster},   // A
    {MAP_FUCHSIA_CITY_HNS,                      LOCALID_FUCHSIA_NINJA_STUDENT,      GetMark_Ninja},         // B
    {MAP_CELADON_CITY_APARTMENTS_1F_HNS,        LOCALID_CELADON_APARTMENTS_MANAGER, GetMark_Eevee},         // C
    {MAP_PALLET_TOWN_LAB_HNS,                   LOCALID_PALLET_LAB_OAK,             GetMark_Oak},           // D
    {MAP_AZALEA_TOWN_KURTS_HOUSE_HNS,           LOCALID_AZALEA_TOWN_KURT,           GetMark_KurtBalls},     // E
    {MAP_NEW_BARK_TOWN_LAB_HNS,                 LOCALID_ELM,                        GetMark_JohtoDex},      // F
    {MAP_NEW_BARK_TOWN_LAB_HNS,                 LOCALID_TYPE_AIDE,                  GetMark_TypeCollector}, // G
    {MAP_RUINS_OF_ALPH_LAB_HNS,                 LOCALID_RUINS_LAB_UNOWN_SCIENTIST,  GetMark_UnownReport},   // H
    {MAP_ROUTE34_DAY_CARE_HNS,                  LOCALID_DAYCARE_GRANDSON,           GetMark_EggSurvey},     // I
    {MAP_SAFFRON_CITY_HNS,                      LOCALID_SAFFRON_HYPER_TRAINER,      GetMark_Hyper},         // J
    {MAP_CHERRYGROVE_CITY_HNS,                  LOCALID_CHERRYGROVE_ACE_TRAINER,    GetMark_Cody},   // K
    {MAP_VERMILION_CITY_HNS,                    LOCALID_VERMILION_ACE_TRAINER,      GetMark_Cara},   // K
    {MAP_NEW_BARK_TOWN_HNS,                     LOCALID_CENSUS_AIDE,                GetMark_Census},        // L
    {MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE_HNS, LOCALID_SAFARI_WARDEN,              GetMark_SafariWarden},  // M
    {MAP_VIOLET_CITY_HNS,                       LOCALID_VIOLETCITY_ALPHA_CAMPER,    GetMark_AlphaHunt},     // N
    // The old Elite Four (Agatha's story is Oak's, above).
    {MAP_FUCHSIA_CITY_HNS,                      LOCALID_FUCHSIA_E4_FISHERMAN,       GetMark_LoreleiStory},
    {MAP_SAFFRON_CITY_FIGHTING_DOJO_HNS,        LOCALID_FIGHTING_DOJO_MASTER,       GetMark_BrunoStory},
    {MAP_BLACKTHORN_CITY_GYM_HNS,               LOCALID_BLACKTHORN_GYM_CLAIR,       GetMark_LanceStory},
    {MAP_SEAFOAM_ISLANDS_B1F_HNS,               LOCALID_SEAFOAM_LORELEI,            GetMark_LoreleiEgg},
    {MAP_LAVENDER_TOWN_SOUL_HOUSE_HNS,          LOCALID_SOUL_HOUSE_AGATHA,          GetMark_AgathaEgg},
    {MAP_SAFFRON_CITY_FIGHTING_DOJO_HNS,        LOCALID_FIGHTING_DOJO_BRUNO,        GetMark_BrunoEgg},
    {MAP_DRAGONS_DEN_CAVERN_HNS,                LOCALID_DRAGONS_DEN_LANCE_QUEST,    GetMark_LanceEgg},
    // docs/plans/side-quests-2.md
    {MAP_GATE_ROUTE2_VIRIDIAN_FOREST_HNS,       LOCALID_VIRIDIAN_GATE_BUG_CATCHER,  GetMark_ForestFriends},
    {MAP_OLIVINE_CITY_CAFE_HNS,                 LOCALID_CAFE_OWNER,                 GetMark_SeaOfMilk},
    {MAP_AZALEA_TOWN_POKEMON_CENTER_HNS,        LOCALID_AZALEA_SOUP_COOK,           GetMark_FamousSoup},
    {MAP_MT_MOON_OUTSIDE_HNS,                    LOCALID_MTMOON_AMY,                 GetMark_MoonDance},
    {MAP_CINNABAR_ISLAND_HNS,                    LOCALID_CINNABAR_BLAINE,            GetMark_Cinnabar},
    {MAP_LILYCOVE_CITY_CONTEST_LOBBY_HNS,        LOCALID_CONTEST_LOBBY_SNUBBULL_FAN, GetMark_Contestant},
    {MAP_VERMILION_CITY_FAN_CLUB_HNS,            LOCALID_FAN_CLUB_CLEFAIRY_GUY,      GetMark_RealClefairy},
    {MAP_SAFFRON_CITY_COPY_CATS_HOUSE_2F_HNS,    LOCALID_COPYCAT,                    GetMark_OriginalCopy},
    {MAP_MAHOGANY_TOWN_HOUSE1_HNS,               LOCALID_MAHOGANY_HOUSE_BOY,         GetMark_Presents},
    {MAP_FUCHSIA_CITY_POKEMON_CENTER_HNS,        LOCALID_NURSE,                      GetMark_HelpWanted},
    {MAP_SPROUT_TOWER_1F_HNS,                    LOCALID_SPROUT_TOWER_QUEST_SAGE,    GetMark_TowerShadow},
    {MAP_ROUTE10_POWER_PLANT_ENTRANCE_HNS,       LOCALID_POWERPLANT_ENGINEER,        GetMark_Flickering},
    {MAP_PEWTER_CITY_MUSEUM_1F_HNS,              LOCALID_MUSEUM_FOSSIL_FAN,          GetMark_LivingFossils},
    {MAP_ROUTE39_BARN_HNS,                       LOCALID_R39_BARN_FARMHAND,          GetMark_RagingBull},
    {MAP_NATIONAL_PARK_NORMAL_HNS,               LOCALID_PARK_RUNNER,                GetMark_DeadlyBuzz},
    {MAP_INDIGO_PLATEAU_POKEMON_CENTER_HNS,      LOCALID_INDIGO_VETERAN,             GetMark_FromZero},
    {MAP_NATIONAL_PARK_NORMAL_HNS,                LOCALID_PARK_PHOTOGRAPHER,          GetMark_ShiningMemory},
    {MAP_LAKE_OF_RAGE_HNS,                        LOCALID_LAKEOFRAGE_MAGIKARP_FAN,    GetMark_Magikarp},
    {MAP_OLIVINE_CITY_LIGHTHOUSE_HNS,             LOCALID_LIGHTHOUSE_SAILOR,          GetMark_GuidingLight},
    {MAP_LILYCOVE_CITY_CONTEST_LOBBY_HNS,         LOCALID_CONTEST_LOBBY_JUDGE,        GetMark_ContestStar},
    {MAP_ROUTE25_BILLS_HOUSE_HNS,                LOCALID_BILLS_GRANDPA,              GetMark_FogShadow},
    // docs/plans/side-quests-3.md
    {MAP_CELADON_CITY_HNS,                       LOCALID_CELADON_POND_OLD_MAN,       GetMark_Garbage},
    {MAP_CERULEAN_CITY_HOUSE2_HNS,               LOCALID_CERULEAN_ROBBED_MAN,        GetMark_CatBurglars},
    {MAP_LAVENDER_TOWN_HOUSE1_HNS,               LOCALID_LAVENDER_FUJI_BOY,          GetMark_Marowak},
    {MAP_CINNABAR_ISLAND_POKEMON_CENTER_HNS,     LOCALID_CINNABAR_RELIEF_TRAINER,    GetMark_HotTracks},
    {MAP_PALLET_TOWN_HOUSE2_HNS,                 LOCALID_PALLET_DAISY,               GetMark_BlueTea},
};

// ---- The sprites ----

#define sNpc     data[0] // index in sQuestMarkNpcs
#define sMapNum  data[1]
#define sMapGrp  data[2]

static EWRAM_DATA u8 sMarkSpriteIds[MAX_MARKS_ON_MAP] = {0};
static EWRAM_DATA u8 sMarks[MAX_MARKS_ON_MAP] = {0};
static EWRAM_DATA u8 sNpcIds[MAX_MARKS_ON_MAP] = {0};
static EWRAM_DATA u8 sNpcCount = 0;
static EWRAM_DATA u16 sMarksMap = 0;
static EWRAM_DATA bool8 sMarksDirty = FALSE;

static u16 GetCurrentMap(void)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
}

static bool32 IsMarkSprite(u32 slot)
{
    struct Sprite *sprite = &gSprites[sMarkSpriteIds[slot]];

    return sMarkSpriteIds[slot] < MAX_SPRITES
        && sprite->inUse
        && sprite->callback == SpriteCB_QuestMark
        && sprite->sNpc == sNpcIds[slot];
}

static void DestroyMark(u32 slot)
{
    if (IsMarkSprite(slot))
        DestroySprite(&gSprites[sMarkSpriteIds[slot]]);
    sMarkSpriteIds[slot] = MAX_SPRITES;
}

static void FreeMarkPaletteIfUnused(void)
{
    u32 paletteNum = IndexOfSpritePaletteTag(TAG_QUEST_MARK);

    if (paletteNum != 0xFF)
        FieldEffectFreePaletteIfUnused(paletteNum);
}

// A full sprite table or no free palette (the Safari leaves few tiles,
// CLAUDE.md 6) only means no mark: never an assert.
static void CreateMark(u32 slot)
{
    u32 paletteNum = IndexOfSpritePaletteTag(TAG_QUEST_MARK);
    u32 spriteId;

    if (paletteNum == 0xFF)
    {
        paletteNum = LoadSpritePalette(&sSpritePalette_QuestMark);
        if (paletteNum == 0xFF)
            return;
        // Tinted like the NPCs' own palettes, and black during a fade in.
        UpdateSpritePaletteWithWeather(paletteNum, FALSE);
    }
    // From the end of the table, like the trainers' icons: sprites run their
    // callbacks in order, and the NPC's must move it before the mark reads it,
    // or the mark trails a frame behind a walking NPC.
    spriteId = CreateSpriteAtEnd(&sSpriteTemplate_QuestMark, 0, 0, 0x52);
    if (spriteId == MAX_SPRITES)
        return;
    gSprites[spriteId].oam.paletteNum = paletteNum;
    gSprites[spriteId].coordOffsetEnabled = TRUE;
    gSprites[spriteId].sNpc = sNpcIds[slot];
    gSprites[spriteId].sMapNum = gSaveBlock1Ptr->location.mapNum;
    gSprites[spriteId].sMapGrp = gSaveBlock1Ptr->location.mapGroup;
    StartSpriteAnim(&gSprites[spriteId], sMarks[slot] - 1);
    sMarkSpriteIds[slot] = spriteId;
    SpriteCB_QuestMark(&gSprites[spriteId]); // placed before its first frame
}

static void SpriteCB_QuestMark(struct Sprite *sprite)
{
    u8 objEventId;
    struct Sprite *npc;

    // TRUE = not found: the NPC walked off screen (its object is removed).
    if (TryGetObjectEventIdByLocalIdAndMap(sQuestMarkNpcs[sprite->sNpc].localId, sprite->sMapNum, sprite->sMapGrp, &objEventId))
    {
        sprite->invisible = TRUE;
        return;
    }
    npc = &gSprites[gObjectEvents[objEventId].spriteId];
    sprite->x = npc->x;
    sprite->y = npc->y + MARK_Y_OFFSET;
    sprite->x2 = npc->x2;
    sprite->y2 = npc->y2;
    sprite->invisible = gObjectEvents[objEventId].invisible || npc->invisible;
}

// A mark that has not changed keeps its sprite: destroying and creating it
// again would blink it for a frame after every dialogue.
static void ReadMarks(void)
{
    u32 i, slot = 0;
    u16 map = GetCurrentMap();

    if (map != sMarksMap)
    {
        for (i = 0; i < sNpcCount; i++)
            DestroyMark(i);
        sNpcCount = 0;
        sMarksMap = map;
    }
    for (i = 0; i < ARRAY_COUNT(sQuestMarkNpcs) && slot < MAX_MARKS_ON_MAP; i++)
    {
        u8 mark;

        if (sQuestMarkNpcs[i].map != map)
            continue;
        mark = sQuestMarkNpcs[i].getMark();
        if (slot < sNpcCount && sNpcIds[slot] == i && sMarks[slot] == mark)
        {
            slot++;
            continue;
        }
        if (slot < sNpcCount)
            DestroyMark(slot);
        sNpcIds[slot] = i;
        sMarks[slot] = mark;
        sMarkSpriteIds[slot] = MAX_SPRITES;
        slot++;
    }
    for (i = slot; i < sNpcCount; i++)
        DestroyMark(i);
    sNpcCount = slot;
    FreeMarkPaletteIfUnused();
}

// Every map load and return to the field (ResumeMap: after a battle or a
// menu), every script that ends (ScriptContext_RunScript: a dialogue, an Egg
// hatching, a call), every catch and every hatch.
void SideQuestMarks_SetDirty(void)
{
    sMarksDirty = TRUE;
    HasepQuests_SetDirty(); // the companion app's copy of the book follows the same moments
}

// callnative from a scene that shows a balloon over an NPC with a mark: they
// come back when the script ends, which reads them again.
void SideQuestMarks_Hide(void)
{
    for (u32 i = 0; i < sNpcCount; i++)
    {
        DestroyMark(i);
        sMarks[i] = MARK_NONE;
    }
}

// OverworldBasic, every frame in the field.
void SideQuestMarks_Update(void)
{
    u32 i;

    if (sMarksDirty || sMarksMap != GetCurrentMap())
    {
        sMarksDirty = FALSE;
        ReadMarks();
    }
    // Not during a fade: a palette loaded then would show at full colour on a
    // dark screen (gPaletteFade only blends the palettes it started with).
    // The mark appears once the screen is back.
    if (gPaletteFade.active
     || gWeatherPtr->palProcessingState == WEATHER_PAL_STATE_SCREEN_FADING_IN
     || gWeatherPtr->palProcessingState == WEATHER_PAL_STATE_SCREEN_FADING_OUT)
        return;

    for (i = 0; i < sNpcCount; i++)
    {
        if (sMarks[i] != MARK_NONE && !IsMarkSprite(i))
            CreateMark(i);
    }
}
