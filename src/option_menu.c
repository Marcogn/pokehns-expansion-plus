#include "global.h"
#include "option_menu.h"
#include "pokemon.h"
#include "main.h"
#include "nuzlocke.h"
#include "field_weather.h"
#include "overworld.h"
#include "constants/party_menu.h"
#include "malloc.h"
#include "palette.h"
#include "settings_screen.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "text_window.h"
#include "gba/m4a_internal.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "event_data.h"
#include "constants/flags.h"
#include "ui_theme.h"

// =============================================================================
// Tab definitions
// =============================================================================

// Four tabs since the overworld catching plan (phase 8): the old MAIN tab had
// 20 rows out of 20. Which option sits in which tab is a menu choice only; the
// value stays wherever it is saved.
enum {
    TAB_GENERAL,
    TAB_OVERWORLD,
    TAB_BATTLE,
    TAB_SOUND,
    TAB_COUNT,
};

// =============================================================================
// Per-tab item enums
// =============================================================================

enum {
    ITEM_GENERAL_TEXTSPEED,
    ITEM_GENERAL_BUTTONMODE,
    ITEM_GENERAL_FASTER_JOY,
    ITEM_GENERAL_UNIT_TYPE,
    ITEM_GENERAL_MATCHCALL,
    ITEM_GENERAL_PARTY_MENU,
    ITEM_GENERAL_NICKNAMES,
    ITEM_GENERAL_DARK_UI,
    ITEM_GENERAL_UI_THEME,
    ITEM_GENERAL_FRAMETYPE,
    ITEM_GENERAL_RTC_TYPE,
    ITEM_GENERAL_SHINY_COLOR,
    ITEM_GENERAL_COUNT,
};

enum {
    ITEM_OVERWORLD_FOLLOWER,
    ITEM_OVERWORLD_LARGE_FOLLOWER,
    ITEM_OVERWORLD_ALPHA_SIZE,
    ITEM_OVERWORLD_AUTORUN,
    ITEM_OVERWORLD_AUTORUN_SURF,
    ITEM_OVERWORLD_OW_SPEED,
    ITEM_OVERWORLD_FAST_HMS,
    ITEM_OVERWORLD_FISHING,
    ITEM_OVERWORLD_NO_ENCOUNTERS,
    ITEM_OVERWORLD_ENHANCED_DEXNAV,
    ITEM_OVERWORLD_CATCH,
    ITEM_OVERWORLD_DYNAMIC_WEATHER,
    ITEM_OVERWORLD_COUNT,
};

enum {
    ITEM_BATTLE_BATTLESCENE,
    ITEM_BATTLE_BATTLESTYLE,
    ITEM_BATTLE_FAST_INTRO,
    ITEM_BATTLE_FAST_TRANSITION,
    ITEM_BATTLE_FAST_BATTLES,
    ITEM_BATTLE_SPEED,
    ITEM_BATTLE_NEW_BACKGROUNDS,
    ITEM_BATTLE_NEW_BATTLEUI,
    ITEM_BATTLE_BALL_PROMPT,
    ITEM_BATTLE_RUN_TYPE,
    ITEM_BATTLE_LR_RUN,
    ITEM_BATTLE_ARCEUS_FORMULAS,
    ITEM_BATTLE_FAST_WEATHER,
    ITEM_BATTLE_COUNT,
};

enum {
    ITEM_SOUND_SOUND,
    ITEM_SOUND_MUSIC,
    ITEM_SOUND_BIKE_MUSIC,
    ITEM_SOUND_SURF_MUSIC,
    ITEM_SOUND_BATTLE_MUSIC,
    ITEM_SOUND_NIGHT_CENTER,
    ITEM_SOUND_COUNT,
};

#define MAX_ITEMS_PER_TAB 20
// The per-tab tables are indexed by item id, so an item past the limit would
// write outside OptionMenuState.selections.
STATIC_ASSERT(ITEM_GENERAL_COUNT <= MAX_ITEMS_PER_TAB, OptionMenuGeneralTabTooLong);
STATIC_ASSERT(ITEM_OVERWORLD_COUNT <= MAX_ITEMS_PER_TAB, OptionMenuOverworldTabTooLong);
STATIC_ASSERT(ITEM_BATTLE_COUNT <= MAX_ITEMS_PER_TAB, OptionMenuBattleTabTooLong);
STATIC_ASSERT(ITEM_SOUND_COUNT <= MAX_ITEMS_PER_TAB, OptionMenuSoundTabTooLong);

// =============================================================================
// EWRAM state
// =============================================================================

struct OptionMenuState
{
    u8 currentTab;
    struct UiKitList cursors[TAB_COUNT];
    u8 selections[TAB_COUNT * MAX_ITEMS_PER_TAB];
};

static EWRAM_DATA struct OptionMenuState *sMenu = NULL;

// =============================================================================
// Choice strings
// =============================================================================

static const u8 *const sChoices_OnOff[] = {
    COMPOUND_STRING("ON"),
    COMPOUND_STRING("OFF"),
};

static const u8 *const sChoices_ShiftSet[] = {
    COMPOUND_STRING("SHIFT"),
    COMPOUND_STRING("SET"),
};

static const u8 *const sChoices_MonoStereo[] = {
    COMPOUND_STRING("MONO"),
    COMPOUND_STRING("STEREO"),
};

static const u8 *const sChoices_ButtonMode[] = {
    COMPOUND_STRING("NORMAL"),
    COMPOUND_STRING("LR"),
    COMPOUND_STRING("L=A"),
};

static const u8 *const sChoices_TextSpeed[] = {
    COMPOUND_STRING("SLOW"),
    COMPOUND_STRING("MID"),
    COMPOUND_STRING("FAST"),
    COMPOUND_STRING("FASTER"),
};

static const u8 *const sChoices_MetricImperial[] = {
    COMPOUND_STRING("METRIC"),
    COMPOUND_STRING("IMPERIAL"),
};

static const u8 *const sChoices_OldModern[] = {
    COMPOUND_STRING("OLD"),
    COMPOUND_STRING("MODERN"),
};

static const u8 *const sChoices_Gen3Gen4[] = {
    COMPOUND_STRING("GEN 3"),
    COMPOUND_STRING("GEN 4"),
};

