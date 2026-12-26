#include "global.h"
#include "battle_partner.h"
#include "event_data.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "palette.h"
#include "settings_screen.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "battle_main.h"
#include "random.h"
#include "config/randomizer.h"
#include "overworld.h"
#include "script.h"
#include "challenge_menu.h"


// =============================================================================
// Submenu (tab) definitions
// =============================================================================

// FEATURES was folded into MODE in the overworld catching plan (phase 8): its
// clock and shiny colour options moved to the options menu, the rest to MODE.
enum {
    TAB_MODE,
    TAB_RANDOMIZER,
    TAB_NUZLOCKE,
    TAB_DIFFICULTY,
    TAB_CHALLENGES,
    TAB_COUNT,
};

// =============================================================================
// Per-tab item enums — placeholder items for skeleton testing
// =============================================================================

enum {
    ITEM_MODE_GAMEMODE,
    ITEM_MODE_MODERN_MOVES,
    ITEM_MODE_SPLIT,
    ITEM_MODE_FAIRY_TYPES,
    ITEM_MODE_INFINITE_TMS,
    ITEM_MODE_MINTS,
    ITEM_MODE_GEN_ONE_RECHARGE,
    ITEM_MODE_SYNCHRONIZE,
    ITEM_MODE_STURDY,
    ITEM_MODE_NEW_CITRUS,
    ITEM_MODE_LEGENDARY_ABILITIES,
    ITEM_MODE_SURVIVE_POISON,
    ITEM_MODE_SHINY_CHANCE,
    ITEM_MODE_ITEM_DROP,
    ITEM_MODE_FRONTIER_BANS,
    ITEM_MODE_NEXT,
    ITEM_MODE_COUNT,
};

enum {
    ITEM_RANDOM_OFF_ON,
    ITEM_RANDOM_STARTER,
    ITEM_RANDOM_WILD_PKMN,
    ITEM_RANDOM_MAP_BASED,
    ITEM_RANDOM_TRAINER,
    ITEM_RANDOM_STATIC,
    ITEM_RANDOM_SIMILAR,
    ITEM_RANDOM_LEGENDARIES,
    ITEM_RANDOM_GEN_SCOPE,
    ITEM_RANDOM_TYPE,
    ITEM_RANDOM_MOVES,
    ITEM_RANDOM_ABILITIES,
    ITEM_RANDOM_EVOLUTIONS,
    ITEM_RANDOM_EVO_METHODS,
    ITEM_RANDOM_TYPE_EFFEC,
    ITEM_RANDOM_ITEMS,
    ITEM_RANDOM_CHAOS,
    ITEM_RANDOM_NEXT,
    ITEM_RANDOM_COUNT,
};

enum {
    ITEM_NUZLOCKE_NUZLOCKE,
    ITEM_NUZLOCKE_SPECIES_CLAUSE,
    ITEM_NUZLOCKE_SHINY_CLAUSE,
    ITEM_NUZLOCKE_NICKNAMING,
    ITEM_NUZLOCKE_DELETION,
    ITEM_NUZLOCKE_RARE_CANDY,
    ITEM_NUZLOCKE_NEXT,
    ITEM_NUZLOCKE_COUNT,
};

enum {
    ITEM_DIFFICULTY_PARTY_LIMIT,
    ITEM_DIFFICULTY_LEVEL_CAP,
    ITEM_DIFFICULTY_EXP_MULTIPLIER,
    ITEM_DIFFICULTY_ITEM_PLAYER,
    ITEM_DIFFICULTY_ITEM_TRAINER,
    ITEM_DIFFICULTY_MAX_PARTY_IVS,
    ITEM_DIFFICULTY_SCALING_IVS,
    ITEM_DIFFICULTY_NO_EVS,
    ITEM_DIFFICULTY_SCALING_EVS,
    ITEM_DIFFICULTY_LESS_ESCAPES,
    ITEM_DIFFICULTY_ESCAPE_ROPE_DIG,
    ITEM_DIFFICULTY_EASY_CATCH,     // from the options menu (phase 8)
    ITEM_DIFFICULTY_LEVEL_SCALING,  // from the options menu (phase 8)
    ITEM_DIFFICULTY_NEXT,
    ITEM_DIFFICULTY_COUNT,
};

enum {
    ITEM_CHALLENGES_POKECENTER,
    ITEM_CHALLENGES_EXPENSIVE,
    ITEM_CHALLENGES_EVO_LIMIT,
    ITEM_CHALLENGES_ONE_TYPE,
    ITEM_CHALLENGES_BST_EQUALIZER,
    ITEM_CHALLENGES_MIRROR,
    ITEM_CHALLENGES_MIRROR_THIEF,
    ITEM_CHALLENGES_SAVE,
    ITEM_CHALLENGES_COUNT,
};

// Maximum items in any single tab
#define MAX_ITEMS_PER_TAB 20
// The per-tab tables are indexed by item id, so an item past the limit would
// write outside ChallengeMenuState.selections and sMidGameLockPolicy.
STATIC_ASSERT(ITEM_MODE_COUNT <= MAX_ITEMS_PER_TAB, ChallengeMenuModeTabTooLong);
STATIC_ASSERT(ITEM_RANDOM_COUNT <= MAX_ITEMS_PER_TAB, ChallengeMenuRandomizerTabTooLong);
STATIC_ASSERT(ITEM_NUZLOCKE_COUNT <= MAX_ITEMS_PER_TAB, ChallengeMenuNuzlockeTabTooLong);
STATIC_ASSERT(ITEM_DIFFICULTY_COUNT <= MAX_ITEMS_PER_TAB, ChallengeMenuDifficultyTabTooLong);
STATIC_ASSERT(ITEM_CHALLENGES_COUNT <= MAX_ITEMS_PER_TAB, ChallengeMenuChallengesTabTooLong);

// =============================================================================
// EWRAM state
// =============================================================================

struct ChallengeMenuState
{
    u8 currentTab;
    struct UiKitList cursors[TAB_COUNT];
    u8 selections[TAB_COUNT * MAX_ITEMS_PER_TAB];
};

static EWRAM_DATA struct ChallengeMenuState *sMenu = NULL;
static EWRAM_DATA bool8 sIsInitialSetup = FALSE;

// =============================================================================
// Mid-game lock policies
// =============================================================================

enum {
    LOCK_FREE,
    LOCK_ONEWAY_DOWN,
    LOCK_ONEWAY_UP,
    LOCK_FULL,
};

static const u8 sMidGameLockPolicy[TAB_COUNT * MAX_ITEMS_PER_TAB] = {
    // TAB_MODE — all free, the old FEATURES rows included
    // TAB_RANDOMIZER
    [TAB_RANDOMIZER * MAX_ITEMS_PER_TAB + ITEM_RANDOM_OFF_ON]      = LOCK_ONEWAY_DOWN,
    [TAB_RANDOMIZER * MAX_ITEMS_PER_TAB + ITEM_RANDOM_STARTER]     = LOCK_ONEWAY_DOWN,
    [TAB_RANDOMIZER * MAX_ITEMS_PER_TAB + ITEM_RANDOM_WILD_PKMN]   = LOCK_ONEWAY_DOWN,
    [TAB_RANDOMIZER * MAX_ITEMS_PER_TAB + ITEM_RANDOM_TRAINER]     = LOCK_ONEWAY_DOWN,
    [TAB_RANDOMIZER * MAX_ITEMS_PER_TAB + ITEM_RANDOM_STATIC]      = LOCK_ONEWAY_DOWN,
    [TAB_RANDOMIZER * MAX_ITEMS_PER_TAB + ITEM_RANDOM_LEGENDARIES] = LOCK_ONEWAY_DOWN,
    [TAB_RANDOMIZER * MAX_ITEMS_PER_TAB + ITEM_RANDOM_TYPE]        = LOCK_ONEWAY_DOWN,
    [TAB_RANDOMIZER * MAX_ITEMS_PER_TAB + ITEM_RANDOM_MOVES]       = LOCK_ONEWAY_DOWN,
    [TAB_RANDOMIZER * MAX_ITEMS_PER_TAB + ITEM_RANDOM_ABILITIES]   = LOCK_ONEWAY_DOWN,
    [TAB_RANDOMIZER * MAX_ITEMS_PER_TAB + ITEM_RANDOM_EVOLUTIONS]  = LOCK_ONEWAY_DOWN,
    [TAB_RANDOMIZER * MAX_ITEMS_PER_TAB + ITEM_RANDOM_EVO_METHODS] = LOCK_ONEWAY_DOWN,
    [TAB_RANDOMIZER * MAX_ITEMS_PER_TAB + ITEM_RANDOM_TYPE_EFFEC]  = LOCK_ONEWAY_DOWN,
    [TAB_RANDOMIZER * MAX_ITEMS_PER_TAB + ITEM_RANDOM_ITEMS]       = LOCK_ONEWAY_DOWN,
    [TAB_RANDOMIZER * MAX_ITEMS_PER_TAB + ITEM_RANDOM_CHAOS]       = LOCK_ONEWAY_DOWN,
    // MAP_BASED, SIMILAR and GEN_SCOPE are LOCK_FREE (default 0) -- GEN_SCOPE is
    // deliberately adjustable in both directions mid-run.
    // TAB_NUZLOCKE
    [TAB_NUZLOCKE * MAX_ITEMS_PER_TAB + ITEM_NUZLOCKE_NUZLOCKE]      = LOCK_ONEWAY_DOWN,
    [TAB_NUZLOCKE * MAX_ITEMS_PER_TAB + ITEM_NUZLOCKE_SPECIES_CLAUSE] = LOCK_ONEWAY_DOWN,
    [TAB_NUZLOCKE * MAX_ITEMS_PER_TAB + ITEM_NUZLOCKE_SHINY_CLAUSE]   = LOCK_ONEWAY_DOWN,
    [TAB_NUZLOCKE * MAX_ITEMS_PER_TAB + ITEM_NUZLOCKE_NICKNAMING]     = LOCK_ONEWAY_DOWN,
    [TAB_NUZLOCKE * MAX_ITEMS_PER_TAB + ITEM_NUZLOCKE_DELETION]       = LOCK_ONEWAY_DOWN,
    [TAB_NUZLOCKE * MAX_ITEMS_PER_TAB + ITEM_NUZLOCKE_RARE_CANDY]     = LOCK_FULL,
    // TAB_DIFFICULTY
    [TAB_DIFFICULTY * MAX_ITEMS_PER_TAB + ITEM_DIFFICULTY_PARTY_LIMIT]    = LOCK_ONEWAY_DOWN,
    [TAB_DIFFICULTY * MAX_ITEMS_PER_TAB + ITEM_DIFFICULTY_LEVEL_CAP]      = LOCK_ONEWAY_DOWN,
    [TAB_DIFFICULTY * MAX_ITEMS_PER_TAB + ITEM_DIFFICULTY_EXP_MULTIPLIER] = LOCK_FREE,
    [TAB_DIFFICULTY * MAX_ITEMS_PER_TAB + ITEM_DIFFICULTY_ITEM_PLAYER]    = LOCK_ONEWAY_DOWN,
    [TAB_DIFFICULTY * MAX_ITEMS_PER_TAB + ITEM_DIFFICULTY_ITEM_TRAINER]   = LOCK_FREE,
    [TAB_DIFFICULTY * MAX_ITEMS_PER_TAB + ITEM_DIFFICULTY_MAX_PARTY_IVS]  = LOCK_FREE,
    [TAB_DIFFICULTY * MAX_ITEMS_PER_TAB + ITEM_DIFFICULTY_SCALING_IVS]    = LOCK_ONEWAY_DOWN,
    [TAB_DIFFICULTY * MAX_ITEMS_PER_TAB + ITEM_DIFFICULTY_NO_EVS]         = LOCK_ONEWAY_DOWN,
    [TAB_DIFFICULTY * MAX_ITEMS_PER_TAB + ITEM_DIFFICULTY_SCALING_EVS]    = LOCK_ONEWAY_DOWN,
    [TAB_DIFFICULTY * MAX_ITEMS_PER_TAB + ITEM_DIFFICULTY_LESS_ESCAPES]   = LOCK_ONEWAY_DOWN,
    [TAB_DIFFICULTY * MAX_ITEMS_PER_TAB + ITEM_DIFFICULTY_ESCAPE_ROPE_DIG]= LOCK_ONEWAY_DOWN,
    // EASY CATCH and LEVEL SCALING were free in the options menu and stay free.
    [TAB_DIFFICULTY * MAX_ITEMS_PER_TAB + ITEM_DIFFICULTY_EASY_CATCH]     = LOCK_FREE,
    [TAB_DIFFICULTY * MAX_ITEMS_PER_TAB + ITEM_DIFFICULTY_LEVEL_SCALING]  = LOCK_FREE,
    // TAB_CHALLENGES
    [TAB_CHALLENGES * MAX_ITEMS_PER_TAB + ITEM_CHALLENGES_POKECENTER]    = LOCK_ONEWAY_DOWN,
    [TAB_CHALLENGES * MAX_ITEMS_PER_TAB + ITEM_CHALLENGES_EXPENSIVE]     = LOCK_ONEWAY_DOWN,
    [TAB_CHALLENGES * MAX_ITEMS_PER_TAB + ITEM_CHALLENGES_EVO_LIMIT]     = LOCK_ONEWAY_DOWN,
    [TAB_CHALLENGES * MAX_ITEMS_PER_TAB + ITEM_CHALLENGES_ONE_TYPE]      = LOCK_FREE,
    [TAB_CHALLENGES * MAX_ITEMS_PER_TAB + ITEM_CHALLENGES_BST_EQUALIZER] = LOCK_ONEWAY_DOWN,
    [TAB_CHALLENGES * MAX_ITEMS_PER_TAB + ITEM_CHALLENGES_MIRROR]        = LOCK_ONEWAY_DOWN,
    [TAB_CHALLENGES * MAX_ITEMS_PER_TAB + ITEM_CHALLENGES_MIRROR_THIEF]  = LOCK_ONEWAY_DOWN,
};

