// Quest book entries, indexed by QUEST_* (include/constants/quests.h).
// Append only: the saved favourite and seen bits follow the id.
//
// A quest reads its progress from one of three places (QUEST_SOURCE_*):
//   .source = QUEST_SOURCE_VAR,  .var = VAR_X, .doneValue = N
//   .source = QUEST_SOURCE_FUNC, .getProgress = SomeFunc
//   .source = QUEST_SOURCE_OWN,  .ownSlot = QUEST_OWN_SLOT_X
// and its subquests, if any, from a function or from their own bits:
//   .numSubquests = N, .subquestSource = QUEST_SOURCE_FUNC, .isSubquestDone = SomeFunc
//   .numSubquests = N, .subquestSource = QUEST_SOURCE_OWN,  .subquestBitStart = QUEST_X_SUBQUEST_START


#include "battle_partner.h"
#include "elite_four_quests.h"
#include "side_deliveries.h"
#include "item.h"
#include "kanto_quests.h"
#include "option_menu.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "randomizer.h"
#include "rocket_infiltrators.h"
#include "side_quests.h"
#include "tcloner.h"
#include "census_areas.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/side_quests.h"
#include "constants/species.h"
#include "constants/vars.h"
#include "string_util.h"

// ---- How far the story is, for what the book reveals by itself ----

enum StoryTier
{
    STORY_TIER_NONE, // nothing: also the tier of a quest whose start is never revealed
    STORY_TIER_CHAMPION,
    STORY_TIER_KANTO_BADGES, // all eight, so all sixteen
    STORY_TIER_RED,
};

static enum StoryTier GetStoryTier(void)
{
    // Highest first: a second landing in Kanto takes its Badges back
    // (SSAqua_1F_EventScript_LeaveBoat), Red beaten stays.
    if (FlagGet(FLAG_DEFEATED_RED))
        return STORY_TIER_RED;
    if (!FlagGet(FLAG_IS_CHAMPION))
        return STORY_TIER_NONE;
    for (u32 flag = FLAG_BADGE09_GET; flag <= FLAG_BADGE16_GET; flag++)
    {
        if (!FlagGet(flag))
            return STORY_TIER_CHAMPION;
    }
    return STORY_TIER_KANTO_BADGES;
}

// ---- The Journey: the main story, one step per mandatory event ----
//
// docs/plans/story-quests.md. Nothing is saved: every step is read from the
// vars and flags the story scripts already write (§3.2 of the plan has the
// table). The step is the first one not done yet, in the order of the list,
// so a step done out of order (the free order of the Gyms, Chuck and the
// medicine) is skipped and one left behind shows again. Each "done" test must
// therefore never go back: a var some later script lowers again needs a later
// flag next to it (VAR_LEAGUE_STATE drops back to 1 when the player loses or
// is crowned, FLAG_IS_CHAMPION covers it).
//
// The subquests are the sixteen Gyms: they used to be the Johto Badges and
// Kanto Badges quests (ids 0 and 1), now hidden from the book (D6).

static const u8 sText_Won[] = _("Won");

static const u8 sText_Violet[] = _("Violet City");
static const u8 sText_Azalea[] = _("Azalea Town");
static const u8 sText_Goldenrod[] = _("Goldenrod City");
static const u8 sText_Ecruteak[] = _("Ecruteak City");
static const u8 sText_Cianwood[] = _("Cianwood City");
static const u8 sText_Olivine[] = _("Olivine City");
static const u8 sText_Mahogany[] = _("Mahogany Town");
static const u8 sText_Blackthorn[] = _("Blackthorn City");
static const u8 sText_DragonsDen[] = _("Dragon's Den");
static const u8 sText_IndigoPlateau[] = _("Indigo Plateau");
static const u8 sText_Pewter[] = _("Pewter City");
static const u8 sText_Cerulean[] = _("Cerulean City");
static const u8 sText_Vermilion[] = _("Vermilion City");
static const u8 sText_Celadon[] = _("Celadon City");
static const u8 sText_Fuchsia[] = _("Fuchsia City");
static const u8 sText_Saffron[] = _("Saffron City");
static const u8 sText_Seafoam[] = _("Seafoam Islands");
static const u8 sText_Cinnabar[] = _("Cinnabar Island");
static const u8 sText_Viridian[] = _("Viridian City");
static const u8 sText_PlaceNewBark[] = _("New Bark Town");
static const u8 sText_PlaceRoute30[] = _("Route 30");
static const u8 sText_PlaceRoute36[] = _("Route 36");
static const u8 sText_PlaceIlex[] = _("Ilex Forest");
static const u8 sText_PlaceLakeOfRage[] = _("Lake of Rage");
static const u8 sText_PlaceTinTower[] = _("Tin Tower");
static const u8 sText_PlaceWhirlIslands[] = _("Whirl Islands");
static const u8 sText_PlaceRoute27[] = _("Route 27");
static const u8 sText_PlaceVictoryRoad[] = _("Victory Road");
static const u8 sText_PlaceMtSilver[] = _("Mt. Silver");
static const u8 sText_PlaceRoute10[] = _("Route 10");
static const u8 sText_PlaceRoute24[] = _("Route 24");
static const u8 sText_PlaceRoute25[] = _("Route 25");

// The sixteen Gyms, Johto then Kanto. Kanto's order is the list's, not the
// game's (it has none); Blue is last because he only takes challengers with
// the other fifteen badges.
STATIC_ASSERT(FLAG_BADGE16_GET - FLAG_BADGE09_GET == 7, KantoBadgeFlagsAreARun); // GetStoryTier
static const u16 sGymBadgeFlags[] =
{
    FLAG_BADGE01_GET, FLAG_BADGE02_GET, FLAG_BADGE03_GET, FLAG_BADGE04_GET,
    FLAG_BADGE05_GET, FLAG_BADGE06_GET, FLAG_BADGE07_GET, FLAG_BADGE08_GET,
    FLAG_BADGE09_GET, FLAG_BADGE10_GET, FLAG_BADGE11_GET, FLAG_BADGE12_GET,
    FLAG_BADGE14_GET, FLAG_BADGE13_GET, FLAG_BADGE15_GET, FLAG_BADGE16_GET,
};

static const u8 sText_GymBadge0[] = _("Zephyr Badge");
static const u8 sText_GymBadge1[] = _("Hive Badge");
static const u8 sText_GymBadge2[] = _("Plain Badge");
static const u8 sText_GymBadge3[] = _("Fog Badge");
static const u8 sText_GymBadge4[] = _("Storm Badge");
static const u8 sText_GymBadge5[] = _("Mineral Badge");
static const u8 sText_GymBadge6[] = _("Glacier Badge");
static const u8 sText_GymBadge7[] = _("Rising Badge");
static const u8 sText_GymBadge8[] = _("Boulder Badge");
static const u8 sText_GymBadge9[] = _("Cascade Badge");
static const u8 sText_GymBadge10[] = _("Thunder Badge");
static const u8 sText_GymBadge11[] = _("Rainbow Badge");
static const u8 sText_GymBadge12[] = _("Soul Badge");
static const u8 sText_GymBadge13[] = _("Marsh Badge");
static const u8 sText_GymBadge14[] = _("Volcano Badge");
static const u8 sText_GymBadge15[] = _("Earth Badge");
static const u8 sText_GymDesc0[] = _("Falkner's Flying-type Gym.");
static const u8 sText_GymDesc1[] = _("Bugsy's Bug-type Gym.");
static const u8 sText_GymDesc2[] = _("Whitney's Normal-type Gym.");
static const u8 sText_GymDesc3[] = _("Morty's Ghost-type Gym.");
static const u8 sText_GymDesc4[] = _("Chuck's Fighting-type Gym.");
static const u8 sText_GymDesc5[] = _("Jasmine's Steel-type Gym.");
static const u8 sText_GymDesc6[] = _("Pryce's Ice-type Gym.");
static const u8 sText_GymDesc7[] = _("Clair's Dragon-type Gym.");
static const u8 sText_GymDesc8[] = _("Brock's Rock-type Gym.");
static const u8 sText_GymDesc9[] = _("Misty's Water-type Gym.");
static const u8 sText_GymDesc10[] = _("Lt. Surge's Electric Gym.");
static const u8 sText_GymDesc11[] = _("Erika's Grass-type Gym.");
static const u8 sText_GymDesc12[] = _("Janine's Poison-type Gym.");
static const u8 sText_GymDesc13[] = _("Sabrina's Psychic Gym.");
static const u8 sText_GymDesc14[] = _("Blaine's Fire-type Gym.");
static const u8 sText_GymDesc15[] = _("Blue's Gym, the last one.");

static const struct QuestSubquestInfo sGymSubquests[] =
{
    { sText_GymBadge0,  sText_GymDesc0,  sText_Violet,     OBJ_EVENT_GFX_FALKNER_HNS, QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge1,  sText_GymDesc1,  sText_Azalea,     OBJ_EVENT_GFX_BUGSY_HNS,   QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge2,  sText_GymDesc2,  sText_Goldenrod,  OBJ_EVENT_GFX_WHITNEY_HNS, QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge3,  sText_GymDesc3,  sText_Ecruteak,   OBJ_EVENT_GFX_MORTY_HNS,   QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge4,  sText_GymDesc4,  sText_Cianwood,   OBJ_EVENT_GFX_CHUCK_HNS,   QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge5,  sText_GymDesc5,  sText_Olivine,    OBJ_EVENT_GFX_JASMINE_HNS, QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge6,  sText_GymDesc6,  sText_Mahogany,   OBJ_EVENT_GFX_PRYCE_HNS,   QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge7,  sText_GymDesc7,  sText_Blackthorn, OBJ_EVENT_GFX_CLAIR_HNS,   QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge8,  sText_GymDesc8,  sText_Pewter,     OBJ_EVENT_GFX_BROCK_HNS,   QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge9,  sText_GymDesc9,  sText_Cerulean,   OBJ_EVENT_GFX_MISTY_HNS,   QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge10, sText_GymDesc10, sText_Vermilion,  OBJ_EVENT_GFX_SURGE_HNS,   QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge11, sText_GymDesc11, sText_Celadon,    OBJ_EVENT_GFX_ERIKA_HNS,   QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge12, sText_GymDesc12, sText_Fuchsia,    OBJ_EVENT_GFX_JANINE_HNS,  QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge13, sText_GymDesc13, sText_Saffron,    OBJ_EVENT_GFX_SABRINA_HNS, QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge14, sText_GymDesc14, sText_Seafoam,    OBJ_EVENT_GFX_BLAINE_HNS,  QUEST_SPRITE_OBJECT, sText_Won },
    { sText_GymBadge15, sText_GymDesc15, sText_Viridian,   OBJ_EVENT_GFX_BLUE_HNS,    QUEST_SPRITE_OBJECT, sText_Won },
};

STATIC_ASSERT(NELEMS(sGymSubquests) == NELEMS(sGymBadgeFlags), GymSubquestsMatchBadges);

static bool32 IsGymBadgeDone(u32 subquest)
{
    return subquest < NELEMS(sGymBadgeFlags) && FlagGet(sGymBadgeFlags[subquest]);
}

// The steps. Variants (marked) are never the first step not done: the
// progress function swaps them in for the step just before them.
enum
{
    // New Bark Town
    JOURNEY_ELM,
    JOURNEY_MR_POKEMON,
    JOURNEY_BACK_TO_ELM,
    JOURNEY_MOM,
    // Violet, Azalea
    JOURNEY_FALKNER,
    JOURNEY_SLOWPOKE_WELL,
    JOURNEY_BUGSY,
    JOURNEY_ILEX_FOREST,
    // Goldenrod
    JOURNEY_WHITNEY,
    JOURNEY_WHITNEY_CRYING,     // variant: beaten, the badge not given yet
    JOURNEY_SQUIRTBOTTLE,
    JOURNEY_SUDOWOODO,
    // Ecruteak
    JOURNEY_BURNED_TOWER,
    JOURNEY_MORTY,
    JOURNEY_THEATER,
    // Olivine, Cianwood
    JOURNEY_LIGHTHOUSE,
    JOURNEY_MEDICINE,
    JOURNEY_CHUCK,
    JOURNEY_AMPHAROS,
    JOURNEY_JASMINE,
    // Mahogany
    JOURNEY_LAKE_OF_RAGE,
    JOURNEY_LANCE_LAKE,
    JOURNEY_LANCE_SHOP,
    JOURNEY_HIDEOUT,
    JOURNEY_PRYCE,
    // Radio Tower
    JOURNEY_RADIO_TOWER,
    JOURNEY_UNDERGROUND,
    JOURNEY_ARCHER,
    // Blackthorn
    JOURNEY_CLAIR,
    JOURNEY_CLAIR_DEN,          // variant: Clair beaten at her Gym
    // The legendary
    JOURNEY_MASTER_BALL,
    JOURNEY_KIMONO_GIRLS,
    JOURNEY_HO_OH,
    JOURNEY_LUGIA,              // variant: the Route 39 choice was Lugia
    // Pokémon League
    JOURNEY_ROUTE_27,
    JOURNEY_VICTORY_ROAD,
    JOURNEY_WILL,
    JOURNEY_KOGA,
    JOURNEY_BRUNO,
    JOURNEY_KAREN,
    JOURNEY_LANCE,
    // Kanto: the ship, the Power Plant, then the Gyms in the free order of the
    // list. The Power Plant is not optional: Misty stays hidden from her Gym
    // (FLAG_HIDE_CERULEAN_GYM_TRAINERS, set by the landing) until her date on
    // Route 25, which only the Machine Part's return opens (VAR_CERULEAN_CITY_STATE 2).
    // Snorlax and the Oak call block nothing: not steps (D2).
    JOURNEY_SS_TICKET,
    JOURNEY_SS_AQUA,
    JOURNEY_POWER_PLANT,
    JOURNEY_CERULEAN_GYM,
    JOURNEY_ROUTE_24,
    JOURNEY_MACHINE_PART,
    JOURNEY_RETURN_PART,
    JOURNEY_MISTY_DATE,
    JOURNEY_BROCK,
    JOURNEY_MISTY,
    JOURNEY_SURGE,
    JOURNEY_ERIKA,
    JOURNEY_JANINE,
    JOURNEY_SABRINA,
    JOURNEY_BLAINE,
    JOURNEY_BLUE_CINNABAR,
    JOURNEY_BLUE_VIRIDIAN,      // variant: Blue has moved to his Gym
    JOURNEY_RED,
    JOURNEY_STEP_COUNT
};

// How a step is known to be done: any of its (up to two) conditions.
enum
{
    JOURNEY_NONE,       // no condition: a variant, never "the first not done"
    JOURNEY_FLAG,       // flag set
    JOURNEY_VAR_GE,     // var >= value
    JOURNEY_ITEM,       // the item in the Bag (a key item the game checks the same way)
};

struct JourneyCondition
{
    u8 type;
    u16 id;
    u16 value;
};

struct JourneyDone
{
    struct JourneyCondition cond[2];
};

#define J_FLAG(f)      { JOURNEY_FLAG, f, 0 }
#define J_VAR(v, n)    { JOURNEY_VAR_GE, v, n }
#define J_ITEM(i)      { JOURNEY_ITEM, i, 0 }

static const struct JourneyDone sJourneyDone[JOURNEY_STEP_COUNT] =
{
    [JOURNEY_ELM]           = {{ J_FLAG(FLAG_SYS_POKEMON_GET) }},
    [JOURNEY_MR_POKEMON]    = {{ J_VAR(VAR_NEWBARKTOWN_LABSTATE, 4) }},      // the Egg, Route30_MrPokemonsHouse_hns
    [JOURNEY_BACK_TO_ELM]   = {{ J_VAR(VAR_NEWBARKTOWN_LABSTATE, 5) }},      // the police, NewBarkTown_Lab_hns
    [JOURNEY_MOM]           = {{ J_VAR(VAR_NEWBARK_TOWN_STATE, 5) }},        // NewBarkTown_PlayersHouse_1F_hns
    [JOURNEY_FALKNER]       = {{ J_FLAG(FLAG_BADGE01_GET) }},
    [JOURNEY_SLOWPOKE_WELL] = {{ J_VAR(VAR_AZALEA_TOWN_STATE, 3) }},         // SlowpokeWell_B1F_hns
    [JOURNEY_BUGSY]         = {{ J_FLAG(FLAG_BADGE02_GET) }},
    [JOURNEY_ILEX_FOREST]   = {{ J_VAR(VAR_AZALEA_TOWN_STATE, 7) }},         // Cut, IlexForest_hns
    [JOURNEY_WHITNEY]       = {{ J_FLAG(FLAG_BADGE03_GET) }},
    [JOURNEY_SQUIRTBOTTLE]  = {{ J_FLAG(FLAG_RECEIVED_SQUIRTBOTTLE), J_FLAG(FLAG_HIDE_SUDOWOODO) }},
    // Beaten or caught (Route36_hns). The Hall of Fame of a Kanto Champion
    // (SetGameClearFlags) clears the flag again to bring Sudowoodo back.
    [JOURNEY_SUDOWOODO]     = {{ J_FLAG(FLAG_HIDE_SUDOWOODO), J_FLAG(FLAG_IS_CHAMPION) }},
    [JOURNEY_BURNED_TOWER]  = {{ J_VAR(VAR_ECRUTEAK_CITY_STATE, 4) }},       // the beasts; Morty's Gym sets it too
    [JOURNEY_MORTY]         = {{ J_FLAG(FLAG_BADGE04_GET) }},
    [JOURNEY_THEATER]       = {{ J_VAR(VAR_ECRUTEAK_CITY_THEATER, 3) }},     // Surf, EcruteakCity_Theater_hns
    [JOURNEY_LIGHTHOUSE]    = {{ J_VAR(VAR_OLIVINE_CITY_STATE, 3) }},
    [JOURNEY_MEDICINE]      = {{ J_VAR(VAR_OLIVINE_CITY_STATE, 4) }},        // CianwoodShop_hns
    [JOURNEY_CHUCK]         = {{ J_FLAG(FLAG_BADGE05_GET) }},
    [JOURNEY_AMPHAROS]      = {{ J_VAR(VAR_OLIVINE_CITY_STATE, 5) }},
    [JOURNEY_JASMINE]       = {{ J_FLAG(FLAG_BADGE06_GET) }},
    [JOURNEY_LAKE_OF_RAGE]  = {{ J_VAR(VAR_MAHOGANY_TOWN_STATE, 2) }},       // the red Gyarados
    [JOURNEY_LANCE_LAKE]    = {{ J_VAR(VAR_MAHOGANY_TOWN_STATE, 4) }},
    [JOURNEY_LANCE_SHOP]    = {{ J_VAR(VAR_MAHOGANY_TOWN_STATE, 5) }},       // MahoganyTown_Shop_hns
    [JOURNEY_HIDEOUT]       = {{ J_VAR(VAR_MAHOGANY_TOWN_STATE, 14) }},      // the Electrode, RocketHideout_B2F_hns
    [JOURNEY_PRYCE]         = {{ J_FLAG(FLAG_BADGE07_GET) }},
    // The takeover starts with Elm's call at the seventh badge
    // (MahoganyTown_Gym_EventScript_SetupElmRocketCall); Mahogany 17 is the end.
    [JOURNEY_RADIO_TOWER]   = {{ J_VAR(VAR_GOLDENROD_CITY_STATE, 7), J_VAR(VAR_MAHOGANY_TOWN_STATE, 17) }}, // Basement Key
    [JOURNEY_UNDERGROUND]   = {{ J_ITEM(ITEM_CARD_KEY), J_VAR(VAR_GOLDENROD_CITY_STATE, 10) }},
    [JOURNEY_ARCHER]        = {{ J_VAR(VAR_GOLDENROD_CITY_STATE, 10), J_VAR(VAR_MAHOGANY_TOWN_STATE, 17) }},
    [JOURNEY_CLAIR]         = {{ J_FLAG(FLAG_BADGE08_GET) }},                // given in the Dragon's Den
    [JOURNEY_MASTER_BALL]   = {{ J_VAR(VAR_NEWBARKTOWN_LABSTATE, 8) }},
    [JOURNEY_KIMONO_GIRLS]  = {{ J_VAR(VAR_ECRUTEAK_CITY_THEATER, 7) }},     // the bell
    [JOURNEY_HO_OH]         = {{ J_VAR(VAR_ECRUTEAK_CITY_THEATER, 8) }},     // beaten or caught; the League gate wants it
    [JOURNEY_ROUTE_27]      = {{ J_VAR(VAR_ROUTE27_STATE, 2), J_FLAG(FLAG_IS_CHAMPION) }}, // ReceptionGate_hns
    [JOURNEY_VICTORY_ROAD]  = {{ J_VAR(VAR_LEAGUE_STATE, 1), J_FLAG(FLAG_IS_CHAMPION) }},  // Indigo Plateau Pokémon Center
    // VAR_LEAGUE_STATE goes back to 1 at the Pokémon Center: a lost run
    // starts again from Will, and so does the book.
    [JOURNEY_WILL]          = {{ J_VAR(VAR_LEAGUE_STATE, 2), J_FLAG(FLAG_IS_CHAMPION) }},
    [JOURNEY_KOGA]          = {{ J_VAR(VAR_LEAGUE_STATE, 3), J_FLAG(FLAG_IS_CHAMPION) }},
    [JOURNEY_BRUNO]         = {{ J_VAR(VAR_LEAGUE_STATE, 4), J_FLAG(FLAG_IS_CHAMPION) }},
    [JOURNEY_KAREN]         = {{ J_VAR(VAR_LEAGUE_STATE, 5), J_FLAG(FLAG_IS_CHAMPION) }},
    [JOURNEY_LANCE]         = {{ J_FLAG(FLAG_IS_CHAMPION) }},
    [JOURNEY_SS_TICKET]     = {{ J_VAR(VAR_NEWBARKTOWN_LABSTATE, 11) }},
    // Set when the ship lands (SSAqua_1F_EventScript_LeaveBoat) and never lowered; VAR_SSAQUA_STATE is not
    // used: the first Hall of Fame resets it to 0 (the landing sets 7).
    [JOURNEY_SS_AQUA]       = {{ J_VAR(VAR_VERMILION_CITY_STATE, 1) }},
    [JOURNEY_BROCK]         = {{ J_FLAG(FLAG_BADGE09_GET) }},
    [JOURNEY_MISTY]         = {{ J_FLAG(FLAG_BADGE10_GET) }},
    [JOURNEY_SURGE]         = {{ J_FLAG(FLAG_BADGE11_GET) }},
    [JOURNEY_ERIKA]         = {{ J_FLAG(FLAG_BADGE12_GET) }},
    [JOURNEY_JANINE]        = {{ J_FLAG(FLAG_BADGE14_GET) }},
    [JOURNEY_SABRINA]       = {{ J_FLAG(FLAG_BADGE13_GET) }},
    [JOURNEY_BLAINE]        = {{ J_FLAG(FLAG_BADGE15_GET) }},
    [JOURNEY_BLUE_CINNABAR] = {{ J_FLAG(FLAG_BADGE16_GET) }},
    // The landing resets VAR_KANTO_ROCKET_STORY_STATE to 0, before any of this
    // can happen; nothing else lowers it.
    [JOURNEY_POWER_PLANT]   = {{ J_VAR(VAR_KANTO_ROCKET_STORY_STATE, 2) }}, // the manager, then the officer (Route10_PowerPlant*_hns)
    [JOURNEY_CERULEAN_GYM]  = {{ J_VAR(VAR_KANTO_ROCKET_STORY_STATE, 3) }}, // CeruleanCity_Gym_hns
    [JOURNEY_ROUTE_24]      = {{ J_VAR(VAR_KANTO_ROCKET_STORY_STATE, 5) }}, // the grunt beaten, Route24_hns
    [JOURNEY_MACHINE_PART]  = {{ J_VAR(VAR_KANTO_ROCKET_STORY_STATE, 6) }}, // found in the Cerulean Gym
    [JOURNEY_RETURN_PART]   = {{ J_VAR(VAR_KANTO_ROCKET_STORY_STATE, 7), J_FLAG(FLAG_RETURNED_MACHINE_PART) }},
    [JOURNEY_MISTY_DATE]    = {{ J_VAR(VAR_CERULEAN_CITY_STATE, 3), J_FLAG(FLAG_BADGE10_GET) }}, // Route25_hns; the part return writes 2, but only before the date (once per save)
    [JOURNEY_RED]           = {{ J_FLAG(FLAG_DEFEATED_RED) }},
};

static const u8 sText_JourneyName[] = _("The Journey");
static const u8 sText_JourneyDone[] = _("Red has fallen. Your journey\nis complete!");

static const u8 sText_JourneyElm[] = _("Prof. Elm is waiting for you\nat his Lab in New Bark Town.");
static const u8 sText_JourneyMrPokemon[] = _("Run Prof. Elm's errand: visit\nMr. Pokémon north of Cherrygrove.");
static const u8 sText_JourneyBackToElm[] = _("Bring the Mystery Egg back to\nProf. Elm in New Bark Town.");
static const u8 sText_JourneyMom[] = _("Talk to Mom before you set off\non your journey.");
static const u8 sText_JourneyFalkner[] = _("Challenge Falkner at the\nViolet City Gym.");
static const u8 sText_JourneySlowpokeWell[] = _("Team Rocket is up to no good\nin the Slowpoke Well.");
static const u8 sText_JourneyBugsy[] = _("Challenge Bugsy at the\nAzalea Town Gym.");
static const u8 sText_JourneyIlex[] = _("Help the charcoal maker's boy\nfind his Farfetch'd.");
static const u8 sText_JourneyWhitney[] = _("Challenge Whitney at the\nGoldenrod City Gym.");
static const u8 sText_JourneyWhitneyCrying[] = _("Whitney is crying! Talk to her\nagain for your badge.");
static const u8 sText_JourneySquirtbottle[] = _("The Flower Shop owner in\nGoldenrod has something for you.");
static const u8 sText_JourneySudowoodo[] = _("An odd tree blocks Route 36.\nTry watering it!");
static const u8 sText_JourneyBurnedTower[] = _("Explore the Burned Tower in\nEcruteak City.");
static const u8 sText_JourneyMorty[] = _("Challenge Morty at the\nEcruteak City Gym.");
static const u8 sText_JourneyTheater[] = _("Team Rocket is making trouble\nat the Dance Theater.");
static const u8 sText_JourneyLighthouse[] = _("Find Jasmine, the Gym Leader,\nat the top of the Lighthouse.");
static const u8 sText_JourneyMedicine[] = _("Ampharos is sick. Get medicine\nat the Cianwood pharmacy.");
static const u8 sText_JourneyChuck[] = _("Challenge Chuck at the\nCianwood City Gym.");
static const u8 sText_JourneyAmpharos[] = _("Bring the medicine to Ampharos\nat the top of the Lighthouse.");
static const u8 sText_JourneyJasmine[] = _("Challenge Jasmine at the\nOlivine City Gym.");
static const u8 sText_JourneyLakeOfRage[] = _("Rumor has it there is a red\nGyarados at the Lake of Rage.");
static const u8 sText_JourneyLanceLake[] = _("Talk to Lance by the shore of\nthe Lake of Rage.");
static const u8 sText_JourneyLanceShop[] = _("Lance is waiting at the\nsouvenir shop in Mahogany.");
static const u8 sText_JourneyHideout[] = _("Stop Team Rocket in their\nhideout under the shop.");
static const u8 sText_JourneyPryce[] = _("Challenge Pryce at the\nMahogany Town Gym.");
static const u8 sText_JourneyRadioTower[] = _("Team Rocket has taken over\nthe Goldenrod Radio Tower!");
static const u8 sText_JourneyUnderground[] = _("Find the real Director in the\nGoldenrod Underground.");
static const u8 sText_JourneyArcher[] = _("Take the Card Key to the Radio\nTower and drive Team Rocket out.");
static const u8 sText_JourneyClair[] = _("Cross the Ice Path and challenge\nClair in Blackthorn City.");
static const u8 sText_JourneyClairDen[] = _("Clair sends you to the\nDragon's Den.");
static const u8 sText_JourneyMasterBall[] = _("Prof. Elm has something for\nyou. Visit his Lab.");
static const u8 sText_JourneyKimonoGirls[] = _("The Kimono Girls are waiting\nat the Ecruteak Dance Theater.");
static const u8 sText_JourneyHoOh[] = _("Take the Clear Bell to the\ntop of the Tin Tower.");
static const u8 sText_JourneyLugia[] = _("Take the Tidal Bell to the\ndepths of the Whirl Islands.");
static const u8 sText_JourneyRoute27[] = _("Head west of New Bark Town to\nthe Pokémon League gate.");
static const u8 sText_JourneyVictoryRoad[] = _("Cross Victory Road to the\nIndigo Plateau.");
static const u8 sText_JourneyWill[] = _("The Elite Four await. First:\nWill, master of Psychic types.");
static const u8 sText_JourneyKoga[] = _("Next of the Elite Four: Koga,\nmaster of Poison types.");
static const u8 sText_JourneyBruno[] = _("Next of the Elite Four: Bruno,\nmaster of Fighting types.");
static const u8 sText_JourneyKaren[] = _("Last of the Elite Four: Karen,\nmaster of Dark types.");
static const u8 sText_JourneyLance[] = _("Champion Lance awaits. Win and\ntake his place!");
static const u8 sText_JourneySsTicket[] = _("Prof. Elm has a gift for the\nnew Champion. Visit his Lab.");
static const u8 sText_JourneySsAqua[] = _("Sail on the S.S. Aqua from\nOlivine Port to reach Kanto.");
static const u8 sText_JourneyBrock[] = _("Challenge Brock at the\nPewter City Gym.");
static const u8 sText_JourneyMisty[] = _("Challenge Misty at the\nCerulean City Gym.");
static const u8 sText_JourneySurge[] = _("Challenge Lt. Surge at the\nVermilion City Gym.");
static const u8 sText_JourneyErika[] = _("Challenge Erika at the\nCeladon City Gym.");
static const u8 sText_JourneyJanine[] = _("Challenge Janine at the\nFuchsia City Gym.");
static const u8 sText_JourneySabrina[] = _("Challenge Sabrina at the\nSaffron City Gym.");
static const u8 sText_JourneyBlaine[] = _("Challenge Blaine at the\nSeafoam Islands Gym.");
static const u8 sText_JourneyBlueCinnabar[] = _("Find Blue on Cinnabar Island.\nHe wants all the other badges.");
static const u8 sText_JourneyBlueViridian[] = _("Blue is waiting at the\nViridian City Gym.");
static const u8 sText_JourneyPowerPlant[] = _("The Route 10 Power Plant has\nlost power. See the manager.");
static const u8 sText_JourneyCeruleanGym[] = _("A shady character was seen in\nCerulean. Check the Gym!");
static const u8 sText_JourneyRoute24[] = _("The Rocket ran north. Catch\nhim on Route 24.");
static const u8 sText_JourneyMachinePart[] = _("The Machine Part is hidden in\nthe Cerulean Gym. Find it!");
static const u8 sText_JourneyReturnPart[] = _("Bring the Machine Part back to\nthe Power Plant manager.");
static const u8 sText_JourneyMistyDate[] = _("Misty isn't at her Gym. Look\nfor her on Route 25.");
static const u8 sText_JourneyRed[] = _("A legendary Trainer waits at\nthe summit of Mt. Silver.");