// Deliberately OFF first, so that a save created before this option existed -
// and therefore reads back a zeroed bit - starts with it switched off. The
// value is the index, but the row is drawn as ON / OFF like sChoices_OnOff
// (issue #159): see GetDisplayedChoices.
static const u8 *const sChoices_OffOn[] = {
    COMPOUND_STRING("OFF"),
    COMPOUND_STRING("ON"),
};

// BIG first: zero, what saves older than the option read, keeps your alphas 1.5x.
static const u8 *const sChoices_AlphaSize[] = {
    COMPOUND_STRING("BIG"),
    COMPOUND_STRING("NORMAL"),
};
static const u8 *const sChoices_LightDark[] = {
    COMPOUND_STRING("LIGHT"),
    COMPOUND_STRING("DARK"),
};
// DEFAULT first: zero, what saves older than the option read, is today's look.
// In enum UiTheme order, without designators: tools/gen_options_doc.py reads
// these arrays as plain lists.
static const u8 *const sChoices_UiTheme[] = {
    COMPOUND_STRING("DEFAULT"),
    COMPOUND_STRING("GOLD"),
    COMPOUND_STRING("SILVER"),
    COMPOUND_STRING("CRYSTAL"),
};

static const u8 *const sChoices_BattleSpeed[] = {
    COMPOUND_STRING("1x"),
    COMPOUND_STRING("2x"),
    COMPOUND_STRING("3x"),
};

static const u8 *const sChoices_PartyMenu[] = {
    COMPOUND_STRING("CLASSIC"),
    COMPOUND_STRING("SWSH"),
};

static const u8 *const sChoices_OwSpeed[] = {
    COMPOUND_STRING("1x"),
    COMPOUND_STRING("2x"),
    COMPOUND_STRING("3x"),
    COMPOUND_STRING("4x"),
};

// Order matches enum BattleMusicTheme: the selection index is the stored value.
static const u8 *const sChoices_BattleMusic[] = {
    COMPOUND_STRING("DEFAULT"),
    COMPOUND_STRING("HG JOHTO"),
    COMPOUND_STRING("HG KANTO"),
    COMPOUND_STRING("FRLG"),
    COMPOUND_STRING("RSE"),
    COMPOUND_STRING("DPPT"),
    COMPOUND_STRING("RANDOM"),
};

static const u8 *const sChoices_RtcFake[] = {
    COMPOUND_STRING("RTC"),
    COMPOUND_STRING("FAKE RTC"),
};

static const u8 *const sChoices_RunType[] = {
    COMPOUND_STRING("NO"),
    COMPOUND_STRING("L+R+A"),
    COMPOUND_STRING("B{RIGHT_ARROW}A"),
    COMPOUND_STRING("B"),
};

// =============================================================================
// Frame type — special: draws "TYPE N" instead of choice text
// =============================================================================

// numChoices = 0 signals special handling; we use WINDOW_FRAMES_COUNT for cycling
#define FRAME_TYPE_SPECIAL 0

// =============================================================================
// Descriptions
// =============================================================================