// =============================================================================
// Placeholder choice strings
// =============================================================================

// OFF first for the save polarity (zero = off), drawn as ON / OFF all the
// same (issue #159): see GetDisplayedChoices.
static const u8 *const sChoices_OffOn[] = {
    COMPOUND_STRING("OFF"),
    COMPOUND_STRING("ON"),
};

static const u8 *const sChoices_OnOff[] = {
    COMPOUND_STRING("ON"),
    COMPOUND_STRING("OFF"),
};

static const u8 *const sChoices_Gamemode[] = {
    COMPOUND_STRING("RECOMMENDED"),
    COMPOUND_STRING("CUSTOM"),
};

static const u8 *const sChoices_OriginalModern[] = {
    COMPOUND_STRING("ORIGINAL"),
    COMPOUND_STRING("MODERN"),
};


// =============================================================================
// Tab item tables — skeleton placeholders
// =============================================================================

static const u8 *const sDesc_Gamemode[] = {
    COMPOUND_STRING("Recommended settings."),
    COMPOUND_STRING("Choose your own rules."),
};
static const u8 *const sDesc_ModernMoves[] = {
    COMPOUND_STRING("Generation 3 LEARNSETS and EGG\n MOVES with no changes."),
    COMPOUND_STRING("Generation 7 LEARNSETS and EGG\n MOVES + minor changes."),
};
static const u8 *const sDesc_Synchronize[] = {
    COMPOUND_STRING("SYNCHRONIZE works as in GEN III.\n50% chance to copy nature."),
    COMPOUND_STRING("SYNCHRONIZE works as in GEN VIII+.\n100% chance to copy nature."),
};
static const u8 *const sDesc_Sturdy[] = {
    COMPOUND_STRING("STURDY works as in GEN III. Only\nnegates OHKO moves (GUILLOTINE, etc.)"),
    COMPOUND_STRING("STURDY works as in GEN V+.\n{PKMN} survive lethal hits with 1HP."),
};
static const u8 *const sDesc_NewCitrus[] = {
    COMPOUND_STRING("SITRUS BERRY restores 30HP.\nSame as GEN III."),
    COMPOUND_STRING("SITRUS BERRY restores 25% of\ntotal HP. Same as GEN IV and up."),
};
static const u8 *const sDesc_FairyTypes[] = {
    COMPOUND_STRING("FAIRY TYPE isn't added to {PKMN}\nthat got it in GEN VI."),
    COMPOUND_STRING("FAIRY TYPE is added / changed to\ncertain {PKMN}, as in GEN VI."),
};
static const u8 *const sDesc_LegAbilities[] = {
    COMPOUND_STRING("PRESSURE stays as the main\nability of some legendaries."),
    COMPOUND_STRING("Legendaries have PRESSURE changed\nfor a better ability."),
};
static const u8 *const sDesc_InfiniteTMs[] = {
    COMPOUND_STRING("TMs are not reusable.\nLike in the original."),
    COMPOUND_STRING("TMs are reusable."),
};
static const u8 *const sDesc_Mints[] = {
    COMPOUND_STRING("Mints are not available ingame until\nfinishing the game."),
    COMPOUND_STRING("Mints can be bought at the\nFLOWER SHOP after the 3rd badge."),
};
static const u8 *const sDesc_SurvivePoison[] = {
    COMPOUND_STRING("Your {PKMN} will faint if they are\nPOISONED."),
    COMPOUND_STRING("Your {PKMN} will survive the POISON\nstatus with 1HP."),
};
static const u8 *const sDesc_Split[] = {
    COMPOUND_STRING("PHYSICAL and SPECIAL MOVES\ndepend on the {PKMN} TYPE."),
    COMPOUND_STRING("PHYSICAL and SPECIAL MOVES\nare MOVE specific."),
};
static const u8 *const sChoices_Gen3Gen7[] = {
    COMPOUND_STRING("GEN 3"),
    COMPOUND_STRING("GEN 7"),
};
static const u8 *const sChoices_Gen3Gen1[] = {
    COMPOUND_STRING("GEN 3"),
    COMPOUND_STRING("GEN 1"),
};
static const u8 *const sDesc_GenOneRecharge[] = {
    COMPOUND_STRING("RECHARGE MOVES like HYPER BEAM will\nalways need to recharge after use."),
    COMPOUND_STRING("If a RECHARGE MOVE KO's the opponent,\nno recharge turn is needed."),
};
static const u8 *const sDesc_Next[] = {
    COMPOUND_STRING("Continue to the next page."),
};

// Formerly the FEATURES tab.
static const u8 *const sChoices_BanUnban[] = {
    COMPOUND_STRING("BAN"),
    COMPOUND_STRING("UNBAN"),
};

static const u8 *const sChoices_ShinyChance[] = {
    COMPOUND_STRING("8192"),
    COMPOUND_STRING("4096"),
    COMPOUND_STRING("2048"),
    COMPOUND_STRING("1024"),
    COMPOUND_STRING("512"),
};

static const u8 *const sDesc_ShinyChance[] = {
    COMPOUND_STRING("Very low chance of SHINY encounter.\nDefault chance from Generation III."),
    COMPOUND_STRING("Low chance of SHINY encounter.\nDefault chance from Generation VI+."),
    COMPOUND_STRING("Decent chance of SHINY encounter."),
    COMPOUND_STRING("High chance of SHINY encounter."),
    COMPOUND_STRING("Very high chance of SHINY encounter."),
};
static const u8 *const sDesc_ItemDrop[] = {
    COMPOUND_STRING("Wild {PKMN} items will be only\nobtainable via capture or THIEF."),
    COMPOUND_STRING("Wild {PKMN} will drop their hold\nitem after defeating them."),
};
static const u8 *const sDesc_FrontierBans[] = {
    COMPOUND_STRING("Powerful legendary {PKMN} are banned\nin the BATTLE FRONTIER. Default."),
    COMPOUND_STRING("All legendaries are allowed to\nparticipate in the BATTLE FRONTIER."),
};

static const struct SettingsItem sTabItems_Mode[] = {
    [ITEM_MODE_GAMEMODE] = {
        .name         = COMPOUND_STRING("Gamemode"),
        .descriptions = sDesc_Gamemode,
        .numChoices   = 2,
        .choiceNames  = sChoices_Gamemode,
    },
    [ITEM_MODE_MODERN_MOVES] = {
        .name         = COMPOUND_STRING("{PKMN} movepool"),
        .descriptions = sDesc_ModernMoves,
        .numChoices   = 2,
        .choiceNames  = sChoices_Gen3Gen7,
    },
    [ITEM_MODE_SYNCHRONIZE] = {
        .name         = COMPOUND_STRING("Synchronize"),
        .descriptions = sDesc_Synchronize,
        .numChoices   = 2,
        .choiceNames  = sChoices_OriginalModern,
    },
    [ITEM_MODE_STURDY] = {
        .name         = COMPOUND_STRING("Sturdy"),
        .descriptions = sDesc_Sturdy,
        .numChoices   = 2,
        .choiceNames  = sChoices_OriginalModern,
    },
    [ITEM_MODE_NEW_CITRUS] = {
        .name         = COMPOUND_STRING("Sitrus Berry"),
        .descriptions = sDesc_NewCitrus,
        .numChoices   = 2,
        .choiceNames  = sChoices_OriginalModern,
    },
    [ITEM_MODE_FAIRY_TYPES] = {
        .name         = COMPOUND_STRING("Add Fairy type"),
        .descriptions = sDesc_FairyTypes,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_MODE_LEGENDARY_ABILITIES] = {
        .name         = COMPOUND_STRING("Legen. abilities"),
        .descriptions = sDesc_LegAbilities,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_MODE_INFINITE_TMS] = {
        .name         = COMPOUND_STRING("Reusable TMs"),
        .descriptions = sDesc_InfiniteTMs,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_MODE_MINTS] = {
        .name         = COMPOUND_STRING("Nature Mints"),
        .descriptions = sDesc_Mints,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_MODE_SURVIVE_POISON] = {
        .name         = COMPOUND_STRING("Survive poison"),
        .descriptions = sDesc_SurvivePoison,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_MODE_SPLIT] = {
        .name         = COMPOUND_STRING("Phys/Sp split"),
        .descriptions = sDesc_Split,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_MODE_GEN_ONE_RECHARGE] = {
        .name         = COMPOUND_STRING("Recharge moves"),
        .descriptions = sDesc_GenOneRecharge,
        .numChoices   = 2,
        .choiceNames  = sChoices_Gen3Gen1,
    },
    [ITEM_MODE_SHINY_CHANCE] = {
        .name         = COMPOUND_STRING("Shiny chance"),
        .descriptions = sDesc_ShinyChance,
        .numChoices   = 5,
        .choiceNames  = sChoices_ShinyChance,
    },
    [ITEM_MODE_ITEM_DROP] = {
        .name         = COMPOUND_STRING("Item drop"),
        .descriptions = sDesc_ItemDrop,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_MODE_FRONTIER_BANS] = {
        .name         = COMPOUND_STRING("Frontier bans"),
        .descriptions = sDesc_FrontierBans,
        .numChoices   = 2,
        .choiceNames  = sChoices_BanUnban,
    },
    [ITEM_MODE_NEXT] = {
        .name         = COMPOUND_STRING("Next"),
        .descriptions = sDesc_Next,
        .numChoices   = 0,
        .choiceNames  = NULL,
    },
};