#define J_OBJ(gfx)  gfx, QUEST_SPRITE_OBJECT
#define J_MON(mon)  mon, QUEST_SPRITE_MON
#define J_ITM(item) item, QUEST_SPRITE_ITEM

static const struct QuestStep sJourneySteps[JOURNEY_STEP_COUNT] =
{
    [JOURNEY_ELM]            = { sText_JourneyElm,           sText_PlaceNewBark,      J_OBJ(OBJ_EVENT_GFX_ELM_HNS) },
    [JOURNEY_MR_POKEMON]     = { sText_JourneyMrPokemon,     sText_PlaceRoute30,      J_OBJ(OBJ_EVENT_GFX_GENTLEMAN_HNS) },
    [JOURNEY_BACK_TO_ELM]    = { sText_JourneyBackToElm,     sText_PlaceNewBark,      J_ITM(ITEM_MYSTERY_EGG) },
    [JOURNEY_MOM]            = { sText_JourneyMom,           sText_PlaceNewBark,      J_OBJ(OBJ_EVENT_GFX_MOM_HNS) },
    [JOURNEY_FALKNER]        = { sText_JourneyFalkner,       sText_Violet,              J_OBJ(OBJ_EVENT_GFX_FALKNER_HNS) },
    [JOURNEY_SLOWPOKE_WELL]  = { sText_JourneySlowpokeWell,  sText_Azalea,              J_OBJ(OBJ_EVENT_GFX_PROTON_HNS) },
    [JOURNEY_BUGSY]          = { sText_JourneyBugsy,         sText_Azalea,              J_OBJ(OBJ_EVENT_GFX_BUGSY_HNS) },
    [JOURNEY_ILEX_FOREST]    = { sText_JourneyIlex,          sText_PlaceIlex,         J_MON(SPECIES_FARFETCHD) },
    [JOURNEY_WHITNEY]        = { sText_JourneyWhitney,       sText_Goldenrod,           J_OBJ(OBJ_EVENT_GFX_WHITNEY_HNS) },
    [JOURNEY_WHITNEY_CRYING] = { sText_JourneyWhitneyCrying, sText_Goldenrod,           J_OBJ(OBJ_EVENT_GFX_WHITNEY_HNS) },
    [JOURNEY_SQUIRTBOTTLE]   = { sText_JourneySquirtbottle,  sText_Goldenrod,           J_ITM(ITEM_SQUIRT_BOTTLE) },
    [JOURNEY_SUDOWOODO]      = { sText_JourneySudowoodo,     sText_PlaceRoute36,      J_MON(SPECIES_SUDOWOODO) },
    [JOURNEY_BURNED_TOWER]   = { sText_JourneyBurnedTower,   sText_Ecruteak,            J_OBJ(OBJ_EVENT_GFX_EUSINE_HNS) },
    [JOURNEY_MORTY]          = { sText_JourneyMorty,         sText_Ecruteak,            J_OBJ(OBJ_EVENT_GFX_MORTY_HNS) },
    [JOURNEY_THEATER]        = { sText_JourneyTheater,       sText_Ecruteak,            J_OBJ(OBJ_EVENT_GFX_ROCKET_M_HNS) },
    [JOURNEY_LIGHTHOUSE]     = { sText_JourneyLighthouse,    sText_Olivine,             J_OBJ(OBJ_EVENT_GFX_JASMINE_HNS) },
    [JOURNEY_MEDICINE]       = { sText_JourneyMedicine,      sText_Cianwood,            J_ITM(ITEM_SECRET_POTION) },
    [JOURNEY_CHUCK]          = { sText_JourneyChuck,         sText_Cianwood,            J_OBJ(OBJ_EVENT_GFX_CHUCK_HNS) },
    [JOURNEY_AMPHAROS]       = { sText_JourneyAmpharos,      sText_Olivine,             J_MON(SPECIES_AMPHAROS) },
    [JOURNEY_JASMINE]        = { sText_JourneyJasmine,       sText_Olivine,             J_OBJ(OBJ_EVENT_GFX_JASMINE_HNS) },
    [JOURNEY_LAKE_OF_RAGE]   = { sText_JourneyLakeOfRage,    sText_PlaceLakeOfRage,   J_OBJ(OBJ_EVENT_GFX_SHINY_GYARADOS_HNS) },
    [JOURNEY_LANCE_LAKE]     = { sText_JourneyLanceLake,     sText_PlaceLakeOfRage,   J_OBJ(OBJ_EVENT_GFX_LANCE_HNS) },
    [JOURNEY_LANCE_SHOP]     = { sText_JourneyLanceShop,     sText_Mahogany,            J_OBJ(OBJ_EVENT_GFX_LANCE_HNS) },
    [JOURNEY_HIDEOUT]        = { sText_JourneyHideout,       sText_Mahogany,            J_OBJ(OBJ_EVENT_GFX_PETREL_HNS) },
    [JOURNEY_PRYCE]          = { sText_JourneyPryce,         sText_Mahogany,            J_OBJ(OBJ_EVENT_GFX_PRYCE_HNS) },
    [JOURNEY_RADIO_TOWER]    = { sText_JourneyRadioTower,    sText_Goldenrod,           J_OBJ(OBJ_EVENT_GFX_ROCKET_M_HNS) },
    [JOURNEY_UNDERGROUND]    = { sText_JourneyUnderground,   sText_Goldenrod,           J_ITM(ITEM_BASEMENT_KEY) },
    [JOURNEY_ARCHER]         = { sText_JourneyArcher,        sText_Goldenrod,           J_OBJ(OBJ_EVENT_GFX_ARCHER_HNS) },
    [JOURNEY_CLAIR]          = { sText_JourneyClair,         sText_Blackthorn,          J_OBJ(OBJ_EVENT_GFX_CLAIR_HNS) },
    [JOURNEY_CLAIR_DEN]      = { sText_JourneyClairDen,      sText_DragonsDen,          J_OBJ(OBJ_EVENT_GFX_CLAIR_HNS) },
    [JOURNEY_MASTER_BALL]    = { sText_JourneyMasterBall,    sText_PlaceNewBark,      J_OBJ(OBJ_EVENT_GFX_ELM_HNS) },
    [JOURNEY_KIMONO_GIRLS]   = { sText_JourneyKimonoGirls,   sText_Ecruteak,            J_OBJ(OBJ_EVENT_GFX_KIMONO_HNS) },
    [JOURNEY_HO_OH]          = { sText_JourneyHoOh,          sText_PlaceTinTower,     J_MON(SPECIES_HO_OH) },
    [JOURNEY_LUGIA]          = { sText_JourneyLugia,         sText_PlaceWhirlIslands, J_MON(SPECIES_LUGIA) },
    [JOURNEY_ROUTE_27]       = { sText_JourneyRoute27,       sText_PlaceRoute27,      J_OBJ(OBJ_EVENT_GFX_OFFICER_HNS) },
    [JOURNEY_VICTORY_ROAD]   = { sText_JourneyVictoryRoad,   sText_PlaceVictoryRoad,  J_OBJ(OBJ_EVENT_GFX_SILVER_HNS) },
    [JOURNEY_WILL]           = { sText_JourneyWill,          sText_IndigoPlateau,       J_OBJ(OBJ_EVENT_GFX_WILL_HNS) },
    [JOURNEY_KOGA]           = { sText_JourneyKoga,          sText_IndigoPlateau,       J_OBJ(OBJ_EVENT_GFX_KOGA_HNS) },
    [JOURNEY_BRUNO]          = { sText_JourneyBruno,         sText_IndigoPlateau,       J_OBJ(OBJ_EVENT_GFX_BRUNO_HNS) },
    [JOURNEY_KAREN]          = { sText_JourneyKaren,         sText_IndigoPlateau,       J_OBJ(OBJ_EVENT_GFX_KAREN_HNS) },
    [JOURNEY_LANCE]          = { sText_JourneyLance,         sText_IndigoPlateau,       J_OBJ(OBJ_EVENT_GFX_LANCE_HNS) },
    [JOURNEY_SS_TICKET]      = { sText_JourneySsTicket,      sText_PlaceNewBark,      J_ITM(ITEM_SS_TICKET) },
    [JOURNEY_SS_AQUA]        = { sText_JourneySsAqua,        sText_Olivine,             J_OBJ(OBJ_EVENT_GFX_SAILOR_HNS) },
    [JOURNEY_BROCK]          = { sText_JourneyBrock,         sText_Pewter,              J_OBJ(OBJ_EVENT_GFX_BROCK_HNS) },
    [JOURNEY_MISTY]          = { sText_JourneyMisty,         sText_Cerulean,            J_OBJ(OBJ_EVENT_GFX_MISTY_HNS) },
    [JOURNEY_SURGE]          = { sText_JourneySurge,         sText_Vermilion,           J_OBJ(OBJ_EVENT_GFX_SURGE_HNS) },
    [JOURNEY_ERIKA]          = { sText_JourneyErika,         sText_Celadon,             J_OBJ(OBJ_EVENT_GFX_ERIKA_HNS) },
    [JOURNEY_JANINE]         = { sText_JourneyJanine,        sText_Fuchsia,             J_OBJ(OBJ_EVENT_GFX_JANINE_HNS) },
    [JOURNEY_SABRINA]        = { sText_JourneySabrina,       sText_Saffron,             J_OBJ(OBJ_EVENT_GFX_SABRINA_HNS) },
    [JOURNEY_BLAINE]         = { sText_JourneyBlaine,        sText_Seafoam,             J_OBJ(OBJ_EVENT_GFX_BLAINE_HNS) },
    [JOURNEY_BLUE_CINNABAR]  = { sText_JourneyBlueCinnabar,  sText_Cinnabar,            J_OBJ(OBJ_EVENT_GFX_BLUE_HNS) },
    [JOURNEY_BLUE_VIRIDIAN]  = { sText_JourneyBlueViridian,  sText_Viridian,            J_OBJ(OBJ_EVENT_GFX_BLUE_HNS) },
    [JOURNEY_POWER_PLANT]    = { sText_JourneyPowerPlant,    sText_PlaceRoute10,      J_OBJ(OBJ_EVENT_GFX_SCIENTIST_M_HNS) },
    [JOURNEY_CERULEAN_GYM]   = { sText_JourneyCeruleanGym,   sText_Cerulean,            J_OBJ(OBJ_EVENT_GFX_OFFICER_HNS) },
    [JOURNEY_ROUTE_24]       = { sText_JourneyRoute24,       sText_PlaceRoute24,      J_OBJ(OBJ_EVENT_GFX_ROCKET_M_HNS) },
    [JOURNEY_MACHINE_PART]   = { sText_JourneyMachinePart,   sText_Cerulean,            J_ITM(ITEM_MACHINE_PART) },
    [JOURNEY_RETURN_PART]    = { sText_JourneyReturnPart,    sText_PlaceRoute10,      J_OBJ(OBJ_EVENT_GFX_SCIENTIST_M_HNS) },
    [JOURNEY_MISTY_DATE]     = { sText_JourneyMistyDate,     sText_PlaceRoute25,      J_OBJ(OBJ_EVENT_GFX_MISTY_HNS) },
    [JOURNEY_RED]            = { sText_JourneyRed,           sText_PlaceMtSilver,     J_OBJ(OBJ_EVENT_GFX_RED_NORMAL_HNS) },
};

static const struct QuestStep sJourneyDoneStep = { sText_JourneyDone, sText_PlaceMtSilver, J_OBJ(OBJ_EVENT_GFX_RED_NORMAL_HNS) };

#undef J_FLAG
#undef J_VAR
#undef J_ITEM
#undef J_OBJ
#undef J_MON
#undef J_ITM

static bool32 IsJourneyConditionMet(const struct JourneyCondition *cond)
{
    switch (cond->type)
    {
    case JOURNEY_FLAG:
        return FlagGet(cond->id);
    case JOURNEY_VAR_GE:
        return VarGet(cond->id) >= cond->value;
    case JOURNEY_ITEM:
        return CheckBagHasItem(cond->id, 1);
    default:
        return FALSE;
    }
}

// TRUE for a variant, so that the scan steps over it.
static bool32 IsJourneyStepDone(u32 step)
{
    const struct JourneyDone *done = &sJourneyDone[step];

    if (done->cond[0].type == JOURNEY_NONE)
        return TRUE;
    return IsJourneyConditionMet(&done->cond[0]) || IsJourneyConditionMet(&done->cond[1]);
}

static void GetJourneyProgress(struct QuestProgress *progress)
{
    u32 step;

    // The last step. The ship's landing clears the Kanto badges again (a second
    // trip), but Red beaten is the end of the story whatever else is undone.
    if (FlagGet(FLAG_DEFEATED_RED))
    {
        progress->state = QUEST_STATE_COMPLETED;
        return;
    }

    for (step = 0; step < JOURNEY_STEP_COUNT; step++)
    {
        if (!IsJourneyStepDone(step))
            break;
    }
    if (step == JOURNEY_STEP_COUNT)
    {
        progress->state = QUEST_STATE_COMPLETED;
        return;
    }

    switch (step)
    {
    case JOURNEY_WHITNEY:
        // Beaten, she cries (3) until the player walks up to her (4), then
        // gives the badge (GoldenrodCity_Gym_hns).
        if (VarGet(VAR_GOLDENROD_CITY_STATE) == 3 || VarGet(VAR_GOLDENROD_CITY_STATE) == 4)
            step = JOURNEY_WHITNEY_CRYING;
        break;
    case JOURNEY_CLAIR:
        // Clair's badge is not given at her Gym: beating her there sends the
        // player to the Dragon's Den, where FLAG_BADGE08_GET is set.
        if (FlagGet(FLAG_DEFEATED_BLACKTHORN_GYM))
            step = JOURNEY_CLAIR_DEN;
        break;
    case JOURNEY_HO_OH:
        // Route 39 asked the player which one (1 Lugia, 2 Ho-Oh).
        if (VarGet(VAR_LUGIA_OR_HOOH) == 1)
            step = JOURNEY_LUGIA;
        break;
    case JOURNEY_BLUE_CINNABAR:
        // Blue is at Cinnabar until the player has talked to him there.
        if (!FlagGet(FLAG_HIDE_VIRIDIAN_BLUE) && FlagGet(FLAG_HIDE_CINNABAR_BLUE))
            step = JOURNEY_BLUE_VIRIDIAN;
        break;
    }
    progress->state = QUEST_STATE_ACTIVE;
    progress->step = step;
}

// The two badge quests the Journey replaced (D6). Their ids stay - they index
// the saved favourite and NEW bits - but the book never lists or counts them
// (they are not in QUEST_STORY_ORDER), and they read as locked.
static const u8 sText_JohtoName[] = _("Johto Badges");
static const u8 sText_KantoName[] = _("Kanto Badges");

// ---- TcloneR ----
//
// Hidden until the first scientist has been met (VAR_TCLONER_STAGE, set by
// the scientist's script). The step is that stage,
// but for Silph Co. (TClonerIsAtSilph). Each prize of the reward
// table (sRewards in tcloner.c) is a subquest, done once collected
// (VAR_TCLONER_REWARDS counts them in order): keep the two lists in step.

static const u8 sText_TcloneName[] = _("The TcloneR");
static const u8 sText_TcloneMap[] = _("Johto and Kanto");
static const u8 sText_TcloneDone[] = _("Every prize collected.\nThe TcloneR has no more to give.");
static const u8 sText_TcloneStep0[] = _("Nothing to do yet.");
static const u8 sText_TcloneStep1[] = _("Find the scientist again in\nMahogany, Goldenrod, Cerulean.");
static const u8 sText_TcloneSilph[] = _("The scientist tried for a job at\nSilph Co. Look for him there.");
static const u8 sText_TcloneStep4[] = _("A scientist now works at Oak's\nLab. Clone Pokémon for prizes.");
static const u8 sText_TcloneStep5[] = _("Clones so far: {STR_VAR_1}.\nNext prize at {STR_VAR_3} clones.");
static const u8 sText_TcloneReward[] = _("A prize is waiting: show your\nclones to the scientist!");
static const u8 sText_PalletTown[] = _("Pallet Town");