static const u8 sText_Desc_TextSpeed[] = _("Choose one of the four text-display\nspeeds.");
static const u8 *const sDesc_TextSpeed[] = {
    sText_Desc_TextSpeed,
    sText_Desc_TextSpeed,
    sText_Desc_TextSpeed,
    sText_Desc_TextSpeed,
};
static const u8 *const sDesc_BattleScene[] = {
    COMPOUND_STRING("Show the {PKMN} animations\nand attack animations."),
    COMPOUND_STRING("Skip the {PKMN} animations\nand attack animations."),
};
static const u8 *const sDesc_BattleStyle[] = {
    COMPOUND_STRING("Get the option to switch your\n{PKMN} after the enemies faints."),
    COMPOUND_STRING("No free switch after fainting the\nenemies {PKMN}."),
};
static const u8 *const sDesc_ButtonMode[] = {
    COMPOUND_STRING("All buttons work as normal."),
    COMPOUND_STRING("On some screens the L and R buttons\nact as left and right."),
    COMPOUND_STRING("The L button acts as another A\nbutton for one-handed play."),
};
static const u8 *const sDesc_Nicknames[] = {
    COMPOUND_STRING("Ask for a nickname when you catch\nor receive a {PKMN}."),
    COMPOUND_STRING("Never ask for a nickname."),
};
static const u8 *const sDesc_NoEncounters[] = {
    COMPOUND_STRING("Wild {PKMN} appear as usual."),
    COMPOUND_STRING("No wild {PKMN} at all: grass, caves,\nfishing, Rock Smash and Sweet Scent."),
};
// Indexed by choice, and the choices are ON then OFF, so the ON text comes
// first. One option now covers what DEXNAV SHOW ALL and DEXNAV SOULGOLD used to
// split. Careful with the wording: the search behaviour is Soulgold's, but
// listing species the Pokedex has not seen is not - Soulgold hides those too.
// So Soulgold is named for the search and the listing is simply stated.
static const u8 *const sDesc_EnhancedDexNav[] = {
    COMPOUND_STRING("SOULGOLD's search, and every {PKMN}\nin the area is listed, seen or not."),
    COMPOUND_STRING("HnS's search, and the DEXNAV hides\n{PKMN} you have never seen."),
};
static const u8 *const sDesc_Follower[] = {
    COMPOUND_STRING("Let the first {PKMN} in your\nparty follow you."),
    COMPOUND_STRING("Walk alone."),
};
static const u8 *const sDesc_LargeFollower[] = {
    COMPOUND_STRING("Enable large {PKMN} followers.\nCan cause graphical issues."),
    COMPOUND_STRING("Disable large {PKMN} followers.\nRecommended."),
};
static const u8 *const sDesc_AlphaSize[] = {
    COMPOUND_STRING("Your alpha {PKMN} following you or\ncarrying you are drawn bigger."),
    COMPOUND_STRING("Your alpha {PKMN} are drawn at their\nreal size. Wild ones stay big."),
};
static const u8 *const sDesc_Autorun[] = {
    COMPOUND_STRING("Run without pressing B."),
    COMPOUND_STRING("Press and hold B to run."),
};
static const u8 *const sDesc_AutorunSurf[] = {
    COMPOUND_STRING("Surf faster without pressing B."),
    COMPOUND_STRING("Press and hold B to surf faster."),
};
static const u8 *const sDesc_OwSpeed[] = {
    COMPOUND_STRING("Move at the normal speed."),
    COMPOUND_STRING("Move at double speed."),
    COMPOUND_STRING("Move at triple speed."),
    COMPOUND_STRING("Move at quadruple speed."),
};
static const u8 *const sDesc_Fishing[] = {
    COMPOUND_STRING("Automatically reel while fishing."),
    COMPOUND_STRING("Manually reel while fishing.\nFish like you always fished!"),
};
static const u8 *const sDesc_FasterJoy[] = {
    COMPOUND_STRING("NURSE JOY heals you faster."),
    COMPOUND_STRING("NURSE JOY heals you with the\nusual animation."),
};
static const u8 *const sDesc_UnitType[] = {
    COMPOUND_STRING("Display BERRY and {PKMN} weight\nand size in kilograms and meters."),
    COMPOUND_STRING("Display BERRY and {PKMN} weight\nand size in pounds and inches."),
};
static const u8 *const sDesc_MatchCall[] = {
    COMPOUND_STRING("TRAINERs will be able to call you,\noffering rematches and info."),
    COMPOUND_STRING("You will not receive calls.\nSpecial events will still occur."),
};
static const u8 *const sDesc_PartyMenu[] = {
    COMPOUND_STRING("Use the classic party screen."),
    COMPOUND_STRING("Use the SWORD/SHIELD-style party\nscreen."),
};
static const u8 *const sDesc_FrameType[] = {
    COMPOUND_STRING("Choose the frame surrounding the\nwindows."),
};
static const u8 *const sDesc_FastIntro[] = {
    COMPOUND_STRING("Skip the sliding animation\nand enter battles faster."),
    COMPOUND_STRING("Battles load at the usual speed."),
};
static const u8 *const sDesc_FastBattles[] = {
    COMPOUND_STRING("Skips all delays in battles, which\nmakes them faster."),
    COMPOUND_STRING("Manual delay skipping. You can\npress A or B to skip delays."),
};
static const u8 *const sDesc_BattleSpeed[] = {
    COMPOUND_STRING("Play battles at the normal speed."),
    COMPOUND_STRING("Play battles at double speed.\nHold {L_BUTTON} for normal speed."),
    COMPOUND_STRING("Play battles at triple speed.\nHold {L_BUTTON} for normal speed."),
};
static const u8 *const sDesc_NewBackgrounds[] = {
    COMPOUND_STRING("Original battle terrain backgrounds."),
    COMPOUND_STRING("Modern backgrounds: CDRX73 scenes,\nCFRU gyms, the rest from HnS."),
};
static const u8 *const sDesc_NewBattleUI[] = {
    COMPOUND_STRING("Original GEN III Battle UI."),
    COMPOUND_STRING("Modernized GEN IV Battle UI."),
};
static const u8 *const sDesc_DarkUi[] = {
    COMPOUND_STRING("Use the normal light interface."),
    COMPOUND_STRING("Darken battles, BAG, party,\nsummary, menus and messages."),
};
static const u8 *const sDesc_UiTheme[] = {
    COMPOUND_STRING("The interface colors of\nHEART and SOUL."),
    COMPOUND_STRING("Gold interface colors.\nDark UI picks light or dark."),
    COMPOUND_STRING("Silver interface colors.\nDark UI picks light or dark."),
    COMPOUND_STRING("Crystal interface colors.\nDark UI picks light or dark."),
};
STATIC_ASSERT(ARRAY_COUNT(sChoices_UiTheme) == UI_THEME_COUNT, UiThemeChoicesCount);
STATIC_ASSERT(ARRAY_COUNT(sDesc_UiTheme) == UI_THEME_COUNT, UiThemeDescCount);
static const u8 *const sDesc_BallPrompt[] = {
    COMPOUND_STRING("Press {R_BUTTON} in battle to use Pokeballs.\nHold {L_BUTTON}/{R_BUTTON} to swap {PKMN}BALLS."),
    COMPOUND_STRING("Disables the prompt to use\n{PKMN}BALLS quickly."),
};
static const u8 *const sDesc_RunType[] = {
    COMPOUND_STRING("No quick running from battles."),
    COMPOUND_STRING("Hold {L_BUTTON}+{R_BUTTON}, then {A_BUTTON} to run from\nbattles before they start."),
    COMPOUND_STRING("Press {B_BUTTON} to move the cursor to the RUN\noption after the battle started."),
    COMPOUND_STRING("Press {B_BUTTON} to run from battles before\nthey start."),
};
static const u8 *const sDesc_LRRun[] = {
    COMPOUND_STRING("Enables a prompt to show that you\ncan run away from battles."),
    COMPOUND_STRING("Disables said prompt to flee.\nButton combo still works."),
};
static const u8 *const sDesc_FastHms[] = {
    COMPOUND_STRING("Show the prompt and animation\nwhen using a field move."),
    COMPOUND_STRING("Skip the prompt and animation\nwhen using a field move."),
};
// Moved here from the challenge menu's FEATURES tab (overworld catch, phase 8).
static const u8 *const sDesc_RtcType[] = {
    COMPOUND_STRING("Use vanilla Real Time Clock."),
    COMPOUND_STRING("Use a fake Real Time Clock.\n1h in real life = 1 day in-game."),
};
static const u8 *const sDesc_ShinyColor[] = {
    COMPOUND_STRING("Original shiny color palette for\nall {PKMN}. Default."),
    COMPOUND_STRING("Some shiny {PKMN} have brand new\ncolor palettes."),
};
// Index 0 is ON: the field is noOverworldCatch, stored inverted.
static const u8 *const sDesc_OverworldCatch[] = {
    COMPOUND_STRING("{R_BUTTON} throws a BALL. Tap {L_BUTTON} to send\nyour {PKMN} instead. Hold {B_BUTTON} to sneak."),
    COMPOUND_STRING("No throwing: {R_BUTTON} searches with the\nDEXNAV and there is no sneaking."),
};
static const u8 *const sDesc_ArceusFormulas[] = {
    COMPOUND_STRING("Stats, damage and catch rates use\nthe usual formulas."),
    COMPOUND_STRING("Stats, damage and overworld catches\nuse the LEGENDS: ARCEUS formulas."),
};
static const u8 *const sDesc_FastWeather[] = {
    COMPOUND_STRING("Weather that goes on is shown with\na message every turn."),
    COMPOUND_STRING("No message every turn while the\nweather goes on. Start and end stay."),
};
static const u8 *const sDesc_FastTransition[] = {
    COMPOUND_STRING("The usual wipes from the map to\nthe battle."),
    COMPOUND_STRING("A quick fade from the map to the\nbattle. GYM LEADERS keep theirs."),
};
static const u8 *const sDesc_DynamicWeather[] = {
    COMPOUND_STRING("Every place keeps its usual weather."),
    COMPOUND_STRING("Weather changes by place and hour,\nboth on the map and in battle."),
};
static const u8 *const sDesc_Sound[] = {
    COMPOUND_STRING("Sound is the same in all speakers.\nRecommended for original hardware."),
    COMPOUND_STRING("Play the left and right audio channel\nseparately. Great with headphones."),
};
static const u8 *const sDesc_Music[] = {
    COMPOUND_STRING("Enables music playback.\nChange maps to take effect."),
    COMPOUND_STRING("Disables music playback.\nChange maps to take effect."),
};
static const u8 *const sDesc_BikeMusic[] = {
    COMPOUND_STRING("Enables BIKE music."),
    COMPOUND_STRING("Disables BIKE music."),
};
static const u8 *const sDesc_SurfMusic[] = {
    COMPOUND_STRING("Enables SURF music."),
    COMPOUND_STRING("Disables SURF music."),
};