static const u8 *const sDesc_SaveExit[] = { COMPOUND_STRING("Save choices and continue...") };
const u8 gText_ConfirmChallenges[] = COMPOUND_STRING("Confirm your choices?");

// =============================================================================
// Choice strings — shared across tabs
// =============================================================================

static const u8 *const sChoices_OffRandom[] = {
    COMPOUND_STRING("OFF"),
    COMPOUND_STRING("RANDOM"),
};

static const u8 *const sChoices_GenScope[] = {
    COMPOUND_STRING("GEN 1-9"),
    COMPOUND_STRING("GEN 1-3"),
};

static const u8 *const sChoices_OffChaos[] = {
    COMPOUND_STRING("OFF"),
    COMPOUND_STRING("CHAOS"),
};

static const u8 *const sChoices_YesNo[] = {
    COMPOUND_STRING("YES"),
    COMPOUND_STRING("NO"),
};

static const u8 *const sChoices_Nuzlocke[] = {
    COMPOUND_STRING("OFF"),
    COMPOUND_STRING("EASY"),
    COMPOUND_STRING("NORMAL"),
    COMPOUND_STRING("HARD"),
};

static const u8 *const sChoices_CemeteryRelease[] = {
    COMPOUND_STRING("CEMETERY"),
    COMPOUND_STRING("RELEASE"),
};

static const u8 *const sChoices_PartyLimit[] = {
    COMPOUND_STRING("OFF"),
    COMPOUND_STRING("5"),
    COMPOUND_STRING("4"),
    COMPOUND_STRING("3"),
    COMPOUND_STRING("2"),
    COMPOUND_STRING("1"),
};

static const u8 *const sChoices_LevelCap[] = {
    COMPOUND_STRING("OFF"),
    COMPOUND_STRING("NORMAL"),
    COMPOUND_STRING("HARD"),
};

static const u8 *const sChoices_ExpMult[] = {
    COMPOUND_STRING("x1.0"),
    COMPOUND_STRING("x1.5"),
    COMPOUND_STRING("x2.0"),
    COMPOUND_STRING("x0.0"),
};

static const u8 *const sChoices_TrainerIVs[] = {
    COMPOUND_STRING("OFF"),
    COMPOUND_STRING("SCALE"),
    COMPOUND_STRING("HARD"),
};

static const u8 *const sChoices_TrainerEVs[] = {
    COMPOUND_STRING("OFF"),
    COMPOUND_STRING("SCALE"),
    COMPOUND_STRING("HARD"),
    COMPOUND_STRING("EXTREM"),
};

static const u8 *const sChoices_PlayerIVs[] = {
    COMPOUND_STRING("YES"),
    COMPOUND_STRING("NO"),
    COMPOUND_STRING("NO (HP)"),
};

static const u8 *const sChoices_PkmnCenter[] = {
    COMPOUND_STRING("YES"),
    COMPOUND_STRING("NO"),
};

static const u8 *const sChoices_Expensive[] = {
    COMPOUND_STRING("OFF"),
    COMPOUND_STRING("x5"),
    COMPOUND_STRING("x10"),
    COMPOUND_STRING("x50!"),
};

static const u8 *const sChoices_EvoLimit[] = {
    COMPOUND_STRING("OFF"),
    COMPOUND_STRING("FIRST"),
    COMPOUND_STRING("ALL"),
};

static const u8 *const sChoices_BstEqual[] = {
    COMPOUND_STRING("OFF"),
    COMPOUND_STRING("100"),
    COMPOUND_STRING("255"),
    COMPOUND_STRING("500"),
};


// =============================================================================
// RANDOMIZER descriptions + table
// =============================================================================

static const u8 *const sDesc_RandomOffOn[] = {
    COMPOUND_STRING("Game will not be randomized."),
    COMPOUND_STRING("Play the game randomized.\nSettings below!"),
};
static const u8 *const sDesc_RandomStarter[] = {
    COMPOUND_STRING("Standard starter {PKMN}."),
    COMPOUND_STRING("Randomize starter {PKMN}."),
};
static const u8 *const sDesc_RandomWild[] = {
    COMPOUND_STRING("Same wild encounter as in the\nbase game."),
    COMPOUND_STRING("Randomize wild {PKMN}."),
};
static const u8 *const sDesc_RandomMapBased[] = {
    COMPOUND_STRING("Wild encounters are fully random\nevery time."),
    COMPOUND_STRING("Wild encounters are seeded per map.\nSame area always has the same {PKMN}."),
};
static const u8 *const sDesc_RandomTrainer[] = {
    COMPOUND_STRING("Trainer will have their expected\nparty."),
    COMPOUND_STRING("Randomize enemy trainer parties."),
};
static const u8 *const sDesc_RandomStatic[] = {
    COMPOUND_STRING("Static encounters will be the same\nas in the base game."),
    COMPOUND_STRING("Named {PKMN}, casino {PKMN}, roamers, and\nsome other special {PKMN} won't change."),
};
static const u8 *const sDesc_RandomSimilar[] = {
    COMPOUND_STRING("{PKMN} replaced with similar tiered\nones. Currently based on evo stages."),
    COMPOUND_STRING("Distribution of {PKMN} not balanced\naround their strength!"),
};
static const u8 *const sDesc_RandomLegendaries[] = {
    COMPOUND_STRING("Legendary {PKMN} will not be\nincluded and randomized."),
    COMPOUND_STRING("Include legendary {PKMN} in\nrandomization!"),
};
static const u8 *const sDesc_RandomGenScope[] = {
    COMPOUND_STRING("Randomize into {PKMN} from every\ngeneration."),
    COMPOUND_STRING("Only GEN 1-3 {PKMN} and their\ncross-gen evolutions."),
};
static const u8 *const sDesc_RandomType[] = {
    COMPOUND_STRING("{PKMN} types stay the same as in\nthe base game."),
    COMPOUND_STRING("Randomize all {PKMN} types."),
};
static const u8 *const sDesc_RandomMoves[] = {
    COMPOUND_STRING("{PKMN} moves stay the same as in\nthe base game."),
    COMPOUND_STRING("Randomize all {PKMN} moves."),
};
static const u8 *const sDesc_RandomAbilities[] = {
    COMPOUND_STRING("{PKMN} abilities stay the same as\nin the base game."),
    COMPOUND_STRING("Randomize all {PKMN} abilities."),
};
static const u8 *const sDesc_RandomEvolutions[] = {
    COMPOUND_STRING("{PKMN} evolutions stay the same as\nin the base game."),
    COMPOUND_STRING("Randomize all {PKMN} evolutions."),
};
static const u8 *const sDesc_RandomEvoMethods[] = {
    COMPOUND_STRING("The {PKMN} that can potentially\nevolve are unchanged."),
    COMPOUND_STRING("Randomize evolution lines. Allows\nnew evolution lines to occur!"),
};
static const u8 *const sDesc_RandomTypeEffec[] = {
    COMPOUND_STRING("Type effectiveness chart will remain\nthe same as in the base game."),
    COMPOUND_STRING("Randomize type effectiveness.\nWARNING: CAN BE BUGGY!"),
};
static const u8 *const sDesc_RandomItems[] = {
    COMPOUND_STRING("All found or received items are the\nsame as in the base game."),
    COMPOUND_STRING("Randomize found, hidden and received\nitems. KEY items are excluded!"),
};
static const u8 *const sDesc_RandomChaos[] = {
    COMPOUND_STRING("Chaos mode disabled."),
    COMPOUND_STRING("Every above chosen option will be\nvery chaotic. NOT recommended!"),
};
static const u8 *const sDesc_RandomNext[] = {
    COMPOUND_STRING("Continue to Nuzlocke options."),
};

static const struct SettingsItem sTabItems_Randomizer[] = {
    [ITEM_RANDOM_OFF_ON] = {
        .name         = COMPOUND_STRING("Randomizer"),
        .descriptions = sDesc_RandomOffOn,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffRandom,
    },
    [ITEM_RANDOM_STARTER] = {
        .name         = COMPOUND_STRING("Starter {PKMN}"),
        .descriptions = sDesc_RandomStarter,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffRandom,
    },
    [ITEM_RANDOM_WILD_PKMN] = {
        .name         = COMPOUND_STRING("Wild {PKMN}"),
        .descriptions = sDesc_RandomWild,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffRandom,
    },
    [ITEM_RANDOM_MAP_BASED] = {
        .name         = COMPOUND_STRING("Map seeded"),
        .descriptions = sDesc_RandomMapBased,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_RANDOM_TRAINER] = {
        .name         = COMPOUND_STRING("Trainer"),
        .descriptions = sDesc_RandomTrainer,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffRandom,
    },
    [ITEM_RANDOM_STATIC] = {
        .name         = COMPOUND_STRING("Static {PKMN}"),
        .descriptions = sDesc_RandomStatic,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffRandom,
    },
    [ITEM_RANDOM_SIMILAR] = {
        .name         = COMPOUND_STRING("Balancing"),
        .descriptions = sDesc_RandomSimilar,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_RANDOM_LEGENDARIES] = {
        .name         = COMPOUND_STRING("Legendaries"),
        .descriptions = sDesc_RandomLegendaries,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_RANDOM_GEN_SCOPE] = {
        .name         = COMPOUND_STRING("Gen scope"),
        .descriptions = sDesc_RandomGenScope,
        .numChoices   = 2,
        .choiceNames  = sChoices_GenScope,
    },
    [ITEM_RANDOM_TYPE] = {
        .name         = COMPOUND_STRING("Type"),
        .descriptions = sDesc_RandomType,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffRandom,
    },
    [ITEM_RANDOM_MOVES] = {
        .name         = COMPOUND_STRING("Moves"),
        .descriptions = sDesc_RandomMoves,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffRandom,
    },
    [ITEM_RANDOM_ABILITIES] = {
        .name         = COMPOUND_STRING("Abilities"),
        .descriptions = sDesc_RandomAbilities,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffRandom,
    },
    [ITEM_RANDOM_EVOLUTIONS] = {
        .name         = COMPOUND_STRING("Evolutions"),
        .descriptions = sDesc_RandomEvolutions,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffRandom,
    },
    [ITEM_RANDOM_EVO_METHODS] = {
        .name         = COMPOUND_STRING("Evo lines"),
        .descriptions = sDesc_RandomEvoMethods,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffRandom,
    },
    [ITEM_RANDOM_TYPE_EFFEC] = {
        .name         = COMPOUND_STRING("Effectiveness"),
        .descriptions = sDesc_RandomTypeEffec,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffRandom,
    },
    [ITEM_RANDOM_ITEMS] = {
        .name         = COMPOUND_STRING("Items"),
        .descriptions = sDesc_RandomItems,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffRandom,
    },
    [ITEM_RANDOM_CHAOS] = {
        .name         = COMPOUND_STRING("Chaos mode"),
        .descriptions = sDesc_RandomChaos,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffChaos,
    },
    [ITEM_RANDOM_NEXT] = {
        .name         = COMPOUND_STRING("Next"),
        .descriptions = sDesc_RandomNext,
        .numChoices   = 0,
        .choiceNames  = NULL,
    },
};