static const struct QuestStep sTcloneSteps[] =
{
    [0] = { sText_TcloneStep0, sText_TcloneMap,   OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
    [1] = { sText_TcloneStep1, sText_TcloneMap,   OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
    [2] = { sText_TcloneStep1, sText_TcloneMap,   OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
    [3] = { sText_TcloneStep1, sText_TcloneMap,   OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
    [4] = { sText_TcloneStep4, sText_PalletTown,  OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
    [5] = { sText_TcloneStep5, sText_PalletTown,  OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
    // The single scientist pays the prize wherever the scientist stands: before
    // stage 4 in any of the cities of step 1, after it at Oak's Lab.
    [6] = { sText_TcloneReward, sText_TcloneMap,  OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
    [7] = { sText_TcloneReward, sText_PalletTown, OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
    // Between Cerulean and Oak's Lab, without and with a prize waiting.
    [8] = { sText_TcloneSilph,  sText_Saffron,    OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
    [9] = { sText_TcloneReward, sText_Saffron,    OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
};

#define TCLONE_STEP_LAB          4
#define TCLONE_STEP_REWARD       6
#define TCLONE_STEP_REWARD_LAB   7
#define TCLONE_STEP_SILPH        8
#define TCLONE_STEP_REWARD_SILPH 9

static const struct QuestStep sTcloneDone = { sText_TcloneDone, sText_PalletTown, OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT };

static const u8 sText_Got[] = _("Got");
static const u8 sText_Tclone10[] = _("10 clones");
static const u8 sText_Tclone20[] = _("20 clones");
static const u8 sText_Tclone30[] = _("30 clones");
static const u8 sText_Tclone40[] = _("40 clones");
static const u8 sText_Tclone50[] = _("50 clones");
static const u8 sText_Tclone60[] = _("60 clones");
static const u8 sText_Tclone70[] = _("70 clones");
static const u8 sText_Tclone80[] = _("80 clones");
static const u8 sText_Tclone90[] = _("90 clones");
static const u8 sText_Tclone100[] = _("100 clones");
static const u8 sText_TclonePrize0[] = _("20 Quick Balls.");
static const u8 sText_TclonePrize1[] = _("10 Nuggets.");
static const u8 sText_TclonePrize2[] = _("20 Ultra Balls.");
static const u8 sText_TclonePrize3[] = _("15 Max Repels.");
static const u8 sText_TclonePrize4[] = _("10 Rare Candies.");
static const u8 sText_TclonePrize5[] = _("10 Big Nuggets.");
static const u8 sText_TclonePrize6[] = _("A shiny Totodile, at Lv. 5.");
static const u8 sText_TclonePrize7[] = _("A shiny Chikorita, at Lv. 5.");
static const u8 sText_TclonePrize8[] = _("A shiny Cyndaquil, at Lv. 5.");
static const u8 sText_TclonePrize9[] = _("A shiny Weezing, at Lv. 50.");
static const u8 sText_TclonePrize10[] = _("A shiny Arbok, at Lv. 50.");
static const u8 sText_TclonePrize11[] = _("A shiny Meowth, at Lv. 50.");

// No map on the prize rows: any scientist pays them, wherever he is.
#define TCLONE_ITEM(clones, n, item) { sText_Tclone##clones, sText_TclonePrize##n, NULL, item, QUEST_SPRITE_ITEM, sText_Got }
#define TCLONE_MON(clones, n, species) { sText_Tclone##clones, sText_TclonePrize##n, NULL, species, QUEST_SPRITE_MON, sText_Got }
static const struct QuestSubquestInfo sTcloneSubquests[TCLONER_REWARD_STEPS] =
{
    TCLONE_ITEM(10,   0, ITEM_QUICK_BALL),
    TCLONE_ITEM(20,   1, ITEM_NUGGET),
    TCLONE_ITEM(30,   2, ITEM_ULTRA_BALL),
    TCLONE_ITEM(40,   3, ITEM_MAX_REPEL),
    TCLONE_ITEM(50,   4, ITEM_RARE_CANDY),
    TCLONE_ITEM(60,   5, ITEM_BIG_NUGGET),
    TCLONE_MON(70,    6, SPECIES_TOTODILE),
    TCLONE_MON(80,    7, SPECIES_CHIKORITA),
    TCLONE_MON(90,    8, SPECIES_CYNDAQUIL),
    TCLONE_MON(100,   9, SPECIES_WEEZING),
    TCLONE_MON(100,  10, SPECIES_ARBOK),
    TCLONE_MON(100,  11, SPECIES_MEOWTH),
};

static void GetTclonerProgress(struct QuestProgress *progress)
{
    u32 stage = VarGet(VAR_TCLONER_STAGE);

    if (TClonerAllRewardsClaimed())
    {
        progress->state = QUEST_STATE_COMPLETED;
        return;
    }
    if (stage == 0)
    {
        progress->state = QUEST_STATE_LOCKED;
        return;
    }
    if (TClonerIsRewardDue())
    {
        progress->state = QUEST_STATE_REWARD;
        if (TClonerIsAtSilph())
            progress->step = TCLONE_STEP_REWARD_SILPH;
        else
            progress->step = stage >= TCLONE_STEP_LAB ? TCLONE_STEP_REWARD_LAB : TCLONE_STEP_REWARD;
        return;
    }
    progress->state = QUEST_STATE_ACTIVE;
    progress->step = TClonerIsAtSilph() ? TCLONE_STEP_SILPH : stage;
}

static bool32 IsTclonePrizeCollected(u32 subquest)
{
    return VarGet(VAR_TCLONER_REWARDS) > subquest;
}

// {STR_VAR_1} clones so far, {STR_VAR_3} needed for the next prize.
static void BufferTclonerText(void)
{
    ConvertIntToDecimalStringN(gStringVar1, VarGet(VAR_TCLONER_COUNT), STR_CONV_MODE_LEFT_ALIGN, 5);
    ConvertIntToDecimalStringN(gStringVar3, TClonerGetNextRewardClones(), STR_CONV_MODE_LEFT_ALIGN, 3);
}

// ---- Red's Path ----
//
// Hidden until the aide's introduction has been seen. Steps 0-7 are the next
// challenge, 8-15 a prize waiting at that challenge's Gym (only the map is
// used there: the book's own "your reward is waiting" text covers the rest).

static const u8 sText_RedsName[] = _("Red's Path");
static const u8 sText_RedsMap[] = _("Kanto Gyms");
static const u8 sText_RedsDone[] = _("Red's journey is finished:\nall eight Gyms and prizes.");
static const struct QuestStep sRedsDone = { sText_RedsDone, sText_RedsMap, OBJ_EVENT_GFX_RED_NORMAL_HNS, QUEST_SPRITE_OBJECT };

static const u8 sText_RedsStep0[] = _("Win the Gym, then ask the aide\nto play Red against Brock.");
static const u8 sText_RedsStep1[] = _("Win the Gym, then ask the aide\nto play Red against Misty.");
static const u8 sText_RedsStep2[] = _("Win the Gym, then ask the aide\nto play Red against Surge.");
static const u8 sText_RedsStep3[] = _("Win the Gym, then ask the aide\nto play Red against Erika.");
static const u8 sText_RedsStep4[] = _("Win the Gym, then ask the aide\nto play Red against Koga.");
static const u8 sText_RedsStep5[] = _("Win the Gym, then ask the aide\nto play Red against Sabrina.");
static const u8 sText_RedsStep6[] = _("Win the Gym, then ask the aide\nto play Red against Blaine.");
static const u8 sText_RedsStep7[] = _("Win the Gym, then ask the aide\nto play Red against Giovanni.");

#define REDS_STEP(n, map, gfx) { sText_RedsStep##n, map, gfx, QUEST_SPRITE_OBJECT }
#define REDS_PRIZE_STEP(map, gfx) { NULL, map, gfx, QUEST_SPRITE_OBJECT }
static const struct QuestStep sRedsSteps[] =
{
    REDS_STEP(0, sText_Pewter,    OBJ_EVENT_GFX_BROCK_HNS),
    REDS_STEP(1, sText_Cerulean,  OBJ_EVENT_GFX_MISTY_HNS),
    REDS_STEP(2, sText_Vermilion, OBJ_EVENT_GFX_SURGE_HNS),
    REDS_STEP(3, sText_Celadon,   OBJ_EVENT_GFX_ERIKA_HNS),
    REDS_STEP(4, sText_Fuchsia,   OBJ_EVENT_GFX_KOGA_HNS),
    REDS_STEP(5, sText_Saffron,   OBJ_EVENT_GFX_SABRINA_HNS),
    REDS_STEP(6, sText_Seafoam,   OBJ_EVENT_GFX_BLAINE_HNS),
    REDS_STEP(7, sText_Viridian,  OBJ_EVENT_GFX_GIOVANNI_HNS),
    REDS_PRIZE_STEP(sText_Pewter,    OBJ_EVENT_GFX_BROCK_HNS),
    REDS_PRIZE_STEP(sText_Cerulean,  OBJ_EVENT_GFX_MISTY_HNS),
    REDS_PRIZE_STEP(sText_Vermilion, OBJ_EVENT_GFX_SURGE_HNS),
    REDS_PRIZE_STEP(sText_Celadon,   OBJ_EVENT_GFX_ERIKA_HNS),
    REDS_PRIZE_STEP(sText_Fuchsia,   OBJ_EVENT_GFX_KOGA_HNS),
    REDS_PRIZE_STEP(sText_Saffron,   OBJ_EVENT_GFX_SABRINA_HNS),
    REDS_PRIZE_STEP(sText_Seafoam,   OBJ_EVENT_GFX_BLAINE_HNS),
    REDS_PRIZE_STEP(sText_Viridian,  OBJ_EVENT_GFX_GIOVANNI_HNS),
};

static const u8 sText_RedsLeader0[] = _("Brock");
static const u8 sText_RedsLeader1[] = _("Misty");
static const u8 sText_RedsLeader2[] = _("Lt. Surge");
static const u8 sText_RedsLeader3[] = _("Erika");
static const u8 sText_RedsLeader4[] = _("Koga");
static const u8 sText_RedsLeader5[] = _("Sabrina");
static const u8 sText_RedsLeader6[] = _("Blaine");
static const u8 sText_RedsLeader7[] = _("Giovanni");
static const u8 sText_RedsWonDesc[] = _("Beaten with Red's team,\nas in his journey.");

#define REDS_SUB(n, map, gfx) { sText_RedsLeader##n, sText_RedsWonDesc, map, gfx, QUEST_SPRITE_OBJECT, sText_Won }
static const struct QuestSubquestInfo sRedsSubquests[] =
{
    REDS_SUB(0, sText_Pewter,    OBJ_EVENT_GFX_BROCK_HNS),
    REDS_SUB(1, sText_Cerulean,  OBJ_EVENT_GFX_MISTY_HNS),
    REDS_SUB(2, sText_Vermilion, OBJ_EVENT_GFX_SURGE_HNS),
    REDS_SUB(3, sText_Celadon,   OBJ_EVENT_GFX_ERIKA_HNS),
    REDS_SUB(4, sText_Fuchsia,   OBJ_EVENT_GFX_KOGA_HNS),
    REDS_SUB(5, sText_Saffron,   OBJ_EVENT_GFX_SABRINA_HNS),
    REDS_SUB(6, sText_Seafoam,   OBJ_EVENT_GFX_BLAINE_HNS),
    REDS_SUB(7, sText_Viridian,  OBJ_EVENT_GFX_GIOVANNI_HNS),
};

static void GetRedsPathProgress(struct QuestProgress *progress)
{
    u32 prize, next;

    if (!RedsPath_IsIntroSeen())
    {
        progress->state = QUEST_STATE_LOCKED;
        return;
    }
    prize = RedsPath_GetPrizeWaiting();
    if (prize < REDS_PATH_CHALLENGE_COUNT)
    {
        progress->state = QUEST_STATE_REWARD;
        progress->step = REDS_PATH_CHALLENGE_COUNT + prize;
        return;
    }
    next = RedsPath_GetNextChallenge();
    if (next >= REDS_PATH_CHALLENGE_COUNT)
    {
        progress->state = QUEST_STATE_COMPLETED;
        return;
    }
    progress->state = QUEST_STATE_ACTIVE;
    progress->step = next;
}

static bool32 IsRedsPathChallengeDone(u32 subquest)
{
    return RedsPath_IsChallengeWon(subquest);
}

// ---- A: Throw Master (side quest, docs/plans/side-quests.md) ----
//
// Hidden until the Camper on Route 36 is told yes. The counts and the prizes
// live in VAR_SQ_THROW_MASTER (constants/side_quests.h). Step 1 is the same
// quest with OVERWORLD CATCH off: only the first task can be done then (D2).

static const u8 sText_ThrowMasterName[] = _("Throw Master");
static const u8 sText_Route36[] = _("Route 36");
static const u8 sText_ThrowMasterStep0[] = _("Unseen, far, water so far:\n{STR_VAR_1}.");
static const u8 sText_ThrowMasterStep1[] = _("Unseen so far: {STR_VAR_1}. The rest\nneeds OVERWORLD CATCH on.");
static const u8 sText_ThrowMasterDone[] = _("The Camper's three tests are\nbehind you. The Charm is yours.");

#define THROW_MASTER_STEP_CATCH_ON  0
#define THROW_MASTER_STEP_CATCH_OFF 1
#define THROW_MASTER_STEP_REWARD    2

static const struct QuestStep sThrowMasterSteps[] =
{
    [THROW_MASTER_STEP_CATCH_ON]  = { sText_ThrowMasterStep0, sText_Route36, OBJ_EVENT_GFX_CAMPER_HNS, QUEST_SPRITE_OBJECT },
    [THROW_MASTER_STEP_CATCH_OFF] = { sText_ThrowMasterStep1, sText_Route36, OBJ_EVENT_GFX_CAMPER_HNS, QUEST_SPRITE_OBJECT },
    // desc NULL: the book's own "your reward is waiting" text.
    [THROW_MASTER_STEP_REWARD]    = { NULL,                   sText_Route36, OBJ_EVENT_GFX_CAMPER_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sThrowMasterDone = { sText_ThrowMasterDone, sText_Route36, ITEM_CATCHING_CHARM, QUEST_SPRITE_ITEM };

static const u8 sText_Done[] = _("Done");
static const u8 sText_ThrowMasterTask0[] = _("Unseen");
static const u8 sText_ThrowMasterTask1[] = _("Long Shot");
static const u8 sText_ThrowMasterTask2[] = _("On the Water");
static const u8 sText_ThrowMasterTaskDesc0[] = _("10 Pokémon caught before\nthey noticed you.");
static const u8 sText_ThrowMasterTaskDesc1[] = _("5 Pokémon caught with a\nBall thrown from 5 tiles.");
static const u8 sText_ThrowMasterTaskDesc2[] = _("3 Pokémon caught while\nthey were on the water.");

static const struct QuestSubquestInfo sThrowMasterSubquests[THROW_MASTER_TASK_COUNT] =
{
    [THROW_MASTER_TASK_UNNOTICED] = { sText_ThrowMasterTask0, sText_ThrowMasterTaskDesc0, sText_Route36, ITEM_QUICK_BALL, QUEST_SPRITE_ITEM, sText_Done },
    [THROW_MASTER_TASK_FAR]       = { sText_ThrowMasterTask1, sText_ThrowMasterTaskDesc1, sText_Route36, ITEM_ULTRA_BALL, QUEST_SPRITE_ITEM, sText_Done },
    [THROW_MASTER_TASK_WATER]     = { sText_ThrowMasterTask2, sText_ThrowMasterTaskDesc2, sText_Route36, ITEM_DIVE_BALL,  QUEST_SPRITE_ITEM, sText_Done },
};

static void GetThrowMasterProgress(struct QuestProgress *progress)
{
    progress->step = IsOverworldCatchEnabled() ? THROW_MASTER_STEP_CATCH_ON : THROW_MASTER_STEP_CATCH_OFF;
    switch (ThrowMaster_GetState())
    {
    case THROW_MASTER_STATE_NEW:
        progress->state = QUEST_STATE_LOCKED;
        break;
    case THROW_MASTER_STATE_REWARD:
    case THROW_MASTER_STATE_CHARM:
        progress->state = QUEST_STATE_REWARD;
        progress->step = THROW_MASTER_STEP_REWARD;
        break;
    case THROW_MASTER_STATE_DONE:
        progress->state = QUEST_STATE_COMPLETED;
        break;
    default:
        progress->state = QUEST_STATE_ACTIVE;
        break;
    }
}

static bool32 IsThrowMasterTaskDone(u32 subquest)
{
    return ThrowMaster_IsTaskDone(subquest);
}

// {STR_VAR_1}: the three counts against their goals, "3/10, 1/5, 0/3"; with
// OVERWORLD CATCH off only the first.
static void BufferThrowMasterText(void)
{
    u8 *str = ConvertIntToDecimalStringN(gStringVar1, ThrowMaster_GetCount(THROW_MASTER_TASK_UNNOTICED), STR_CONV_MODE_LEFT_ALIGN, 2);

    str = StringCopy(str, COMPOUND_STRING("/"));
    str = ConvertIntToDecimalStringN(str, THROW_MASTER_UNNOTICED_GOAL, STR_CONV_MODE_LEFT_ALIGN, 2);
    if (!IsOverworldCatchEnabled())
        return;
    str = StringCopy(str, COMPOUND_STRING(", "));
    str = ConvertIntToDecimalStringN(str, ThrowMaster_GetCount(THROW_MASTER_TASK_FAR), STR_CONV_MODE_LEFT_ALIGN, 1);
    str = StringCopy(str, COMPOUND_STRING("/"));
    str = ConvertIntToDecimalStringN(str, THROW_MASTER_FAR_GOAL, STR_CONV_MODE_LEFT_ALIGN, 1);
    str = StringCopy(str, COMPOUND_STRING(", "));
    str = ConvertIntToDecimalStringN(str, ThrowMaster_GetCount(THROW_MASTER_TASK_WATER), STR_CONV_MODE_LEFT_ALIGN, 1);
    str = StringCopy(str, COMPOUND_STRING("/"));
    ConvertIntToDecimalStringN(str, THROW_MASTER_WATER_GOAL, STR_CONV_MODE_LEFT_ALIGN, 1);
}

// ---- B: Ninja School (side quest, docs/plans/side-quests.md) ----
//
// Hidden until Janine's student outside the Fuchsia Gym is told yes. The count is
// in VAR_SQ_NINJA (constants/side_quests.h). No subquests.

static const u8 sText_NinjaName[] = _("Ninja School");
static const u8 sText_FuchsiaCity[] = _("Fuchsia City");
static const u8 sText_NinjaStep0[] = _("Touch a Pokémon that has not seen\nyou to start a battle: {STR_VAR_1} left.");
static const u8 sText_NinjaDone[] = _("Janine's student is pleased.\nThe Focus Sash is yours.");

#define NINJA_STEP_ACTIVE 0
#define NINJA_STEP_REWARD 1

static const struct QuestStep sNinjaSteps[] =
{
    [NINJA_STEP_ACTIVE] = { sText_NinjaStep0, sText_FuchsiaCity, OBJ_EVENT_GFX_JANINE_HNS, QUEST_SPRITE_OBJECT },
    [NINJA_STEP_REWARD] = { NULL,             sText_FuchsiaCity, OBJ_EVENT_GFX_JANINE_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sNinjaDone = { sText_NinjaDone, sText_FuchsiaCity, ITEM_FOCUS_SASH, QUEST_SPRITE_ITEM };

static void GetNinjaProgress(struct QuestProgress *progress)
{
    switch (Ninja_GetState())
    {
    case NINJA_STATE_LOCKED:
    case NINJA_STATE_NEW:
        progress->state = QUEST_STATE_LOCKED;
        break;
    case NINJA_STATE_REWARD:
        progress->state = QUEST_STATE_REWARD;
        progress->step = NINJA_STEP_REWARD;
        break;
    case NINJA_STATE_DONE:
        progress->state = QUEST_STATE_COMPLETED;
        break;
    default:
        progress->state = QUEST_STATE_ACTIVE;
        progress->step = NINJA_STEP_ACTIVE;
        break;
    }
}

// {STR_VAR_1}: battles still to start.
static void BufferNinjaText(void)
{
    u32 count = Ninja_GetCount();

    ConvertIntToDecimalStringN(gStringVar1, count < NINJA_GOAL ? NINJA_GOAL - count : 0, STR_CONV_MODE_LEFT_ALIGN, 1);
}

// ---- C: Eevee in the Sun ----
//
// Hidden until the old lady of the Celadon Mansion tells her story, which she
// does once Red's Path is complete. State in two flags (side_quests.c).

static const u8 sText_EeveeName[] = _("Eevee in the Sun");
static const u8 sText_CeladonMansion[] = _("Celadon Mansion");
static const u8 sText_EeveeStep0[] = _("Show an Umbreon to the old lady\nof the Celadon Mansion.");
static const u8 sText_EeveeDone[] = _("She saw an Umbreon at last.\nYou have her last Eevee.");

static const struct QuestStep sEeveeSteps[] =
{
    { sText_EeveeStep0, sText_CeladonMansion, OBJ_EVENT_GFX_OLD_WOMAN_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sEeveeDone = { sText_EeveeDone, sText_CeladonMansion, SPECIES_EEVEE, QUEST_SPRITE_MON };

static void GetEeveeProgress(struct QuestProgress *progress)
{
    switch (Eevee_GetState())
    {
    case EEVEE_STATE_ACTIVE:
        progress->state = QUEST_STATE_ACTIVE;
        break;
    case EEVEE_STATE_DONE:
        progress->state = QUEST_STATE_COMPLETED;
        break;
    default:
        progress->state = QUEST_STATE_LOCKED;
        break;
    }
}

// ---- J: Hyper Training, then the stat editor ----
//
// Hidden until the black belt outside the Saffron Dojo is told yes. Closed by
// the 100,000 payment (FLAG_SQ_HYPER_PAID, plan ev-editor D3): a save that had
// the old quest finished (FLAG_SQ_HYPER_DONE) has it open again, step 1.

static const u8 sText_HyperName[] = _("Hyper Training");
static const u8 sText_SaffronCity[] = _("Saffron City");
static const u8 sText_HyperStep0[] = _("Show a Level 100 Pokémon to the\nblack belt outside the Dojo.");
static const u8 sText_HyperStep1[] = _("Pay the black belt 100,000 for the\nIV and EV editor.");
static const u8 sText_HyperDone[] = _("The black belt edits IVs and EVs,\nfree of charge.");

static const struct QuestStep sHyperSteps[] =
{
    { sText_HyperStep0, sText_SaffronCity, OBJ_EVENT_GFX_BLACK_BELT_HNS, QUEST_SPRITE_OBJECT },
    { sText_HyperStep1, sText_SaffronCity, OBJ_EVENT_GFX_BLACK_BELT_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sHyperDone = { sText_HyperDone, sText_SaffronCity, ITEM_GOLD_BOTTLE_CAP, QUEST_SPRITE_ITEM };

static void GetHyperProgress(struct QuestProgress *progress)
{
    if (FlagGet(FLAG_SQ_HYPER_PAID))
    {
        progress->state = QUEST_STATE_COMPLETED;
    }
    else if (FlagGet(FLAG_SQ_HYPER_ACCEPTED) || FlagGet(FLAG_SQ_HYPER_DONE))
    {
        progress->state = QUEST_STATE_ACTIVE;
        // With PLAYER IVs active the Lv. 100 step does not exist (plan D6).
        progress->step = (FlagGet(FLAG_SQ_HYPER_DONE) || Hyper_GetState() == HYPER_STATE_PAY) ? 1 : 0;
    }
    else
    {
        progress->state = QUEST_STATE_LOCKED;
    }
}

// ---- D: Oak's Starters ----
//
// Hidden until Oak has told the first story (side_quests.c). One step pair per
// part: win more of Red's Path challenges, then go back to Oak. {STR_VAR_1} is
// the challenges still to win.

static const u8 sText_OakName[] = _("Oak's Starters");
static const u8 sText_OakWait[] = _("Red's Path challenges left to\nwin: {STR_VAR_1}. Then go back to Oak.");
static const u8 sText_OakDone[] = _("Oak found a trainer for the three\nstarters Red left in his care.");

#define OAK_STEP_WAIT   0 // + the part, 0-2
#define OAK_STEP_REWARD 3 // + the part, 0-2

static const struct QuestStep sOakSteps[] =
{
    [OAK_STEP_WAIT + 0]   = { sText_OakWait, sText_PalletTown, OBJ_EVENT_GFX_PROF_OAK_HNS, QUEST_SPRITE_OBJECT },
    [OAK_STEP_WAIT + 1]   = { sText_OakWait, sText_PalletTown, OBJ_EVENT_GFX_PROF_OAK_HNS, QUEST_SPRITE_OBJECT },
    [OAK_STEP_WAIT + 2]   = { sText_OakWait, sText_PalletTown, OBJ_EVENT_GFX_PROF_OAK_HNS, QUEST_SPRITE_OBJECT },
    [OAK_STEP_REWARD + 0] = { NULL,          sText_PalletTown, SPECIES_BULBASAUR,          QUEST_SPRITE_MON },
    [OAK_STEP_REWARD + 1] = { NULL,          sText_PalletTown, SPECIES_SQUIRTLE,           QUEST_SPRITE_MON },
    [OAK_STEP_REWARD + 2] = { NULL,          sText_PalletTown, SPECIES_CHARMANDER,         QUEST_SPRITE_MON },
};

static const struct QuestStep sOakDone = { sText_OakDone, sText_PalletTown, OBJ_EVENT_GFX_PROF_OAK_HNS, QUEST_SPRITE_OBJECT };

static void GetOakProgress(struct QuestProgress *progress)
{
    switch (Oak_GetState())
    {
    case OAK_STATE_WAITING:
        progress->state = QUEST_STATE_ACTIVE;
        progress->step = OAK_STEP_WAIT + Oak_GetPart();
        break;
    case OAK_STATE_READY:
        progress->state = QUEST_STATE_REWARD;
        progress->step = OAK_STEP_REWARD + Oak_GetPart();
        break;
    case OAK_STATE_DONE:
        progress->state = QUEST_STATE_COMPLETED;
        break;
    default:
        progress->state = QUEST_STATE_LOCKED;
        break;
    }
}

static void BufferOakText(void)
{
    u32 won = Oak_GetChallengesWon();
    u32 needed = Oak_GetChallengesNeeded(Oak_GetPart());

    ConvertIntToDecimalStringN(gStringVar1, won < needed ? needed - won : 0, STR_CONV_MODE_LEFT_ALIGN, 1);
}

// ---- F: The Johto Pokédex ----
//
// Open once the player has the Pokédex and is back at the lab (side_quests.c).
// One waiting step ({STR_VAR_1} caught, {STR_VAR_3} the next goal), then a
// reward step per prize, its picture the item Elm hands over.

static const u8 sText_JohtoDexName[] = _("The Johto Pokédex");
static const u8 sText_JohtoDexWait[] = _("Caught in the Johto Pokédex:\n{STR_VAR_1}/{STR_VAR_3}. Then go see Prof. Elm.");
static const u8 sText_JohtoDexDone[] = _("Every species that lives in Johto\nis in your Pokédex.");
static const u8 sText_NewBarkTown[] = _("New Bark Town");

#define JOHTO_DEX_BOOK_WAIT   0
#define JOHTO_DEX_BOOK_REWARD 1 // + the step, 0-5

static const struct QuestStep sJohtoDexBookSteps[] =
{
    [JOHTO_DEX_BOOK_WAIT]       = { sText_JohtoDexWait, sText_NewBarkTown, OBJ_EVENT_GFX_ELM_HNS, QUEST_SPRITE_OBJECT },
    [JOHTO_DEX_BOOK_REWARD + 0] = { NULL, sText_NewBarkTown, ITEM_ULTRA_BALL,   QUEST_SPRITE_ITEM },
    [JOHTO_DEX_BOOK_REWARD + 1] = { NULL, sText_NewBarkTown, ITEM_BOTTLE_CAP,   QUEST_SPRITE_ITEM },
    [JOHTO_DEX_BOOK_REWARD + 2] = { NULL, sText_NewBarkTown, ITEM_EXP_CANDY_XL, QUEST_SPRITE_ITEM },
    [JOHTO_DEX_BOOK_REWARD + 3] = { NULL, sText_NewBarkTown, ITEM_BOTTLE_CAP,   QUEST_SPRITE_ITEM },
    [JOHTO_DEX_BOOK_REWARD + 4] = { NULL, sText_NewBarkTown, ITEM_RARE_CANDY,   QUEST_SPRITE_ITEM },
    [JOHTO_DEX_BOOK_REWARD + 5] = { NULL, sText_NewBarkTown, ITEM_SHINY_CHARM,  QUEST_SPRITE_ITEM },
};
STATIC_ASSERT(NELEMS(sJohtoDexBookSteps) == JOHTO_DEX_BOOK_REWARD + JOHTO_DEX_STEP_COUNT, JohtoDexBookStepsMatchPrizes);

static const struct QuestStep sJohtoDexBookDone = { sText_JohtoDexDone, sText_NewBarkTown, ITEM_SHINY_CHARM, QUEST_SPRITE_ITEM };

static void GetJohtoDexProgress(struct QuestProgress *progress)
{
    switch (JohtoDex_GetState())
    {
    case JOHTO_DEX_STATE_ACTIVE:
        progress->state = QUEST_STATE_ACTIVE;
        progress->step = JOHTO_DEX_BOOK_WAIT;
        break;
    case JOHTO_DEX_STATE_REWARD:
    case JOHTO_DEX_STATE_CHARM:
        progress->state = QUEST_STATE_REWARD;
        progress->step = JOHTO_DEX_BOOK_REWARD + JohtoDex_GetStepsGiven();
        break;
    case JOHTO_DEX_STATE_DONE:
        progress->state = QUEST_STATE_COMPLETED;
        break;
    default:
        progress->state = QUEST_STATE_LOCKED;
        break;
    }
}

static void BufferJohtoDexText(void)
{
    ConvertIntToDecimalStringN(gStringVar1, JohtoDex_GetCaught(), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, JohtoDex_GetGoal(), STR_CONV_MODE_LEFT_ALIGN, 3);
}

// ---- G: Type Collector ----
//
// Open once the aide has explained the research. A subquest per type, done
// at five caught species (the prize may still be waiting): the order is
// sTypeCollectorTypes' (side_quests.c), the picture the type's held item.

static const u8 sText_TypeCollectorName[] = _("Type Collector");
static const u8 sText_TypeCollectorWait[] = _("Types with five caught: {STR_VAR_1}\nof 18. Show the aide your Pokédex.");
static const u8 sText_TypeCollectorDone[] = _("Five Pokémon of every type are in\nyour Pokédex. Research complete!");
static const u8 sText_TypeCollectorTypeDesc[] = _("Five Pokémon of this type are\nin your Pokédex.");

#define TYPE_COLLECTOR_BOOK_WAIT  0
#define TYPE_COLLECTOR_BOOK_TYPE  1 // a type's Bottle Cap
#define TYPE_COLLECTOR_BOOK_FINAL 2 // the Gold Bottle Caps

static const struct QuestStep sTypeCollectorSteps[] =
{
    [TYPE_COLLECTOR_BOOK_WAIT]  = { sText_TypeCollectorWait, sText_NewBarkTown, OBJ_EVENT_GFX_SUPER_NERD_HNS, QUEST_SPRITE_OBJECT },
    [TYPE_COLLECTOR_BOOK_TYPE]  = { NULL, sText_NewBarkTown, ITEM_BOTTLE_CAP,      QUEST_SPRITE_ITEM },
    [TYPE_COLLECTOR_BOOK_FINAL] = { NULL, sText_NewBarkTown, ITEM_GOLD_BOTTLE_CAP, QUEST_SPRITE_ITEM },
};

static const struct QuestStep sTypeCollectorDone = { sText_TypeCollectorDone, sText_NewBarkTown, ITEM_GOLD_BOTTLE_CAP, QUEST_SPRITE_ITEM };

static const u8 sText_TypeNormal[]   = _("Normal");
static const u8 sText_TypeFighting[] = _("Fighting");
static const u8 sText_TypeFlying[]   = _("Flying");
static const u8 sText_TypePoison[]   = _("Poison");
static const u8 sText_TypeGround[]   = _("Ground");
static const u8 sText_TypeRock[]     = _("Rock");
static const u8 sText_TypeBug[]      = _("Bug");
static const u8 sText_TypeGhost[]    = _("Ghost");
static const u8 sText_TypeSteel[]    = _("Steel");
static const u8 sText_TypeFire[]     = _("Fire");
static const u8 sText_TypeWater[]    = _("Water");
static const u8 sText_TypeGrass[]    = _("Grass");
static const u8 sText_TypeElectric[] = _("Electric");
static const u8 sText_TypePsychic[]  = _("Psychic");
static const u8 sText_TypeIce[]      = _("Ice");
static const u8 sText_TypeDragon[]   = _("Dragon");
static const u8 sText_TypeDark[]     = _("Dark");
static const u8 sText_TypeFairy[]    = _("Fairy");

#define TYPE_SUBQUEST(name, item) { sText_Type##name, sText_TypeCollectorTypeDesc, sText_NewBarkTown, item, QUEST_SPRITE_ITEM, sText_Done }
// Same order as sTypeCollectorTypes (side_quests.c): tools/check_quest_prizes.py checks it.
static const struct QuestSubquestInfo sTypeCollectorSubquests[TYPE_COLLECTOR_TYPE_COUNT] =
{
    TYPE_SUBQUEST(Normal,   ITEM_SILK_SCARF),
    TYPE_SUBQUEST(Fighting, ITEM_BLACK_BELT),
    TYPE_SUBQUEST(Flying,   ITEM_SHARP_BEAK),
    TYPE_SUBQUEST(Poison,   ITEM_POISON_BARB),
    TYPE_SUBQUEST(Ground,   ITEM_SOFT_SAND),
    TYPE_SUBQUEST(Rock,     ITEM_HARD_STONE),
    TYPE_SUBQUEST(Bug,      ITEM_SILVER_POWDER),
    TYPE_SUBQUEST(Ghost,    ITEM_SPELL_TAG),
    TYPE_SUBQUEST(Steel,    ITEM_METAL_COAT),
    TYPE_SUBQUEST(Fire,     ITEM_CHARCOAL),
    TYPE_SUBQUEST(Water,    ITEM_MYSTIC_WATER),
    TYPE_SUBQUEST(Grass,    ITEM_MIRACLE_SEED),
    TYPE_SUBQUEST(Electric, ITEM_MAGNET),
    TYPE_SUBQUEST(Psychic,  ITEM_TWISTED_SPOON),
    TYPE_SUBQUEST(Ice,      ITEM_NEVER_MELT_ICE),
    TYPE_SUBQUEST(Dragon,   ITEM_DRAGON_FANG),
    TYPE_SUBQUEST(Dark,     ITEM_BLACK_GLASSES),
    TYPE_SUBQUEST(Fairy,    ITEM_FAIRY_FEATHER),
};

static void GetTypeCollectorProgress(struct QuestProgress *progress)
{
    switch (TypeCollector_GetState())
    {
    case TYPE_COLLECTOR_STATE_ACTIVE:
        progress->state = QUEST_STATE_ACTIVE;
        progress->step = TYPE_COLLECTOR_BOOK_WAIT;
        break;
    case TYPE_COLLECTOR_STATE_REWARD:
        progress->state = QUEST_STATE_REWARD;
        progress->step = TYPE_COLLECTOR_BOOK_TYPE;
        break;
    case TYPE_COLLECTOR_STATE_FINAL:
        progress->state = QUEST_STATE_REWARD;
        progress->step = TYPE_COLLECTOR_BOOK_FINAL;
        break;
    case TYPE_COLLECTOR_STATE_DONE:
        progress->state = QUEST_STATE_COMPLETED;
        break;
    default:
        progress->state = QUEST_STATE_LOCKED;
        break;
    }
}

static bool32 IsTypeCollectorTypeDone(u32 subquest)
{
    u8 counts[TYPE_COLLECTOR_TYPE_COUNT];

    if (subquest >= TYPE_COLLECTOR_TYPE_COUNT)
        return FALSE;
    TypeCollector_CountCaught(counts);
    return counts[subquest] >= TYPE_COLLECTOR_GOAL;
}

static void BufferTypeCollectorText(void)
{
    ConvertIntToDecimalStringN(gStringVar1, TypeCollector_CountTypesDone(), STR_CONV_MODE_LEFT_ALIGN, 2);
}

// ---- E: Kurt's Balls ----
//
// Open once the player says yes to Kurt (side_quests.c). A waiting step
// ({STR_VAR_1} Balls done), then one reward step per prize, its picture the
// item Kurt hands over (before the randomizer: giveitem randomizes it, as for
// every quest prize). A subquest per Ball, in sKurtBalls' order.

static const u8 sText_KurtBallsName[] = _("Kurt's Balls");
static const u8 sText_KurtBallsWait[] = _("Catch a Pokémon with each of Kurt's\nBalls: {STR_VAR_1}/7 so far.");
static const u8 sText_KurtBallsDone[] = _("Every one of Kurt's Balls has\nproved itself in the field.");
static const u8 sText_KurtBallsBallDesc[] = _("A Pokémon caught with this\nBall of Kurt's.");
static const u8 sText_AzaleaTown[] = _("Azalea Town");

#define KURT_BALLS_BOOK_WAIT   0
#define KURT_BALLS_BOOK_REWARD 1 // + the prize, 0-6

static const struct QuestStep sKurtBallsSteps[] =
{
    [KURT_BALLS_BOOK_WAIT]       = { sText_KurtBallsWait, sText_AzaleaTown, OBJ_EVENT_GFX_KURT_HNS, QUEST_SPRITE_OBJECT },
    [KURT_BALLS_BOOK_REWARD + 0] = { NULL, sText_AzaleaTown, ITEM_BOTTLE_CAP,   QUEST_SPRITE_ITEM },
    [KURT_BALLS_BOOK_REWARD + 1] = { NULL, sText_AzaleaTown, ITEM_QUICK_BALL,   QUEST_SPRITE_ITEM },
    [KURT_BALLS_BOOK_REWARD + 2] = { NULL, sText_AzaleaTown, ITEM_BOTTLE_CAP,   QUEST_SPRITE_ITEM },
    [KURT_BALLS_BOOK_REWARD + 3] = { NULL, sText_AzaleaTown, ITEM_BOTTLE_CAP,   QUEST_SPRITE_ITEM },
    [KURT_BALLS_BOOK_REWARD + 4] = { NULL, sText_AzaleaTown, ITEM_PREMIER_BALL, QUEST_SPRITE_ITEM },
    [KURT_BALLS_BOOK_REWARD + 5] = { NULL, sText_AzaleaTown, ITEM_BOTTLE_CAP,   QUEST_SPRITE_ITEM },
    [KURT_BALLS_BOOK_REWARD + 6] = { NULL, sText_AzaleaTown, ITEM_DREAM_BALL,   QUEST_SPRITE_ITEM },
};
STATIC_ASSERT(NELEMS(sKurtBallsSteps) == KURT_BALLS_BOOK_REWARD + KURT_BALL_COUNT, KurtBallsStepsMatchPrizes);

static const struct QuestStep sKurtBallsDoneStep = { sText_KurtBallsDone, sText_AzaleaTown, ITEM_DREAM_BALL, QUEST_SPRITE_ITEM };

static const u8 sText_KurtBallLove[]   = _("Love Ball");
static const u8 sText_KurtBallLure[]   = _("Lure Ball");
static const u8 sText_KurtBallFriend[] = _("Friend Ball");
static const u8 sText_KurtBallHeavy[]  = _("Heavy Ball");
static const u8 sText_KurtBallMoon[]   = _("Moon Ball");
static const u8 sText_KurtBallFast[]   = _("Fast Ball");
static const u8 sText_KurtBallLevel[]  = _("Level Ball");

#define KURT_BALL_SUBQUEST(name, item) { sText_KurtBall##name, sText_KurtBallsBallDesc, sText_AzaleaTown, item, QUEST_SPRITE_ITEM, sText_Done }
// Same order as sKurtBalls (side_quests.c): tools/check_quest_prizes.py checks it.
static const struct QuestSubquestInfo sKurtBallsSubquests[KURT_BALL_COUNT] =
{
    KURT_BALL_SUBQUEST(Love,   ITEM_LOVE_BALL),
    KURT_BALL_SUBQUEST(Lure,   ITEM_LURE_BALL),
    KURT_BALL_SUBQUEST(Friend, ITEM_FRIEND_BALL),
    KURT_BALL_SUBQUEST(Heavy,  ITEM_HEAVY_BALL),
    KURT_BALL_SUBQUEST(Moon,   ITEM_MOON_BALL),
    KURT_BALL_SUBQUEST(Fast,   ITEM_FAST_BALL),
    KURT_BALL_SUBQUEST(Level,  ITEM_LEVEL_BALL),
};

static void GetKurtBallsProgress(struct QuestProgress *progress)
{
    switch (KurtBalls_GetState())
    {
    case KURT_BALLS_STATE_ACTIVE:
        progress->state = QUEST_STATE_ACTIVE;
        progress->step = KURT_BALLS_BOOK_WAIT;
        break;
    case KURT_BALLS_STATE_REWARD:
    case KURT_BALLS_STATE_FINAL:
        progress->state = QUEST_STATE_REWARD;
        progress->step = KURT_BALLS_BOOK_REWARD + KurtBalls_GetStepsGiven();
        break;
    case KURT_BALLS_STATE_DONE:
        progress->state = QUEST_STATE_COMPLETED;
        break;
    default:
        progress->state = QUEST_STATE_LOCKED;
        break;
    }
}

static bool32 IsKurtBallDone(u32 subquest)
{
    return KurtBalls_IsBallDone(subquest);
}

static void BufferKurtBallsText(void)
{
    ConvertIntToDecimalStringN(gStringVar1, KurtBalls_CountDone(), STR_CONV_MODE_LEFT_ALIGN, 1);
}

// ---- H: Unown Report ----
//
// Open once the scientist has explained the survey (side_quests.c). One
// waiting step ({STR_VAR_1} letters caught, {STR_VAR_3} the next goal), then a
// reward step per prize (its picture the item before the randomizer).

static const u8 sText_UnownReportName[] = _("Unown Report");
static const u8 sText_UnownReportWait[] = _("Unown forms caught: {STR_VAR_1}/{STR_VAR_3}.\nReport to the lab in the Ruins.");
static const u8 sText_UnownReportDone[] = _("Every Unown form is catalogued.\nThe lab thanks you!");
static const u8 sText_RuinsOfAlph[] = _("Ruins of Alph");

#define UNOWN_REPORT_BOOK_WAIT   0
#define UNOWN_REPORT_BOOK_REWARD 1 // + the prize, 0-3

static const struct QuestStep sUnownReportSteps[] =
{
    [UNOWN_REPORT_BOOK_WAIT]       = { sText_UnownReportWait, sText_RuinsOfAlph, OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
    [UNOWN_REPORT_BOOK_REWARD + 0] = { NULL, sText_RuinsOfAlph, ITEM_BOTTLE_CAP,      QUEST_SPRITE_ITEM },
    [UNOWN_REPORT_BOOK_REWARD + 1] = { NULL, sText_RuinsOfAlph, ITEM_BOTTLE_CAP,      QUEST_SPRITE_ITEM },
    [UNOWN_REPORT_BOOK_REWARD + 2] = { NULL, sText_RuinsOfAlph, ITEM_BOTTLE_CAP,      QUEST_SPRITE_ITEM },
    [UNOWN_REPORT_BOOK_REWARD + 3] = { NULL, sText_RuinsOfAlph, ITEM_GOLD_BOTTLE_CAP, QUEST_SPRITE_ITEM },
};
STATIC_ASSERT(NELEMS(sUnownReportSteps) == UNOWN_REPORT_BOOK_REWARD + UNOWN_REPORT_STEP_COUNT, UnownReportStepsMatchPrizes);

static const struct QuestStep sUnownReportDoneStep = { sText_UnownReportDone, sText_RuinsOfAlph, ITEM_CHOICE_SCARF, QUEST_SPRITE_ITEM };

static void GetUnownReportProgress(struct QuestProgress *progress)
{
    switch (UnownReport_GetState())
    {
    case UNOWN_REPORT_STATE_ACTIVE:
        progress->state = QUEST_STATE_ACTIVE;
        progress->step = UNOWN_REPORT_BOOK_WAIT;
        break;
    case UNOWN_REPORT_STATE_REWARD:
    case UNOWN_REPORT_STATE_FINAL:
        progress->state = QUEST_STATE_REWARD;
        progress->step = UNOWN_REPORT_BOOK_REWARD + UnownReport_GetStepsGiven();
        break;
    case UNOWN_REPORT_STATE_DONE:
        progress->state = QUEST_STATE_COMPLETED;
        break;
    default:
        progress->state = QUEST_STATE_LOCKED;
        break;
    }
}

static void BufferUnownReportText(void)
{
    ConvertIntToDecimalStringN(gStringVar1, SideQuests_CountUnownLetters(), STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar3, UnownReport_GetGoal(), STR_CONV_MODE_LEFT_ALIGN, 2);
}

// ---- I: Egg Survey ----
//
// Open once the grandson has explained the survey (side_quests.c). One waiting
// step ({STR_VAR_1} Eggs to go), then a reward step per prize.

static const u8 sText_EggSurveyName[] = _("Egg Survey");
static const u8 sText_EggSurveyWait[] = _("Eggs still to hatch: {STR_VAR_1}.\nShow the Day Care your data.");
static const u8 sText_EggSurveyDone[] = _("The Egg data is with Prof. Elm.\nThe League thanks you!");
static const u8 sText_DayCare[] = _("Day Care");

#define EGG_SURVEY_BOOK_WAIT   0
#define EGG_SURVEY_BOOK_REWARD 1 // + the prize, 0-4

static const struct QuestStep sEggSurveySteps[] =
{
    [EGG_SURVEY_BOOK_WAIT]       = { sText_EggSurveyWait, sText_DayCare, OBJ_EVENT_GFX_YOUNGSTER_HNS, QUEST_SPRITE_OBJECT },
    [EGG_SURVEY_BOOK_REWARD + 0] = { NULL, sText_DayCare, ITEM_BOTTLE_CAP, QUEST_SPRITE_ITEM },
    [EGG_SURVEY_BOOK_REWARD + 1] = { NULL, sText_DayCare, ITEM_BOTTLE_CAP, QUEST_SPRITE_ITEM },
    [EGG_SURVEY_BOOK_REWARD + 2] = { NULL, sText_DayCare, ITEM_BOTTLE_CAP, QUEST_SPRITE_ITEM },
    [EGG_SURVEY_BOOK_REWARD + 3] = { NULL, sText_DayCare, ITEM_BOTTLE_CAP, QUEST_SPRITE_ITEM },
    [EGG_SURVEY_BOOK_REWARD + 4] = { NULL, sText_DayCare, ITEM_OVAL_CHARM, QUEST_SPRITE_ITEM },
};
STATIC_ASSERT(NELEMS(sEggSurveySteps) == EGG_SURVEY_BOOK_REWARD + EGG_SURVEY_STEP_COUNT, EggSurveyStepsMatchPrizes);

static const struct QuestStep sEggSurveyDoneStep = { sText_EggSurveyDone, sText_DayCare, ITEM_OVAL_CHARM, QUEST_SPRITE_ITEM };

static void GetEggSurveyProgress(struct QuestProgress *progress)
{
    switch (EggSurvey_GetState())
    {
    case EGG_SURVEY_STATE_ACTIVE:
        progress->state = QUEST_STATE_ACTIVE;
        progress->step = EGG_SURVEY_BOOK_WAIT;
        break;
    case EGG_SURVEY_STATE_REWARD:
    case EGG_SURVEY_STATE_FINAL:
        progress->state = QUEST_STATE_REWARD;
        progress->step = EGG_SURVEY_BOOK_REWARD + EggSurvey_GetStepsGiven();
        break;
    case EGG_SURVEY_STATE_DONE:
        progress->state = QUEST_STATE_COMPLETED;
        break;
    default:
        progress->state = QUEST_STATE_LOCKED;
        break;
    }
}

static void BufferEggSurveyText(void)
{
    ConvertIntToDecimalStringN(gStringVar1, EGG_SURVEY_GOAL - EggSurvey_GetCount(), STR_CONV_MODE_LEFT_ALIGN, 2);
}

// ---- N: Alpha Hunter (plan overworld-catch, phase 14) ----
//
// Open once the camper in Violet City has told about alphas (side_quests.c).
// One waiting step (alphas caught, next goal), then a reward step per prize:
// the items follow sAlphaHuntPrizes, by hand.

// The camper stands in the south-west corner of the city (13,48), in a pocket
// off the road to Route 32 (#192): "Violet City" alone sent players around the
// whole town.
static const u8 sText_VioletCamper[] = _("Violet City, south-west corner");
static const u8 sText_AlphaHuntName[] = _("Alpha Hunter");
static const u8 sText_AlphaHuntWait[] = _("Alphas caught: {STR_VAR_1}.\nNext reward at {STR_VAR_3}.");
static const u8 sText_AlphaHuntDone[] = _("Thirty alphas caught! The camper's\nresearch is complete.");

#define ALPHA_HUNT_BOOK_WAIT   0
#define ALPHA_HUNT_BOOK_REWARD 1 // + the prize, 0-3

static const struct QuestStep sAlphaHuntSteps[] =
{
    [ALPHA_HUNT_BOOK_WAIT]       = { sText_AlphaHuntWait, sText_VioletCamper, OBJ_EVENT_GFX_CAMPER_HNS, QUEST_SPRITE_OBJECT },
    [ALPHA_HUNT_BOOK_REWARD + 0] = { NULL, sText_VioletCamper, ITEM_ULTRA_BALL, QUEST_SPRITE_ITEM },
    [ALPHA_HUNT_BOOK_REWARD + 1] = { NULL, sText_VioletCamper, ITEM_GOLD_BOTTLE_CAP, QUEST_SPRITE_ITEM },
    [ALPHA_HUNT_BOOK_REWARD + 2] = { NULL, sText_VioletCamper, ITEM_BIG_NUGGET, QUEST_SPRITE_ITEM },
    [ALPHA_HUNT_BOOK_REWARD + 3] = { NULL, sText_VioletCamper, ITEM_MASTER_BALL, QUEST_SPRITE_ITEM },
};
STATIC_ASSERT(NELEMS(sAlphaHuntSteps) == ALPHA_HUNT_BOOK_REWARD + ALPHA_HUNT_STEP_COUNT, AlphaHuntStepsMatchPrizes);

static const struct QuestStep sAlphaHuntDoneStep = { sText_AlphaHuntDone, sText_VioletCamper, ITEM_MASTER_BALL, QUEST_SPRITE_ITEM };

static void GetAlphaHuntProgress(struct QuestProgress *progress)
{
    switch (AlphaHunt_GetState())
    {
    case ALPHA_HUNT_STATE_ACTIVE:
        progress->state = QUEST_STATE_ACTIVE;
        progress->step = ALPHA_HUNT_BOOK_WAIT;
        break;
    case ALPHA_HUNT_STATE_REWARD:
    case ALPHA_HUNT_STATE_FINAL:
        progress->state = QUEST_STATE_REWARD;
        progress->step = ALPHA_HUNT_BOOK_REWARD + AlphaHunt_GetStepsGiven();
        break;
    case ALPHA_HUNT_STATE_DONE:
        progress->state = QUEST_STATE_COMPLETED;
        break;
    default:
        progress->state = QUEST_STATE_LOCKED;
        break;
    }
}

static void BufferAlphaHuntText(void)
{
    ConvertIntToDecimalStringN(gStringVar1, AlphaHunt_GetCount(), STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar3, AlphaHunt_GetNextGoal(), STR_CONV_MODE_LEFT_ALIGN, 2);
}

// ---- M: Safari Challenge ----
//
// Open once the warden has set the challenge. One waiting step ({STR_VAR_1}
// Pokémon caught), one reward step, and a subquest per Pokémon.

static const u8 sText_SafariName[] = _("Safari Challenge");
static const u8 sText_SafariWait[] = _("Pokémon caught: {STR_VAR_1}/4.\nFind them all in the Safari Zone.");
static const u8 sText_SafariDone[] = _("All four Pokémon caught.\nUntil the next challenge!");
static const u8 sText_SafariZone[] = _("Safari Zone");
static const u8 sText_SafariBeldum[] = _("Beldum");
static const u8 sText_SafariCastform[] = _("Castform");
static const u8 sText_SafariBagon[] = _("Bagon");
static const u8 sText_SafariAbsol[] = _("Absol");
static const u8 sText_SafariBeldumDesc[] = _("Catch it on the Safari's beach.");
static const u8 sText_SafariCastformDesc[] = _("Catch it in the Safari's brush.");
static const u8 sText_SafariBagonDesc[] = _("Catch it in the Safari's cave.");
static const u8 sText_SafariAbsolDesc[] = _("Catch it on the Safari's mountain.");

#define SAFARI_BOOK_WAIT   0
#define SAFARI_BOOK_REWARD 1

static const struct QuestStep sSafariSteps[] =
{
    [SAFARI_BOOK_WAIT]   = { sText_SafariWait, sText_SafariZone, OBJ_EVENT_GFX_WORKER_M_HNS, QUEST_SPRITE_OBJECT },
    [SAFARI_BOOK_REWARD] = { NULL, sText_SafariZone, ITEM_GOLD_BOTTLE_CAP, QUEST_SPRITE_ITEM },
};

static const struct QuestStep sSafariDoneStep = { sText_SafariDone, sText_SafariZone, ITEM_GOLD_BOTTLE_CAP, QUEST_SPRITE_ITEM };

// In the order of sSafariTargets (side_quests.c).
static const struct QuestSubquestInfo sSafariSubquests[SAFARI_TARGET_COUNT] =
{
    { sText_SafariBeldum,   sText_SafariBeldumDesc,   sText_SafariZone, SPECIES_BELDUM,   QUEST_SPRITE_MON, sText_Done },
    { sText_SafariCastform, sText_SafariCastformDesc, sText_SafariZone, SPECIES_CASTFORM, QUEST_SPRITE_MON, sText_Done },
    { sText_SafariBagon,    sText_SafariBagonDesc,    sText_SafariZone, SPECIES_BAGON,    QUEST_SPRITE_MON, sText_Done },
    { sText_SafariAbsol,    sText_SafariAbsolDesc,    sText_SafariZone, SPECIES_ABSOL,    QUEST_SPRITE_MON, sText_Done },
};

static void GetSafariProgress(struct QuestProgress *progress)
{
    switch (SafariWarden_GetState())
    {
    case SAFARI_STATE_ACTIVE:
        progress->state = QUEST_STATE_ACTIVE;
        progress->step = SAFARI_BOOK_WAIT;
        break;
    case SAFARI_STATE_FINAL:
        progress->state = QUEST_STATE_REWARD;
        progress->step = SAFARI_BOOK_REWARD;
        break;
    case SAFARI_STATE_DONE:
        progress->state = QUEST_STATE_COMPLETED;
        break;
    default:
        progress->state = QUEST_STATE_LOCKED;
        break;
    }
}

static bool32 IsSafariTargetDone(u32 subquest)
{
    return SafariWarden_IsTargetDone(subquest);
}

static void BufferSafariText(void)
{
    ConvertIntToDecimalStringN(gStringVar1, SafariWarden_CountDone(), STR_CONV_MODE_LEFT_ALIGN, 1);
}

// ---- L: DexNav Census ----
//
// Two quests, Johto's and Kanto's, each open once Al has offered it (Kanto's
// to a Champion). A subquest per area of the region (data/census_areas.h),
// done when every wild species the DexNav lists there is caught; one waiting step (prizes collected so far) and one reward
// step for prizes still to collect.

static const u8 sText_CensusName[] = _("Catch'em all in Johto!");
static const u8 sText_CensusWait[] = _("Prizes collected: {STR_VAR_1}/{STR_VAR_3}.\nCatch every wild POKéMON of each area.");
static const u8 sText_CensusDone[] = _("All of Johto is surveyed.\nAL thanks you for your help!");
static const u8 sText_CensusKantoName[] = _("Catch'em all in Kanto!");
static const u8 sText_CensusKantoDone[] = _("All of Kanto is surveyed.\nAL thanks you for your help!");
static const u8 sText_CensusNewBark[] = _("New Bark Town");
static const u8 sText_CensusRouteDesc[] = _("Catch every wild POKéMON here,\nin the grass and on the water.");

#define CENSUS_BOOK_WAIT   0
#define CENSUS_BOOK_REWARD 1

static const struct QuestStep sCensusSteps[] =
{
    [CENSUS_BOOK_WAIT]   = { sText_CensusWait, sText_CensusNewBark, OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
    [CENSUS_BOOK_REWARD] = { NULL, sText_CensusNewBark, ITEM_EXP_CANDY_XL, QUEST_SPRITE_ITEM },
};

static const struct QuestStep sCensusDoneStep = { sText_CensusDone, sText_CensusNewBark, ITEM_GOLD_BOTTLE_CAP, QUEST_SPRITE_ITEM };
static const struct QuestStep sCensusKantoDoneStep = { sText_CensusKantoDone, sText_CensusNewBark, SPECIES_PIKACHU_STARTER, QUEST_SPRITE_MON };

// The rows of data/census_areas.h, which the quest reads too; the picture is
// the Exp. Candy of that area's prize.
#define CENSUS_SUBQUEST(name, size, prize, ...) \
    { COMPOUND_STRING(name), sText_CensusRouteDesc, COMPOUND_STRING(name), ITEM_EXP_CANDY_##size, QUEST_SPRITE_ITEM, sText_Done },

static const struct QuestSubquestInfo sCensusSubquests[CENSUS_JOHTO_COUNT] =
{
    CENSUS_JOHTO_AREAS(CENSUS_SUBQUEST)
};

static const struct QuestSubquestInfo sCensusKantoSubquests[CENSUS_KANTO_COUNT] =
{
    CENSUS_KANTO_AREAS(CENSUS_SUBQUEST)
};

static void GetCensusRegionProgress(struct QuestProgress *progress, u32 region, u32 acceptedFlag)
{
    switch (Census_GetState(region))
    {
    case CENSUS_STATE_ACTIVE:
        progress->state = QUEST_STATE_ACTIVE;
        progress->step = CENSUS_BOOK_WAIT;
        break;
    case CENSUS_STATE_REWARD:
    case CENSUS_STATE_REWARDS:
    case CENSUS_STATE_FINAL:
        progress->state = QUEST_STATE_REWARD;
        progress->step = CENSUS_BOOK_REWARD;
        break;
    case CENSUS_STATE_DONE:
        progress->state = QUEST_STATE_COMPLETED;
        break;
    case CENSUS_STATE_RANDOM:
        // Wild randomizer without MAP BASED: open only if taken on before.
        progress->state = FlagGet(acceptedFlag) ? QUEST_STATE_ACTIVE : QUEST_STATE_LOCKED;
        progress->step = CENSUS_BOOK_WAIT;
        break;
    default:
        progress->state = QUEST_STATE_LOCKED;
        break;
    }
}

static void GetCensusProgress(struct QuestProgress *progress)
{
    GetCensusRegionProgress(progress, CENSUS_JOHTO, FLAG_SQ_CENSUS_ACCEPTED);
}

static void GetCensusKantoProgress(struct QuestProgress *progress)
{
    GetCensusRegionProgress(progress, CENSUS_KANTO, FLAG_SQ_CENSUS_KANTO_ACCEPTED);
}

static bool32 IsCensusAreaDone(u32 subquest)
{
    return Census_IsAreaDone(CENSUS_JOHTO, subquest);
}

static bool32 IsCensusKantoAreaDone(u32 subquest)
{
    return Census_IsAreaDone(CENSUS_KANTO, subquest);
}

static void BufferCensusRegionText(u32 region)
{
    ConvertIntToDecimalStringN(gStringVar1, Census_CountCollected(region), STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar3, Census_GetAreaCount(region), STR_CONV_MODE_LEFT_ALIGN, 2);
}

static void BufferCensusText(void)
{
    BufferCensusRegionText(CENSUS_JOHTO);
}

static void BufferCensusKantoText(void)
{
    BufferCensusRegionText(CENSUS_KANTO);
}

// ---- K: Ace Trainers ----
//
// Two challenges, Cody's on Johto's routes and Cara's on Kanto's, each open
// once taken on. A subquest per route with trainers (AceTrainers_* order:
// Johto, then Kanto), done when every trainer there is beaten; the picture is
// the route's prize. One waiting step and one reward step.

static const u8 sText_AceName[] = _("The Strongest in Johto");
static const u8 sText_AceKantoName[] = _("The Strongest in Kanto");
static const u8 sText_AceWait[] = _("Prizes: {STR_VAR_3}/20. TRAINERS left: {STR_VAR_1}.\nBeat every TRAINER in Johto.");
static const u8 sText_AceKantoWait[] = _("Prizes: {STR_VAR_3}/18. TRAINERS left: {STR_VAR_1}.\nBeat every TRAINER in Kanto.");
static const u8 sText_AceReward[] = _("A prize is waiting for you\nin Cherrygrove City!");
static const u8 sText_AceKantoReward[] = _("A prize is waiting for you\nin Vermilion City!");
static const u8 sText_AceDone[] = _("Every TRAINER is beaten.\nYou are the strongest of Johto!");
static const u8 sText_AceKantoDone[] = _("Every TRAINER is beaten.\nYou are the strongest of Kanto!");
static const u8 sText_AceCherrygrove[] = _("Cherrygrove City");
static const u8 sText_AceVermilion[] = _("Vermilion City");
static const u8 sText_AceRouteDesc[] = _("Beat every TRAINER\non this route.");

#define ACE_BOOK_WAIT   0
#define ACE_BOOK_REWARD 1

static const struct QuestStep sAceSteps[] =
{
    [ACE_BOOK_WAIT]   = { sText_AceWait, sText_AceCherrygrove, OBJ_EVENT_GFX_COOLTRAINER_M_HNS, QUEST_SPRITE_OBJECT },
    [ACE_BOOK_REWARD] = { sText_AceReward, sText_AceCherrygrove, OBJ_EVENT_GFX_COOLTRAINER_M_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sAceKantoSteps[] =
{
    [ACE_BOOK_WAIT]   = { sText_AceKantoWait, sText_AceVermilion, OBJ_EVENT_GFX_COOLTRAINER_F_HNS, QUEST_SPRITE_OBJECT },
    [ACE_BOOK_REWARD] = { sText_AceKantoReward, sText_AceVermilion, OBJ_EVENT_GFX_COOLTRAINER_F_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sAceDoneStep = { sText_AceDone, sText_AceCherrygrove, SPECIES_LARVITAR, QUEST_SPRITE_MON };
static const struct QuestStep sAceKantoDoneStep = { sText_AceKantoDone, sText_AceVermilion, SPECIES_DRATINI, QUEST_SPRITE_MON };

// In AceTrainers_* route order (tools/gen_ace_trainer_routes.py); the item is
// that route's prize: the same as sAcePrizes (side_quests.c), checked by
// tools/check_quest_prizes.py.
#define ACE_ROUTE(n, item) { sText_AceRoute##n, sText_AceRouteDesc, sText_AceRoute##n, item, QUEST_SPRITE_ITEM, sText_Done }
#define ACE_ROUTE_TEXT(n) static const u8 sText_AceRoute##n[] = _("Route " #n)
ACE_ROUTE_TEXT(26); ACE_ROUTE_TEXT(27); ACE_ROUTE_TEXT(30); ACE_ROUTE_TEXT(31); ACE_ROUTE_TEXT(32); ACE_ROUTE_TEXT(33);
ACE_ROUTE_TEXT(34); ACE_ROUTE_TEXT(35); ACE_ROUTE_TEXT(36); ACE_ROUTE_TEXT(37); ACE_ROUTE_TEXT(38); ACE_ROUTE_TEXT(39);
ACE_ROUTE_TEXT(40); ACE_ROUTE_TEXT(41); ACE_ROUTE_TEXT(42); ACE_ROUTE_TEXT(43); ACE_ROUTE_TEXT(44); ACE_ROUTE_TEXT(45);
ACE_ROUTE_TEXT(46); ACE_ROUTE_TEXT(47); ACE_ROUTE_TEXT(1); ACE_ROUTE_TEXT(3); ACE_ROUTE_TEXT(4); ACE_ROUTE_TEXT(6);
ACE_ROUTE_TEXT(8); ACE_ROUTE_TEXT(9); ACE_ROUTE_TEXT(10); ACE_ROUTE_TEXT(11); ACE_ROUTE_TEXT(12); ACE_ROUTE_TEXT(13);
ACE_ROUTE_TEXT(14); ACE_ROUTE_TEXT(15); ACE_ROUTE_TEXT(17); ACE_ROUTE_TEXT(18); ACE_ROUTE_TEXT(19); ACE_ROUTE_TEXT(20);
ACE_ROUTE_TEXT(21); ACE_ROUTE_TEXT(25);

static const struct QuestSubquestInfo sAceSubquests[ACE_ROUTE_COUNT] =
{
    ACE_ROUTE(26, ITEM_TERRAIN_EXTENDER), ACE_ROUTE(27, ITEM_PUNCHING_GLOVE),
    ACE_ROUTE(30, ITEM_MUSCLE_BAND), ACE_ROUTE(31, ITEM_WIDE_LENS),
    ACE_ROUTE(32, ITEM_METRONOME), ACE_ROUTE(33, ITEM_BINDING_BAND),
    ACE_ROUTE(34, ITEM_SHED_SHELL), ACE_ROUTE(35, ITEM_POWER_HERB),
    ACE_ROUTE(36, ITEM_FLAME_ORB), ACE_ROUTE(37, ITEM_TOXIC_ORB),
    ACE_ROUTE(38, ITEM_AIR_BALLOON), ACE_ROUTE(39, ITEM_RED_CARD),
    ACE_ROUTE(40, ITEM_EJECT_BUTTON), ACE_ROUTE(41, ITEM_EJECT_PACK),
    ACE_ROUTE(42, ITEM_SAFETY_GOGGLES), ACE_ROUTE(43, ITEM_PROTECTIVE_PADS),
    ACE_ROUTE(44, ITEM_UTILITY_UMBRELLA), ACE_ROUTE(45, ITEM_THROAT_SPRAY),
    ACE_ROUTE(46, ITEM_BLUNDER_POLICY), ACE_ROUTE(47, ITEM_ROOM_SERVICE),
    ACE_ROUTE(1, ITEM_COVERT_CLOAK), ACE_ROUTE(3, ITEM_ABILITY_SHIELD),
    ACE_ROUTE(4, ITEM_BOOSTER_ENERGY), ACE_ROUTE(6, ITEM_HEAVY_DUTY_BOOTS),
    ACE_ROUTE(8, ITEM_ROCKY_HELMET), ACE_ROUTE(9, ITEM_WEAKNESS_POLICY),
    ACE_ROUTE(10, ITEM_LEFTOVERS), ACE_ROUTE(11, ITEM_LIFE_ORB),
    ACE_ROUTE(12, ITEM_CHOICE_SPECS), ACE_ROUTE(13, ITEM_CHOICE_SCARF),
    ACE_ROUTE(14, ITEM_FOCUS_SASH), ACE_ROUTE(15, ITEM_EXPERT_BELT),
    ACE_ROUTE(17, ITEM_LIGHT_CLAY), ACE_ROUTE(18, ITEM_BLACK_SLUDGE),
    ACE_ROUTE(19, ITEM_ASSAULT_VEST), ACE_ROUTE(20, ITEM_EVIOLITE),
    ACE_ROUTE(21, ITEM_CHOICE_BAND), ACE_ROUTE(25, ITEM_LOADED_DICE),
};

static void GetAceRegionProgress(struct QuestProgress *progress, u32 region)
{
    switch (AceTrainers_GetState(region))
    {
    case ACE_STATE_ACTIVE:
        progress->state = QUEST_STATE_ACTIVE;
        progress->step = ACE_BOOK_WAIT;
        break;
    case ACE_STATE_REWARD:
    case ACE_STATE_FINAL:
        progress->state = QUEST_STATE_REWARD;
        progress->step = ACE_BOOK_REWARD;
        break;
    case ACE_STATE_DONE:
        progress->state = QUEST_STATE_COMPLETED;
        break;
    default:
        progress->state = QUEST_STATE_LOCKED;
        break;
    }
}

static void GetAceProgress(struct QuestProgress *progress)
{
    GetAceRegionProgress(progress, ACE_JOHTO);
}

static void GetAceKantoProgress(struct QuestProgress *progress)
{
    GetAceRegionProgress(progress, ACE_KANTO);
}

static bool32 IsAceRouteDone(u32 subquest)
{
    return AceTrainers_IsRouteDone(subquest);
}

static bool32 IsAceKantoRouteDone(u32 subquest)
{
    return AceTrainers_IsRouteDone(ACE_JOHTO_COUNT + subquest);
}

static void BufferAceRegionText(u32 region)
{
    ConvertIntToDecimalStringN(gStringVar1, AceTrainers_CountTrainersLeft(region), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, AceTrainers_CountCollected(region), STR_CONV_MODE_LEFT_ALIGN, 2);
}

static void BufferAceText(void)
{
    BufferAceRegionText(ACE_JOHTO);
}

static void BufferAceKantoText(void)
{
    BufferAceRegionText(ACE_KANTO);
}

// ---- Rocket infiltrators (docs/plans/rocket-infiltrators.md) ----
//
// Hidden until Looker gives the mission (Lavender Town, after the League). One
// subquest per grunt, in TRAINER_ROCKET_INFILTRATOR_1_HNS order, read from the
// trainer flags. Each row shows its place from the start (D9: the place is the
// clue), the disguise only once the grunt is unmasked. The state needs no slot of
// its own: the mission flag and the fifteen trainer flags are all there is.

static const u8 sText_RocketName[] = _("Rocket Infiltrators");
static const u8 sText_RocketLavender[] = _("Lavender Town");
static const u8 sText_RocketActive[] = _("{STR_VAR_1} of 50 agents caught,\n{STR_VAR_3} of them by you.");
static const u8 sText_RocketReward[] = _("Looker has a prize for you in\nLavender Town. It needs Bag space.");
static const u8 sText_RocketDone[] = _("All 50 agents are caught.\nKanto is safe again.");
static const u8 sText_RocketUnmasked[] = _("Beaten");
static const u8 sText_RocketHint[] = _("A grunt hides here in disguise.\nTalk to the locals.");
static const u8 sText_RocketBeaten[] = _("Unmasked and beaten. Looker\ntook the grunt away.");

#define ROCKET_STEP_ACTIVE 0
#define ROCKET_STEP_REWARD 1

static const struct QuestStep sRocketSteps[] =
{
    [ROCKET_STEP_ACTIVE] = { sText_RocketActive, sText_RocketLavender, OBJ_EVENT_GFX_LOOKER_HNS, QUEST_SPRITE_OBJECT },
    [ROCKET_STEP_REWARD] = { sText_RocketReward, sText_RocketLavender, OBJ_EVENT_GFX_LOOKER_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sRocketDoneStep = { sText_RocketDone, sText_RocketLavender, OBJ_EVENT_GFX_LOOKER_HNS, QUEST_SPRITE_OBJECT };

static const u8 sText_RocketPlaceRoute11[] = _("Route 11");
static const u8 sText_RocketPlacePallet[] = _("Pallet Town");
static const u8 sText_RocketPlaceViridian[] = _("Viridian City");
static const u8 sText_RocketPlacePewter[] = _("Pewter City");
static const u8 sText_RocketPlaceCerulean[] = _("Cerulean City");
static const u8 sText_RocketPlaceVermilion[] = _("Vermilion City");
static const u8 sText_RocketPlaceCeladon[] = _("Celadon City");
static const u8 sText_RocketPlaceSaffron[] = _("Saffron City");
static const u8 sText_RocketPlaceFuchsia[] = _("Fuchsia City");
static const u8 sText_RocketPlaceCinnabar[] = _("Cinnabar Island");
static const u8 sText_RocketPlaceRoute2[] = _("Route 2");
static const u8 sText_RocketPlaceRoute5[] = _("Route 5");
static const u8 sText_RocketPlaceRoute15[] = _("Route 15");
static const u8 sText_RocketPlaceRoute22[] = _("Route 22");
static const u8 sText_RocketPlaceRoute25[] = _("Route 25");

// In the order of the trainer ids (fases 4-5 of the plan, 1 to 15). The picture is
// the grunt's disguise in that map.
#define ROCKET_SUB(place, gfx) { sText_RocketPlace##place, sText_RocketBeaten, sText_RocketPlace##place, gfx, QUEST_SPRITE_OBJECT, sText_RocketUnmasked, sText_RocketHint }
static const struct QuestSubquestInfo sRocketSubquests[ROCKET_INFILTRATOR_COUNT] =
{
    ROCKET_SUB(Route11, OBJ_EVENT_GFX_MAN_HNS),
    ROCKET_SUB(Pallet, OBJ_EVENT_GFX_WOMAN_2_HNS),
    ROCKET_SUB(Viridian, OBJ_EVENT_GFX_GENTLEMAN_HNS),
    ROCKET_SUB(Pewter, OBJ_EVENT_GFX_LASS_HNS),
    ROCKET_SUB(Cerulean, OBJ_EVENT_GFX_COOLTRAINER_M_HNS),
    ROCKET_SUB(Vermilion, OBJ_EVENT_GFX_PICNICKER_HNS),
    ROCKET_SUB(Celadon, OBJ_EVENT_GFX_CAMPER_HNS),
    ROCKET_SUB(Saffron, OBJ_EVENT_GFX_WOMAN_3_HNS),
    ROCKET_SUB(Fuchsia, OBJ_EVENT_GFX_FISHERMAN_HNS),
    ROCKET_SUB(Cinnabar, OBJ_EVENT_GFX_SWIMMER_F_LAND_HNS),
    ROCKET_SUB(Route2, OBJ_EVENT_GFX_HIKER_HNS),
    ROCKET_SUB(Route5, OBJ_EVENT_GFX_BEAUTY_HNS),
    ROCKET_SUB(Route15, OBJ_EVENT_GFX_SUPER_NERD_HNS),
    ROCKET_SUB(Route22, OBJ_EVENT_GFX_COOLTRAINER_F_HNS),
    ROCKET_SUB(Route25, OBJ_EVENT_GFX_ROCKER_HNS),
};

static void GetRocketProgress(struct QuestProgress *progress)
{
    if (!RocketInfiltrator_IsAccepted())
    {
        progress->state = QUEST_STATE_LOCKED;
        return;
    }
    // A prize can still be owed after the fifteenth grunt (full bag), so the
    // prize comes before "completed".
    if (RocketInfiltrator_IsPrizeWaiting())
    {
        progress->state = QUEST_STATE_REWARD;
        progress->step = ROCKET_STEP_REWARD;
        return;
    }
    progress->state = RocketInfiltrator_GetBeaten() >= ROCKET_INFILTRATOR_COUNT ? QUEST_STATE_COMPLETED : QUEST_STATE_ACTIVE;
    progress->step = ROCKET_STEP_ACTIVE;
}

static bool32 IsRocketGruntBeaten(u32 subquest)
{
    return RocketInfiltrator_IsBeaten(subquest);
}

static void BufferRocketText(void)
{
    // STR_VAR_2 is the step's map (PrintFooter): agents caught in all, then the
    // player's share.
    u32 player = RocketInfiltrator_GetBeaten();

    ConvertIntToDecimalStringN(gStringVar1, player + RocketInfiltrator_GetLookerCaught(), STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar3, player, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// ---- Dojo Leaders (docs/plans/polish-1.md) ----
//
// The Gym Leaders leave their Gyms after the League: each one waits somewhere and,
// once spoken to, moves to the Fighting Dojo for rematches. Nothing in the game
// said so. Hidden until the ship lands in Kanto (that script sets every
// FLAG_HIDE_DOJO_*: before it a clear flag means nothing). A subquest is done when
// the Leader is at the Dojo, not when beaten there: Kanto's rematches share the
// trainer id of the Gym battle, so the save cannot tell the two wins apart.
// Only the first Leader still to be found has a hint, a vague one (#337).

static const u8 sText_DojoName[] = _("Dojo Leaders");
static const u8 sText_DojoActive[] = _("Invite the Gym Leaders of Johto\nand Kanto: {STR_VAR_1} of 16 found.");
static const u8 sText_DojoDone[] = _("All sixteen are at the Dojo, ready\nfor a rematch at any time.");
static const u8 sText_DojoThere[] = _("Dojo");
static const u8 sText_DojoInvited[] = _("Found here. Now at the Fighting\nDojo in Saffron City.");
static const u8 sText_DojoViridianForest[] = _("Viridian Forest");
static const u8 sText_DojoDiglettsCave[] = _("Diglett's Cave");
static const u8 sText_DojoKanto[] = _("Kanto");

static const u8 sText_DojoLeader0[] = _("Falkner");
static const u8 sText_DojoHint0[] = _("He is taking a break from the\nsky, and doing some shopping.");
static const u8 sText_DojoLeader1[] = _("Bugsy");
static const u8 sText_DojoHint1[] = _("Where there are trees, there\nare Bug Pokémon.");
static const u8 sText_DojoLeader2[] = _("Whitney");
static const u8 sText_DojoHint2[] = _("She is out having fun in\nher own city.");
static const u8 sText_DojoLeader3[] = _("Morty");
static const u8 sText_DojoHint3[] = _("He likes to walk among the\nautumn leaves.");
static const u8 sText_DojoLeader4[] = _("Chuck");
static const u8 sText_DojoHint4[] = _("He is not the type to take\na day off.");
static const u8 sText_DojoLeader5[] = _("Jasmine");
static const u8 sText_DojoHint5[] = _("Even a Gym Leader has to\neat something.");
static const u8 sText_DojoLeader6[] = _("Pryce");
static const u8 sText_DojoHint6[] = _("He is thinking of the\nold days.");
static const u8 sText_DojoLeader7[] = _("Clair");
static const u8 sText_DojoHint7[] = _("She never stops training.");
static const u8 sText_DojoLeader8[] = _("Brock");
static const u8 sText_DojoHint8[] = _("Beat his Gym first. Then he\ngoes looking at rocks.");
static const u8 sText_DojoLeader9[] = _("Misty");
static const u8 sText_DojoHint9[] = _("Beat her Gym first. Then she\ngoes for a walk by the sea.");
static const u8 sText_DojoLeader10[] = _("Lt. Surge");
static const u8 sText_DojoHint10[] = _("Beat his Gym first. Then he\ngoes where the power is.");
static const u8 sText_DojoLeader11[] = _("Erika");
static const u8 sText_DojoHint11[] = _("Beat her Gym first. Then she\nenjoys the open air.");
static const u8 sText_DojoLeader12[] = _("Janine");
static const u8 sText_DojoHint12[] = _("Beat her Gym first. Then she\ndreams of the League.");
static const u8 sText_DojoLeader13[] = _("Sabrina");
static const u8 sText_DojoHint13[] = _("Beat her Gym first. Then she\ncrosses the sea.");
static const u8 sText_DojoLeader14[] = _("Blaine");
static const u8 sText_DojoHint14[] = _("Beat Blue's Gym first. Then\nhe misses his old home.");
static const u8 sText_DojoLeader15[] = _("Blue");
static const u8 sText_DojoHint15[] = _("Beat his Gym first. He does\nnot go far.");

static const struct QuestStep sDojoStep = { sText_DojoActive, sText_Saffron, OBJ_EVENT_GFX_BLACK_BELT_HNS, QUEST_SPRITE_OBJECT };
static const struct QuestStep sDojoDoneStep = { sText_DojoDone, sText_Saffron, OBJ_EVENT_GFX_BLACK_BELT_HNS, QUEST_SPRITE_OBJECT };

static const u16 sDojoLeaderFlags[] =
{
    FLAG_HIDE_DOJO_FALKNER,
    FLAG_HIDE_DOJO_BUGSY,
    FLAG_HIDE_DOJO_WHITNEY,
    FLAG_HIDE_DOJO_MORTY,
    FLAG_HIDE_DOJO_CHUCK,
    FLAG_HIDE_DOJO_JASMINE,
    FLAG_HIDE_DOJO_PRYCE,
    FLAG_HIDE_DOJO_CLAIR,
    FLAG_HIDE_DOJO_BROCK,
    FLAG_HIDE_DOJO_MISTY,
    FLAG_HIDE_DOJO_SURGE,
    FLAG_HIDE_DOJO_ERIKA,
    FLAG_HIDE_DOJO_JANINE,
    FLAG_HIDE_DOJO_SABRINA,
    FLAG_HIDE_DOJO_BLAINE,
    FLAG_HIDE_DOJO_BLUE,
};

// In the order of the Badges. The place is where the Leader waits to be found, or
// the city around it where the exact one would say it all.
#define DOJO_SUB(i, place, gfx) { sText_DojoLeader##i, sText_DojoInvited, place, gfx, QUEST_SPRITE_OBJECT, sText_DojoThere, sText_DojoHint##i }
static const struct QuestSubquestInfo sDojoSubquests[] =
{
    DOJO_SUB(0, sText_Celadon, OBJ_EVENT_GFX_FALKNER_HNS),
    DOJO_SUB(1, sText_DojoViridianForest, OBJ_EVENT_GFX_BUGSY_HNS),
    DOJO_SUB(2, sText_Goldenrod, OBJ_EVENT_GFX_WHITNEY_HNS),
    DOJO_SUB(3, sText_Ecruteak, OBJ_EVENT_GFX_MORTY_HNS),
    DOJO_SUB(4, sText_Cianwood, OBJ_EVENT_GFX_CHUCK_HNS),
    DOJO_SUB(5, sText_Olivine, OBJ_EVENT_GFX_JASMINE_HNS),
    DOJO_SUB(6, sText_PlaceLakeOfRage, OBJ_EVENT_GFX_PRYCE_HNS),
    DOJO_SUB(7, sText_Blackthorn, OBJ_EVENT_GFX_CLAIR_HNS),
    DOJO_SUB(8, sText_DojoDiglettsCave, OBJ_EVENT_GFX_BROCK_HNS),
    DOJO_SUB(9, sText_PlaceRoute25, OBJ_EVENT_GFX_MISTY_HNS),
    DOJO_SUB(10, sText_PlaceRoute10, OBJ_EVENT_GFX_SURGE_HNS),
    DOJO_SUB(11, sText_Celadon, OBJ_EVENT_GFX_ERIKA_HNS),
    DOJO_SUB(12, sText_DojoKanto, OBJ_EVENT_GFX_JANINE_HNS),
    DOJO_SUB(13, sText_Olivine, OBJ_EVENT_GFX_SABRINA_HNS),
    DOJO_SUB(14, sText_Cinnabar, OBJ_EVENT_GFX_BLAINE_HNS),
    DOJO_SUB(15, sText_Viridian, OBJ_EVENT_GFX_BLUE_HNS),
};

STATIC_ASSERT(NELEMS(sDojoSubquests) == NELEMS(sDojoLeaderFlags), DojoSubquestsMatchFlags);

static bool32 IsLeaderAtDojo(u32 subquest)
{
    return !FlagGet(sDojoLeaderFlags[subquest]);
}

static u32 CountLeadersAtDojo(void)
{
    u32 i, count = 0;

    for (i = 0; i < NELEMS(sDojoLeaderFlags); i++)
        count += IsLeaderAtDojo(i);
    return count;
}

static void GetDojoProgress(struct QuestProgress *progress)
{
    // Set when the ship lands and never lowered (see JOURNEY_SS_AQUA).
    if (VarGet(VAR_VERMILION_CITY_STATE) < 1)
    {
        progress->state = QUEST_STATE_LOCKED;
        return;
    }
    progress->state = CountLeadersAtDojo() == NELEMS(sDojoLeaderFlags) ? QUEST_STATE_COMPLETED : QUEST_STATE_ACTIVE;
    progress->step = 0;
}

static void BufferDojoText(void)
{
    ConvertIntToDecimalStringN(gStringVar1, CountLeadersAtDojo(), STR_CONV_MODE_LEFT_ALIGN, 2);
}

// Throwaway quests for looking at the screen; see QUEST_BOOK_TEST_QUESTS.
// Their data comes first because the table points at it.
// ---- The old Elite Four (docs/plans/elite-four-quests.md) ----
//
// Hidden until somebody tells the story, after the 16th Badge. The steps are the
// E4_STATE_* from STARTED on: Agatha has one more, Mr. Fuji's. An Egg still to be
// given (no room) is the reward state. State: src/elite_four_quests.c.

static const u8 sText_E4PlaceCinnabar[] = _("Cinnabar Island");
static const u8 sText_E4PlaceSeafoam[] = _("Seafoam Islands");
static const u8 sText_E4PlaceSoul[] = _("Soul House");
static const u8 sText_E4PlaceLavender[] = _("Lavender Town");
static const u8 sText_E4PlaceCianwood[] = _("Cianwood City");
static const u8 sText_E4PlaceDojo[] = _("Fighting Dojo");
static const u8 sText_E4PlaceShrine[] = _("Dragon's Den");

static const u8 sText_E4LoreleiName[] = _("Lorelei's Watch");
static const u8 sText_E4Lorelei0[] = _("Ask Blaine about the woman at sea.\nHe may be at the Dojo in Saffron.");
static const u8 sText_E4Lorelei1[] = _("Take the Unmelting Ice to Lorelei,\ndown in the caves.");
static const u8 sText_E4Lorelei2[] = _("Beat Lorelei, down in the caves.");
static const u8 sText_E4Lorelei3[] = _("The Lapras are back home, and one\nof their Eggs is with you.");
static const u8 sText_E4LoreleiEgg[] = _("Lorelei has an Egg for you. Make\nroom in the party or in the PC.");

static const struct QuestStep sE4LoreleiSteps[] =
{
    { sText_E4Lorelei0, sText_E4PlaceCinnabar, OBJ_EVENT_GFX_BLAINE_HNS, QUEST_SPRITE_OBJECT },
    { sText_E4Lorelei1, sText_E4PlaceSeafoam, ITEM_UNMELTING_ICE, QUEST_SPRITE_ITEM },
    { sText_E4Lorelei2, sText_E4PlaceSeafoam, OBJ_EVENT_GFX_LORELEI, QUEST_SPRITE_OBJECT },
    { sText_E4LoreleiEgg, sText_E4PlaceSeafoam, SPECIES_LAPRAS, QUEST_SPRITE_MON },
};

static const struct QuestStep sE4LoreleiDone = { sText_E4Lorelei3, sText_E4PlaceSeafoam, SPECIES_LAPRAS, QUEST_SPRITE_MON };

static const u8 sText_E4AgathaName[] = _("The Nameless Grave");
static const u8 sText_E4Agatha0[] = _("Ask Mr. Fuji about Agatha.");
static const u8 sText_E4Agatha1[] = _("Ask the old man in town about the\ntag from the nameless grave.");
static const u8 sText_E4Agatha2[] = _("Take the Grave Tag to Agatha. She\ncomes to the graves after dark.");
static const u8 sText_E4Agatha3[] = _("Beat Agatha. She comes to the\ngraves after dark.");
static const u8 sText_E4Agatha4[] = _("Somebody remembers the nameless\ngrave, and Agatha gave you an Egg.");
static const u8 sText_E4AgathaEgg[] = _("Agatha has an Egg for you. She\ncomes to the graves after dark.");

static const struct QuestStep sE4AgathaSteps[] =
{
    { sText_E4Agatha0, sText_E4PlaceSoul, OBJ_EVENT_GFX_SAGE_ELDER_HNS, QUEST_SPRITE_OBJECT },
    { sText_E4Agatha1, sText_E4PlaceLavender, OBJ_EVENT_GFX_OLD_MAN_2_HNS, QUEST_SPRITE_OBJECT },
    { sText_E4Agatha2, sText_E4PlaceSoul, ITEM_GRAVE_TAG, QUEST_SPRITE_ITEM },
    { sText_E4Agatha3, sText_E4PlaceSoul, OBJ_EVENT_GFX_AGATHA, QUEST_SPRITE_OBJECT },
    { sText_E4AgathaEgg, sText_E4PlaceSoul, SPECIES_GASTLY, QUEST_SPRITE_MON },
};

static const struct QuestStep sE4AgathaDone = { sText_E4Agatha4, sText_E4PlaceSoul, SPECIES_GASTLY, QUEST_SPRITE_MON };

static const u8 sText_E4BrunoName[] = _("The Hundredth Defeat");
static const u8 sText_E4Bruno0[] = _("Ask Chuck for Bruno's old belt.");
static const u8 sText_E4Bruno1[] = _("Take the Worn Belt to Bruno, at the\nDojo in Saffron City.");
static const u8 sText_E4Bruno2[] = _("Beat Bruno where he learned to\nlose.");
static const u8 sText_E4Bruno3[] = _("Bruno lost for the hundredth time,\nand gave you an Egg.");
static const u8 sText_E4BrunoEgg[] = _("Bruno has an Egg for you. Make\nroom in the party or in the PC.");

static const struct QuestStep sE4BrunoSteps[] =
{
    { sText_E4Bruno0, sText_E4PlaceCianwood, OBJ_EVENT_GFX_CHUCK_HNS, QUEST_SPRITE_OBJECT },
    { sText_E4Bruno1, sText_E4PlaceDojo, ITEM_WORN_BELT, QUEST_SPRITE_ITEM },
    { sText_E4Bruno2, sText_E4PlaceDojo, OBJ_EVENT_GFX_BRUNO_HNS, QUEST_SPRITE_OBJECT },
    { sText_E4BrunoEgg, sText_E4PlaceDojo, SPECIES_MACHOP, QUEST_SPRITE_MON },
};

static const struct QuestStep sE4BrunoDone = { sText_E4Bruno3, sText_E4PlaceDojo, SPECIES_MACHOP, QUEST_SPRITE_MON };

static const u8 sText_E4LanceName[] = _("The First Scale");
static const u8 sText_E4Lance0[] = _("Ask the elder at the Shrine what\nLance is doing in the Den.");
static const u8 sText_E4Lance1[] = _("Take the First Scale to Lance, by\nthe lake near the entrance.");
static const u8 sText_E4Lance2[] = _("Beat Lance and the team of his\nfirst years in the Elite Four.");
static const u8 sText_E4Lance3[] = _("The scale is back in the lake, and\nLance gave you an Egg.");
static const u8 sText_E4LanceEgg[] = _("Lance has an Egg for you. Make\nroom in the party or in the PC.");

static const struct QuestStep sE4LanceSteps[] =
{
    { sText_E4Lance0, sText_E4PlaceShrine, OBJ_EVENT_GFX_OLD_MAN_HNS, QUEST_SPRITE_OBJECT },
    { sText_E4Lance1, sText_E4PlaceShrine, ITEM_ELDERS_SCALE, QUEST_SPRITE_ITEM },
    { sText_E4Lance2, sText_E4PlaceShrine, OBJ_EVENT_GFX_LANCE_HNS, QUEST_SPRITE_OBJECT },
    { sText_E4LanceEgg, sText_E4PlaceShrine, SPECIES_DRATINI, QUEST_SPRITE_MON },
};

static const struct QuestStep sE4LanceDone = { sText_E4Lance3, sText_E4PlaceShrine, SPECIES_DRATINI, QUEST_SPRITE_MON };

static void GetEliteFourProgress(u32 quest, struct QuestProgress *progress)
{
    u32 state = EliteFour_GetState(quest);

    progress->step = 0;
    if (state < E4_STATE_STARTED)
    {
        progress->state = QUEST_STATE_LOCKED;
        return;
    }
    if (state == E4_STATE_DONE)
    {
        progress->state = QUEST_STATE_COMPLETED;
        return;
    }
    progress->state = state == E4_STATE_WON ? QUEST_STATE_REWARD : QUEST_STATE_ACTIVE;
    // Agatha: tag to ask for, tag to find, tag to deliver, battle, Egg. The others
    // have no second step.
    progress->step = state - E4_STATE_STARTED;
    if (quest != E4_AGATHA && state >= E4_STATE_ITEM)
        progress->step--;
}

static void GetLoreleiProgress(struct QuestProgress *progress) { GetEliteFourProgress(E4_LORELEI, progress); }
static void GetAgathaProgress(struct QuestProgress *progress)  { GetEliteFourProgress(E4_AGATHA, progress); }
static void GetBrunoProgress(struct QuestProgress *progress)   { GetEliteFourProgress(E4_BRUNO, progress); }
static void GetLanceProgress(struct QuestProgress *progress)   { GetEliteFourProgress(E4_LANCE, progress); }

// ---- Deliveries (src/side_deliveries.c) ----
//
// Step 0 asks for the items ({STR_VAR_1} of {STR_VAR_3} in the Bag), step 1 is
// the prize still to collect: only a full Bag leaves the quest there.

static const u8 sText_DeliveryReward[] = _("Make room in the Bag and go back\nfor the reward.");

static const u8 sText_ForestFriendsName[] = _("Friends in the Woods");
static const u8 sText_ForestFriendsMap[] = _("Viridian Forest");
static const u8 sText_ForestFriends[] = _("Bring Repels to the Bug Catcher at\nthe south gate: {STR_VAR_1}/{STR_VAR_3}.");
static const u8 sText_ForestFriendsDone[] = _("He got through the forest, but his\nfriends had already left.");

static const struct QuestStep sForestFriendsSteps[] =
{
    { sText_ForestFriends, sText_ForestFriendsMap, ITEM_REPEL, QUEST_SPRITE_ITEM },
    { sText_DeliveryReward, sText_ForestFriendsMap, OBJ_EVENT_GFX_BUG_CATCHER_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sForestFriendsDone = { sText_ForestFriendsDone, sText_ForestFriendsMap, OBJ_EVENT_GFX_BUG_CATCHER_HNS, QUEST_SPRITE_OBJECT };

static void BufferForestFriendsText(void) { SideDelivery_BufferCount(QUEST_FOREST_FRIENDS); }

static const u8 sText_SeaOfMilkName[] = _("A Sea of Milk");
static const u8 sText_SeaOfMilkMap[] = _("Olivine Cafe");
static const u8 sText_SeaOfMilk[] = _("Bring Moomoo Milk from the farm on\nRoute 39: {STR_VAR_1}/{STR_VAR_3}.");
static const u8 sText_SeaOfMilkDone[] = _("The sailors have their milk, and\nthe Cafe is calm again.");

static const struct QuestStep sSeaOfMilkSteps[] =
{
    { sText_SeaOfMilk, sText_SeaOfMilkMap, ITEM_MOOMOO_MILK, QUEST_SPRITE_ITEM },
    { sText_DeliveryReward, sText_SeaOfMilkMap, OBJ_EVENT_GFX_MART_EMPLOYEE_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sSeaOfMilkDone = { sText_SeaOfMilkDone, sText_SeaOfMilkMap, OBJ_EVENT_GFX_SAILOR_HNS, QUEST_SPRITE_OBJECT };

static void BufferSeaOfMilkText(void) { SideDelivery_BufferCount(QUEST_SEA_OF_MILK); }

static const u8 sText_FamousSoupName[] = _("The Famous Soup");
static const u8 sText_FamousSoupMap[] = _("Azalea Pokémon Center");
static const u8 sText_FamousSoup[] = _("Bring Tiny Mushrooms: {STR_VAR_1}/{STR_VAR_3}.\nThe Paras of Ilex Forest hold them.");
static const u8 sText_FamousSoupDone[] = _("The soup was gone in a second.\nIt was delicious!");

static const struct QuestStep sFamousSoupSteps[] =
{
    { sText_FamousSoup, sText_FamousSoupMap, ITEM_TINY_MUSHROOM, QUEST_SPRITE_ITEM },
    { sText_DeliveryReward, sText_FamousSoupMap, OBJ_EVENT_GFX_COOK_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sFamousSoupDone = { sText_FamousSoupDone, sText_FamousSoupMap, OBJ_EVENT_GFX_COOK_HNS, QUEST_SPRITE_OBJECT };

static void BufferFamousSoupText(void) { SideDelivery_BufferCount(QUEST_FAMOUS_SOUP); }

static const u8 sText_NoRoomCleffa[] = _("Cleffa is waiting. Make room in\nthe party or in the PC.");
static const u8 sText_NoRoomEgg[] = _("An Egg is waiting for you. Make\nroom in the party or in the PC.");

static const u8 sText_MoonDanceName[] = _("The Moon Dance");
static const u8 sText_MoonDanceMap[] = _("Mt. Moon Square");
static const u8 sText_MoonDance[] = _("Bring Amy, at night:\n{STR_VAR_1}.");
static const u8 sText_MoonDanceDone[] = _("You saw the Clefairy dance, and\na Cleffa chose to come with you.");

static const struct QuestStep sMoonDanceSteps[] =
{
    { sText_MoonDance, sText_MoonDanceMap, OBJ_EVENT_GFX_SCIENTIST_F_HNS, QUEST_SPRITE_OBJECT },
    { sText_NoRoomCleffa, sText_MoonDanceMap, OBJ_EVENT_GFX_SCIENTIST_F_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sMoonDanceDone = { sText_MoonDanceDone, sText_MoonDanceMap, OBJ_EVENT_GFX_SPECIES(CLEFFA), QUEST_SPRITE_OBJECT };

static void BufferMoonDanceText(void) { SideDelivery_BufferItems(QUEST_MOON_DANCE); }

static const u8 sText_RebuildName[] = _("Rebuilding Cinnabar");
static const u8 sText_RebuildMap[] = _("Cinnabar Island");
static const u8 sText_Rebuild[] = _("Bring Blaine what he needs.\n{STR_VAR_1}.");
static const u8 sText_RebuildDone[] = _("The work has begun, and an Egg of\nBlaine's Magcargo is with you.");

static const struct QuestStep sCinnabarSteps[] =
{
    { sText_Rebuild, sText_RebuildMap, OBJ_EVENT_GFX_BLAINE_HNS, QUEST_SPRITE_OBJECT },
    { sText_NoRoomEgg, sText_RebuildMap, OBJ_EVENT_GFX_BLAINE_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sCinnabarDone = { sText_RebuildDone, sText_RebuildMap, OBJ_EVENT_GFX_BLAINE_HNS, QUEST_SPRITE_OBJECT };

static void BufferCinnabarText(void) { SideDelivery_BufferItems(QUEST_CINNABAR); }

static const u8 sText_ContestantName[] = _("A New Contestant");
static const u8 sText_ContestantMap[] = _("Viridian Contest Hall");
static const u8 sText_Contestant[] = _("A lady in the lobby wants to see\na real {STR_VAR_1}.");
static const u8 sText_ContestantDone[] = _("She found a Snubbull of her own.\nThe Contests are going so-so.");

static const struct QuestStep sContestantSteps[] =
{
    { sText_Contestant, sText_ContestantMap, OBJ_EVENT_GFX_BEAUTY_HNS, QUEST_SPRITE_OBJECT },
    { sText_DeliveryReward, sText_ContestantMap, OBJ_EVENT_GFX_BEAUTY_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sContestantDone = { sText_ContestantDone, sText_ContestantMap, OBJ_EVENT_GFX_BEAUTY_HNS, QUEST_SPRITE_OBJECT };

static void BufferContestantText(void) { SideShow_BufferTarget(QUEST_CONTESTANT); }

static const u8 sText_RealClefairyName[] = _("A Real Clefairy");
static const u8 sText_RealClefairyMap[] = _("Vermilion Fan Club");
static const u8 sText_RealClefairy[] = _("Show the lonely Clefairy fan\na real {STR_VAR_1}.");
static const u8 sText_RealClefairyDone[] = _("He cried with joy. Now he is off\nto look for one himself.");

static const struct QuestStep sRealClefairySteps[] =
{
    { sText_RealClefairy, sText_RealClefairyMap, OBJ_EVENT_GFX_FAT_MAN_HNS, QUEST_SPRITE_OBJECT },
    { sText_DeliveryReward, sText_RealClefairyMap, OBJ_EVENT_GFX_FAT_MAN_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sRealClefairyDone = { sText_RealClefairyDone, sText_RealClefairyMap, OBJ_EVENT_GFX_SPECIES(CLEFAIRY), QUEST_SPRITE_OBJECT };

static void BufferRealClefairyText(void) { SideShow_BufferTarget(QUEST_REAL_CLEFAIRY); }

static const u8 sText_OriginalCopyName[] = _("Original Copy");
static const u8 sText_OriginalCopyMap[] = _("Copycat's House");
static const u8 sText_OriginalCopy[] = _("The Copycat wants to see\na real {STR_VAR_1}.");
static const u8 sText_OriginalCopyDone[] = _("She copied you, Ditto copied your\nPokémon. Nobody won.");

static const struct QuestStep sOriginalCopySteps[] =
{
    { sText_OriginalCopy, sText_OriginalCopyMap, OBJ_EVENT_GFX_TWIN_HNS, QUEST_SPRITE_OBJECT },
    { sText_DeliveryReward, sText_OriginalCopyMap, OBJ_EVENT_GFX_TWIN_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sOriginalCopyDone = { sText_OriginalCopyDone, sText_OriginalCopyMap, OBJ_EVENT_GFX_SPECIES(DITTO), QUEST_SPRITE_OBJECT };

static void BufferOriginalCopyText(void) { SideShow_BufferTarget(QUEST_ORIGINAL_COPY); }

static const u8 sText_PresentsName[] = _("The Delivery");
static const u8 sText_PresentsMap[] = _("Mahogany Town");
static const u8 sText_Presents[] = _("A boy is waiting for his presents.\nShow him a real {STR_VAR_1}.");
static const u8 sText_PresentsDone[] = _("Delibird came after all, and it had\na present for you, too.");

static const struct QuestStep sPresentsSteps[] =
{
    { sText_Presents, sText_PresentsMap, OBJ_EVENT_GFX_LITTLE_BOY_HNS, QUEST_SPRITE_OBJECT },
    { sText_NoRoomEgg, sText_PresentsMap, OBJ_EVENT_GFX_LITTLE_BOY_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sPresentsDone = { sText_PresentsDone, sText_PresentsMap, OBJ_EVENT_GFX_SPECIES(DELIBIRD), QUEST_SPRITE_OBJECT };

static void BufferPresentsText(void) { SideShow_BufferTarget(QUEST_PRESENTS); }

static const u8 sText_HelpWantedName[] = _("Help Wanted");
static const u8 sText_HelpWantedMap[] = _("Fuchsia City, Pokémon Center");
static const u8 sText_HelpWanted[] = _("The Center is closed. Give the\nnurse a {STR_VAR_1}.");
static const u8 sText_NoRoomLuckyEgg[] = _("A Lucky Egg is waiting. Make room\nin the Bag.");
static const u8 sText_HelpWantedDone[] = _("Chansey helps the nurse now. The\nCenter is open again.");

static const struct QuestStep sHelpWantedSteps[] =
{
    { sText_HelpWanted, sText_HelpWantedMap, OBJ_EVENT_GFX_NURSE_HNS, QUEST_SPRITE_OBJECT },
    { sText_NoRoomLuckyEgg, sText_HelpWantedMap, OBJ_EVENT_GFX_NURSE_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sHelpWantedDone = { sText_HelpWantedDone, sText_HelpWantedMap, OBJ_EVENT_GFX_NURSE_CHANSEY_HNS, QUEST_SPRITE_OBJECT };

static void BufferHelpWantedText(void) { SideShow_BufferTarget(QUEST_HELP_WANTED); }

static const u8 sText_TowerShadowName[] = _("Shadow on the Tower");
static const u8 sText_TowerShadowMap[] = _("Sprout Tower, top floor");
static const u8 sText_TowerShadow[] = _("Something laughs at the top of the\ntower. Climb it at night.");
static const u8 sText_TowerShadowDone[] = _("The laughter is gone. The monks\ncan pray in peace.");

static const struct QuestStep sTowerShadowSteps[] =
{
    { sText_TowerShadow, sText_TowerShadowMap, OBJ_EVENT_GFX_SAGE_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sTowerShadowDone = { sText_TowerShadowDone, sText_TowerShadowMap, OBJ_EVENT_GFX_SAGE_HNS, QUEST_SPRITE_OBJECT };

static const u8 sText_FlickeringName[] = _("Flickering Lights");
static const u8 sText_FlickeringMap[] = _("Power Plant");
static const u8 sText_Flickering[] = _("Something too fast to see disturbs\nthe power. Search the generators.");
static const u8 sText_FlickeringReport[] = _("Tell the engineer at the entrance\nwhat was behind it.");
static const u8 sText_FlickeringDone[] = _("The power is steady again, thanks\nto you.");

static const struct QuestStep sFlickeringSteps[] =
{
    { sText_Flickering, sText_FlickeringMap, OBJ_EVENT_GFX_ENGINEER_HNS, QUEST_SPRITE_OBJECT },
    { sText_FlickeringReport, sText_FlickeringMap, OBJ_EVENT_GFX_ENGINEER_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sFlickeringDone = { sText_FlickeringDone, sText_FlickeringMap, OBJ_EVENT_GFX_ENGINEER_HNS, QUEST_SPRITE_OBJECT };

static const u8 sText_FossilsName[] = _("Living Fossils");
static const u8 sText_FossilsMap[] = _("Pewter City, Museum");
static const u8 sText_Fossils[] = _("Show the scientist every fossil\nPokémon revived: {STR_VAR_1} to go.");
static const u8 sText_FossilsReward[] = _("An Ability Patch is waiting. Make\nroom in the Bag.");
static const u8 sText_FossilsDone[] = _("The scientist saw all five of them\nalive. A lifetime's dream.");
static const u8 sText_FossilsSeen[] = _("Seen");
static const u8 sText_FossilsShown[] = _("The scientist saw it alive.");
static const u8 sText_FossilsAlph[] = _("Ruins of Alph");
static const u8 sText_FossilsHintHelix[] = _("Helix Fossil, a Ruins puzzle");
static const u8 sText_FossilsHintDome[] = _("Dome Fossil, a Ruins puzzle");
static const u8 sText_FossilsHintAmber[] = _("Old Amber, a Ruins puzzle");
static const u8 sText_FossilsHintRoot[] = _("Root Fossil, at the Museum");
static const u8 sText_FossilsHintClaw[] = _("Claw Fossil, at the Museum");

static const struct QuestStep sFossilsSteps[] =
{
    { sText_Fossils, sText_FossilsMap, OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
    { sText_FossilsReward, sText_FossilsMap, OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sFossilsDone = { sText_FossilsDone, sText_FossilsMap, OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT };

// FOSSIL_* order.
static const struct QuestSubquestInfo sFossilsSubquests[QUEST_FOSSILS_SUBQUEST_COUNT] =
{
    { COMPOUND_STRING("Omanyte"), sText_FossilsShown, sText_FossilsAlph, SPECIES_OMANYTE, QUEST_SPRITE_MON, sText_FossilsSeen, sText_FossilsHintHelix },
    { COMPOUND_STRING("Kabuto"), sText_FossilsShown, sText_FossilsAlph, SPECIES_KABUTO, QUEST_SPRITE_MON, sText_FossilsSeen, sText_FossilsHintDome },
    { COMPOUND_STRING("Aerodactyl"), sText_FossilsShown, sText_FossilsAlph, SPECIES_AERODACTYL, QUEST_SPRITE_MON, sText_FossilsSeen, sText_FossilsHintAmber },
    { COMPOUND_STRING("Lileep"), sText_FossilsShown, sText_FossilsMap, SPECIES_LILEEP, QUEST_SPRITE_MON, sText_FossilsSeen, sText_FossilsHintRoot },
    { COMPOUND_STRING("Anorith"), sText_FossilsShown, sText_FossilsMap, SPECIES_ANORITH, QUEST_SPRITE_MON, sText_FossilsSeen, sText_FossilsHintClaw },
};

static void BufferFossilsText(void)
{
    ConvertIntToDecimalStringN(gStringVar1, Fossils_CountMissing(), STR_CONV_MODE_LEFT_ALIGN, 1);
}

static const u8 sText_RagingBullName[] = _("The Raging Bull");
static const u8 sText_RagingBullMap[] = _("Route 39, the farm");
static const u8 sText_RagingBull[] = _("A huge Tauros runs wild in the\npasture. The Miltank are scared.");
static const u8 sText_RagingBullReport[] = _("Tell the farmhand in the barn that\nthe Tauros is gone.");
static const u8 sText_RagingBullDone[] = _("The Miltank are back outside, and\ngive more milk than ever.");

static const struct QuestStep sRagingBullSteps[] =
{
    { sText_RagingBull, sText_RagingBullMap, OBJ_EVENT_GFX_HIKER_HNS, QUEST_SPRITE_OBJECT },
    { sText_RagingBullReport, sText_RagingBullMap, OBJ_EVENT_GFX_HIKER_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sRagingBullDone = { sText_RagingBullDone, sText_RagingBullMap, OBJ_EVENT_GFX_SPECIES(MILTANK), QUEST_SPRITE_OBJECT };

static const u8 sText_DeadlyBuzzName[] = _("The Deadly Buzz");
static const u8 sText_DeadlyBuzzMap[] = _("National Park");
static const u8 sText_DeadlyBuzz[] = _("A boy is running from a swarm of\nBeedrill. Beat all three in a row.");
static const u8 sText_DeadlyBuzzReward[] = _("A Poison Barb is waiting. Make\nroom in the Bag.");
static const u8 sText_DeadlyBuzzDone[] = _("The swarm is gone. He has already\nfound something else to hit.");

static const struct QuestStep sDeadlyBuzzSteps[] =
{
    { sText_DeadlyBuzz, sText_DeadlyBuzzMap, OBJ_EVENT_GFX_CAMPER_HNS, QUEST_SPRITE_OBJECT },
    { sText_DeadlyBuzzReward, sText_DeadlyBuzzMap, OBJ_EVENT_GFX_CAMPER_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sDeadlyBuzzDone = { sText_DeadlyBuzzDone, sText_DeadlyBuzzMap, OBJ_EVENT_GFX_CAMPER_HNS, QUEST_SPRITE_OBJECT };

static const u8 sText_FromZeroName[] = _("From Zero to 68");
static const u8 sText_FromZeroMap[] = _("Indigo Plateau");
static const u8 sText_FromZero[] = _("Show a Pokémon met at Lv. 10 or\nlower, now at Lv. 68 or higher.");
static const u8 sText_FromZeroReward[] = _("A Gold Bottle Cap is waiting. Make\nroom in the Bag.");
static const u8 sText_FromZeroDone[] = _("The veteran saw what a Pokémon\nraised with care can become.");

static const struct QuestStep sFromZeroSteps[] =
{
    { sText_FromZero, sText_FromZeroMap, OBJ_EVENT_GFX_GENTLEMAN_HNS, QUEST_SPRITE_OBJECT },
    { sText_FromZeroReward, sText_FromZeroMap, OBJ_EVENT_GFX_GENTLEMAN_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sFromZeroDone = { sText_FromZeroDone, sText_FromZeroMap, OBJ_EVENT_GFX_GENTLEMAN_HNS, QUEST_SPRITE_OBJECT };

static const u8 sText_ShiningMemoryName[] = _("A Shining Memory");
static const u8 sText_ShiningMemoryMap[] = _("National Park");
static const u8 sText_ShiningMemory[] = _("Show the photographer a shiny you\ncaught. No Gyarados: he has one.");
static const u8 sText_ShiningMemoryDone[] = _("The photo of a lifetime hangs over\nhis desk.");

static const struct QuestStep sShiningMemorySteps[] =
{
    { sText_ShiningMemory, sText_ShiningMemoryMap, OBJ_EVENT_GFX_SUPER_NERD_HNS, QUEST_SPRITE_OBJECT },
    { sText_DeliveryReward, sText_ShiningMemoryMap, OBJ_EVENT_GFX_SUPER_NERD_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sShiningMemoryDone = { sText_ShiningMemoryDone, sText_ShiningMemoryMap, OBJ_EVENT_GFX_SUPER_NERD_HNS, QUEST_SPRITE_OBJECT };

static const u8 sText_MagikarpName[] = _("Stubborn Magikarp");
static const u8 sText_MagikarpMap[] = _("Lake of Rage");
static const u8 sText_Magikarp[] = _("Show a {STR_VAR_1} at Lv. 50\nor higher to the fisherman.");
static const u8 sText_MagikarpDone[] = _("He believes in Magikarp more than\never. The others stopped laughing.");

static const struct QuestStep sMagikarpSteps[] =
{
    { sText_Magikarp, sText_MagikarpMap, OBJ_EVENT_GFX_FISHERMAN_HNS, QUEST_SPRITE_OBJECT },
    { sText_DeliveryReward, sText_MagikarpMap, OBJ_EVENT_GFX_FISHERMAN_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sMagikarpDone = { sText_MagikarpDone, sText_MagikarpMap, OBJ_EVENT_GFX_FISHERMAN_HNS, QUEST_SPRITE_OBJECT };

static void BufferMagikarpText(void) { SideShow_BufferTarget(QUEST_MAGIKARP); }

static const u8 sText_GuidingLightName[] = _("A Mighty Flash");
static const u8 sText_GuidingLightMap[] = _("Olivine Lighthouse");
static const u8 sText_GuidingLight[] = _("The sailor wants to see your own\n{STR_VAR_1}, met below Lv. 30.");
static const u8 sText_GuidingLightDone[] = _("Amphy has somebody to count on.\nThe sea of Olivine is never dark.");

static const struct QuestStep sGuidingLightSteps[] =
{
    { sText_GuidingLight, sText_GuidingLightMap, OBJ_EVENT_GFX_SAILOR_HNS, QUEST_SPRITE_OBJECT },
    { sText_DeliveryReward, sText_GuidingLightMap, OBJ_EVENT_GFX_SAILOR_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sGuidingLightDone = { sText_GuidingLightDone, sText_GuidingLightMap, OBJ_EVENT_GFX_SAILOR_HNS, QUEST_SPRITE_OBJECT };

static void BufferGuidingLightText(void) { SideShow_BufferTarget(QUEST_GUIDING_LIGHT); }

static const u8 sText_ContestStarName[] = _("Contest Star");
static const u8 sText_ContestStarMap[] = _("Viridian Contest Hall");
static const u8 sText_ContestStar[] = _("Show the judge a Pokémon with a\nribbon won in a Contest.");
static const u8 sText_ContestStarDone[] = _("The judge wrote down the name of a\nnew star.");

static const struct QuestStep sContestStarSteps[] =
{
    { sText_ContestStar, sText_ContestStarMap, OBJ_EVENT_GFX_WOMAN_3_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sContestStarDone = { sText_ContestStarDone, sText_ContestStarMap, OBJ_EVENT_GFX_WOMAN_3_HNS, QUEST_SPRITE_OBJECT };

static const u8 sText_FogShadowName[] = _("A Shadow in the Fog");
static const u8 sText_FogShadow[] = _("On the right night, look for what sings\nat sea with Bill's grandpa.");
static const u8 sText_FogShadowDone[] = _("Dragonite no longer wanders the sea\nlooking for its Trainer.");

static const struct QuestStep sFogShadowSteps[] =
{
    { sText_FogShadow, sText_PlaceRoute25, OBJ_EVENT_GFX_OLD_MAN_HNS, QUEST_SPRITE_OBJECT },
};

static const struct QuestStep sFogShadowDone = { sText_FogShadowDone, sText_PlaceRoute25, SPECIES_DRAGONITE, QUEST_SPRITE_MON };

// ---- docs/plans/side-quests-3.md ----

static const u8 sText_GarbageName[] = _("Garbage Disposal");
static const u8 sText_Garbage[] = _("Someone dumps garbage in the pond at\nnight. Wait there with the old man.");
static const u8 sText_GarbageDone[] = _("Nobody throws garbage in the pond\nanymore.");

static const struct QuestStep sGarbageSteps[] =
{
    { sText_Garbage, sText_Celadon, OBJ_EVENT_GFX_OLD_MAN_2_HNS, QUEST_SPRITE_OBJECT },
    { NULL, sText_Celadon, ITEM_BLACK_SLUDGE, QUEST_SPRITE_ITEM },
};

static const struct QuestStep sGarbageDone = { sText_GarbageDone, sText_Celadon, SPECIES_GRIMER, QUEST_SPRITE_MON };

static const u8 sText_BurglarsName[] = _("The Cat Burglars");
static const u8 sText_BurglarsWitnesses[] = _("Ask the people who were robbed what\nthey saw or heard.");
static const u8 sText_BurglarsChase[] = _("The thieves ran south, toward Saffron\nCity. Go after them!");
static const u8 sText_BurglarsLoot[] = _("The thieves got away without the\nloot. Pick it up!");
static const u8 sText_BurglarsReward[] = _("Take everything back to the man who\nasked for your help.");
static const u8 sText_BurglarsDone[] = _("The stolen things are home again, and\nso is the Meowth.");
static const u8 sText_PlaceRoute5[] = _("Route 5");
static const u8 sText_PlaceUnderground[] = _("Underground Path");
static const u8 sText_BurglarsHeard[] = _("Heard");

static const struct QuestStep sBurglarsSteps[] =
{
    [BURGLARS_BOOK_WITNESSES] = { sText_BurglarsWitnesses, sText_Cerulean, OBJ_EVENT_GFX_BALDING_MAN_HNS, QUEST_SPRITE_OBJECT },
    [BURGLARS_BOOK_CHASE]     = { sText_BurglarsChase, sText_PlaceRoute5, SPECIES_MEOWTH, QUEST_SPRITE_MON },
    [BURGLARS_BOOK_LOOT]      = { sText_BurglarsLoot, sText_PlaceUnderground, OBJ_EVENT_GFX_BURGLAR_HNS, QUEST_SPRITE_OBJECT },
    [BURGLARS_BOOK_REWARD]    = { sText_BurglarsReward, sText_Cerulean, ITEM_BIG_NUGGET, QUEST_SPRITE_ITEM },
};

static const struct QuestStep sBurglarsDone = { sText_BurglarsDone, sText_Cerulean, SPECIES_MEOWTH, QUEST_SPRITE_MON };

// BURGLARS_WITNESS_* order.
static const struct QuestSubquestInfo sBurglarsSubquests[QUEST_BURGLARS_SUBQUEST_COUNT] =
{
    { COMPOUND_STRING("The robbed woman"), COMPOUND_STRING("Only things that shine are gone."), sText_Cerulean, OBJ_EVENT_GFX_WOMAN_3_HNS, QUEST_SPRITE_OBJECT, sText_BurglarsHeard, COMPOUND_STRING("At home, with the man") },
    { COMPOUND_STRING("The old lady"), COMPOUND_STRING("Light footsteps on the roof."), sText_Cerulean, OBJ_EVENT_GFX_OLD_WOMAN_HNS, QUEST_SPRITE_OBJECT, sText_BurglarsHeard, COMPOUND_STRING("She has a Kangaskhan") },
    { COMPOUND_STRING("The Hiker"), COMPOUND_STRING("The thieves ran south."), sText_Cerulean, OBJ_EVENT_GFX_HIKER_HNS, QUEST_SPRITE_OBJECT, sText_BurglarsHeard, COMPOUND_STRING("He likes Kanto's Badges") },
};

static const u8 sText_MarowakName[] = _("Mourning Marowak");
static const u8 sText_MarowakBox[] = _("Marowak won't eat, and always looks\ntoward the Radio Tower.");
static const u8 sText_MarowakFuji[] = _("A bone and a photo of a Marowak. Who\nknows about them? Mr. Fuji, maybe.");
static const u8 sText_MarowakShow[] = _("The bone was its mother's. Show it to\nMarowak.");
static const u8 sText_MarowakReward[] = _("Marowak has something for you.");
static const u8 sText_MarowakDone[] = _("Marowak has found its voice again.");
static const u8 sText_PlaceFujiHouse[] = _("Lavender Town, Mr. Fuji's");
static const u8 sText_PlaceLavenderRadio[] = _("Lavender Radio Tower");
static const u8 sText_PlaceSoulHouse[] = _("Lavender Town, Soul House");

static const struct QuestStep sMarowakSteps[] =
{
    [MAROWAK_BOOK_BOX]    = { sText_MarowakBox, sText_PlaceLavenderRadio, SPECIES_MAROWAK, QUEST_SPRITE_MON },
    [MAROWAK_BOOK_FUJI]   = { sText_MarowakFuji, sText_PlaceSoulHouse, ITEM_GREEN_BOX, QUEST_SPRITE_ITEM },
    [MAROWAK_BOOK_SHOW]   = { sText_MarowakShow, sText_PlaceFujiHouse, SPECIES_MAROWAK, QUEST_SPRITE_MON },
    [MAROWAK_BOOK_REWARD] = { sText_MarowakReward, sText_PlaceFujiHouse, ITEM_THICK_CLUB, QUEST_SPRITE_ITEM },
};

static const struct QuestStep sMarowakDone = { sText_MarowakDone, sText_PlaceFujiHouse, SPECIES_MAROWAK, QUEST_SPRITE_MON };

static void GetMarowakProgress(struct QuestProgress *progress)
{
    switch (Marowak_GetStage())
    {
    case MAROWAK_STAGE_FUJI:
        progress->step = MAROWAK_BOOK_FUJI;
        break;
    case MAROWAK_STAGE_SHOW:
        progress->step = MAROWAK_BOOK_SHOW;
        break;
    }
}

static const u8 sText_HotTracksName[] = _("Hot Tracks");
static const u8 sText_HotTracksClimb[] = _("The Fire-type Pokémon climb to the\ncrater. Follow the path that leads up.");
static const u8 sText_HotTracksEgg[] = _("They have gathered at the top, all\naround something.");
static const u8 sText_HotTracksReward[] = _("The egg has hatched! Tell the Trainer\nat the Pokémon Center.");
static const u8 sText_HotTracksDone[] = _("The Slugma were keeping an egg warm.");
static const u8 sText_PlaceVolcano[] = _("Cinnabar Island, volcano");
static const u8 sText_PlaceCinnabarCenter[] = _("Cinnabar Pokémon Center");

static const struct QuestStep sHotTracksSteps[] =
{
    [HOT_TRACKS_BOOK_CLIMB]  = { sText_HotTracksClimb, sText_PlaceVolcano, SPECIES_SLUGMA, QUEST_SPRITE_MON },
    [HOT_TRACKS_BOOK_EGG]    = { sText_HotTracksEgg, sText_PlaceVolcano, SPECIES_MAGMAR, QUEST_SPRITE_MON },
    [HOT_TRACKS_BOOK_REWARD] = { sText_HotTracksReward, sText_PlaceCinnabarCenter, ITEM_HEAT_ROCK, QUEST_SPRITE_ITEM },
};

static const struct QuestStep sHotTracksDone = { sText_HotTracksDone, sText_PlaceCinnabarCenter, SPECIES_SLUGMA, QUEST_SPRITE_MON };

static void GetHotTracksProgress(struct QuestProgress *progress)
{
    if (HotTracks_GetStage() == HOT_TRACKS_STAGE_EGG)
        progress->step = HOT_TRACKS_BOOK_EGG;
}

static const u8 sText_BlueTeaName[] = _("Blue Tea");
static const u8 sText_BlueTeaFind[] = _("Daisy's tea is for her brother Blue. He\nis seldom at his Gym in Viridian City.");
static const u8 sText_BlueTeaReward[] = _("Tell Daisy what her brother said.");
static const u8 sText_BlueTeaDone[] = _("Daisy grooms a Pokémon whenever you\nlike.");
static const u8 sText_PlaceDaisyHouse[] = _("Pallet Town, Blue's house");
static const u8 sText_PlaceWhereBlue[] = _("Somewhere in Kanto");

static const struct QuestStep sBlueTeaSteps[] =
{
    { sText_BlueTeaFind, sText_PlaceWhereBlue, ITEM_TEA, QUEST_SPRITE_ITEM },
    { sText_BlueTeaReward, sText_PlaceDaisyHouse, ITEM_TEA, QUEST_SPRITE_ITEM },
};

static const struct QuestStep sBlueTeaDone = { sText_BlueTeaDone, sText_PlaceDaisyHouse, ITEM_TEA, QUEST_SPRITE_ITEM };

static void GetBurglarsProgress(struct QuestProgress *progress)
{
    switch (CatBurglars_GetStage())
    {
    case BURGLARS_STAGE_CHASE:
    case BURGLARS_STAGE_BOSS:
        progress->step = BURGLARS_BOOK_CHASE;
        break;
    case BURGLARS_STAGE_LOOT:
        progress->step = BURGLARS_BOOK_LOOT;
        break;
    default:
        progress->step = BURGLARS_BOOK_WITNESSES;
        break;
    }
}

#if QUEST_BOOK_TEST_QUESTS
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/species.h"
#include "constants/vars.h"

static const u8 sText_TestStepsName[] = _("Test: Scientists");
static const u8 sText_TestStepsDesc0[] = _("Nothing to do yet.\nThis is step 0.");
static const u8 sText_TestStepsDesc1[] = _("Find the first scientist.\nHe is an object sprite.");
static const u8 sText_TestStepsDesc2[] = _("Bring a Poké Ball.\nThis step shows an item.");
static const u8 sText_TestStepsDesc3[] = _("Look for the Ralts.\nThis step shows a Pokémon.");
static const u8 sText_TestStepsDesc4[] = _("Last step before the end\nof the test quest.");
static const u8 sText_TestStepsDone[] = _("All done. The quest book\nshows this once completed.");
static const u8 sText_TestMapNewBark[] = _("New Bark Town");
static const u8 sText_TestMapRoute29[] = _("Route 29");

static const struct QuestStep sTestStepsSteps[] =
{
    [0] = { sText_TestStepsDesc0, sText_TestMapNewBark, OBJ_EVENT_GFX_PROF_OAK, QUEST_SPRITE_OBJECT },
    [1] = { sText_TestStepsDesc1, sText_TestMapNewBark, OBJ_EVENT_GFX_BILL, QUEST_SPRITE_OBJECT },
    [2] = { sText_TestStepsDesc2, sText_TestMapRoute29, ITEM_POKE_BALL, QUEST_SPRITE_ITEM },
    [3] = { sText_TestStepsDesc3, sText_TestMapRoute29, SPECIES_RALTS, QUEST_SPRITE_MON },
    [4] = { sText_TestStepsDesc4, NULL, OBJ_EVENT_GFX_RED, QUEST_SPRITE_OBJECT },
    [5] = { sText_TestStepsDesc4, NULL, OBJ_EVENT_GFX_RED, QUEST_SPRITE_OBJECT },
};

static const u8 sText_TestBadgesName[] = _("Test: Badges");
static const u8 sText_TestBadgesDesc[] = _("Collect the badges.\nPress {A_BUTTON} for the list.");
static const u8 sText_TestBadgesDone[] = _("Every badge found.");
static const u8 sText_TestBadgesMap[] = _("Johto");
static const u8 sText_TestFound[] = _("Won");
static const struct QuestStep sTestStepsDone = { sText_TestStepsDone, NULL, OBJ_EVENT_GFX_RED, QUEST_SPRITE_OBJECT };
static const struct QuestStep sTestBadgesDone = { sText_TestBadgesDone, sText_TestBadgesMap, OBJ_EVENT_GFX_LITTLE_GIRL, QUEST_SPRITE_OBJECT };

static const u8 sText_TestBadgeName0[] = _("Zephyr Badge");
static const u8 sText_TestBadgeName1[] = _("Hive Badge");
static const u8 sText_TestBadgeName2[] = _("Plain Badge");
static const u8 sText_TestBadgeName3[] = _("Fog Badge");
static const u8 sText_TestBadgeName4[] = _("Storm Badge");
static const u8 sText_TestBadgeName5[] = _("Mineral Badge");
static const u8 sText_TestBadgeName6[] = _("Glacier Badge");
static const u8 sText_TestBadgeName7[] = _("Rising Badge");
static const u8 sText_TestBadgeDesc[] = _("Beaten and won.\nNo more to say.");

static const struct QuestStep sTestBadgesSteps[] =
{
    { sText_TestBadgesDesc, sText_TestBadgesMap, OBJ_EVENT_GFX_LITTLE_GIRL, QUEST_SPRITE_OBJECT },
};

#define TEST_BADGE(n) { sText_TestBadgeName##n, sText_TestBadgeDesc, sText_TestBadgesMap, ITEM_POKE_BALL, QUEST_SPRITE_ITEM, sText_TestFound }
static const struct QuestSubquestInfo sTestBadgesSubquests[] =
{
    TEST_BADGE(0), TEST_BADGE(1), TEST_BADGE(2), TEST_BADGE(3),
    TEST_BADGE(4), TEST_BADGE(5), TEST_BADGE(6), TEST_BADGE(7),
};

static u32 CountTestBadges(void)
{
    u32 i, count = 0;

    for (i = 0; i < 8; i++)
    {
        if (FlagGet(FLAG_BADGE01_GET + i))
            count++;
    }
    return count;
}

static void GetTestBadgesProgress(struct QuestProgress *progress)
{
    u32 count = CountTestBadges();

    progress->step = 0;
    progress->state = count == 0 ? QUEST_STATE_UNLOCKED : count < 8 ? QUEST_STATE_ACTIVE : QUEST_STATE_COMPLETED;
}

static bool32 IsTestBadgeDone(u32 subquest)
{
    return FlagGet(FLAG_BADGE01_GET + subquest);
}
#endif // QUEST_BOOK_TEST_QUESTS

// ---- Legends & Mysteries ----
//
// Every legendary and mythical Pokémon the player can meet and catch, in National
// Pokédex order. No NPC, open from the start. A line is "??????" until it is done; the
// place is the only clue, and shows from the tier of its region on (sLegendTiers): Johto
// for a Champion, Kanto with the 16 Badges, everywhere else after Red. The places come
// from the map scripts that start each battle (seteventmon, setwildbossbattle for Arceus)
// and from src/roamer.c. A line is done once the species is caught in the Pokédex.

static const u8 sText_LegendsName[] = _("Legends & Mysteries");
static const u8 sText_LegendsActive[] = _("Legendary Pokémon caught: {STR_VAR_1}/29.\nA Champion would hear about Johto's.");
static const u8 sText_LegendsJohto[] = _("Legendary Pokémon caught: {STR_VAR_1}/29.\nThe list says where Johto's are.");
static const u8 sText_LegendsKanto[] = _("Legendary Pokémon caught: {STR_VAR_1}/29.\nIt says where Johto's and Kanto's are.");
static const u8 sText_LegendsAll[] = _("Legendary Pokémon caught: {STR_VAR_1}/29.\nThe list says where the others are.");
static const u8 sText_LegendsRandom[] = _("Legendary Pokémon caught: {STR_VAR_1}/29.\nThe others could be anywhere.");
static const u8 sText_LegendsDone[] = _("Every legend has been caught, and\nevery mystery solved.");
static const u8 sText_LegendsHint[] = _("{STR_VAR_3}");
static const u8 sText_LegendsHintLeague[] = _("Nobody will say where it is, not\nbefore you are the Champion.");
// The same line for every place still hidden: it must not say which region it is in.
static const u8 sText_LegendsHintBadges[] = _("Nobody will say where it is yet.\nWin all sixteen Badges, then ask.");
static const u8 sText_LegendsHintRed[] = _("Few know where it is. Beat Red, and\nyou will hear.");
static const u8 sText_LegendsHintRandom[] = _("It could be anywhere.");
static const u8 sText_LegendsCaught[] = _("Caught, and registered in the\nPokédex.");
static const u8 sText_LegendsTag[] = _("Caught");

static const u8 sText_LegendsCeruleanCave[] = _("Cerulean Cave");
static const u8 sText_LegendsFaraway[] = _("Faraway Island");
static const u8 sText_LegendsRoamJohto[] = _("Roaming Johto");
static const u8 sText_LegendsRoamKanto[] = _("Roaming Kanto");
static const u8 sText_LegendsSinjoh[] = _("Sinjoh Ruins");
static const u8 sText_LegendsSouthern[] = _("Southern Island");
static const u8 sText_LegendsLatiEither[] = _("Kanto or Southern Island");
static const u8 sText_LegendsRoute19[] = _("Route 19");
static const u8 sText_LegendsEmbedded[] = _("Embedded Tower");
static const u8 sText_LegendsMtMoon[] = _("Mt. Moon");
static const u8 sText_LegendsBirth[] = _("Birth Island");
static const u8 sText_LegendsMelemele[] = _("Melemele Isle");
static const u8 sText_LegendsAkala[] = _("Akala Isle");
static const u8 sText_LegendsUlaula[] = _("Ula'ula Isle");
static const u8 sText_LegendsPoni[] = _("Poni Isle");

#define LEGEND_SUB(species, place) { gSpeciesInfo[SPECIES_##species].speciesName, sText_LegendsCaught, place, SPECIES_##species, QUEST_SPRITE_MON, sText_LegendsTag, sText_LegendsHint }
static const struct QuestSubquestInfo sLegendsSubquests[] =
{
    LEGEND_SUB(ARTICUNO, sText_Seafoam),
    LEGEND_SUB(ZAPDOS, sText_PlaceRoute10),
    LEGEND_SUB(MOLTRES, sText_PlaceMtSilver),
    LEGEND_SUB(MEWTWO, sText_LegendsCeruleanCave),
    LEGEND_SUB(MEW, sText_LegendsFaraway),
    LEGEND_SUB(RAIKOU, sText_LegendsRoamJohto),
    LEGEND_SUB(ENTEI, sText_LegendsRoamJohto),
    LEGEND_SUB(SUICUNE, sText_PlaceRoute25),
    LEGEND_SUB(LUGIA, sText_PlaceWhirlIslands),
    LEGEND_SUB(HO_OH, sText_PlaceTinTower),
    LEGEND_SUB(CELEBI, sText_PlaceIlex),
    LEGEND_SUB(REGIROCK, sText_LegendsSinjoh),
    LEGEND_SUB(REGICE, sText_LegendsSinjoh),
    LEGEND_SUB(REGISTEEL, sText_LegendsSinjoh),
    LEGEND_SUB(LATIAS, NULL), // GetLegendPlace
    LEGEND_SUB(LATIOS, NULL), // GetLegendPlace
    LEGEND_SUB(KYOGRE, sText_LegendsRoute19),
    LEGEND_SUB(GROUDON, sText_Seafoam),
    LEGEND_SUB(RAYQUAZA, sText_LegendsEmbedded),
    LEGEND_SUB(JIRACHI, sText_LegendsMtMoon),
    LEGEND_SUB(DEOXYS, sText_LegendsBirth),
    LEGEND_SUB(REGIGIGAS, sText_LegendsSinjoh),
    LEGEND_SUB(ARCEUS, sText_LegendsSinjoh),
    LEGEND_SUB(TAPU_KOKO, sText_LegendsMelemele),
    LEGEND_SUB(TAPU_LELE, sText_LegendsAkala),
    LEGEND_SUB(TAPU_BULU, sText_LegendsUlaula),
    LEGEND_SUB(TAPU_FINI, sText_LegendsPoni),
    LEGEND_SUB(REGIELEKI, sText_LegendsSinjoh),
    LEGEND_SUB(REGIDRAGO, sText_LegendsSinjoh),
};

STATIC_ASSERT(NELEMS(sLegendsSubquests) == 29, LegendsCountMatchesTexts); // written in sText_Legends*

// When each place shows, in the same order: by the region of its map. Mt. Silver counts
// as Kanto (as in the DexNav census), the Embedded Tower is on Route 47. The Sinjoh
// Ruins, Alola and the event islands are in neither.
static const u8 sLegendTiers[] =
{
    STORY_TIER_KANTO_BADGES, // Articuno
    STORY_TIER_KANTO_BADGES, // Zapdos
    STORY_TIER_KANTO_BADGES, // Moltres
    STORY_TIER_KANTO_BADGES, // Mewtwo
    STORY_TIER_RED,          // Mew
    STORY_TIER_CHAMPION,     // Raikou
    STORY_TIER_CHAMPION,     // Entei
    STORY_TIER_KANTO_BADGES, // Suicune
    STORY_TIER_CHAMPION,     // Lugia
    STORY_TIER_CHAMPION,     // Ho-Oh
    STORY_TIER_CHAMPION,     // Celebi
    STORY_TIER_RED,          // Regirock
    STORY_TIER_RED,          // Regice
    STORY_TIER_RED,          // Registeel
    STORY_TIER_RED,          // Latias: the one that roams Kanto earlier, GetLegendPlace
    STORY_TIER_RED,          // Latios: as Latias
    STORY_TIER_KANTO_BADGES, // Kyogre
    STORY_TIER_KANTO_BADGES, // Groudon
    STORY_TIER_CHAMPION,     // Rayquaza
    STORY_TIER_KANTO_BADGES, // Jirachi
    STORY_TIER_RED,          // Deoxys
    STORY_TIER_RED,          // Regigigas
    STORY_TIER_RED,          // Arceus
    STORY_TIER_RED,          // Tapu Koko
    STORY_TIER_RED,          // Tapu Lele
    STORY_TIER_RED,          // Tapu Bulu
    STORY_TIER_RED,          // Tapu Fini
    STORY_TIER_RED,          // Regieleki
    STORY_TIER_RED,          // Regidrago
};

STATIC_ASSERT(NELEMS(sLegendTiers) == NELEMS(sLegendsSubquests), LegendTiersMatchSubquests);

enum { LEGENDS_STEP_START, LEGENDS_STEP_JOHTO, LEGENDS_STEP_KANTO, LEGENDS_STEP_ALL, LEGENDS_STEP_RANDOM, LEGENDS_STEP_COUNT };

static const struct QuestStep sLegendsSteps[LEGENDS_STEP_COUNT] =
{
    [LEGENDS_STEP_START]    = { sText_LegendsActive,   NULL, SPECIES_MEW, QUEST_SPRITE_MON },
    [LEGENDS_STEP_JOHTO]    = { sText_LegendsJohto,    NULL, SPECIES_MEW, QUEST_SPRITE_MON },
    [LEGENDS_STEP_KANTO]    = { sText_LegendsKanto,    NULL, SPECIES_MEW, QUEST_SPRITE_MON },
    [LEGENDS_STEP_ALL]      = { sText_LegendsAll,      NULL, SPECIES_MEW, QUEST_SPRITE_MON },
    [LEGENDS_STEP_RANDOM]   = { sText_LegendsRandom,   NULL, SPECIES_MEW, QUEST_SPRITE_MON },
};
static const struct QuestStep sLegendsDoneStep = { sText_LegendsDone, NULL, SPECIES_MEW, QUEST_SPRITE_MON };

// With the fixed encounters randomized, what waits in each place is drawn anew at every
// battle: only the roamers and Arceus (a boss battle) are still themselves.
static bool32 AreLegendPlacesRandom(void)
{
#if RANDOMIZER_AVAILABLE
    return RandomizerFeatureEnabled(RANDOMIZE_FIXED_MON);
#else
    return FALSE;
#endif
}

static bool32 IsLegendCaught(u32 subquest)
{
    return GetSetPokedexFlag(SpeciesToNationalPokedexNum(sLegendsSubquests[subquest].sprite), FLAG_GET_CAUGHT);
}

static u32 CountLegendsCaught(void)
{
    u32 i, count = 0;

    for (i = 0; i < NELEMS(sLegendsSubquests); i++)
        count += IsLegendCaught(i);
    return count;
}

// Steven asks in Vermilion which of the two was seen on TV (0 is Latias): that one
// roams Kanto, the other waits on Southern Island.
static bool32 IsLatiRoaming(u32 species)
{
    return FlagGet(FLAG_LATIOS_OR_LATIAS_ROAMING)
        && (VarGet(VAR_ROAMER_POKEMON_HNS) == 0) == (species == SPECIES_LATIAS);
}

static const u8 *GetLegendPlace(u32 subquest)
{
    u32 species = sLegendsSubquests[subquest].sprite;
    bool32 random = AreLegendPlacesRandom();
    enum StoryTier tier = GetStoryTier();

    if ((species == SPECIES_LATIAS || species == SPECIES_LATIOS)
     && tier >= STORY_TIER_KANTO_BADGES && IsLatiRoaming(species))
        return sText_LegendsRoamKanto;
    if (tier < sLegendTiers[subquest])
        return NULL;

    switch (species)
    {
    case SPECIES_LATIAS:
    case SPECIES_LATIOS:
        if (random)
            return NULL;
        return FlagGet(FLAG_LATIOS_OR_LATIAS_ROAMING) ? sText_LegendsSouthern : sText_LegendsLatiEither;
    case SPECIES_RAIKOU:
    case SPECIES_ENTEI:
    case SPECIES_ARCEUS:
        break;
    default:
        if (random)
            return NULL;
        break;
    }
    return sLegendsSubquests[subquest].map;
}

static void GetLegendsProgress(struct QuestProgress *progress)
{
    progress->state = CountLegendsCaught() == NELEMS(sLegendsSubquests) ? QUEST_STATE_COMPLETED : QUEST_STATE_ACTIVE;
    progress->step = LEGENDS_STEP_START + GetStoryTier();
    if (progress->step != LEGENDS_STEP_START && AreLegendPlacesRandom())
        progress->step = LEGENDS_STEP_RANDOM;
}

STATIC_ASSERT(LEGENDS_STEP_START + STORY_TIER_RED == LEGENDS_STEP_ALL, LegendsStepsFollowTheTiers);

static const u8 *GetLegendsHint(void)
{
    static const u8 *const sHints[] =
    {
        [STORY_TIER_NONE]         = sText_LegendsHintLeague,
        [STORY_TIER_CHAMPION]     = sText_LegendsHintBadges,
        [STORY_TIER_KANTO_BADGES] = sText_LegendsHintRed,
        [STORY_TIER_RED]          = sText_LegendsHintRandom, // every place shows but those drawn at random
    };
    enum StoryTier tier = GetStoryTier();

    return tier != STORY_TIER_NONE && AreLegendPlacesRandom() ? sText_LegendsHintRandom : sHints[tier];
}

static void BufferLegendsText(void)
{
    ConvertIntToDecimalStringN(gStringVar1, CountLegendsCaught(), STR_CONV_MODE_LEFT_ALIGN, 2);
    StringCopy(gStringVar3, GetLegendsHint());
}

// ---- Side stories ----
//
// Stories Heart & Soul already tells, with no "!" over anyone: each one opens at the
// first talk (questadded in the map scripts) and follows the vars and flags its own
// scripts write, so an old save finds it at the right step.

static const u8 sText_StoryAlolaIsles[] = _("Alola Isles");
static const u8 sText_StorySafari[] = _("Fuchsia Safari Zone");
static const u8 sText_StoryViridianForest[] = _("Viridian Forest");
static const u8 sText_StoryRoute13[] = _("Route 13");
static const u8 sText_StoryRoute49[] = _("Route 49");
static const u8 sText_StoryNewSinjoh[] = _("New Sinjoh");
static const u8 sText_StorySnowswept[] = _("Snowswept Cavern");
static const u8 sText_StorySinjohRegion[] = _("Sinjoh");

// Forest Creatures: the GS Ball (VAR_AZALEA_TOWN_STATE 8-10), Celebi, then the Pichu
// (VAR_VIRIDIAN_FOREST_PICHU: 1-3 it runs from place to place, 4 it is cornered).
static const u8 sText_ForestName[] = _("Forest Creatures");
static const u8 sText_ForestSound[] = _("The GS Ball shook, and something was\nheard. Go outside with Kurt.");
static const u8 sText_ForestShrine[] = _("Ilex Forest is restless. Take the GS\nBall to the shrine.");
static const u8 sText_ForestKurtAgain[] = _("Celebi got away. Let Kurt look at the\nGS Ball again.");
static const u8 sText_ForestNoBall[] = _("No GS Ball in the Bag. One more turns\nup when you win at the League again.");
static const u8 sText_ForestOtherBall[] = _("No GS Ball in the Bag. Another one is\nunderground, where the first was.");
static const u8 sText_ForestCelebi[] = _("Celebi feels another forest. Walk in\nwith it first, following, at full HP.");
static const u8 sText_ForestNoCelebi[] = _("It was not Celebi. Only a real one can\nlead you on, wherever it is.");
static const u8 sText_ForestFollow[] = _("A Pichu with a spiky ear runs away as\nyou come close. Keep after it.");
static const u8 sText_ForestCatch[] = _("The Pichu with the spiky ear has\nnowhere left to run. Catch it.");
static const u8 sText_ForestGone[] = _("The Pichu got away. It comes back when\nyou win at the League again.");
static const u8 sText_ForestDone[] = _("Celebi's friend from Viridian Forest\nis with you."); // another species, if randomized

enum { FOREST_STEP_SOUND, FOREST_STEP_SHRINE, FOREST_STEP_KURT_AGAIN, FOREST_STEP_NO_BALL, FOREST_STEP_OTHER_BALL, FOREST_STEP_CELEBI, FOREST_STEP_NO_CELEBI, FOREST_STEP_FOLLOW, FOREST_STEP_CATCH, FOREST_STEP_GONE, FOREST_STEP_COUNT };

static const struct QuestStep sForestSteps[FOREST_STEP_COUNT] =
{
    [FOREST_STEP_SOUND]      = { sText_ForestSound,     sText_Azalea,    OBJ_EVENT_GFX_KURT_HNS, QUEST_SPRITE_OBJECT },
    [FOREST_STEP_SHRINE]     = { sText_ForestShrine,    sText_PlaceIlex, ITEM_GS_BALL, QUEST_SPRITE_ITEM },
    [FOREST_STEP_KURT_AGAIN] = { sText_ForestKurtAgain, sText_Azalea,    ITEM_GS_BALL, QUEST_SPRITE_ITEM },
    [FOREST_STEP_NO_BALL]    = { sText_ForestNoBall,    sText_RuinsOfAlph, ITEM_GS_BALL, QUEST_SPRITE_ITEM },
    [FOREST_STEP_OTHER_BALL] = { sText_ForestOtherBall, sText_RuinsOfAlph, ITEM_GS_BALL, QUEST_SPRITE_ITEM },
    [FOREST_STEP_CELEBI]     = { sText_ForestCelebi,    sText_StoryViridianForest, SPECIES_CELEBI, QUEST_SPRITE_MON },
    [FOREST_STEP_NO_CELEBI]  = { sText_ForestNoCelebi,  sText_TcloneMap, ITEM_GS_BALL, QUEST_SPRITE_ITEM },
    [FOREST_STEP_FOLLOW]     = { sText_ForestFollow,    sText_StoryViridianForest, SPECIES_PICHU_SPIKY_EARED, QUEST_SPRITE_MON },
    [FOREST_STEP_CATCH]      = { sText_ForestCatch,     sText_StoryViridianForest, SPECIES_PICHU_SPIKY_EARED, QUEST_SPRITE_MON },
    [FOREST_STEP_GONE]       = { sText_ForestGone,      sText_StoryViridianForest, SPECIES_PICHU_SPIKY_EARED, QUEST_SPRITE_MON },
};
static const struct QuestStep sForestDone = { sText_ForestDone, sText_StoryViridianForest, SPECIES_PICHU_SPIKY_EARED, QUEST_SPRITE_MON };

static bool32 IsSpikyEaredPichuInBox(u32 box)
{
    for (u32 pos = 0; pos < IN_BOX_COUNT; pos++)
    {
        if (GetBoxMonDataAt(box, pos, MON_DATA_SPECIES) == SPECIES_PICHU_SPIKY_EARED)
            return TRUE;
    }
    return FALSE;
}

static bool32 IsSpikyEaredPichuOutOfBoxes(void)
{
    u32 pos;

    // Not the Route 5 Day Care's slot: only FireRed's map has a script for it.
    for (pos = 0; pos < DAYCARE_MON_COUNT; pos++)
    {
        if (GetBoxMonData(&gSaveBlock1Ptr->daycare.mons[pos].mon, MON_DATA_SPECIES) == SPECIES_PICHU_SPIKY_EARED)
            return TRUE;
    }

    for (pos = 0; pos < PARTY_SIZE; pos++)
    {
        if (GetMonData(&gPlayerParty[pos], MON_DATA_SPECIES) == SPECIES_PICHU_SPIKY_EARED)
            return TRUE;
    }
    return FALSE;
}

static bool32 OwnsSpikyEaredPichu(void)
{
    if (IsSpikyEaredPichuOutOfBoxes())
        return TRUE;
    for (u32 box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        if (IsSpikyEaredPichuInBox(box))
            return TRUE;
    }
    return FALSE;
}

// The same search a piece a frame, for QuestLog_PreparePiece: every box
// decrypted at once takes more than a frame.
static bool32 SearchSpikyEaredPichu(u32 piece)
{
    if (piece > TOTAL_BOXES_COUNT || VarGet(VAR_VIRIDIAN_FOREST_PICHU) < 4 || FlagGet(FLAG_CAUGHT_SPIKY_EARED_PICHU))
        return FALSE;
    if (piece == 0 ? IsSpikyEaredPichuOutOfBoxes() : IsSpikyEaredPichuInBox(piece - 1))
        FlagSet(FLAG_CAUGHT_SPIKY_EARED_PICHU);
    return TRUE;
}

static void GetForestProgress(struct QuestProgress *progress)
{
    u32 azalea = VarGet(VAR_AZALEA_TOWN_STATE);
    u32 pichu = VarGet(VAR_VIRIDIAN_FOREST_PICHU);
    bool32 pichuGone = pichu >= 4 && FlagGet(FLAG_HIDE_VIRIDIAN_FOREST_SPIKY_EARED_PICHU);

    if (!FlagGet(FLAG_QUEST_FOREST_OPEN) && azalea < 8 && pichu == 0)
        return; // locked

    // Caught in a save from before the flag: the Pokémon itself is the only proof.
    // Not only while the Pichu is gone: winning at the League brings it back anyway.
    if (pichu >= 4 && !FlagGet(FLAG_CAUGHT_SPIKY_EARED_PICHU) && !sUsePrepared && OwnsSpikyEaredPichu())
        FlagSet(FLAG_CAUGHT_SPIKY_EARED_PICHU);

    progress->state = QUEST_STATE_ACTIVE;
    if (FlagGet(FLAG_CAUGHT_SPIKY_EARED_PICHU))
        progress->state = QUEST_STATE_COMPLETED;
    else if (pichuGone)
        progress->step = FOREST_STEP_GONE;
    else if (pichu >= 4)
        progress->step = FOREST_STEP_CATCH;
    else if (pichu >= 1)
        progress->step = FOREST_STEP_FOLLOW;
    else if (azalea == 8)
        progress->step = FOREST_STEP_SOUND;
    else if (azalea == 9)
        progress->step = FOREST_STEP_SHRINE;
    else if (FlagGet(FLAG_CAUGHT_CELEBI)) // whatever the shrine held, if randomized; CheckCelebi wants a Celebi
        progress->step = GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_CELEBI), FLAG_GET_CAUGHT) ? FOREST_STEP_CELEBI : FOREST_STEP_NO_CELEBI;
    else if (CheckBagHasItem(ITEM_GS_BALL, 1))
        progress->step = FOREST_STEP_KURT_AGAIN;
    else // Kurt checks the bag; the Hall of Fame puts another one where the first was
        progress->step = FlagGet(FLAG_ITEM_GS_BALL) ? FOREST_STEP_NO_BALL : FOREST_STEP_OTHER_BALL;
}

// Sinjoh Tour: VAR_SINJOH_STORYLINE walks it, 0 is before Meara takes the player to the
// cave. VAR_PLATECOUNTER counts 16 Plates; the 17th is Steven's.
static const u8 sText_SinjohName[] = _("Sinjoh Tour");
static const u8 sText_SinjohFlute[] = _("Meara looks for something strange lost\nin the mountain: maybe a flute.");
static const u8 sText_SinjohMeara[] = _("Show the Azure Flute to Meara, at the\nPokémon Center.");
static const u8 sText_SinjohCave[] = _("Explore the cave Meara showed you. A\nMachamp there holds a Plate.");
static const u8 sText_SinjohRoute49[] = _("The boulder is gone: the way out of\nthe cave is open.");
static const u8 sText_SinjohKimono[] = _("The Kimono Girls' sisters want to meet\nyou in the town up ahead.");
static const u8 sText_SinjohSteven[] = _("A team is digging at the ruins. See\nwho leads it, in their lab.");
static const u8 sText_SinjohPlates[] = _("Win the Plates from Noble Pokémon and\nstrong Trainers. Found: {STR_VAR_1}/16.");
static const u8 sText_SinjohLab[] = _("The Plates are gathered. Go back to\nSteven in the lab.");
static const u8 sText_SinjohStairs[] = _("Steven waits on the landing of the\nstairs, with the last Plate.");
static const u8 sText_SinjohTemple[] = _("Climb to the top of the stairs, and\nplay the Azure Flute.");
static const u8 sText_SinjohArceus[] = _("Arceus has answered the flute.\nFace it.");
static const u8 sText_SinjohAfter[] = _("Arceus is weakened. When you are done,\nwalk back to the stairs.");
static const u8 sText_SinjohDone[] = _("The Plates are gathered, and the ruins\nhave told their secret.");

enum { SINJOH_STEP_FLUTE, SINJOH_STEP_MEARA, SINJOH_STEP_CAVE, SINJOH_STEP_ROUTE49, SINJOH_STEP_KIMONO, SINJOH_STEP_STEVEN, SINJOH_STEP_PLATES, SINJOH_STEP_LAB, SINJOH_STEP_STAIRS, SINJOH_STEP_TEMPLE, SINJOH_STEP_ARCEUS, SINJOH_STEP_AFTER, SINJOH_STEP_COUNT };

static const struct QuestStep sSinjohSteps[SINJOH_STEP_COUNT] =
{
    [SINJOH_STEP_FLUTE]   = { sText_SinjohFlute,   sText_PlaceMtSilver, OBJ_EVENT_GFX_SCIENTIST_F_HNS, QUEST_SPRITE_OBJECT },
    [SINJOH_STEP_MEARA]   = { sText_SinjohMeara,   sText_PlaceMtSilver, ITEM_AZURE_FLUTE, QUEST_SPRITE_ITEM },
    [SINJOH_STEP_CAVE]    = { sText_SinjohCave,    sText_StorySnowswept, SPECIES_MACHAMP, QUEST_SPRITE_MON },
    [SINJOH_STEP_ROUTE49] = { sText_SinjohRoute49, sText_StoryRoute49, OBJ_EVENT_GFX_KIMONO_HNS, QUEST_SPRITE_OBJECT },
    [SINJOH_STEP_KIMONO]  = { sText_SinjohKimono,  sText_StoryNewSinjoh, OBJ_EVENT_GFX_KIMONO_HNS, QUEST_SPRITE_OBJECT },
    [SINJOH_STEP_STEVEN]  = { sText_SinjohSteven,  sText_LegendsSinjoh, OBJ_EVENT_GFX_STEVEN_HNS, QUEST_SPRITE_OBJECT },
    [SINJOH_STEP_PLATES]  = { sText_SinjohPlates,  sText_StorySinjohRegion, ITEM_FIST_PLATE, QUEST_SPRITE_ITEM },
    [SINJOH_STEP_LAB]     = { sText_SinjohLab,     sText_LegendsSinjoh, OBJ_EVENT_GFX_STEVEN_HNS, QUEST_SPRITE_OBJECT },
    [SINJOH_STEP_STAIRS]  = { sText_SinjohStairs,  sText_LegendsSinjoh, OBJ_EVENT_GFX_STEVEN_HNS, QUEST_SPRITE_OBJECT },
    [SINJOH_STEP_TEMPLE]  = { sText_SinjohTemple,  sText_LegendsSinjoh, ITEM_AZURE_FLUTE, QUEST_SPRITE_ITEM },
    [SINJOH_STEP_ARCEUS]  = { sText_SinjohArceus,  sText_LegendsSinjoh, SPECIES_ARCEUS, QUEST_SPRITE_MON },
    [SINJOH_STEP_AFTER]   = { sText_SinjohAfter,   sText_LegendsSinjoh, SPECIES_ARCEUS, QUEST_SPRITE_MON },
};
static const struct QuestStep sSinjohDone = { sText_SinjohDone, sText_LegendsSinjoh, SPECIES_ARCEUS, QUEST_SPRITE_MON };

static void GetSinjohProgress(struct QuestProgress *progress)
{
    // By VAR_SINJOH_STORYLINE; 0 is the flute's, below.
    static const u8 sSteps[] =
    {
        [1] = SINJOH_STEP_CAVE, [2] = SINJOH_STEP_CAVE,
        [3] = SINJOH_STEP_ROUTE49,
        [4] = SINJOH_STEP_KIMONO,
        [5] = SINJOH_STEP_STEVEN,
        [6] = SINJOH_STEP_PLATES,
        [7] = SINJOH_STEP_LAB, [8] = SINJOH_STEP_LAB,
        [9] = SINJOH_STEP_STAIRS,
        [10] = SINJOH_STEP_TEMPLE,
        [11] = SINJOH_STEP_ARCEUS,
        [12] = SINJOH_STEP_AFTER,
    };
    u32 story = VarGet(VAR_SINJOH_STORYLINE);

    if (story == 0)
    {
        if (!FlagGet(FLAG_QUEST_SINJOH_OPEN))
            return; // locked
        progress->state = QUEST_STATE_ACTIVE;
        progress->step = CheckBagHasItem(ITEM_AZURE_FLUTE, 1) ? SINJOH_STEP_MEARA : SINJOH_STEP_FLUTE;
        return;
    }
    if (story >= NELEMS(sSteps))
    {
        progress->state = QUEST_STATE_COMPLETED;
        return;
    }
    progress->state = QUEST_STATE_ACTIVE;
    progress->step = sSteps[story];
}

// The sixteen Plates VAR_PLATECOUNTER counts (Steven's Stone Plate comes after them).
// Nothing records the item itself, which can be sold: each one is told by who held it.
static const u8 sText_PlateFist[] = _("Fist Plate");
static const u8 sText_PlateToxic[] = _("Toxic Plate");
static const u8 sText_PlateSky[] = _("Sky Plate");
static const u8 sText_PlateDread[] = _("Dread Plate");
static const u8 sText_PlateMind[] = _("Mind Plate");
static const u8 sText_PlateMeadow[] = _("Meadow Plate");
static const u8 sText_PlateIcicle[] = _("Icicle Plate");
static const u8 sText_PlatePixie[] = _("Pixie Plate");
static const u8 sText_PlateSpooky[] = _("Spooky Plate");
static const u8 sText_PlateSplash[] = _("Splash Plate");
static const u8 sText_PlateFlame[] = _("Flame Plate");
static const u8 sText_PlateEarth[] = _("Earth Plate");
static const u8 sText_PlateIron[] = _("Iron Plate");
static const u8 sText_PlateDraco[] = _("Draco Plate");
static const u8 sText_PlateInsect[] = _("Insect Plate");
static const u8 sText_PlateZap[] = _("Zap Plate");
static const u8 sText_PlateHideout[] = _("Kimono house, New Sinjoh");
static const u8 sText_PlateHouse[] = _("Empty house, New Sinjoh");
static const u8 sText_PlateHotSprings[] = _("Hot Springs, New Sinjoh");
static const u8 sText_PlateRoute50[] = _("Route 50");
static const u8 sText_PlateHint[] = _("The team at the Sinjoh Ruins may know\nabout it.");
static const u8 sText_PlateWon[] = _("Won, and counted by the team at the\nSinjoh Ruins.");

#define PLATE_SUB(plate, item, place) { sText_Plate##plate, sText_PlateWon, place, ITEM_##item##_PLATE, QUEST_SPRITE_ITEM, sText_Got, sText_PlateHint }
static const struct QuestSubquestInfo sSinjohPlates[] =
{
    PLATE_SUB(Fist, FIST, sText_StorySnowswept),
    PLATE_SUB(Toxic, TOXIC, sText_StorySnowswept),
    PLATE_SUB(Sky, SKY, sText_StoryRoute49),
    PLATE_SUB(Dread, DREAD, sText_StoryRoute49),
    PLATE_SUB(Mind, MIND, sText_StoryRoute49),
    PLATE_SUB(Meadow, MEADOW, sText_PlateHideout),
    PLATE_SUB(Icicle, ICICLE, sText_PlateHideout),
    PLATE_SUB(Pixie, PIXIE, sText_PlateHideout),
    PLATE_SUB(Spooky, SPOOKY, sText_PlateHouse),
    PLATE_SUB(Splash, SPLASH, sText_PlateHotSprings),
    PLATE_SUB(Flame, FLAME, sText_PlateHotSprings),
    PLATE_SUB(Earth, EARTH, sText_PlateHotSprings),
    PLATE_SUB(Iron, IRON, sText_PlateRoute50),
    PLATE_SUB(Draco, DRACO, sText_PlateRoute50),
    PLATE_SUB(Insect, INSECT, sText_PlateRoute50),
    PLATE_SUB(Zap, ZAP, sText_PlateRoute50),
};
STATIC_ASSERT(NELEMS(sSinjohPlates) == 16, SinjohPlatesMatchTexts); // written in sText_SinjohPlates

// Same order as sSinjohPlates.
struct SinjohPlateHolder
{
    u16 trainer; // beaten once, no rematch
    u16 var;     // a Noble Pokémon: 2 once the flute has called it...
    u16 flag;    // ...and hidden again only when it is beaten. Alone: set with the Plate.
};
#define PLATE_TRAINER(trainer) { trainer, 0, 0 }
#define PLATE_NOBLE(var, flag) { 0, var, flag }
static const struct SinjohPlateHolder sSinjohPlateHolders[NELEMS(sSinjohPlates)] =
{
    { 0, 0, FLAG_GOT_FIST_PLATE }, // Machamp's
    PLATE_NOBLE(VAR_NOBLE_SNEASLER, FLAG_HIDE_SNOWSWEPT_NOBLE_SNEASLER),
    PLATE_TRAINER(TRAINER_SKYLAR_HNS),
    PLATE_NOBLE(VAR_NOBLE_OVERQWIL, FLAG_HIDE_ROUTE49_NOBLE_OVERQWIL),
    PLATE_NOBLE(VAR_NOBLE_WYRDEER, FLAG_HIDE_ROUTE49_NOBLE_WYRDEER),
    PLATE_TRAINER(TRAINER_MIHARU_HNS),
    PLATE_TRAINER(TRAINER_YOUKO_HNS),
    PLATE_TRAINER(TRAINER_SHIZUKO_HNS),
    PLATE_NOBLE(VAR_NOBLE_TYPHLOSION, FLAG_HIDE_NEWSINJOH_HOUSE3_NOBLE_TYPHLOSION),
    PLATE_TRAINER(TRAINER_MUALANI_HNS),
    PLATE_NOBLE(VAR_NOBLE_ARCANINE, FLAG_HIDE_HOTSPRINGS_NOBLE_ARCANINE),
    PLATE_NOBLE(VAR_NOBLE_URSALUNA, FLAG_HIDE_HOTSPRINGS_NOBLE_URSALUNA),
    PLATE_TRAINER(TRAINER_WESSEL_HNS),
    PLATE_TRAINER(TRAINER_FINLEY_HNS),
    PLATE_NOBLE(VAR_NOBLE_KLEAVOR, FLAG_HIDE_ROUTE50_NOBLE_KLEAVOR),
    PLATE_NOBLE(VAR_NOBLE_ELECTRODE, FLAG_HIDE_ROUTE50_NOBLE_ELECTRODE),
};

static bool32 IsSinjohPlateWon(u32 subquest)
{
    const struct SinjohPlateHolder *holder = &sSinjohPlateHolders[subquest];

    if (holder->trainer != 0)
        return HasTrainerBeenFought(holder->trainer);
    if (holder->var != 0 && VarGet(holder->var) < 2)
        return FALSE;
    return FlagGet(holder->flag);
}

// The places are for who has met Steven, who sends the player after the Plates.
static const u8 *GetSinjohPlatePlace(u32 subquest)
{
    if (VarGet(VAR_SINJOH_STORYLINE) < 6 && !IsSinjohPlateWon(subquest))
        return NULL;
    return sSinjohPlates[subquest].map;
}

static void BufferSinjohText(void)
{
    ConvertIntToDecimalStringN(gStringVar1, min(VarGet(VAR_PLATECOUNTER), 16), STR_CONV_MODE_LEFT_ALIGN, 2);
}

// Alola Tour: VAR_ALOLA_STATE 1-2 Samson Oak's research, 3 he is beaten, 4 he has heard of
// the Tapus, 5 the Egg. The research itself is in flags, one per isle.
static const u8 sText_AlolaName[] = _("Alola Tour");
static const u8 sText_AlolaSouvenir[] = _("The captain only takes on board who\ncarries a strange souvenir. Find one.");
static const u8 sText_AlolaCaptain[] = _("Show the strange souvenir to the\ncaptain, and set sail.");
static const u8 sText_AlolaVilla[] = _("Samson Oak waits for you in his villa\non the first isle.");
static const u8 sText_AlolaForms[] = _("Catch the Alolan forms of {STR_VAR_3}\nand tell Samson Oak. Isles: {STR_VAR_1}/4.");
static const u8 sText_AlolaTotems[] = _("Beat the Totem by the strange pillar\nof {STR_VAR_3}. Totems: {STR_VAR_1}/4.");
static const u8 sText_AlolaOak[] = _("The four Totems are beaten. Samson Oak\nwants a battle.");
static const u8 sText_AlolaTapus[] = _("A guardian is near the pillar of\n{STR_VAR_3}. Guardians met: {STR_VAR_1}/4.");
static const u8 sText_AlolaReport[] = _("You met the four guardians. Tell\nSamson Oak.");
static const u8 sText_AlolaPhant[] = _("Somebody new has come to the isle.\nFollow them home.");
static const u8 sText_AlolaDone[] = _("You saw all there is to see on the\nisles, and an Egg came with you.");

enum { ALOLA_STEP_SOUVENIR, ALOLA_STEP_CAPTAIN, ALOLA_STEP_VILLA, ALOLA_STEP_FORMS, ALOLA_STEP_TOTEMS, ALOLA_STEP_OAK, ALOLA_STEP_TAPUS, ALOLA_STEP_REPORT, ALOLA_STEP_PHANT, ALOLA_STEP_COUNT };

static const struct QuestStep sAlolaSteps[ALOLA_STEP_COUNT] =
{
    [ALOLA_STEP_SOUVENIR] = { sText_AlolaSouvenir, sText_LegendsMtMoon, OBJ_EVENT_GFX_CAPTAIN_HNS, QUEST_SPRITE_OBJECT }, // MtMoon_Shop_hns sells it
    [ALOLA_STEP_CAPTAIN]  = { sText_AlolaCaptain,  sText_StoryRoute13, ITEM_STRANGE_SOUVENIR, QUEST_SPRITE_ITEM },
    [ALOLA_STEP_VILLA]    = { sText_AlolaVilla,    sText_LegendsMelemele, OBJ_EVENT_GFX_ALOLA_OAK_HNS, QUEST_SPRITE_OBJECT },
    [ALOLA_STEP_FORMS]    = { sText_AlolaForms,    sText_StoryAlolaIsles, OBJ_EVENT_GFX_ALOLA_OAK_HNS, QUEST_SPRITE_OBJECT },
    [ALOLA_STEP_TOTEMS]   = { sText_AlolaTotems,   sText_StoryAlolaIsles, OBJ_EVENT_GFX_ALOLA_OAK_HNS, QUEST_SPRITE_OBJECT },
    [ALOLA_STEP_OAK]      = { sText_AlolaOak,      sText_LegendsMelemele, OBJ_EVENT_GFX_ALOLA_OAK_HNS, QUEST_SPRITE_OBJECT },
    [ALOLA_STEP_TAPUS]    = { sText_AlolaTapus,    sText_StoryAlolaIsles, SPECIES_TAPU_KOKO, QUEST_SPRITE_MON },
    [ALOLA_STEP_REPORT]   = { sText_AlolaReport,   sText_LegendsMelemele, OBJ_EVENT_GFX_ALOLA_OAK_HNS, QUEST_SPRITE_OBJECT },
    [ALOLA_STEP_PHANT]    = { sText_AlolaPhant,    sText_LegendsUlaula, OBJ_EVENT_GFX_SCIENTIST_M_HNS, QUEST_SPRITE_OBJECT },
};
static const struct QuestStep sAlolaDone = { sText_AlolaDone, sText_StoryAlolaIsles, SPECIES_NOIBAT, QUEST_SPRITE_MON };

#define ALOLA_ISLE_COUNT 4
static const u8 *const sAlolaIsles[ALOLA_ISLE_COUNT] = { sText_LegendsMelemele, sText_LegendsAkala, sText_LegendsUlaula, sText_LegendsPoni };
static const u16 sAlolaFormFlags[ALOLA_ISLE_COUNT] = { FLAG_CAUGHT_ALL_MELEMELE, FLAG_CAUGHT_ALL_AKALA, FLAG_CAUGHT_ALL_ULAULA, FLAG_CAUGHT_ALL_PONI };
static const u16 sAlolaTotemFlags[ALOLA_ISLE_COUNT] = { FLAG_DEFEATED_MELEMELE_TOTEM, FLAG_DEFEATED_AKALA_TOTEM, FLAG_DEFEATED_ULAULA_TOTEM, FLAG_DEFEATED_PONI_TOTEM };
static const u16 sAlolaTapuFlags[ALOLA_ISLE_COUNT] = { FLAG_BATTLED_TAPU_KOKO, FLAG_BATTLED_TAPU_LELE, FLAG_BATTLED_TAPU_BULU, FLAG_BATTLED_TAPU_FINI };

static u32 CountAlolaIsles(const u16 *flags)
{
    u32 i, count = 0;

    for (i = 0; i < ALOLA_ISLE_COUNT; i++)
        count += FlagGet(flags[i]);
    return count;
}

static void GetAlolaProgress(struct QuestProgress *progress)
{
    u32 story = VarGet(VAR_ALOLA_STATE);

    if (story == 0 && !FlagGet(FLAG_QUEST_ALOLA_OPEN) && !FlagGet(FLAG_VISITED_ALOLA))
        return; // locked

    progress->state = QUEST_STATE_ACTIVE;
    if (story >= 5)
        progress->state = QUEST_STATE_COMPLETED;
    else if (story == 4)
        progress->step = ALOLA_STEP_PHANT;
    else if (story == 3)
        progress->step = CountAlolaIsles(sAlolaTapuFlags) == ALOLA_ISLE_COUNT ? ALOLA_STEP_REPORT : ALOLA_STEP_TAPUS;
    else if (story == 2)
        progress->step = CountAlolaIsles(sAlolaFormFlags) < ALOLA_ISLE_COUNT ? ALOLA_STEP_FORMS
                       : CountAlolaIsles(sAlolaTotemFlags) < ALOLA_ISLE_COUNT ? ALOLA_STEP_TOTEMS : ALOLA_STEP_OAK;
    else if (story == 1)
        progress->step = ALOLA_STEP_VILLA;
    else
        progress->step = CheckBagHasItem(ITEM_STRANGE_SOUVENIR, 1) ? ALOLA_STEP_CAPTAIN : ALOLA_STEP_SOUVENIR;
}

// The first isle still to do and how many are done, for the step's own flags.
static void BufferAlolaText(void)
{
    struct QuestProgress progress = {0};
    const u16 *flags;
    u32 i;

    GetAlolaProgress(&progress);
    flags = progress.step == ALOLA_STEP_TAPUS ? sAlolaTapuFlags : progress.step == ALOLA_STEP_TOTEMS ? sAlolaTotemFlags : sAlolaFormFlags;
    for (i = 0; i < ALOLA_ISLE_COUNT - 1 && FlagGet(flags[i]); i++)
        ;
    StringCopy(gStringVar3, sAlolaIsles[i]);
    ConvertIntToDecimalStringN(gStringVar1, CountAlolaIsles(flags), STR_CONV_MODE_LEFT_ALIGN, 1);
}

// Baoba's Business: VAR_BAOBA_QUEST_STATE, 1 from the call in Fuchsia City, then one more
// for each Pokémon shown (baobacheckmon, src/scrcmd.c); 5 is done.
static const u8 sText_BaobaName[] = _("Baoba's Business");
static const u8 sText_BaobaBeach[] = _("Catch an exotic Pokémon on the BEACH.\nShow it to Baoba, west of Cianwood.");
static const u8 sText_BaobaBrush[] = _("Catch an exotic Pokémon in the BRUSH.\nShow it to Baoba, west of Cianwood.");
static const u8 sText_BaobaMountain[] = _("Catch an exotic one on the MOUNTAIN.\nShow it to Baoba, west of Cianwood.");
static const u8 sText_BaobaCave[] = _("Catch an exotic Pokémon in the CAVE.\nShow it to Baoba, west of Cianwood.");
static const u8 sText_BaobaDone[] = _("Baoba knows what Devon is up to, and\nhis Safari Zone is thriving.");

static const struct QuestStep sBaobaSteps[] =
{
    { sText_BaobaBeach,    sText_StorySafari, OBJ_EVENT_GFX_GENTLEMAN_HNS, QUEST_SPRITE_OBJECT }, // 0 is locked
    { sText_BaobaBeach,    sText_StorySafari, OBJ_EVENT_GFX_GENTLEMAN_HNS, QUEST_SPRITE_OBJECT },
    { sText_BaobaBrush,    sText_StorySafari, OBJ_EVENT_GFX_GENTLEMAN_HNS, QUEST_SPRITE_OBJECT },
    { sText_BaobaMountain, sText_StorySafari, OBJ_EVENT_GFX_GENTLEMAN_HNS, QUEST_SPRITE_OBJECT },
    { sText_BaobaCave,     sText_StorySafari, OBJ_EVENT_GFX_GENTLEMAN_HNS, QUEST_SPRITE_OBJECT },
};
static const struct QuestStep sBaobaDone = { sText_BaobaDone, NULL, OBJ_EVENT_GFX_GENTLEMAN_HNS, QUEST_SPRITE_OBJECT };

// Bill's Grandpa: VAR_BILLS_GRANDPA, 1-5 the Pokémon he asks for, 6 all shown. The book
// repeats his riddles and gives no name, as he does.
static const u8 sText_GrandpaName[] = _("Bill's Grandpa");
static const u8 sText_GrandpaMeowth[] = _("Show him a Pokémon with sharp claws\nand a charm on its head.");
static const u8 sText_GrandpaZigzagoon[] = _("Show him a little scavenger that runs\nabout in a zigzag.");
static const u8 sText_GrandpaPonyta[] = _("Show him a Pokémon with a fiery mane,\nfaster than most trains.");
static const u8 sText_GrandpaFarfetchd[] = _("Show him a Pokémon that always carries\na stalk of leek.");
static const u8 sText_GrandpaSlowpoke[] = _("Show him a Pokémon that stares\nblankly, with a prized tail.");
static const u8 sText_GrandpaDone[] = _("He saw every Pokémon Bill told him\nabout. The Teleporter is yours to use.");

#define GRANDPA_STEP(text) { text, sText_PlaceRoute25, OBJ_EVENT_GFX_OLD_MAN_HNS, QUEST_SPRITE_OBJECT }
static const struct QuestStep sGrandpaSteps[] =
{
    GRANDPA_STEP(sText_GrandpaMeowth), // 0 is locked
    GRANDPA_STEP(sText_GrandpaMeowth),
    GRANDPA_STEP(sText_GrandpaZigzagoon),
    GRANDPA_STEP(sText_GrandpaPonyta),
    GRANDPA_STEP(sText_GrandpaFarfetchd),
    GRANDPA_STEP(sText_GrandpaSlowpoke),
};
static const struct QuestStep sGrandpaDone = GRANDPA_STEP(sText_GrandpaDone);

// Story order of the book (the "not A-Z" order): the order the player meets the
// quests, from the user's list (docs/plans/story-quests.md, D5) with the later
// ones at the place where they open (docs/plans/side-quests-2.md, 5.7). Ids are NOT
// reordered: they index the saved favourite / NEW bits. A quest left out of it
// is not listed: QUEST_HIDDEN_QUESTS are the badge quests The Journey replaced.
#if QUEST_BOOK_TEST_QUESTS
#define QUEST_STORY_ORDER_TEST(X) X(QUEST_TEST_STEPS) X(QUEST_TEST_BADGES)
#else
#define QUEST_STORY_ORDER_TEST(X)
#endif

#define QUEST_HIDDEN_QUESTS(X) X(QUEST_JOHTO_BADGES) X(QUEST_KANTO_BADGES)

#define QUEST_STORY_ORDER(X) \
    /* Johto. The Kanto half of a pair stays next to its Johto one. */ \
    X(QUEST_JOURNEY) X(QUEST_JOHTO_DEX) \
    X(QUEST_DEXNAV_CENSUS) X(QUEST_DEXNAV_KANTO) X(QUEST_ACE_TRAINERS) X(QUEST_ACE_KANTO) X(QUEST_TYPE_COLLECTOR) \
    X(QUEST_ALPHA_HUNT) X(QUEST_TOWER_SHADOW) X(QUEST_UNOWN_REPORT) \
    X(QUEST_TCLONER) X(QUEST_FAMOUS_SOUP) X(QUEST_KURT_BALLS) X(QUEST_FOREST) X(QUEST_EGG_SURVEY) \
    X(QUEST_DEADLY_BUZZ) X(QUEST_SHINING_MEMORY) X(QUEST_THROW_MASTER) X(QUEST_RAGING_BULL) X(QUEST_SEA_OF_MILK) \
    X(QUEST_GUIDING_LIGHT) X(QUEST_PRESENTS) X(QUEST_MAGIKARP) X(QUEST_FROM_ZERO) \
    /* Kanto, east side: the ship, the Power Plant, Saffron and Cerulean, Route 13, Fuchsia. */ \
    X(QUEST_DOJO_LEADERS) X(QUEST_ROCKET_INFILTRATORS) X(QUEST_FLICKERING_LIGHTS) \
    X(QUEST_REAL_CLEFAIRY) X(QUEST_ORIGINAL_COPY) X(QUEST_HYPER) X(QUEST_CAT_BURGLARS) X(QUEST_MAROWAK) X(QUEST_BILLS_GRANDPA) X(QUEST_FOG_SHADOW) X(QUEST_ALOLA) \
    X(QUEST_BAOBA) X(QUEST_HELP_WANTED) X(QUEST_NINJA) X(QUEST_SAFARI) \
    /* West side, once the Snorlax of Vermilion is gone. */ \
    X(QUEST_GARBAGE) X(QUEST_LIVING_FOSSILS) X(QUEST_MOON_DANCE) X(QUEST_FOREST_FRIENDS) X(QUEST_CONTESTANT) X(QUEST_CONTEST_STAR) \
    X(QUEST_HOT_TRACKS) X(QUEST_BLUE_TEA) \
    X(QUEST_REDS_PATH) X(QUEST_OAK_STARTERS) X(QUEST_EEVEE) \
    /* After the 16th Badge. */ \
    X(QUEST_CINNABAR) X(QUEST_E4_LORELEI) X(QUEST_E4_AGATHA) X(QUEST_E4_BRUNO) X(QUEST_E4_LANCE) \
    X(QUEST_SINJOH) X(QUEST_LEGENDS) \
    QUEST_STORY_ORDER_TEST(X)

#define STORY_ORDER_ENTRY(id) id,
#define STORY_ORDER_COUNT(id) + 1
#define STORY_ORDER_MASK(id) | (1ull << (id))

static const u8 sQuestStoryOrder[] = { QUEST_STORY_ORDER(STORY_ORDER_ENTRY) };

// Every id exactly once, in the order or hidden: right count and every bit of
// 0..QUEST_COUNT-1 set.
STATIC_ASSERT(QUEST_COUNT < 64, QuestStoryOrderMaskFitsU64);
STATIC_ASSERT((0 QUEST_STORY_ORDER(STORY_ORDER_COUNT) QUEST_HIDDEN_QUESTS(STORY_ORDER_COUNT)) == QUEST_COUNT, QuestStoryOrderCount);
STATIC_ASSERT((0ull QUEST_STORY_ORDER(STORY_ORDER_MASK) QUEST_HIDDEN_QUESTS(STORY_ORDER_MASK)) == (1ull << QUEST_COUNT) - 1, QuestStoryOrderCoversAll);

// startTier and startPlace: where a quest nobody has opened yet begins, shown without
// its name once the story is that far (QuestLog_GetStartPlace). Johto's for a Champion,
// Kanto's with its eight Badges, after Red those that open with the 16th Badge and what
// is outside both. The place is the map of the script that opens the quest (questadded),
// also when it still asks for something else first. None for The Journey, Dojo Leaders
// and Legends & Mysteries, which open by themselves.
static const u8 sText_StartSproutTower[] = _("Sprout Tower");
static const u8 sText_StartRoute34[] = _("Route 34, Day Care");

static const struct QuestInfo sQuests[QUEST_COUNT] =
{
    [QUEST_JOHTO_BADGES] = { .name = sText_JohtoName, .source = QUEST_SOURCE_FUNC },
    [QUEST_KANTO_BADGES] = { .name = sText_KantoName, .source = QUEST_SOURCE_FUNC },
    [QUEST_JOURNEY] =
    {
        .name = sText_JourneyName,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = JOURNEY_STEP_COUNT,
        .getProgress = GetJourneyProgress,
        .numSubquests = NELEMS(sGymSubquests),
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsGymBadgeDone,
        .steps = sJourneySteps,
        .done = &sJourneyDoneStep,
        .subquestInfo = sGymSubquests,
    },
    [QUEST_TCLONER] =
    {
        .name = sText_TcloneName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_Azalea,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sTcloneSteps),
        .getProgress = GetTclonerProgress,
        .numSubquests = NELEMS(sTcloneSubquests),
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsTclonePrizeCollected,
        .steps = sTcloneSteps,
        .done = &sTcloneDone,
        .subquestInfo = sTcloneSubquests,
        .bufferText = BufferTclonerText,
    },
    [QUEST_REDS_PATH] =
    {
        .name = sText_RedsName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_RedsMap,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sRedsSteps),
        .getProgress = GetRedsPathProgress,
        .numSubquests = NELEMS(sRedsSubquests),
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsRedsPathChallengeDone,
        .steps = sRedsSteps,
        .done = &sRedsDone,
        .subquestInfo = sRedsSubquests,
    },
    [QUEST_THROW_MASTER] =
    {
        .name = sText_ThrowMasterName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_Route36,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sThrowMasterSteps),
        .getProgress = GetThrowMasterProgress,
        .numSubquests = NELEMS(sThrowMasterSubquests),
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsThrowMasterTaskDone,
        .steps = sThrowMasterSteps,
        .done = &sThrowMasterDone,
        .subquestInfo = sThrowMasterSubquests,
        .bufferText = BufferThrowMasterText,
    },
    [QUEST_NINJA] =
    {
        .name = sText_NinjaName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_Fuchsia,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sNinjaSteps),
        .getProgress = GetNinjaProgress,
        .steps = sNinjaSteps,
        .done = &sNinjaDone,
        .bufferText = BufferNinjaText,
    },
    [QUEST_EEVEE] =
    {
        .name = sText_EeveeName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_CeladonMansion,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sEeveeSteps),
        .getProgress = GetEeveeProgress,
        .steps = sEeveeSteps,
        .done = &sEeveeDone,
    },
    [QUEST_OAK_STARTERS] =
    {
        .name = sText_OakName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_PalletTown,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sOakSteps),
        .getProgress = GetOakProgress,
        .steps = sOakSteps,
        .done = &sOakDone,
        .bufferText = BufferOakText,
    },
    [QUEST_HYPER] =
    {
        .name = sText_HyperName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_Saffron,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sHyperSteps),
        .getProgress = GetHyperProgress,
        .steps = sHyperSteps,
        .done = &sHyperDone,
    },
    [QUEST_JOHTO_DEX] =
    {
        .name = sText_JohtoDexName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_NewBarkTown,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sJohtoDexBookSteps),
        .getProgress = GetJohtoDexProgress,
        .steps = sJohtoDexBookSteps,
        .done = &sJohtoDexBookDone,
        .bufferText = BufferJohtoDexText,
    },
    [QUEST_TYPE_COLLECTOR] =
    {
        .name = sText_TypeCollectorName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_NewBarkTown,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sTypeCollectorSteps),
        .getProgress = GetTypeCollectorProgress,
        .numSubquests = NELEMS(sTypeCollectorSubquests),
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsTypeCollectorTypeDone,
        .steps = sTypeCollectorSteps,
        .done = &sTypeCollectorDone,
        .subquestInfo = sTypeCollectorSubquests,
        .bufferText = BufferTypeCollectorText,
    },
    [QUEST_KURT_BALLS] =
    {
        .name = sText_KurtBallsName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_Azalea,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sKurtBallsSteps),
        .getProgress = GetKurtBallsProgress,
        .numSubquests = NELEMS(sKurtBallsSubquests),
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsKurtBallDone,
        .steps = sKurtBallsSteps,
        .done = &sKurtBallsDoneStep,
        .subquestInfo = sKurtBallsSubquests,
        .bufferText = BufferKurtBallsText,
    },
    [QUEST_UNOWN_REPORT] =
    {
        .name = sText_UnownReportName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_RuinsOfAlph,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sUnownReportSteps),
        .getProgress = GetUnownReportProgress,
        .steps = sUnownReportSteps,
        .done = &sUnownReportDoneStep,
        .bufferText = BufferUnownReportText,
    },
    [QUEST_EGG_SURVEY] =
    {
        .name = sText_EggSurveyName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_StartRoute34,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sEggSurveySteps),
        .getProgress = GetEggSurveyProgress,
        .steps = sEggSurveySteps,
        .done = &sEggSurveyDoneStep,
        .bufferText = BufferEggSurveyText,
    },
    [QUEST_SAFARI] =
    {
        .name = sText_SafariName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_Fuchsia,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sSafariSteps),
        .getProgress = GetSafariProgress,
        .numSubquests = NELEMS(sSafariSubquests),
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsSafariTargetDone,
        .steps = sSafariSteps,
        .done = &sSafariDoneStep,
        .subquestInfo = sSafariSubquests,
        .bufferText = BufferSafariText,
    },
    [QUEST_DEXNAV_CENSUS] =
    {
        .name = sText_CensusName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_NewBarkTown,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sCensusSteps),
        .getProgress = GetCensusProgress,
        .numSubquests = NELEMS(sCensusSubquests),
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsCensusAreaDone,
        .steps = sCensusSteps,
        .done = &sCensusDoneStep,
        .subquestInfo = sCensusSubquests,
        .bufferText = BufferCensusText,
    },
    [QUEST_DEXNAV_KANTO] =
    {
        .name = sText_CensusKantoName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_NewBarkTown,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sCensusSteps),
        .getProgress = GetCensusKantoProgress,
        .numSubquests = NELEMS(sCensusKantoSubquests),
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsCensusKantoAreaDone,
        .steps = sCensusSteps,
        .done = &sCensusKantoDoneStep,
        .subquestInfo = sCensusKantoSubquests,
        .bufferText = BufferCensusKantoText,
    },
    [QUEST_ACE_TRAINERS] =
    {
        .name = sText_AceName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_AceCherrygrove,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sAceSteps),
        .getProgress = GetAceProgress,
        .numSubquests = ACE_JOHTO_COUNT,
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsAceRouteDone,
        .steps = sAceSteps,
        .done = &sAceDoneStep,
        .subquestInfo = sAceSubquests,
        .bufferText = BufferAceText,
    },
    [QUEST_ACE_KANTO] =
    {
        .name = sText_AceKantoName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_Vermilion,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sAceKantoSteps),
        .getProgress = GetAceKantoProgress,
        .numSubquests = ACE_ROUTE_COUNT - ACE_JOHTO_COUNT,
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsAceKantoRouteDone,
        .steps = sAceKantoSteps,
        .done = &sAceKantoDoneStep,
        .subquestInfo = &sAceSubquests[ACE_JOHTO_COUNT],
        .bufferText = BufferAceKantoText,
    },
    [QUEST_ALPHA_HUNT] =
    {
        .name = sText_AlphaHuntName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_Violet,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sAlphaHuntSteps),
        .getProgress = GetAlphaHuntProgress,
        .steps = sAlphaHuntSteps,
        .done = &sAlphaHuntDoneStep,
        .bufferText = BufferAlphaHuntText,
    },
    [QUEST_ROCKET_INFILTRATORS] =
    {
        .name = sText_RocketName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_RocketLavender,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sRocketSteps),
        .getProgress = GetRocketProgress,
        .numSubquests = ROCKET_INFILTRATOR_COUNT,
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsRocketGruntBeaten,
        .steps = sRocketSteps,
        .done = &sRocketDoneStep,
        .subquestInfo = sRocketSubquests,
        .bufferText = BufferRocketText,
    },
    [QUEST_DOJO_LEADERS] =
    {
        .name = sText_DojoName,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = 1,
        .getProgress = GetDojoProgress,
        .numSubquests = NELEMS(sDojoSubquests),
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsLeaderAtDojo,
        .steps = &sDojoStep,
        .done = &sDojoDoneStep,
        .subquestInfo = sDojoSubquests,
        .oneHintAtATime = TRUE,
        .bufferText = BufferDojoText,
    },
    [QUEST_E4_LORELEI] =
    {
        .name = sText_E4LoreleiName,
        .startTier = STORY_TIER_RED,
        .startPlace = sText_Fuchsia,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sE4LoreleiSteps),
        .getProgress = GetLoreleiProgress,
        .steps = sE4LoreleiSteps,
        .done = &sE4LoreleiDone,
    },
    [QUEST_E4_AGATHA] =
    {
        .name = sText_E4AgathaName,
        .startTier = STORY_TIER_RED,
        .startPlace = sText_PalletTown,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sE4AgathaSteps),
        .getProgress = GetAgathaProgress,
        .steps = sE4AgathaSteps,
        .done = &sE4AgathaDone,
    },
    [QUEST_E4_BRUNO] =
    {
        .name = sText_E4BrunoName,
        .startTier = STORY_TIER_RED,
        .startPlace = sText_E4PlaceDojo,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sE4BrunoSteps),
        .getProgress = GetBrunoProgress,
        .steps = sE4BrunoSteps,
        .done = &sE4BrunoDone,
    },
    [QUEST_E4_LANCE] =
    {
        .name = sText_E4LanceName,
        .startTier = STORY_TIER_RED,
        .startPlace = sText_Blackthorn,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sE4LanceSteps),
        .getProgress = GetLanceProgress,
        .steps = sE4LanceSteps,
        .done = &sE4LanceDone,
    },
    [QUEST_LEGENDS] =
    {
        .name = sText_LegendsName,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sLegendsSteps),
        .getProgress = GetLegendsProgress,
        .numSubquests = NELEMS(sLegendsSubquests),
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsLegendCaught,
        .steps = sLegendsSteps,
        .done = &sLegendsDoneStep,
        .subquestInfo = sLegendsSubquests,
        .getSubquestMap = GetLegendPlace,
        .hideSubquestNames = TRUE,
        .bufferText = BufferLegendsText,
    },
    [QUEST_FOREST] =
    {
        .name = sText_ForestName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_Azalea,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sForestSteps),
        .getProgress = GetForestProgress,
        .steps = sForestSteps,
        .done = &sForestDone,
    },
    [QUEST_SINJOH] =
    {
        .name = sText_SinjohName,
        .startTier = STORY_TIER_RED,
        .startPlace = sText_PlaceMtSilver,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sSinjohSteps),
        .getProgress = GetSinjohProgress,
        .numSubquests = NELEMS(sSinjohPlates),
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsSinjohPlateWon,
        .steps = sSinjohSteps,
        .done = &sSinjohDone,
        .subquestInfo = sSinjohPlates,
        .getSubquestMap = GetSinjohPlatePlace,
        .bufferText = BufferSinjohText,
    },
    [QUEST_ALOLA] =
    {
        .name = sText_AlolaName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_StoryRoute13,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sAlolaSteps),
        .getProgress = GetAlolaProgress,
        .steps = sAlolaSteps,
        .done = &sAlolaDone,
        .bufferText = BufferAlolaText,
    },
    [QUEST_BAOBA] =
    {
        .name = sText_BaobaName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_Fuchsia,
        .source = QUEST_SOURCE_VAR,
        .numSteps = NELEMS(sBaobaSteps),
        .var = VAR_BAOBA_QUEST_STATE,
        .doneValue = 5,
        .steps = sBaobaSteps,
        .done = &sBaobaDone,
    },
    [QUEST_BILLS_GRANDPA] =
    {
        .name = sText_GrandpaName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_PlaceRoute25,
        .source = QUEST_SOURCE_VAR,
        .numSteps = NELEMS(sGrandpaSteps),
        .var = VAR_BILLS_GRANDPA,
        .doneValue = 6,
        .steps = sGrandpaSteps,
        .done = &sGrandpaDone,
    },
    [QUEST_FOREST_FRIENDS] =
    {
        .name = sText_ForestFriendsName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_RocketPlaceRoute2,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sForestFriendsSteps),
        .ownSlot = QUEST_OWN_SLOT_FOREST_FRIENDS,
        .steps = sForestFriendsSteps,
        .done = &sForestFriendsDone,
        .bufferText = BufferForestFriendsText,
    },
    [QUEST_SEA_OF_MILK] =
    {
        .name = sText_SeaOfMilkName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_Olivine,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sSeaOfMilkSteps),
        .ownSlot = QUEST_OWN_SLOT_SEA_OF_MILK,
        .steps = sSeaOfMilkSteps,
        .done = &sSeaOfMilkDone,
        .bufferText = BufferSeaOfMilkText,
    },
    [QUEST_FAMOUS_SOUP] =
    {
        .name = sText_FamousSoupName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_Azalea,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sFamousSoupSteps),
        .ownSlot = QUEST_OWN_SLOT_FAMOUS_SOUP,
        .steps = sFamousSoupSteps,
        .done = &sFamousSoupDone,
        .bufferText = BufferFamousSoupText,
    },
    [QUEST_MOON_DANCE] =
    {
        .name = sText_MoonDanceName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_MoonDanceMap,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sMoonDanceSteps),
        .ownSlot = QUEST_OWN_SLOT_MOON_DANCE,
        .steps = sMoonDanceSteps,
        .done = &sMoonDanceDone,
        .bufferText = BufferMoonDanceText,
    },
    [QUEST_CINNABAR] =
    {
        .name = sText_RebuildName,
        .startTier = STORY_TIER_RED,
        .startPlace = sText_Cinnabar,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sCinnabarSteps),
        .ownSlot = QUEST_OWN_SLOT_CINNABAR,
        .steps = sCinnabarSteps,
        .done = &sCinnabarDone,
        .bufferText = BufferCinnabarText,
    },
    [QUEST_CONTESTANT] =
    {
        .name = sText_ContestantName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_ContestantMap,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sContestantSteps),
        .ownSlot = QUEST_OWN_SLOT_CONTESTANT,
        .steps = sContestantSteps,
        .done = &sContestantDone,
        .bufferText = BufferContestantText,
    },
    [QUEST_REAL_CLEFAIRY] =
    {
        .name = sText_RealClefairyName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_Vermilion,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sRealClefairySteps),
        .ownSlot = QUEST_OWN_SLOT_REAL_CLEFAIRY,
        .steps = sRealClefairySteps,
        .done = &sRealClefairyDone,
        .bufferText = BufferRealClefairyText,
    },
    [QUEST_ORIGINAL_COPY] =
    {
        .name = sText_OriginalCopyName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_Saffron,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sOriginalCopySteps),
        .ownSlot = QUEST_OWN_SLOT_ORIGINAL_COPY,
        .steps = sOriginalCopySteps,
        .done = &sOriginalCopyDone,
        .bufferText = BufferOriginalCopyText,
    },
    [QUEST_PRESENTS] =
    {
        .name = sText_PresentsName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_Mahogany,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sPresentsSteps),
        .ownSlot = QUEST_OWN_SLOT_PRESENTS,
        .steps = sPresentsSteps,
        .done = &sPresentsDone,
        .bufferText = BufferPresentsText,
    },
    [QUEST_HELP_WANTED] =
    {
        .name = sText_HelpWantedName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_Fuchsia,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sHelpWantedSteps),
        .ownSlot = QUEST_OWN_SLOT_HELP_WANTED,
        .steps = sHelpWantedSteps,
        .done = &sHelpWantedDone,
        .bufferText = BufferHelpWantedText,
    },
    [QUEST_TOWER_SHADOW] =
    {
        .name = sText_TowerShadowName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_StartSproutTower,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sTowerShadowSteps),
        .ownSlot = QUEST_OWN_SLOT_TOWER_SHADOW,
        .steps = sTowerShadowSteps,
        .done = &sTowerShadowDone,
    },
    [QUEST_FLICKERING_LIGHTS] =
    {
        .name = sText_FlickeringName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_FlickeringMap,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sFlickeringSteps),
        .ownSlot = QUEST_OWN_SLOT_FLICKERING_LIGHTS,
        .steps = sFlickeringSteps,
        .done = &sFlickeringDone,
    },
    [QUEST_LIVING_FOSSILS] =
    {
        .name = sText_FossilsName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_Pewter,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sFossilsSteps),
        .ownSlot = QUEST_OWN_SLOT_LIVING_FOSSILS,
        .numSubquests = QUEST_FOSSILS_SUBQUEST_COUNT,
        .subquestSource = QUEST_SOURCE_OWN,
        .subquestBitStart = QUEST_FOSSILS_SUBQUEST_START,
        .steps = sFossilsSteps,
        .done = &sFossilsDone,
        .subquestInfo = sFossilsSubquests,
        .bufferText = BufferFossilsText,
    },
    [QUEST_RAGING_BULL] =
    {
        .name = sText_RagingBullName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_RagingBullMap,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sRagingBullSteps),
        .ownSlot = QUEST_OWN_SLOT_RAGING_BULL,
        .steps = sRagingBullSteps,
        .done = &sRagingBullDone,
    },
    [QUEST_DEADLY_BUZZ] =
    {
        .name = sText_DeadlyBuzzName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_DeadlyBuzzMap,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sDeadlyBuzzSteps),
        .ownSlot = QUEST_OWN_SLOT_DEADLY_BUZZ,
        .steps = sDeadlyBuzzSteps,
        .done = &sDeadlyBuzzDone,
    },
    [QUEST_FROM_ZERO] =
    {
        .name = sText_FromZeroName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_FromZeroMap,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sFromZeroSteps),
        .ownSlot = QUEST_OWN_SLOT_FROM_ZERO,
        .steps = sFromZeroSteps,
        .done = &sFromZeroDone,
    },
    [QUEST_SHINING_MEMORY] =
    {
        .name = sText_ShiningMemoryName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_ShiningMemoryMap,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sShiningMemorySteps),
        .ownSlot = QUEST_OWN_SLOT_SHINING_MEMORY,
        .steps = sShiningMemorySteps,
        .done = &sShiningMemoryDone,
    },
    [QUEST_MAGIKARP] =
    {
        .name = sText_MagikarpName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_MagikarpMap,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sMagikarpSteps),
        .ownSlot = QUEST_OWN_SLOT_MAGIKARP,
        .steps = sMagikarpSteps,
        .done = &sMagikarpDone,
        .bufferText = BufferMagikarpText,
    },
    [QUEST_GUIDING_LIGHT] =
    {
        .name = sText_GuidingLightName,
        .startTier = STORY_TIER_CHAMPION,
        .startPlace = sText_Olivine,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sGuidingLightSteps),
        .ownSlot = QUEST_OWN_SLOT_GUIDING_LIGHT,
        .steps = sGuidingLightSteps,
        .done = &sGuidingLightDone,
        .bufferText = BufferGuidingLightText,
    },
    [QUEST_CONTEST_STAR] =
    {
        .name = sText_ContestStarName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_ContestStarMap,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sContestStarSteps),
        .ownSlot = QUEST_OWN_SLOT_CONTEST_STAR,
        .steps = sContestStarSteps,
        .done = &sContestStarDone,
    },
    [QUEST_FOG_SHADOW] =
    {
        .name = sText_FogShadowName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_PlaceRoute25,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sFogShadowSteps),
        .ownSlot = QUEST_OWN_SLOT_FOG_SHADOW,
        .steps = sFogShadowSteps,
        .done = &sFogShadowDone,
    },
    [QUEST_GARBAGE] =
    {
        .name = sText_GarbageName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_Celadon,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sGarbageSteps),
        .ownSlot = QUEST_OWN_SLOT_GARBAGE,
        .steps = sGarbageSteps,
        .done = &sGarbageDone,
    },
    [QUEST_CAT_BURGLARS] =
    {
        .name = sText_BurglarsName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_Cerulean,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sBurglarsSteps),
        .getProgress = GetBurglarsProgress,
        .ownSlot = QUEST_OWN_SLOT_CAT_BURGLARS,
        .numSubquests = QUEST_BURGLARS_SUBQUEST_COUNT,
        .subquestSource = QUEST_SOURCE_OWN,
        .subquestBitStart = QUEST_BURGLARS_SUBQUEST_START,
        .steps = sBurglarsSteps,
        .done = &sBurglarsDone,
        .subquestInfo = sBurglarsSubquests,
    },
    [QUEST_MAROWAK] =
    {
        .name = sText_MarowakName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_PlaceFujiHouse,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sMarowakSteps),
        .getProgress = GetMarowakProgress,
        .ownSlot = QUEST_OWN_SLOT_MAROWAK,
        .steps = sMarowakSteps,
        .done = &sMarowakDone,
    },
    [QUEST_HOT_TRACKS] =
    {
        .name = sText_HotTracksName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_PlaceCinnabarCenter,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sHotTracksSteps),
        .getProgress = GetHotTracksProgress,
        .ownSlot = QUEST_OWN_SLOT_HOT_TRACKS,
        .steps = sHotTracksSteps,
        .done = &sHotTracksDone,
    },
    [QUEST_BLUE_TEA] =
    {
        .name = sText_BlueTeaName,
        .startTier = STORY_TIER_KANTO_BADGES,
        .startPlace = sText_PlaceDaisyHouse,
        .source = QUEST_SOURCE_OWN,
        .numSteps = NELEMS(sBlueTeaSteps),
        .ownSlot = QUEST_OWN_SLOT_BLUE_TEA,
        .steps = sBlueTeaSteps,
        .done = &sBlueTeaDone,
    },
#if QUEST_BOOK_TEST_QUESTS
    [QUEST_TEST_STEPS] =
    {
        .name = sText_TestStepsName,
        .source = QUEST_SOURCE_VAR,
        .numSteps = NELEMS(sTestStepsSteps),
        .var = VAR_TCLONER_STAGE,
        .doneValue = 5,
        .steps = sTestStepsSteps,
        .done = &sTestStepsDone,
    },
    [QUEST_TEST_BADGES] =
    {
        .name = sText_TestBadgesName,
        .source = QUEST_SOURCE_FUNC,
        .numSteps = NELEMS(sTestBadgesSteps),
        .getProgress = GetTestBadgesProgress,
        .numSubquests = 8,
        .subquestSource = QUEST_SOURCE_FUNC,
        .isSubquestDone = IsTestBadgeDone,
        .steps = sTestBadgesSteps,
        .done = &sTestBadgesDone,
        .subquestInfo = sTestBadgesSubquests,
    },
#endif
};