#define DESC_BATTLE_MUSIC_THEME(theme) \
    COMPOUND_STRING("Wild, Trainer, Gym and Elite Four\nbattles use the " theme " themes.")
static const u8 *const sDesc_BattleMusic[] = {
    COMPOUND_STRING("Each region keeps its own\nbattle themes."),
    DESC_BATTLE_MUSIC_THEME("HG/SS Johto"),
    DESC_BATTLE_MUSIC_THEME("HG/SS Kanto"),
    DESC_BATTLE_MUSIC_THEME("FRLG"),
    DESC_BATTLE_MUSIC_THEME("RSE"),
    DESC_BATTLE_MUSIC_THEME("DPPt"),
    COMPOUND_STRING("A random theme\nfor every battle."),
};
// Index 0 is ON, see sChoices_OnOff and noNightCenterMusic.
static const u8 *const sDesc_NightCenter[] = {
    COMPOUND_STRING("{PKMN} Centers play the\nDPPt night theme at night."),
    COMPOUND_STRING("{PKMN} Centers keep their\nusual theme at night."),
};

// =============================================================================
// Tab item tables
// =============================================================================

static const struct SettingsItem sTabItems_General[] = {
    [ITEM_GENERAL_TEXTSPEED] = {
        .name         = COMPOUND_STRING("Text speed"),
        .descriptions = sDesc_TextSpeed,
        .numChoices   = 4,
        .choiceNames  = sChoices_TextSpeed,
    },
    [ITEM_GENERAL_BUTTONMODE] = {
        .name         = COMPOUND_STRING("Button mode"),
        .descriptions = sDesc_ButtonMode,
        .numChoices   = 3,
        .choiceNames  = sChoices_ButtonMode,
    },
    [ITEM_GENERAL_FASTER_JOY] = {
        .name         = COMPOUND_STRING("Faster Joy"),
        .descriptions = sDesc_FasterJoy,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_GENERAL_UNIT_TYPE] = {
        .name         = COMPOUND_STRING("Unit system"),
        .descriptions = sDesc_UnitType,
        .numChoices   = 2,
        .choiceNames  = sChoices_MetricImperial,
    },
    [ITEM_GENERAL_MATCHCALL] = {
        .name         = COMPOUND_STRING("Match calls"),
        .descriptions = sDesc_MatchCall,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_GENERAL_PARTY_MENU] = {
        .name         = COMPOUND_STRING("Party menu"),
        .descriptions = sDesc_PartyMenu,
        .numChoices   = PARTY_MENU_OPTION_COUNT,
        .choiceNames  = sChoices_PartyMenu,
    },
    [ITEM_GENERAL_NICKNAMES] = {
        .name         = COMPOUND_STRING("Nicknames"),
        .descriptions = sDesc_Nicknames,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_GENERAL_DARK_UI] = {
        .name         = COMPOUND_STRING("Dark UI"),
        .descriptions = sDesc_DarkUi,
        .numChoices   = 2,
        .choiceNames  = sChoices_LightDark,
    },
    [ITEM_GENERAL_UI_THEME] = {
        .name         = COMPOUND_STRING("Color"),
        .descriptions = sDesc_UiTheme,
        .numChoices   = UI_THEME_COUNT,
        .choiceNames  = sChoices_UiTheme,
    },
    [ITEM_GENERAL_FRAMETYPE] = {
        .name         = COMPOUND_STRING("Frame"),
        .descriptions = sDesc_FrameType,
        .numChoices   = FRAME_TYPE_SPECIAL,
        .choiceNames  = NULL,
    },
    [ITEM_GENERAL_RTC_TYPE] = {
        .name         = COMPOUND_STRING("Clock type"),
        .descriptions = sDesc_RtcType,
        .numChoices   = 2,
        .choiceNames  = sChoices_RtcFake,
    },
    [ITEM_GENERAL_SHINY_COLOR] = {
        .name         = COMPOUND_STRING("Alt shiny"),
        .descriptions = sDesc_ShinyColor,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
};

static const struct SettingsItem sTabItems_Overworld[] = {
    [ITEM_OVERWORLD_FOLLOWER] = {
        .name         = COMPOUND_STRING("Follower"),
        .descriptions = sDesc_Follower,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_OVERWORLD_LARGE_FOLLOWER] = {
        .name         = COMPOUND_STRING("Big followers"),
        .descriptions = sDesc_LargeFollower,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_OVERWORLD_ALPHA_SIZE] = {
        .name         = COMPOUND_STRING("Alpha size"),
        .descriptions = sDesc_AlphaSize,
        .numChoices   = 2,
        .choiceNames  = sChoices_AlphaSize,
    },
    [ITEM_OVERWORLD_AUTORUN] = {
        .name         = COMPOUND_STRING("Autorun"),
        .descriptions = sDesc_Autorun,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_OVERWORLD_AUTORUN_SURF] = {
        .name         = COMPOUND_STRING("Autorun (Surf)"),
        .descriptions = sDesc_AutorunSurf,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_OVERWORLD_OW_SPEED] = {
        .name         = COMPOUND_STRING("OW speed"),
        .descriptions = sDesc_OwSpeed,
        .numChoices   = OPTIONS_OVERWORLD_SPEED_COUNT,
        .choiceNames  = sChoices_OwSpeed,
    },
    [ITEM_OVERWORLD_FAST_HMS] = {
        .name         = COMPOUND_STRING("Fast HMs"),
        .descriptions = sDesc_FastHms,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_OVERWORLD_FISHING] = {
        .name         = COMPOUND_STRING("Easier fishing"),
        .descriptions = sDesc_Fishing,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_OVERWORLD_NO_ENCOUNTERS] = {
        .name         = COMPOUND_STRING("Wild battles"),
        .descriptions = sDesc_NoEncounters,
        .numChoices   = 2,
        // ON first, because the stored bit is noWildEncounters: zero is what an
        // older save reads back and has to mean "wild battles happen", so the
        // label for zero is the one that must come first.
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_OVERWORLD_ENHANCED_DEXNAV] = {
        .name         = COMPOUND_STRING("Enhanced DexNav"),
        .descriptions = sDesc_EnhancedDexNav,
        .numChoices   = 2,
        // ON first, and this is the one option whose default is ON: the field is
        // stored inverted so that zero - what an older save reads back - is the
        // ON side, and the label for zero still has to come first.
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_OVERWORLD_CATCH] = {
        .name         = COMPOUND_STRING("Overworld catch"),
        .descriptions = sDesc_OverworldCatch,
        .numChoices   = 2,
        // ON first: the stored bit is noOverworldCatch, and zero - what an
        // older save reads after the SAVE_VERSION 15 step - is the ON side.
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_OVERWORLD_DYNAMIC_WEATHER] = {
        .name         = COMPOUND_STRING("Dynamic weather"),
        .descriptions = sDesc_DynamicWeather,
        .numChoices   = 2,
        // OFF first: zero, what saves older than the option read, is OFF.
        .choiceNames  = sChoices_OffOn,
    },
};


static const struct SettingsItem sTabItems_Battle[] = {
    [ITEM_BATTLE_BATTLESCENE] = {
        .name         = COMPOUND_STRING("Battle scene"),
        .descriptions = sDesc_BattleScene,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_BATTLE_BATTLESTYLE] = {
        .name         = COMPOUND_STRING("Battle style"),
        .descriptions = sDesc_BattleStyle,
        .numChoices   = 2,
        .choiceNames  = sChoices_ShiftSet,
    },
    [ITEM_BATTLE_FAST_INTRO] = {
        .name         = COMPOUND_STRING("Fast intro"),
        .descriptions = sDesc_FastIntro,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_BATTLE_FAST_TRANSITION] = {
        .name         = COMPOUND_STRING("Fast transition"),
        .descriptions = sDesc_FastTransition,
        .numChoices   = 2,
        // OFF first: zero, what saves older than the option read, keeps the wipes.
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_BATTLE_FAST_BATTLES] = {
        .name         = COMPOUND_STRING("Fast battles"),
        .descriptions = sDesc_FastBattles,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_BATTLE_SPEED] = {
        .name         = COMPOUND_STRING("Battle speed"),
        .descriptions = sDesc_BattleSpeed,
        .numChoices   = OPTIONS_BATTLE_SPEED_COUNT,
        .choiceNames  = sChoices_BattleSpeed,
    },
    [ITEM_BATTLE_NEW_BACKGROUNDS] = {
        .name         = COMPOUND_STRING("Battle terrain"),
        .descriptions = sDesc_NewBackgrounds,
        .numChoices   = 2,
        .choiceNames  = sChoices_OldModern,
    },
    [ITEM_BATTLE_NEW_BATTLEUI] = {
        .name         = COMPOUND_STRING("Battle UI"),
        .descriptions = sDesc_NewBattleUI,
        .numChoices   = 2,
        .choiceNames  = sChoices_Gen3Gen4,
    },
    [ITEM_BATTLE_BALL_PROMPT] = {
        .name         = COMPOUND_STRING("Ball prompt"),
        .descriptions = sDesc_BallPrompt,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_BATTLE_RUN_TYPE] = {
        .name         = COMPOUND_STRING("Quick run"),
        .descriptions = sDesc_RunType,
        .numChoices   = 4,
        .choiceNames  = sChoices_RunType,
    },
    [ITEM_BATTLE_LR_RUN] = {
        .name         = COMPOUND_STRING("Run prompt"),
        .descriptions = sDesc_LRRun,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_BATTLE_ARCEUS_FORMULAS] = {
        .name         = COMPOUND_STRING("Arceus formulas"),
        .descriptions = sDesc_ArceusFormulas,
        .numChoices   = 2,
        .choiceNames  = sChoices_OffOn,
    },
    [ITEM_BATTLE_FAST_WEATHER] = {
        .name         = COMPOUND_STRING("Fast weather"),
        .descriptions = sDesc_FastWeather,
        .numChoices   = 2,
        // OFF first: zero, what saves older than the option read, keeps the message.
        .choiceNames  = sChoices_OffOn,
    },
};

static const struct SettingsItem sTabItems_Sound[] = {
    [ITEM_SOUND_SOUND] = {
        .name         = COMPOUND_STRING("Sound"),
        .descriptions = sDesc_Sound,
        .numChoices   = 2,
        .choiceNames  = sChoices_MonoStereo,
    },
    [ITEM_SOUND_MUSIC] = {
        .name         = COMPOUND_STRING("Music"),
        .descriptions = sDesc_Music,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_SOUND_BIKE_MUSIC] = {
        .name         = COMPOUND_STRING("Bike music"),
        .descriptions = sDesc_BikeMusic,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_SOUND_SURF_MUSIC] = {
        .name         = COMPOUND_STRING("Surf music"),
        .descriptions = sDesc_SurfMusic,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
    [ITEM_SOUND_BATTLE_MUSIC] = {
        .name         = COMPOUND_STRING("Battle music"),
        .descriptions = sDesc_BattleMusic,
        .numChoices   = BATTLE_MUSIC_THEME_COUNT,
        .choiceNames  = sChoices_BattleMusic,
    },
    [ITEM_SOUND_NIGHT_CENTER] = {
        .name         = COMPOUND_STRING("Night center"),
        .descriptions = sDesc_NightCenter,
        .numChoices   = 2,
        .choiceNames  = sChoices_OnOff,
    },
};

// =============================================================================
// Per-tab metadata
// =============================================================================

// Read by GetBattleBGM(). Clamped so a stray value in the save falls back to the
// regional themes instead of indexing past the song table.
enum BattleMusicTheme GetBattleMusicTheme(void)
{
    u32 theme = gSaveBlock3Ptr->soundAndFieldOptions.battleMusicTheme;

    if (theme >= BATTLE_MUSIC_THEME_COUNT)
        return BATTLE_MUSIC_THEME_DEFAULT;
    return theme;
}

// Read by GetLocationMusic(). The field is stored inverted (0 = ON) so a save
// that predates it keeps the night theme without a migration to set it.
bool32 IsNightCenterMusicEnabled(void)
{
    return !gSaveBlock3Ptr->soundAndFieldOptions.noNightCenterMusic;
}

// Read by the capture maths. Kept here next to the option it mirrors.
bool8 IsGuaranteedCatchEnabled(void)
{
    return gSaveBlock3Ptr->challengeSettings.guaranteedCatch;
}

// Read by the capture code, the egg hatch screen and the asknickname macro.
bool8 ShouldSkipNicknamePrompt(void)
{
    // The Nuzlocke's compulsory nicknames are a rule of the run and win over
    // the option, as they already did for gifts and overworld catches.
    return gSaveBlock3Ptr->challengeSettings.skipNicknamePrompt && !IsNuzlockeNicknamingActive();
}

// Read by the overworld catching (phase 9). Stored inverted: 0 = ON.
bool8 IsOverworldCatchEnabled(void)
{
    return !gSaveBlock3Ptr->challengeSettings.noOverworldCatch;
}

// Read by the stat, catch and damage formulas (phases 10 and 11).
bool8 AreArceusFormulasEnabled(void)
{
    return gSaveBlock3Ptr->extraOptions.arceusFormulas;
}

// The player's own alphas: the follower (ShouldFollowerBeAlpha), the surf
// mount (UpdateAlphaSurfMonSprites) and the PokeRide mount
// (UpdateAlphaRideMonSprite). Wild alphas on the map stay 1.5x whatever the
// setting. Stored inverted: 0 = BIG.
bool8 ArePartyAlphasBig(void)
{
    return !gSaveBlock3Ptr->extraOptions.normalSizePartyAlphas;
}

// Read by EndOrContinueWeather (battle_util.c).
bool8 IsFastWeatherEnabled(void)
{
    return gSaveBlock3Ptr->extraOptions.fastWeather;
}

// Read by GetDynamicWeather (dynamic_weather.c).
bool8 IsDynamicWeatherEnabled(void)
{
    return gSaveBlock3Ptr->extraOptions.dynamicWeather;
}

// Read by GetWildBattleTransition and GetTrainerBattleTransition.
bool8 IsFastTransitionEnabled(void)
{
    return gSaveBlock3Ptr->extraOptions.fastTransition;
}

const struct SettingsTab gOptionMenuTabs[TAB_COUNT] = {
    [TAB_GENERAL]   = { COMPOUND_STRING("General"),   sTabItems_General,   ITEM_GENERAL_COUNT },
    [TAB_OVERWORLD] = { COMPOUND_STRING("Overworld"), sTabItems_Overworld, ITEM_OVERWORLD_COUNT },
    [TAB_BATTLE]    = { COMPOUND_STRING("Battle"),    sTabItems_Battle,    ITEM_BATTLE_COUNT },
    [TAB_SOUND]     = { COMPOUND_STRING("Sound"),     sTabItems_Sound,     ITEM_SOUND_COUNT },
};

static void Task_FadeIn(u8 taskId);
static void Task_ProcessInput(u8 taskId);
static void Task_Save(u8 taskId);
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
    return gOptionMenuTabs[sMenu->currentTab].items;
}

static u32 GetSelectedItem(void)
{
    return UiKitList_GetSelected(&sMenu->cursors[sMenu->currentTab]);
}

// =============================================================================
// Conditions
// =============================================================================

static bool8 CheckConditions(u8 tab, u8 itemIndex)
{
    if (tab == TAB_BATTLE && itemIndex == ITEM_BATTLE_LR_RUN)
    {
        u8 runType = *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_RUN_TYPE);
        return runType == 1 || runType == 3;
    }
    return TRUE;
}