// =============================================================================
// NUZLOCKE descriptions + table
// =============================================================================

static const u8 *const sDesc_Nuzlocke[] = {
    COMPOUND_STRING("Nuzlocke mode is disabled."),
    COMPOUND_STRING("Fainted {PKMN} can't be used anymore!\nNo more rules are enforced."),
    COMPOUND_STRING("One catch per route! Fainted {PKMN}\ncan't be used anymore."),
    COMPOUND_STRING("Same rules as NORMAL but also\ndeletes SAVE on battle loss!"),
};
static const u8 *const sDesc_SpeciesClause[] = {
    COMPOUND_STRING("Only not prior caught {PKMN} count\nas first encounter. RECOMMENDED!"),
    COMPOUND_STRING("The player always has to catch the\nfirst {PKMN} per route."),
};
static const u8 *const sDesc_ShinyClause[] = {
    COMPOUND_STRING("The player can always catch shiny\n{PKMN}. RECOMMENDED!"),
    COMPOUND_STRING("The player can only catch a shiny\n{PKMN} if it's the first encounter."),
};
static const u8 *const sDesc_Nicknaming[] = {
    COMPOUND_STRING("Forces the player to nickname every\n{PKMN}. RECOMMENDED!"),
    COMPOUND_STRING("Nicknames are optional."),
};
static const u8 *const sDesc_Deletion[] = {
    COMPOUND_STRING("Fainted {PKMN} are sent to the PC\nafter battle and can't be retrieved."),
    COMPOUND_STRING("Fainted {PKMN} are released after\nbattle!"),
};
static const u8 *const sDesc_RareCandy[] = {
    COMPOUND_STRING("Infinite Rare Candy will be in the\nplayer's PC at game start."),
    COMPOUND_STRING("Player will not have access to\nInfinite Rare Candy."),
};
static const u8 *const sDesc_NuzlockeNext[] = {
    COMPOUND_STRING("Continue to difficulty options."),
};

static const struct SettingsItem sTabItems_Nuzlocke[] = {
    [ITEM_NUZLOCKE_NUZLOCKE] = {
        .name         = COMPOUND_STRING("Nuzlocke"),
        .descriptions = sDesc_Nuzlocke,
        .numChoices   = 4,
        .choiceNames  = sChoices_Nuzlocke,
    },
    [ITEM_NUZLOCKE_SPECIES_CLAUSE] = {
        .name         = COMPOUND_STRING("Dupes clause"),
        .descriptions = sDesc_SpeciesClause,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_NUZLOCKE_SHINY_CLAUSE] = {
        .name         = COMPOUND_STRING("Shiny clause"),
        .descriptions = sDesc_ShinyClause,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_NUZLOCKE_NICKNAMING] = {
        .name         = COMPOUND_STRING("Nicknames"),
        .descriptions = sDesc_Nicknaming,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_NUZLOCKE_DELETION] = {
        .name         = COMPOUND_STRING("Fainting"),
        .descriptions = sDesc_Deletion,
        .numChoices   = 2,
        .choiceNames  = sChoices_CemeteryRelease,
    },
    [ITEM_NUZLOCKE_RARE_CANDY] = {
        .name         = COMPOUND_STRING("Inf. Rare Candy"),
        .descriptions = sDesc_RareCandy,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_NUZLOCKE_NEXT] = {
        .name         = COMPOUND_STRING("Next"),
        .descriptions = sDesc_NuzlockeNext,
        .numChoices   = 0,
        .choiceNames  = NULL,
    },
};

// =============================================================================
// DIFFICULTY descriptions + table
// =============================================================================

static const u8 sText_Desc_PartyLimit[] = _("Limits the amount of {PKMN} in the\nparty. 1 has visual bugs in DOUBLES.");
static const u8 *const sDesc_PartyLimit[] = {
    sText_Desc_PartyLimit, sText_Desc_PartyLimit, sText_Desc_PartyLimit,
    sText_Desc_PartyLimit, sText_Desc_PartyLimit, sText_Desc_PartyLimit,
};
static const u8 *const sDesc_LevelCap[] = {
    COMPOUND_STRING("No level cap. Overleveling possible."),
    COMPOUND_STRING("Maximum level is based on the next\ngym's highest {PKMN} level."),
    COMPOUND_STRING("Maximum level is based on the next\ngym's lowest {PKMN} level."),
};
static const u8 *const sDesc_ExpMult[] = {
    COMPOUND_STRING("{PKMN} gain normal EXP. Points.\nStacks with HARD MODE EXP."),
    COMPOUND_STRING("{PKMN} gain 50 percent more EXP.\nPoints! Stacks with HARD MODE EXP."),
    COMPOUND_STRING("{PKMN} gain double EXP. Points!\nStacks with HARD MODE EXP."),
    COMPOUND_STRING("{PKMN} gain ZERO EXP. Points!!!\nApplies to HARD MODE EXP. as well."),
};
static const u8 *const sDesc_ItemPlayer[] = {
    COMPOUND_STRING("The player can use battle items."),
    COMPOUND_STRING("The player can NOT use battle items.\nHold items are allowed!"),
};
static const u8 *const sDesc_ItemTrainer[] = {
    COMPOUND_STRING("Enemy trainers can use battle items."),
    COMPOUND_STRING("Enemy trainers can NOT use battle\nitems."),
};
static const u8 *const sDesc_NoEVs[] = {
    COMPOUND_STRING("The player's {PKMN} gain effort\nvalues as expected."),
    COMPOUND_STRING("The player's {PKMN} do NOT gain any\neffort values!"),
};
static const u8 *const sDesc_ScalingIVs[] = {
    COMPOUND_STRING("The {PKMN} of enemy Trainer have\nthe expected IVs."),
    COMPOUND_STRING("The IVs of Trainer {PKMN} increase\nwith gym badges!"),
    COMPOUND_STRING("All Trainer {PKMN} have perfect IVs!"),
};
static const u8 *const sDesc_ScalingEVs[] = {
    COMPOUND_STRING("The {PKMN} of enemy Trainer have\nno EVs."),
    COMPOUND_STRING("The EVs of Trainer {PKMN} increase\nwith gym badges!"),
    COMPOUND_STRING("All Trainer {PKMN} have high EVs!"),
    COMPOUND_STRING("All Trainer {PKMN} have 252 EVs!\nVery Hard!"),
};
static const u8 *const sDesc_MaxPartyIVs[] = {
    COMPOUND_STRING("Your {PKMN} have the expected IVs\n(between 0 and 31)."),
    COMPOUND_STRING("The IVs of your {PKMN} are set\nalways to the maximum (31)."),
    COMPOUND_STRING("IVs are set between 30 and 31 to\nallow different Hidden Powers."),
};
static const u8 *const sDesc_LessEscapes[] = {
    COMPOUND_STRING("The player can easily run away from\nbattles, as usual."),
    COMPOUND_STRING("The player can't easily run away\nfrom battles. Use repels!"),
};
static const u8 *const sDesc_EscapeRopeDig[] = {
    COMPOUND_STRING("ESCAPE ROPE and DIG can be used to\nexit dungeons."),
    COMPOUND_STRING("ESCAPE ROPE and DIG can't be used\nto exit dungeons."),
};
// Moved here from the options menu (phase 8).
static const u8 *const sDesc_GuaranteedCatch[] = {
    COMPOUND_STRING("Wild {PKMN} are caught at the\nnormal rate."),
    COMPOUND_STRING("Every Ball catches a wild {PKMN}\nwithout fail."),
};
static const u8 *const sDesc_LevelScaling[] = {
    COMPOUND_STRING("Trainers and wild {PKMN} keep the\nlevels they always had."),
    COMPOUND_STRING("Trainers and wild {PKMN} rise to your\nteam's level, wild ones by 15 at most."),
};
static const u8 *const sDesc_DifficultyNext[] = {
    COMPOUND_STRING("Continue to challenge options."),
};

static const struct SettingsItem sTabItems_Difficulty[] = {
    [ITEM_DIFFICULTY_PARTY_LIMIT] = {
        .name         = COMPOUND_STRING("Party limit"),
        .descriptions = sDesc_PartyLimit,
        .numChoices   = 6,
        .choiceNames  = sChoices_PartyLimit,
    },
    [ITEM_DIFFICULTY_LEVEL_CAP] = {
        .name         = COMPOUND_STRING("Level cap"),
        .descriptions = sDesc_LevelCap,
        .numChoices   = 3,
        .choiceNames  = sChoices_LevelCap,
    },
    [ITEM_DIFFICULTY_EXP_MULTIPLIER] = {
        .name         = COMPOUND_STRING("Exp. multiplier"),
        .descriptions = sDesc_ExpMult,
        .numChoices   = 4,
        .choiceNames  = sChoices_ExpMult,
    },
    [ITEM_DIFFICULTY_ITEM_PLAYER] = {
        .name         = COMPOUND_STRING("Player items"),
        .descriptions = sDesc_ItemPlayer,
        .numChoices   = 2,
        .choiceNames  = sChoices_YesNo,
    },
    [ITEM_DIFFICULTY_ITEM_TRAINER] = {
        .name         = COMPOUND_STRING("Trainer items"),
        .descriptions = sDesc_ItemTrainer,
        .numChoices   = 2,
        .choiceNames  = sChoices_YesNo,
    },
    [ITEM_DIFFICULTY_MAX_PARTY_IVS] = {
        .name         = COMPOUND_STRING("Player IVs"),
        .descriptions = sDesc_MaxPartyIVs,
        .numChoices   = 3,
        .choiceNames  = sChoices_PlayerIVs,
    },
    [ITEM_DIFFICULTY_SCALING_IVS] = {
        .name         = COMPOUND_STRING("Trainer IVs"),
        .descriptions = sDesc_ScalingIVs,
        .numChoices   = 3,
        .choiceNames  = sChoices_TrainerIVs,
    },
    [ITEM_DIFFICULTY_NO_EVS] = {
        .name         = COMPOUND_STRING("Player EVs"),
        .descriptions = sDesc_NoEVs,
        .numChoices   = 2,
        .choiceNames  = sChoices_YesNo,
    },
    [ITEM_DIFFICULTY_SCALING_EVS] = {
        .name         = COMPOUND_STRING("Trainer EVs"),
        .descriptions = sDesc_ScalingEVs,
        .numChoices   = 4,
        .choiceNames  = sChoices_TrainerEVs,
    },
    [ITEM_DIFFICULTY_LESS_ESCAPES] = {
        .name         = COMPOUND_STRING("Less escapes"),
        .descriptions = sDesc_LessEscapes,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_DIFFICULTY_ESCAPE_ROPE_DIG] = {
        .name         = COMPOUND_STRING("Esc. Rope / Dig"),
        .descriptions = sDesc_EscapeRopeDig,
        .numChoices   = 2,
        .choiceNames  = sChoices_YesNo,
    },
    [ITEM_DIFFICULTY_EASY_CATCH] = {
        .name         = COMPOUND_STRING("Easy catch"),
        .descriptions = sDesc_GuaranteedCatch,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_DIFFICULTY_LEVEL_SCALING] = {
        .name         = COMPOUND_STRING("Level scaling"),
        .descriptions = sDesc_LevelScaling,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_DIFFICULTY_NEXT] = {
        .name         = COMPOUND_STRING("Next"),
        .descriptions = sDesc_DifficultyNext,
        .numChoices   = 0,
        .choiceNames  = NULL,
    },
};

// =============================================================================
// CHALLENGES descriptions + table
// =============================================================================

static const u8 *const sDesc_Pokecenter[] = {
    COMPOUND_STRING("The player can visit {PKMN}centers\nand other locations to heal."),
    COMPOUND_STRING("The player CAN'T visit {PKMN}centers\nor other locations to heal."),
};
static const u8 *const sDesc_Expensive[] = {
    COMPOUND_STRING("Everything has the usual cost."),
    COMPOUND_STRING("Everything is 5 times more\nexpensive!"),
    COMPOUND_STRING("Everything is 10 times more\nexpensive! Good ol' capitalism."),
    COMPOUND_STRING("Everything is 50 times more\nexpensive! Ultra capitalism!"),
};
static const u8 *const sDesc_EvoLimit[] = {
    COMPOUND_STRING("{PKMN} evolve as expected."),
    COMPOUND_STRING("{PKMN} can only evolve into their\nfirst evolution."),
    COMPOUND_STRING("{PKMN} can NOT evolve at all!"),
};
#define NUM_ONE_TYPE_CHOICES 20
#define EVO_LINE_TYPE_SEARCH_DEPTH 4 // deepest evolution chain worth walking

static const u8 sText_Desc_OneType[] = _("Allow only one {PKMN} type the\nplayer can capture and use.");
static const u8 *const sDesc_OneType[] = {
    sText_Desc_OneType, sText_Desc_OneType, sText_Desc_OneType, sText_Desc_OneType,
    sText_Desc_OneType, sText_Desc_OneType, sText_Desc_OneType, sText_Desc_OneType,
    sText_Desc_OneType, sText_Desc_OneType, sText_Desc_OneType, sText_Desc_OneType,
    sText_Desc_OneType, sText_Desc_OneType, sText_Desc_OneType, sText_Desc_OneType,
    sText_Desc_OneType, sText_Desc_OneType, sText_Desc_OneType, sText_Desc_OneType,
};
static const u8 *const sDesc_BstEqualizer[] = {
    COMPOUND_STRING("All {PKMN} have their original\nbase stats."),
    COMPOUND_STRING("{PKMN} stats are calculated with\n100 of each base stat."),
    COMPOUND_STRING("{PKMN} stats are calculated with\n255 of each base stat."),
    COMPOUND_STRING("{PKMN} stats are calculated with\n500 of each base stat."),
};
static const u8 *const sDesc_Mirror[] = {
    COMPOUND_STRING("The player uses their own party."),
    COMPOUND_STRING("In Trainer battles, the player gets\na copy of the enemy's party!"),
};
static const u8 *const sDesc_MirrorThief[] = {
    COMPOUND_STRING("The player gets their own party\nback after battles."),
    COMPOUND_STRING("The player keeps the enemies party\nafter battle!"),
};

static const struct SettingsItem sTabItems_Challenges[] = {
    [ITEM_CHALLENGES_POKECENTER] = {
        .name         = COMPOUND_STRING("{PKMN}Center"),
        .descriptions = sDesc_Pokecenter,
        .numChoices   = 2,
        .choiceNames  = sChoices_PkmnCenter,
    },
    [ITEM_CHALLENGES_EXPENSIVE] = {
        .name         = COMPOUND_STRING("Ultra expensive!"),
        .descriptions = sDesc_Expensive,
        .numChoices   = 4,
        .choiceNames  = sChoices_Expensive,
    },
    [ITEM_CHALLENGES_EVO_LIMIT] = {
        .name         = COMPOUND_STRING("Evo limit"),
        .descriptions = sDesc_EvoLimit,
        .numChoices   = 3,
        .choiceNames  = sChoices_EvoLimit,
    },
    [ITEM_CHALLENGES_ONE_TYPE] = {
        .name         = COMPOUND_STRING("One type only"),
        .descriptions = sDesc_OneType,
        .numChoices   = NUM_ONE_TYPE_CHOICES,
        .choiceNames  = NULL,
    },
    [ITEM_CHALLENGES_BST_EQUALIZER] = {
        .name         = COMPOUND_STRING("BST equalizer"),
        .descriptions = sDesc_BstEqualizer,
        .numChoices   = 4,
        .choiceNames  = sChoices_BstEqual,
    },
    [ITEM_CHALLENGES_MIRROR] = {
        .name         = COMPOUND_STRING("Mirror mode"),
        .descriptions = sDesc_Mirror,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_CHALLENGES_MIRROR_THIEF] = {
        .name         = COMPOUND_STRING("Mirror thief"),
        .descriptions = sDesc_MirrorThief,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_CHALLENGES_SAVE] = {
        .name         = COMPOUND_STRING("Save"),
        .descriptions = sDesc_SaveExit,
        .numChoices   = 0,
        .choiceNames  = NULL,
    },
};

// =============================================================================
// Per-tab metadata
// =============================================================================

const struct SettingsTab gChallengeMenuTabs[TAB_COUNT] = {
    [TAB_MODE]       = { COMPOUND_STRING("Mode"),       sTabItems_Mode,       ITEM_MODE_COUNT },
    [TAB_RANDOMIZER] = { COMPOUND_STRING("Randomizer"), sTabItems_Randomizer, ITEM_RANDOM_COUNT },
    [TAB_NUZLOCKE]   = { COMPOUND_STRING("Nuzlocke"),   sTabItems_Nuzlocke,   ITEM_NUZLOCKE_COUNT },
    [TAB_DIFFICULTY] = { COMPOUND_STRING("Difficulty"),  sTabItems_Difficulty, ITEM_DIFFICULTY_COUNT },
    [TAB_CHALLENGES] = { COMPOUND_STRING("Challenges"), sTabItems_Challenges, ITEM_CHALLENGES_COUNT },
};

static void Task_FadeIn(u8 taskId);
static void Task_ProcessInput(u8 taskId);
static void Task_Save(u8 taskId);
static void Task_ConfirmSave(u8 taskId);
static void Task_ConfirmSaveYes(u8 taskId);
static void Task_ConfirmSaveNo(u8 taskId);
static void Task_FadeOut(u8 taskId);

// =============================================================================
// Helpers
// =============================================================================

static u8 *GetSelectionPtr(u8 tab, u8 itemIndex)
{
    return &sMenu->selections[tab * MAX_ITEMS_PER_TAB + itemIndex];
}

static const struct SettingsItem *GetCurrentTabItems(void)
{
    return gChallengeMenuTabs[sMenu->currentTab].items;
}

static u32 GetSelectedItem(void)
{
    return UiKitList_GetSelected(&sMenu->cursors[sMenu->currentTab]);
}

// =============================================================================
// Conditions / presets
// =============================================================================

static u8 GetLockPolicy(u8 tab, u8 itemIndex)
{
    if (sIsInitialSetup)
        return LOCK_FREE;
    return sMidGameLockPolicy[tab * MAX_ITEMS_PER_TAB + itemIndex];
}

static bool8 CheckConditions(u8 tab, u8 itemIndex)
{
    if (GetLockPolicy(tab, itemIndex) == LOCK_FULL)
        return FALSE;

    switch (tab)
    {
    case TAB_MODE:
        switch (itemIndex)
        {
        case ITEM_MODE_GAMEMODE:
        case ITEM_MODE_NEXT:
        // The old FEATURES rows are not part of the RECOMMENDED preset.
        case ITEM_MODE_SHINY_CHANCE:
        case ITEM_MODE_ITEM_DROP:
        case ITEM_MODE_FRONTIER_BANS:
            return TRUE;
        case ITEM_MODE_FAIRY_TYPES:
            // Lock Fairy Type enabled if Fairy One Type Challenge enabled, otherwise fall through
            if (*GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_ONE_TYPE) == (TYPE_FAIRY - 2))
                return FALSE;
        default:
            return *GetSelectionPtr(TAB_MODE, ITEM_MODE_GAMEMODE) == 1; // CUSTOM
        }
    case TAB_RANDOMIZER:
    {
        u8 masterOn = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_OFF_ON);
        bool8 anyPkmn = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_WILD_PKMN)
                      || *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_STARTER)
                      || *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_TRAINER)
                      || *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_STATIC);
        switch (itemIndex)
        {
        case ITEM_RANDOM_OFF_ON:
        case ITEM_RANDOM_NEXT:
            return TRUE;
        case ITEM_RANDOM_MAP_BASED:
            return masterOn && *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_WILD_PKMN);
        case ITEM_RANDOM_SIMILAR:
            return masterOn && anyPkmn && !(*GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_CHAOS));
        case ITEM_RANDOM_LEGENDARIES:
        case ITEM_RANDOM_GEN_SCOPE:
            return masterOn && anyPkmn;
        case ITEM_RANDOM_CHAOS:
            return masterOn && (anyPkmn
                || *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_TYPE)
                || *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_MOVES)
                || *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_ABILITIES)
                || *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_EVOLUTIONS)
                || *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_EVO_METHODS)
                || *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_TYPE_EFFEC));
        default:
            return masterOn;
        }
    }
    case TAB_NUZLOCKE:
    {
        u8 nuzSel = *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_NUZLOCKE);
        switch (itemIndex)
        {
        case ITEM_NUZLOCKE_NUZLOCKE:
        case ITEM_NUZLOCKE_NEXT:
            return TRUE;
        case ITEM_NUZLOCKE_RARE_CANDY:
            return nuzSel > 0;
        default:
            if (nuzSel == 1) // EASY — lock all sub-options except RARE_CANDY
                return FALSE;
            return nuzSel > 0;
        }
    }
    case TAB_CHALLENGES:
        switch (itemIndex)
        {
        case ITEM_CHALLENGES_MIRROR_THIEF:
            return *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_MIRROR) == 1;
        default:
            return TRUE;
        }
    default:
        return TRUE;
    }
}