// =============================================================================
// Drawing
// =============================================================================

// Every ON / OFF row shows ON on the left (issue #159). The rows whose stored
// value is OFF first (sChoices_OffOn, for the save polarity) are drawn with
// the two names swapped and the highlight on the other side: only the screen
// changes, the stored index, the descriptions (indexed by value) and Left /
// Right (both toggle a two-choice row) stay as they were.
static const u8 *const *GetDisplayedChoices(const u8 *const *choices, u8 *sel)
{
    if (choices != sChoices_OffOn)
        return choices;
    *sel = 1 - *sel;
    return sChoices_OnOff;
}

static void GetRow(u32 itemId, struct SettingsRow *row, u8 *buffer)
{
    const struct SettingsItem *item = &GetCurrentTabItems()[itemId];
    u8 sel = *GetSelectionPtr(sMenu->currentTab, itemId);

    row->name = item->name;
    row->locked = !CheckConditions(sMenu->currentTab, itemId);

    // Frame type is special — no choiceNames array
    if (sMenu->currentTab == TAB_GENERAL && itemId == ITEM_GENERAL_FRAMETYPE)
    {
        static const u8 sText_Type[] = _("TYPE ");

        ConvertIntToDecimalStringN(StringCopy(buffer, sText_Type), sel + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
        row->single = buffer;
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

    if (sMenu->currentTab == TAB_GENERAL && itemIndex == ITEM_GENERAL_FRAMETYPE)
    {
        SettingsScreen_DrawDescription(item->descriptions[0]);
        SettingsScreen_DrawFrameSample(sel);
        return;
    }
    if (sel >= item->numChoices)
        sel = 0;
    SettingsScreen_DrawDescription(item->descriptions[sel]);
}

static void OpenTab(void)
{
    static const u8 sHints_FirstTab[] = _("{R_BUTTON} Page   {B_BUTTON} Save and exit");
    static const u8 sHints_LastTab[] = _("{L_BUTTON} Page   {B_BUTTON} Save and exit");
    static const u8 sHints[] = _("{L_BUTTON}{R_BUTTON} Page   {B_BUTTON} Save and exit");
    u32 tab = sMenu->currentTab;

    SettingsScreen_OpenPage(&sMenu->cursors[tab], gOptionMenuTabs[tab].tabName, tab, TAB_COUNT,
                            tab == 0 ? sHints_FirstTab : tab == TAB_COUNT - 1 ? sHints_LastTab : sHints);
    DrawDescription();
}

// =============================================================================
// Tab switching
// =============================================================================

static void SwitchTab(s8 direction)
{
    s8 newTab = sMenu->currentTab + direction;

    if (newTab < 0 || newTab >= TAB_COUNT)
        return;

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

    if (!CheckConditions(sMenu->currentTab, itemIndex))
        return;

    // Frame type special handling
    if (sMenu->currentTab == TAB_GENERAL && itemIndex == ITEM_GENERAL_FRAMETYPE)
    {
        u8 *sel = GetSelectionPtr(sMenu->currentTab, itemIndex);
        u8 prev = *sel;

        if (JOY_NEW(DPAD_RIGHT))
        {
            if (*sel < WINDOW_FRAMES_COUNT - 1)
                (*sel)++;
            else
                *sel = 0;
        }
        else if (JOY_NEW(DPAD_LEFT))
        {
            if (*sel > 0)
                (*sel)--;
            else
                *sel = WINDOW_FRAMES_COUNT - 1;
        }

        if (*sel != prev)
        {
            PlaySE(SE_SELECT);
            SettingsScreen_DrawRows();
            DrawDescription();
        }
        return;
    }

    if (items[itemIndex].numChoices == 0)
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

    if (*sel != prev)
    {
        // Sound setting side effect
        if (sMenu->currentTab == TAB_SOUND && itemIndex == ITEM_SOUND_SOUND)
            SetPokemonCryStereo(*sel);

        // Quick Run → disable LR Run when not applicable
        if (sMenu->currentTab == TAB_BATTLE && itemIndex == ITEM_BATTLE_RUN_TYPE)
        {
            if (*sel == 0 || *sel == 2)
                *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_LR_RUN) = 1; // OFF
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
        SwitchTab(-1);
        return;
    }

    if (JOY_NEW(R_BUTTON))
    {
        SwitchTab(+1);
        return;
    }

    if (JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].func = Task_Save;
        return;
    }

    if (SettingsScreen_MoveCursor())
        DrawDescription();
}

static void Task_Save(u8 taskId)
{
    // SaveBlock2 — original options
    gSaveBlock2Ptr->optionsTextSpeed        = *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_TEXTSPEED);
    gSaveBlock2Ptr->optionsBattleSceneOff   = *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_BATTLESCENE);
    gSaveBlock2Ptr->optionsBattleStyle      = *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_BATTLESTYLE);
    gSaveBlock2Ptr->optionsButtonMode       = *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_BUTTONMODE);
    gSaveBlock2Ptr->optionsWindowFrameType  = *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_FRAMETYPE);
    gSaveBlock2Ptr->optionsSound            = *GetSelectionPtr(TAB_SOUND, ITEM_SOUND_SOUND);

    // SaveBlock3 — HnS options plus
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;
    cs->followerEnable     = *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_FOLLOWER);
    cs->followerLargeEnable= *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_LARGE_FOLLOWER);
    cs->autoRun            = *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_AUTORUN);
    cs->autorunSurf        = *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_AUTORUN_SURF);
    cs->overworldSpeed     = *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_OW_SPEED);
    cs->partyMenuStyle     = *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_PARTY_MENU);
    cs->fishing            = *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_FISHING);
    cs->evenFasterJoy      = *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_FASTER_JOY);
    if (cs->evenFasterJoy == 0)
        FlagSet(FLAG_EVEN_FASTER_JOY);
    else
        FlagClear(FLAG_EVEN_FASTER_JOY);
    cs->unitSystem         = *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_UNIT_TYPE);
    cs->disableMatchCall   = *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_MATCHCALL);
    // sChoices_OnOff is ON first, so ON stores 0 and the field reads "skip".
    cs->skipNicknamePrompt = *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_NICKNAMES);
    cs->darkUi             = *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_DARK_UI);
    cs->tx_Features_RTCType     = *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_RTC_TYPE);
    cs->tx_Features_ShinyColors = *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_SHINY_COLOR);
    cs->noWildEncounters = *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_NO_ENCOUNTERS);
    cs->basicDexNav      = *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_ENHANCED_DEXNAV);
    // sChoices_OnOff again: ON stores 0, and the field reads "no catching".
    cs->noOverworldCatch = *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_CATCH);

    cs->fastIntro          = *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_FAST_INTRO);
    cs->fastBattle         = *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_FAST_BATTLES);
    cs->battleSpeed        = *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_SPEED);
    cs->newBackgrounds     = *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_NEW_BACKGROUNDS);
    cs->newBattleUI        = *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_NEW_BATTLEUI);
    cs->ballPrompt         = *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_BALL_PROMPT);
    cs->lrToRun            = *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_LR_RUN);
    cs->runType            = *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_RUN_TYPE);

    cs->musicOnOff         = *GetSelectionPtr(TAB_SOUND, ITEM_SOUND_MUSIC);
    cs->bikeMusic          = *GetSelectionPtr(TAB_SOUND, ITEM_SOUND_BIKE_MUSIC);
    cs->surfMusic          = *GetSelectionPtr(TAB_SOUND, ITEM_SOUND_SURF_MUSIC);

    // The options that live outside ChallengeSettings (SaveBlock3 tail).
    struct SoundAndFieldOptions *sf = &gSaveBlock3Ptr->soundAndFieldOptions;
    sf->fastHms            = *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_FAST_HMS);
    // The scripts read the flag; the field only survives ClearSav1() at new game.
    if (sf->fastHms)
        FlagSet(FLAG_FAST_HMS);
    else
        FlagClear(FLAG_FAST_HMS);
    sf->battleMusicTheme   = *GetSelectionPtr(TAB_SOUND, ITEM_SOUND_BATTLE_MUSIC);
    // sChoices_OnOff is ON first, so ON stores 0 and the field reads "no night theme".
    sf->noNightCenterMusic = *GetSelectionPtr(TAB_SOUND, ITEM_SOUND_NIGHT_CENTER);
    // LEVEL SCALING and EASY CATCH are in the challenge menu now.

    gSaveBlock3Ptr->extraOptions.fastWeather = *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_FAST_WEATHER);
    gSaveBlock3Ptr->extraOptions.fastTransition = *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_FAST_TRANSITION);
    gSaveBlock3Ptr->extraOptions.normalSizePartyAlphas = *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_ALPHA_SIZE);
    gSaveBlock3Ptr->extraOptions.dynamicWeather = *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_DYNAMIC_WEATHER);
    if (!gSaveBlock3Ptr->extraOptions.dynamicWeather)
        ClearSavedDynamicWeather();
    gSaveBlock3Ptr->extraOptions.uiTheme = *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_UI_THEME);

    if (gSaveBlock3Ptr->extraOptions.arceusFormulas != *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_ARCEUS_FORMULAS))
    {
        gSaveBlock3Ptr->extraOptions.arceusFormulas = *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_ARCEUS_FORMULAS);
        // Every stat formula changed: the party follows now, and the HP
        // lost of the Pokémon in the PC and the Day Care is rescaled (phase 10).
        RecalculatePartyStats();
        ConvertStoredMonsHPForStatFormulaSwitch();
    }

    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_FadeOut;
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