static void ApplyRecommendedPresets(void)
{
    // When RECOMMENDED is selected, force all mode options to their "on/new" values
    *GetSelectionPtr(TAB_MODE, ITEM_MODE_MODERN_MOVES)       = 1; // ON
    *GetSelectionPtr(TAB_MODE, ITEM_MODE_SYNCHRONIZE)        = 1; // NEW
    *GetSelectionPtr(TAB_MODE, ITEM_MODE_STURDY)             = 1; // NEW
    *GetSelectionPtr(TAB_MODE, ITEM_MODE_NEW_CITRUS)         = 1; // NEW
    *GetSelectionPtr(TAB_MODE, ITEM_MODE_FAIRY_TYPES)        = 1; // ON
    *GetSelectionPtr(TAB_MODE, ITEM_MODE_LEGENDARY_ABILITIES)= 1; // ON
    *GetSelectionPtr(TAB_MODE, ITEM_MODE_INFINITE_TMS)       = 1; // ON
    *GetSelectionPtr(TAB_MODE, ITEM_MODE_MINTS)              = 1; // ON
    *GetSelectionPtr(TAB_MODE, ITEM_MODE_SURVIVE_POISON)     = 1; // ON
    *GetSelectionPtr(TAB_MODE, ITEM_MODE_SPLIT)              = 1; // ON
    *GetSelectionPtr(TAB_MODE, ITEM_MODE_GEN_ONE_RECHARGE)   = 0; // GEN 3
}

// =============================================================================
// Drawing
// =============================================================================

// Every ON / OFF row shows ON on the left, as in the options menu (issue
// #159). sChoices_OffOn rows are drawn swapped: the stored index, the
// descriptions (indexed by value), the presets and the one-way locks of the
// PC (they compare values) stay as they were. OFF / RANDOM and OFF / CHAOS
// keep OFF first: they are not ON / OFF rows.
static const u8 *const *GetDisplayedChoices(const u8 *const *choices, u8 *sel)
{
    if (choices != sChoices_OffOn)
        return choices;
    *sel = 1 - *sel;
    return sChoices_OnOff;
}

// The rows of ONE TYPE ONLY: the types without Mystery, then RANDOM and OFF.
const u8 *ChallengeMenu_GetOneTypeName(u32 sel)
{
    static const u8 sText_Random[] = _("RANDOM");
    static const u8 sText_Off[] = _("OFF");

    if (sel > 18)
        return sText_Off;
    if (sel == 18)
        return sText_Random;
    if (sel >= 9)
        return gTypesInfo[sel + 2].name;
    return gTypesInfo[sel + 1].name;
}

static void GetRow(u32 itemId, struct SettingsRow *row, u8 *buffer)
{
    const struct SettingsItem *item = &GetCurrentTabItems()[itemId];
    u8 sel = *GetSelectionPtr(sMenu->currentTab, itemId);

    row->name = item->name;
    row->locked = !CheckConditions(sMenu->currentTab, itemId);

    // ONE_TYPE draws type names dynamically instead of using choiceNames
    if (sMenu->currentTab == TAB_CHALLENGES && itemId == ITEM_CHALLENGES_ONE_TYPE)
    {
        row->single = ChallengeMenu_GetOneTypeName(sel);
        row->choices = &row->single;
        row->choiceCount = 1;
        return;
    }

    if (sel >= item->numChoices)
        sel = 0;
    row->choices = GetDisplayedChoices(item->choiceNames, &sel);
    row->choiceCount = item->numChoices;
    row->chosen = sel;
}

static void DrawDescription(void)
{
    u32 itemIndex = GetSelectedItem();
    const struct SettingsItem *item = &GetCurrentTabItems()[itemIndex];
    u8 sel = *GetSelectionPtr(sMenu->currentTab, itemIndex);

    if (sel >= item->numChoices)
        sel = 0;
    SettingsScreen_DrawDescription(item->descriptions[sel]);
}

static const u8 *GetHints(void)
{
    static const u8 sFirst[] = _("{R_BUTTON} Page");
    static const u8 sFirstCancel[] = _("{R_BUTTON} Page   {B_BUTTON} Cancel");
    static const u8 sMiddle[] = _("{L_BUTTON}{R_BUTTON} Page");
    static const u8 sMiddleCancel[] = _("{L_BUTTON}{R_BUTTON} Page   {B_BUTTON} Cancel");
    static const u8 sLast[] = _("{L_BUTTON} Page   {R_BUTTON} Save");
    static const u8 sLastCancel[] = _("{L_BUTTON} Page   {R_BUTTON} Save   {B_BUTTON} Cancel");

    // A new game has no way out but the last page.
    if (sMenu->currentTab == 0)
        return sIsInitialSetup ? sFirst : sFirstCancel;
    if (sMenu->currentTab == TAB_COUNT - 1)
        return sIsInitialSetup ? sLast : sLastCancel;
    return sIsInitialSetup ? sMiddle : sMiddleCancel;
}

static void OpenTab(void)
{
    u32 tab = sMenu->currentTab;

    SettingsScreen_OpenPage(&sMenu->cursors[tab], gChallengeMenuTabs[tab].tabName, tab, TAB_COUNT, GetHints());
    DrawDescription();
}

// =============================================================================
// Tab switching
// =============================================================================

static void SwitchTab(u8 taskId, s8 direction)
{
    s8 newTab = sMenu->currentTab + direction;

    if (newTab < 0 || newTab > TAB_COUNT)
        return;
    else if (newTab == TAB_COUNT)
    {
        // R on the last page: as if SAVE, its last row, had been chosen.
        struct UiKitList *cursor = &sMenu->cursors[sMenu->currentTab];
        while (UiKitList_Move(cursor, TRUE, FALSE))
            ;
        SettingsScreen_DrawRows();
        gTasks[taskId].func = Task_Save;
        return;
    }

    sMenu->currentTab = newTab;
    OpenTab();
    PlaySE(SE_SELECT);
}

// =============================================================================
// Input: cycle selection left/right
// =============================================================================

static void ProcessLeftRight(void)
{
    u32 itemIndex = GetSelectedItem();
    const struct SettingsItem *items = GetCurrentTabItems();

    if (items[itemIndex].numChoices == 0)
        return;
    if (!CheckConditions(sMenu->currentTab, itemIndex))
        return;

    u8 *sel = GetSelectionPtr(sMenu->currentTab, itemIndex);
    u8 prev = *sel;

    if (JOY_NEW(DPAD_RIGHT))
    {
        if (*sel < items[itemIndex].numChoices - 1)
            (*sel)++;
        else
            *sel = 0;
    }
    else if (JOY_NEW(DPAD_LEFT))
    {
        if (*sel > 0)
            (*sel)--;
        else
            *sel = items[itemIndex].numChoices - 1;
    }

    if (*sel != prev && GetLockPolicy(sMenu->currentTab, itemIndex) == LOCK_ONEWAY_DOWN && *sel > prev)
    {
        *sel = prev;
        PlaySE(SE_FAILURE);
        return;
    }

    if (*sel != prev && GetLockPolicy(sMenu->currentTab, itemIndex) == LOCK_ONEWAY_UP && *sel < prev)
    {
        *sel = prev;
        PlaySE(SE_FAILURE);
        return;
    }

    if (*sel != prev)
    {
        // When GAMEMODE changes to RECOMMENDED, apply presets
        if (sMenu->currentTab == TAB_MODE && itemIndex == ITEM_MODE_GAMEMODE && *sel == 0)
            ApplyRecommendedPresets();

        // Nuzlocke OFF or EASY — reset sub-options to defaults
        if (sMenu->currentTab == TAB_NUZLOCKE && itemIndex == ITEM_NUZLOCKE_NUZLOCKE
            && (*sel == 0 || *sel == 1))
        {
            *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_SPECIES_CLAUSE) = 0; // ON
            *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_SHINY_CLAUSE)   = 0; // ON
            *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_NICKNAMING)     = 0; // ON
            *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_DELETION)       = 0; // CEMETERY
            *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_RARE_CANDY)     = 1; // OFF
        }

        // If Fairy monotype challenge set, force "Add Fairy Type" on
        if (sMenu->currentTab == TAB_CHALLENGES && itemIndex == ITEM_CHALLENGES_ONE_TYPE
            && *sel == (TYPE_FAIRY - 2))
        {
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_FAIRY_TYPES) = 1; // ON
        }

        PlaySE(SE_SELECT);
        SettingsScreen_DrawRows();
        DrawDescription();
    }
}

// =============================================================================
// Tasks
// =============================================================================

static void Task_FadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_ProcessInput;
}

static void Task_ProcessInput(u8 taskId)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        ProcessLeftRight();
        return;
    }

    if (JOY_NEW(L_BUTTON))
    {
        SwitchTab(taskId, -1);
        return;
    }

    if (JOY_NEW(R_BUTTON))
    {
        SwitchTab(taskId, +1);
        return;
    }

    if (JOY_NEW(A_BUTTON))
    {
        // Only the rows without a value (NEXT, SAVE) are buttons.
        if (GetCurrentTabItems()[GetSelectedItem()].numChoices != 0)
            return;
        if (sMenu->currentTab == TAB_COUNT - 1)
            gTasks[taskId].func = Task_Save;
        else
            SwitchTab(taskId, +1);
        return;
    }

    if (JOY_NEW(B_BUTTON))
    {
        if (!sIsInitialSetup)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            gTasks[taskId].func = Task_FadeOut;
        }
        return;
    }

    if (SettingsScreen_MoveCursor())
        DrawDescription();
}

static void Task_Save(u8 taskId)
{
    static const u8 sHints[] = _("{A_BUTTON} Choose   {B_BUTTON} Back");

    SettingsScreen_AskYesNo(gText_ConfirmChallenges);
    SettingsScreen_SetHints(sHints);
    gTasks[taskId].func = Task_ConfirmSave;
}

static void Task_ConfirmSave(u8 taskId)
{
    switch (SettingsScreen_ProcessYesNo())
    {
    case 0:
        Task_ConfirmSaveYes(taskId);
        break;
    case 1:
    case MENU_B_PRESSED:
        Task_ConfirmSaveNo(taskId);
        break;
    }
}

static void Task_ConfirmSaveYes(u8 taskId)
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;

#if IS_HNS
    SeedRngAndSetTrainerId();
#endif

    // Mode tab
    cs->tx_Mode_Modern_Moves       = *GetSelectionPtr(TAB_MODE, ITEM_MODE_MODERN_MOVES);
    cs->tx_Mode_Synchronize        = *GetSelectionPtr(TAB_MODE, ITEM_MODE_SYNCHRONIZE);
    cs->tx_Mode_Sturdy             = *GetSelectionPtr(TAB_MODE, ITEM_MODE_STURDY);
    cs->tx_Mode_New_Citrus         = *GetSelectionPtr(TAB_MODE, ITEM_MODE_NEW_CITRUS);
    cs->tx_Mode_Fairy_Types        = *GetSelectionPtr(TAB_MODE, ITEM_MODE_FAIRY_TYPES);
    cs->tx_Mode_Legendary_Abilities= *GetSelectionPtr(TAB_MODE, ITEM_MODE_LEGENDARY_ABILITIES);
    cs->tx_Mode_InfiniteTMs        = *GetSelectionPtr(TAB_MODE, ITEM_MODE_INFINITE_TMS);
    cs->tx_Mode_Mints              = *GetSelectionPtr(TAB_MODE, ITEM_MODE_MINTS);
    if (cs->tx_Mode_Mints)
        FlagClear(FLAG_MINTS_DISABLED);
    else
        FlagSet(FLAG_MINTS_DISABLED);
    cs->tx_Mode_PoisonSurvive      = *GetSelectionPtr(TAB_MODE, ITEM_MODE_SURVIVE_POISON);
    cs->optionStyle                = !*GetSelectionPtr(TAB_MODE, ITEM_MODE_SPLIT);
    cs->genOneRecharge             = *GetSelectionPtr(TAB_MODE, ITEM_MODE_GEN_ONE_RECHARGE);

    // Features tab
    // CLOCK TYPE and ALT SHINY are in the options menu now.
    cs->tx_Features_ShinyChance    = *GetSelectionPtr(TAB_MODE, ITEM_MODE_SHINY_CHANCE);
    cs->tx_Features_WildMonDropItems = *GetSelectionPtr(TAB_MODE, ITEM_MODE_ITEM_DROP);
    cs->tx_Features_FrontierBans   = *GetSelectionPtr(TAB_MODE, ITEM_MODE_FRONTIER_BANS);

    // Randomizer tab — if master toggle is OFF, clear all sub-fields
    if (*GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_OFF_ON) == 0)
    {
        cs->tx_Random_Starter          = 0;
        cs->tx_Random_WildPokemon      = 0;
        cs->tx_Random_MapBased         = 0;
        cs->tx_Random_Trainer          = 0;
        cs->tx_Random_Static           = 0;
        cs->tx_Random_Similar          = 0;
        cs->tx_Random_IncludeLegendaries = 0;
        // Not cleared to 0 like the rest: 0 means "all generations", so zeroing
        // it here would quietly drop the default the next time the randomizer is
        // switched back on. It is inert while the randomizer is off, and it is
        // not part of the master-toggle derivation on load.
        cs->tx_Random_GenScope         = RANDOMIZER_DEFAULT_GEN_SCOPE_1_3;
        cs->tx_Random_Type             = 0;
        cs->tx_Random_Moves            = 0;
        cs->tx_Random_Abilities        = 0;
        cs->tx_Random_Evolutions       = 0;
        cs->tx_Random_EvolutionMethods = 0;
        cs->tx_Random_TypeEffectiveness= 0;
        cs->tx_Random_Items            = 0;
        cs->tx_Random_Chaos            = 0;
    }
    else
    {
        cs->tx_Random_Starter          = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_STARTER);
        cs->tx_Random_WildPokemon      = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_WILD_PKMN);
        cs->tx_Random_MapBased         = cs->tx_Random_WildPokemon ? *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_MAP_BASED) : 0;
        cs->tx_Random_Trainer          = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_TRAINER);
        cs->tx_Random_Static           = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_STATIC);
        cs->tx_Random_Similar          = !(*GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_SIMILAR));
        cs->tx_Random_IncludeLegendaries = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_LEGENDARIES);
        cs->tx_Random_GenScope         = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_GEN_SCOPE);
        cs->tx_Random_Type             = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_TYPE);
        cs->tx_Random_Moves            = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_MOVES);
        cs->tx_Random_Abilities        = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_ABILITIES);
        cs->tx_Random_Evolutions       = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_EVOLUTIONS);
        cs->tx_Random_EvolutionMethods = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_EVO_METHODS);
        cs->tx_Random_TypeEffectiveness= *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_TYPE_EFFEC);
        cs->tx_Random_Items            = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_ITEMS);
        cs->tx_Random_Chaos            = *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_CHAOS);
    }

    // Nuzlocke tab — decompose selection back to 3 bits (matches HnS encoding)
    {
        u8 nuzSel = *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_NUZLOCKE);
        cs->tx_Challenges_Nuzlocke         = (nuzSel >= 2) ? 1 : 0;
        cs->tx_Nuzlocke_EasyMode           = (nuzSel == 1) ? 1 : 0;
        cs->tx_Challenges_NuzlockeHardcore = (nuzSel == 3) ? 1 : 0;

        if (nuzSel == 0) // OFF — clear sub-options
        {
            cs->tx_Nuzlocke_SpeciesClause = 0;
            cs->tx_Nuzlocke_ShinyClause   = 0;
            cs->tx_Nuzlocke_Nicknaming    = 0;
        }
        else if (nuzSel == 1) // EASY — save RareCandy, clear clauses
        {
            cs->tx_Nuzlocke_RareCandy     = !(*GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_RARE_CANDY));
            cs->tx_Nuzlocke_SpeciesClause = 0;
            cs->tx_Nuzlocke_ShinyClause   = 0;
            cs->tx_Nuzlocke_Nicknaming    = 0;
        }
        else // NORMAL or HARD — save all sub-options with polarity inversion
        {
            cs->tx_Nuzlocke_SpeciesClause = !(*GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_SPECIES_CLAUSE));
            cs->tx_Nuzlocke_ShinyClause   = !(*GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_SHINY_CLAUSE));
            cs->tx_Nuzlocke_Nicknaming    = !(*GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_NICKNAMING));
            cs->tx_Nuzlocke_Deletion      = *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_DELETION);
            cs->tx_Nuzlocke_RareCandy     = !(*GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_RARE_CANDY));
        }
    }

    // Difficulty tab
    cs->tx_Challenges_PartyLimit      = *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_PARTY_LIMIT);
    cs->tx_Challenges_LevelCap        = *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_LEVEL_CAP);
    cs->tx_Challenges_ExpMultiplier   = *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_EXP_MULTIPLIER);
    cs->tx_Challenges_NoItemPlayer    = *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_ITEM_PLAYER);
    cs->tx_Challenges_NoItemTrainer   = *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_ITEM_TRAINER);
    cs->tx_Challenges_NoEVs           = *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_NO_EVS);
    cs->tx_Challenges_TrainerScalingIVs = *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_SCALING_IVS);
    cs->tx_Challenges_TrainerScalingEVs = *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_SCALING_EVS);
    cs->tx_Challenges_MaxPartyIVs     = *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_MAX_PARTY_IVS);
    cs->tx_Challenges_LessEscapes     = *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_LESS_ESCAPES);
    cs->tx_Difficulty_EscapeRopeDig   = *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_ESCAPE_ROPE_DIG);
    cs->guaranteedCatch               = *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_EASY_CATCH);
    gSaveBlock3Ptr->soundAndFieldOptions.levelScaling = *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_LEVEL_SCALING);

    // Challenges tab
    cs->tx_Challenges_PkmnCenter      = *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_POKECENTER);
    cs->tx_Challenges_Expensive       = *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_EXPENSIVE);
    cs->tx_Challenges_EvoLimit        = *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_EVO_LIMIT);
    // ONE_TYPE: map selection position back to type index
    {
        u8 otSel = *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_ONE_TYPE);
        static const u8 sValidTypes[] = {
            TYPE_NORMAL, TYPE_FIGHTING, TYPE_FLYING, TYPE_POISON, TYPE_GROUND,
            TYPE_ROCK, TYPE_BUG, TYPE_GHOST, TYPE_STEEL, TYPE_FIRE, TYPE_WATER,
            TYPE_GRASS, TYPE_ELECTRIC, TYPE_PSYCHIC, TYPE_ICE, TYPE_DRAGON,
            TYPE_DARK, TYPE_FAIRY,
        };
        if (otSel > 18)
            cs->tx_Challenges_OneTypeChallenge = ONE_TYPE_OFF;
        else if (otSel == 18)
            cs->tx_Challenges_OneTypeChallenge = sValidTypes[Random() % ARRAY_COUNT(sValidTypes)];
        else if (otSel >= 9)
            cs->tx_Challenges_OneTypeChallenge = otSel + 2;
        else
            cs->tx_Challenges_OneTypeChallenge = otSel + 1;
    }
    cs->tx_Challenges_BaseStatEqualizer = *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_BST_EQUALIZER);
    cs->tx_Challenges_Mirror          = *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_MIRROR);
    cs->tx_Challenges_Mirror_Thief    = *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_MIRROR_THIEF);

    // If Fairy monotype challenge set, force "Add Fairy Type" on
    if (!cs->tx_Mode_Fairy_Types)    
        cs->tx_Mode_Fairy_Types = cs->tx_Challenges_OneTypeChallenge == TYPE_FAIRY;

    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_FadeOut;
}

static void Task_ConfirmSaveNo(u8 taskId)
{
    DrawDescription();
    SettingsScreen_SetHints(GetHints());
    gTasks[taskId].func = Task_ProcessInput;
}

static void Task_FadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        SettingsScreen_Free();
        FREE_AND_SET_NULL(sMenu);
        SetMainCallback2(gMain.savedCallback);
    }
}

// =============================================================================
// Init
// =============================================================================