void CB2_InitOptionMenu(void)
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
    {
        sMenu = AllocZeroed(sizeof(struct OptionMenuState));
        sMenu->currentTab = TAB_GENERAL;
        for (u32 i = 0; i < TAB_COUNT; i++)
            sMenu->cursors[i] = (struct UiKitList){ .count = gOptionMenuTabs[i].count, .shown = SETTINGS_ROWS_SHOWN };

        // Load SaveBlock2 options
        *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_TEXTSPEED)  = gSaveBlock2Ptr->optionsTextSpeed;
        *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_BATTLESCENE)  = gSaveBlock2Ptr->optionsBattleSceneOff;
        *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_BATTLESTYLE)  = gSaveBlock2Ptr->optionsBattleStyle;
        *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_BUTTONMODE) = gSaveBlock2Ptr->optionsButtonMode;
        *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_FRAMETYPE)  = gSaveBlock2Ptr->optionsWindowFrameType;
        *GetSelectionPtr(TAB_SOUND, ITEM_SOUND_SOUND)          = gSaveBlock2Ptr->optionsSound;

        // Load SaveBlock3 HnS options
        struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;
        *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_FOLLOWER)        = cs->followerEnable;
        *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_LARGE_FOLLOWER)  = cs->followerLargeEnable;
        *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_AUTORUN)         = cs->autoRun;
        *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_AUTORUN_SURF)    = cs->autorunSurf;
        *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_OW_SPEED)        = cs->overworldSpeed;
        *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_FISHING)         = cs->fishing;
        *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_NO_ENCOUNTERS)   = cs->noWildEncounters;
        *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_ENHANCED_DEXNAV) = cs->basicDexNav;
        *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_CATCH)           = cs->noOverworldCatch;
        *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_PARTY_MENU)  = cs->partyMenuStyle;
        *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_FASTER_JOY)  = cs->evenFasterJoy;
        *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_UNIT_TYPE)   = cs->unitSystem;
        *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_MATCHCALL)   = cs->disableMatchCall;
        *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_NICKNAMES)   = cs->skipNicknamePrompt;
        *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_DARK_UI)     = cs->darkUi;
        *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_UI_THEME)    = gSaveBlock3Ptr->extraOptions.uiTheme;
        *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_RTC_TYPE)    = cs->tx_Features_RTCType;
        *GetSelectionPtr(TAB_GENERAL, ITEM_GENERAL_SHINY_COLOR) = cs->tx_Features_ShinyColors;

        *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_FAST_INTRO)      = cs->fastIntro;
        *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_FAST_BATTLES)    = cs->fastBattle;
        *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_SPEED)           = cs->battleSpeed;
        *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_NEW_BACKGROUNDS) = cs->newBackgrounds;
        *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_NEW_BATTLEUI)    = cs->newBattleUI;
        *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_BALL_PROMPT)     = cs->ballPrompt;
        *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_LR_RUN)          = cs->lrToRun;
        *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_RUN_TYPE)        = cs->runType;
        *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_ARCEUS_FORMULAS) = gSaveBlock3Ptr->extraOptions.arceusFormulas;
        *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_FAST_WEATHER)    = gSaveBlock3Ptr->extraOptions.fastWeather;
        *GetSelectionPtr(TAB_BATTLE, ITEM_BATTLE_FAST_TRANSITION) = gSaveBlock3Ptr->extraOptions.fastTransition;
        *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_ALPHA_SIZE) = gSaveBlock3Ptr->extraOptions.normalSizePartyAlphas;
        *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_DYNAMIC_WEATHER) = gSaveBlock3Ptr->extraOptions.dynamicWeather;

        *GetSelectionPtr(TAB_SOUND, ITEM_SOUND_MUSIC)      = cs->musicOnOff;
        *GetSelectionPtr(TAB_SOUND, ITEM_SOUND_BIKE_MUSIC) = cs->bikeMusic;
        *GetSelectionPtr(TAB_SOUND, ITEM_SOUND_SURF_MUSIC) = cs->surfMusic;

        struct SoundAndFieldOptions *sf = &gSaveBlock3Ptr->soundAndFieldOptions;
        *GetSelectionPtr(TAB_OVERWORLD, ITEM_OVERWORLD_FAST_HMS) = sf->fastHms;
        *GetSelectionPtr(TAB_SOUND, ITEM_SOUND_BATTLE_MUSIC)     = GetBattleMusicTheme();
        *GetSelectionPtr(TAB_SOUND, ITEM_SOUND_NIGHT_CENTER)     = sf->noNightCenterMusic;

        gMain.state++;
        break;
    }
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