void CB2_InitChallengeMenu(void)
{
    switch (gMain.state)
    {
    default:
    case 0:
        SettingsScreen_Init(GetRow);
        gMain.state++;
        break;
    case 1:
        SettingsScreen_LoadGraphics();
        gMain.state++;
        break;
    case 2:
        sMenu = AllocZeroed(sizeof(struct ChallengeMenuState));
        sMenu->currentTab = TAB_MODE;
        for (u32 i = 0; i < TAB_COUNT; i++)
            sMenu->cursors[i] = (struct UiKitList){ .count = gChallengeMenuTabs[i].count, .shown = SETTINGS_ROWS_SHOWN };

        {
            struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;

            // Mode tab — load sub-items, then derive GAMEMODE from whether they match recommended
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_MODERN_MOVES)       = cs->tx_Mode_Modern_Moves;
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_SYNCHRONIZE)        = cs->tx_Mode_Synchronize;
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_STURDY)             = cs->tx_Mode_Sturdy;
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_NEW_CITRUS)         = cs->tx_Mode_New_Citrus;
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_FAIRY_TYPES)        = cs->tx_Mode_Fairy_Types;
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_LEGENDARY_ABILITIES)= cs->tx_Mode_Legendary_Abilities;
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_INFINITE_TMS)       = cs->tx_Mode_InfiniteTMs;
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_MINTS)              = cs->tx_Mode_Mints;
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_SURVIVE_POISON)     = cs->tx_Mode_PoisonSurvive;
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_SPLIT)              = !cs->optionStyle;
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_GEN_ONE_RECHARGE)   = cs->genOneRecharge;

            if (cs->tx_Mode_Modern_Moves == 1
             && cs->tx_Mode_Synchronize == 1
             && cs->tx_Mode_Sturdy == 1
             && cs->tx_Mode_New_Citrus == 1
             && cs->tx_Mode_Fairy_Types == 1
             && cs->tx_Mode_Legendary_Abilities == 1
             && cs->tx_Mode_InfiniteTMs == 1
             && cs->tx_Mode_Mints == 1
             && cs->tx_Mode_PoisonSurvive == 1
             && cs->optionStyle == 0
             && cs->genOneRecharge == 0)
                *GetSelectionPtr(TAB_MODE, ITEM_MODE_GAMEMODE) = 0; // RECOMMENDED
            else
                *GetSelectionPtr(TAB_MODE, ITEM_MODE_GAMEMODE) = 1; // CUSTOM

            // Features tab
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_SHINY_CHANCE)   = cs->tx_Features_ShinyChance;
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_ITEM_DROP)      = cs->tx_Features_WildMonDropItems;
            *GetSelectionPtr(TAB_MODE, ITEM_MODE_FRONTIER_BANS)  = cs->tx_Features_FrontierBans;

            // Randomizer tab — derive master toggle from whether any sub-field is active
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_OFF_ON) =
                (cs->tx_Random_Starter || cs->tx_Random_WildPokemon
              || cs->tx_Random_Trainer || cs->tx_Random_Static
              || cs->tx_Random_Type || cs->tx_Random_Moves
              || cs->tx_Random_Abilities || cs->tx_Random_Evolutions
              || cs->tx_Random_EvolutionMethods || cs->tx_Random_TypeEffectiveness
              || cs->tx_Random_Items) ? 1 : 0;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_STARTER)     = cs->tx_Random_Starter;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_WILD_PKMN)   = cs->tx_Random_WildPokemon;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_MAP_BASED)  = cs->tx_Random_MapBased;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_TRAINER)     = cs->tx_Random_Trainer;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_STATIC)      = cs->tx_Random_Static;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_SIMILAR)     = !cs->tx_Random_Similar;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_LEGENDARIES) = cs->tx_Random_IncludeLegendaries;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_GEN_SCOPE)   = cs->tx_Random_GenScope;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_TYPE)        = cs->tx_Random_Type;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_MOVES)       = cs->tx_Random_Moves;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_ABILITIES)   = cs->tx_Random_Abilities;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_EVOLUTIONS)  = cs->tx_Random_Evolutions;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_EVO_METHODS) = cs->tx_Random_EvolutionMethods;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_TYPE_EFFEC)  = cs->tx_Random_TypeEffectiveness;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_ITEMS)       = cs->tx_Random_Items;
            *GetSelectionPtr(TAB_RANDOMIZER, ITEM_RANDOM_CHAOS)       = cs->tx_Random_Chaos;

            // Nuzlocke tab — 3 bits → 4 selection states (matches HnS encoding)
            if (cs->tx_Challenges_Nuzlocke && cs->tx_Challenges_NuzlockeHardcore)
                *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_NUZLOCKE) = 3; // HARD
            else if (cs->tx_Challenges_Nuzlocke)
                *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_NUZLOCKE) = 2; // NORMAL
            else if (cs->tx_Nuzlocke_EasyMode)
                *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_NUZLOCKE) = 1; // EASY
            else
                *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_NUZLOCKE) = 0; // OFF
            // Polarity inversion: SaveBlock 1 = active, UI 0 = ON
            *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_SPECIES_CLAUSE) = !cs->tx_Nuzlocke_SpeciesClause;
            *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_SHINY_CLAUSE)   = !cs->tx_Nuzlocke_ShinyClause;
            *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_NICKNAMING)     = !cs->tx_Nuzlocke_Nicknaming;
            *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_DELETION)       = cs->tx_Nuzlocke_Deletion;
            *GetSelectionPtr(TAB_NUZLOCKE, ITEM_NUZLOCKE_RARE_CANDY)     = !cs->tx_Nuzlocke_RareCandy;

            // Difficulty tab
            *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_PARTY_LIMIT)    = cs->tx_Challenges_PartyLimit;
            *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_LEVEL_CAP)      = cs->tx_Challenges_LevelCap;
            *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_EXP_MULTIPLIER) = cs->tx_Challenges_ExpMultiplier;
            *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_ITEM_PLAYER)    = cs->tx_Challenges_NoItemPlayer;
            *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_ITEM_TRAINER)   = cs->tx_Challenges_NoItemTrainer;
            *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_NO_EVS)         = cs->tx_Challenges_NoEVs;
            *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_SCALING_IVS)    = cs->tx_Challenges_TrainerScalingIVs;
            *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_SCALING_EVS)    = cs->tx_Challenges_TrainerScalingEVs;
            *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_MAX_PARTY_IVS)  = cs->tx_Challenges_MaxPartyIVs;
            *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_LESS_ESCAPES)   = cs->tx_Challenges_LessEscapes;
            *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_ESCAPE_ROPE_DIG)= cs->tx_Difficulty_EscapeRopeDig;
            *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_EASY_CATCH)     = cs->guaranteedCatch;
            *GetSelectionPtr(TAB_DIFFICULTY, ITEM_DIFFICULTY_LEVEL_SCALING)  = gSaveBlock3Ptr->soundAndFieldOptions.levelScaling;

            // Challenges tab
            *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_POKECENTER)    = cs->tx_Challenges_PkmnCenter;
            *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_EXPENSIVE)     = cs->tx_Challenges_Expensive;
            *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_EVO_LIMIT)     = cs->tx_Challenges_EvoLimit;
            // ONE_TYPE: map SaveBlock type index to selection position
            {
                u8 typeVal = cs->tx_Challenges_OneTypeChallenge;
                u8 oneTypeSel;
                if (typeVal >= ONE_TYPE_OFF || typeVal == TYPE_NONE || typeVal == TYPE_MYSTERY || typeVal == TYPE_STELLAR)
                    oneTypeSel = 19; // OFF
                else if (typeVal <= TYPE_STEEL)
                    oneTypeSel = typeVal - 1; // types 1-9 → sel 0-8
                else
                    oneTypeSel = typeVal - 2; // types 11-19 → sel 9-17
                *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_ONE_TYPE) = oneTypeSel;
            }
            *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_BST_EQUALIZER) = cs->tx_Challenges_BaseStatEqualizer;
            *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_MIRROR)        = cs->tx_Challenges_Mirror;
            *GetSelectionPtr(TAB_CHALLENGES, ITEM_CHALLENGES_MIRROR_THIEF)  = cs->tx_Challenges_Mirror_Thief;
        }

        gMain.state++;
        break;
    case 3:
        OpenTab();
        gMain.state++;
        break;
    case 4:
        CreateTask(Task_FadeIn, 0);
        SettingsScreen_FadeIn();
        break;
    }
}

// =============================================================================
// Script entry point (for callnative)
// =============================================================================

void ChallengeMenu_SetInitialSetup(bool8 isInitial)
{
    sIsInitialSetup = isInitial;
}

void Script_OpenChallengeMenu(struct ScriptContext *ctx)
{
    sIsInitialSetup = FALSE;
    ScriptContext_Stop();
    gMain.savedCallback = CB2_ReturnToFieldContinueScriptPlayMapMusic;
    SetMainCallback2(CB2_InitChallengeMenu);
}

bool32 HMsOverwriteOptionActive(void)
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;
    return (cs->tx_Challenges_Nuzlocke
            || cs->tx_Nuzlocke_EasyMode
            || cs->tx_Challenges_Mirror
            || cs->tx_Random_Moves
            || cs->tx_Challenges_PartyLimit != 0
            || cs->tx_Challenges_OneTypeChallenge != ONE_TYPE_OFF);
}

u8 GetMaxPartySize(void)
{
    return (PARTY_SIZE - gSaveBlock3Ptr->challengeSettings.tx_Challenges_PartyLimit);
}

bool8 IsPartyLimitChallengeActive(void)
{
    return (gSaveBlock3Ptr->challengeSettings.tx_Challenges_PartyLimit != 0);
}

u32 GetBaseStatEqualizerValue(void)
{
    static const u16 sEqualizerValues[] = {0, 100, 255, 500};
    u8 setting = gSaveBlock3Ptr->challengeSettings.tx_Challenges_BaseStatEqualizer;
    if (IsRedsPathBattle())
        return 0;
    if (setting >= ARRAY_COUNT(sEqualizerValues))
        return 0;
    return sEqualizerValues[setting];
}

static u8 GetChallengesBadgeCount(void)
{
    u16 i;
    u8 badgeCount = 0;
    for (i = FLAG_BADGE01_GET; i < FLAG_BADGE01_GET + NUM_BADGES; i++)
    {
        if (FlagGet(i))
            badgeCount++;
    }
    if (badgeCount > 8)
        badgeCount = 8;
    return badgeCount;
}

static const u8 sTrainerIVTable[] =
{
    [0] = 7,
    [1] = 10,
    [2] = 13,
    [3] = 16,
    [4] = 19,
    [5] = 22,
    [6] = 25,
    [7] = 28,
    [8] = 31,
};

static const u8 sTrainerEVTable[] =
{
    [0] = 12,
    [1] = 24,
    [2] = 36,
    [3] = 48,
    [4] = 60,
    [5] = 72,
    [6] = 80,
    [7] = 100,
    [8] = 128,
};

u8 GetCurrentTrainerIVs(void)
{
    switch (gSaveBlock3Ptr->challengeSettings.tx_Challenges_TrainerScalingIVs)
    {
    case 1:     return sTrainerIVTable[GetChallengesBadgeCount()];
    default:    return MAX_PER_STAT_IVS;
    }
}

u8 GetCurrentTrainerEVs(void)
{
    switch (gSaveBlock3Ptr->challengeSettings.tx_Challenges_TrainerScalingEVs)
    {
    case 1:     return sTrainerEVTable[GetChallengesBadgeCount()];
    case 2:     return 128;
    case 3:     return 252;
    default:    return 0;
    }
}

bool8 IsPokecenterChallengeActivated(void)
{
    return gSaveBlock3Ptr->challengeSettings.tx_Challenges_PkmnCenter;
}

bool8 IsOneTypeChallengeActive(void)
{
    return gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge != ONE_TYPE_OFF;
}

// Returns TRUE if the species has the given type, or if any species it can
// eventually evolve into has it. Lets pre-evolutions that "grow into" the
// challenge type (e.g. Trapinch for a Dragon run) be used.
static bool8 DoesEvoLineHaveType(u16 species, u8 type, u8 depth)
{
    const struct Evolution *evolutions;
    u32 i;

    if (species == SPECIES_NONE || depth > EVO_LINE_TYPE_SEARCH_DEPTH)
        return FALSE;

    if (GetSpeciesType(species, 0) == type || GetSpeciesType(species, 1) == type)
        return TRUE;

    evolutions = GetSpeciesEvolutions(species);
    if (evolutions == NULL)
        return FALSE;

    for (i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
    {
        u16 target = evolutions[i].targetSpecies;

        // An evolution can point at a species this build has compiled out.
        if (target == SPECIES_NONE || target > NUM_SPECIES || !IsSpeciesEnabled(target))
            continue;

        if (DoesEvoLineHaveType(target, type, depth + 1))
            return TRUE;
    }

    return FALSE;
}

bool8 DoesSpeciesPassOneTypeChallenge(u16 species)
{
    if (!IsOneTypeChallengeActive())
        return TRUE;

    return DoesEvoLineHaveType(species, gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge, 0);
}
