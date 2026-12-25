#ifndef GUARD_POKEMON_SUMMARY_SCREEN_H
#define GUARD_POKEMON_SUMMARY_SCREEN_H

#include "main.h"
#include "config/summary_screen.h"
#include "constants/move_relearner.h"

extern u8 gLastViewedMonIndex;

extern const struct SpriteTemplate gSpriteTemplate_MoveTypes;
extern const struct CompressedSpriteSheet gSpriteSheet_MoveTypes;
extern const struct CompressedSpriteSheet gSpriteSheet_CategoryIcons;
extern const struct SpritePalette gSpritePal_CategoryIcons;
extern const struct SpriteTemplate gSpriteTemplate_CategoryIcons;
extern MainCallback gInitialSummaryScreenCallback;

enum IncrDecrUpdateValues
{
    TRY_SET_UPDATE,
    TRY_INCREMENT,
    TRY_DECREMENT,
};

// The Pokémon Summary Screen can operate in different modes. Certain features,
// such as move re-ordering, are available in the different modes.
enum PokemonSummaryScreenMode
{
    SUMMARY_MODE_NORMAL,
    SUMMARY_MODE_LOCK_MOVES,
    SUMMARY_MODE_BOX,
    SUMMARY_MODE_BOX_CURSOR, // mon is being moved in PC
    SUMMARY_MODE_SELECT_MOVE,
    SUMMARY_MODE_RELEARNER_BATTLE, // returning from move relearner initiated from battle moves page
    SUMMARY_MODE_RELEARNER_CONTEST, // returning from move relearner initiated from contest moves page
};

enum PokemonSummaryScreenPage
{
    PSS_PAGE_INFO,
    PSS_PAGE_SKILLS,
    PSS_PAGE_BATTLE_MOVES,
    PSS_PAGE_CONTEST_MOVES,
    PSS_PAGE_COUNT,
};

enum PokemonSummarySkillsMode
{
    SUMMARY_SKILLS_MODE_STATS,
    SUMMARY_SKILLS_MODE_IVS,
    SUMMARY_SKILLS_MODE_EVS,
};

void ShowPokemonSummaryScreen(u8 mode, void *mons, u8 monIndex, u8 maxMonIndex, void (*callback)(void));
void ShowSelectMovePokemonSummaryScreen(struct Pokemon *mons, u8 monIndex, void (*callback)(void), u16 newMove);
u8 GetMoveSlotToReplace(void);
void SummaryScreen_SetAnimDelayTaskId(u8 taskId);
bool32 CheckRelearnerStateFlag(enum MoveRelearnerStates state);

// Room for the descriptions.
#define SUMMARY_MOVE_TEXT_WIDTH     114
#define SUMMARY_MOVE_TEXT_LINES     4
#define SUMMARY_ABILITY_TEXT_WIDTH  178
#define SUMMARY_ABILITY_TEXT_LINES  2
#define SUMMARY_EGG_TEXT_WIDTH      208
#define SUMMARY_EGG_TEXT_LINES      2   // for where it comes from, and for its state

// The entries of the text palette: the kit's, with the colors of the summary
// in place of the ones that no text or tab here uses.
#define SUMMARY_TEXT_RED        UI_KIT_BAND_DIM     // raised by the nature, female
#define SUMMARY_TEXT_BLUE       UI_KIT_LINE         // lowered, male, the mint's nature
#define SUMMARY_TEXT_PP_HALF    UI_KIT_RIM
#define SUMMARY_TEXT_PP_FEW     UI_KIT_TAB_LIGHT
#define SUMMARY_TEXT_PP_NONE    UI_KIT_BAND_LIT

// What the entries of bw/tiles.png are (docs/plans/ui-restyle/summary.py).
enum
{
    PSS_COLOR_PAPER = 1,
    PSS_COLOR_PAPER_LINE,
    PSS_COLOR_PAPER_LINE_DARK,
    PSS_COLOR_PAPER_LINE_DARKER,
    PSS_COLOR_EDGE,
    PSS_COLOR_LABEL,
    PSS_COLOR_PILL,
    PSS_COLOR_PILL_DARK,
    PSS_COLOR_EDGE_DIM,
    PSS_COLOR_BORDER,
    PSS_COLOR_FILL,
    PSS_COLOR_PANEL,
    PSS_COLOR_SQUARE,
    PSS_COLOR_SQUARE_LINE,
    PSS_COLOR_HEADER,
};

void SummaryScreen_GetPalettes(u16 *page, u16 *text);
void SummaryScreen_BreakText(u8 *text, u32 width);
u32 SummaryScreen_GetBarPixels(u32 value, u32 total);

#if TESTING
struct SummaryScreenTestState
{
    u16 skills[NUM_STATS];
    u32 page;
    u32 hpBarPixels;
    u32 cursorRow; // 0xFF if there is none
    const u8 *hint;
    bool32 detailsInVram; // something is drawn in the details of a move
};
bool32 SummaryScreen_TestIsFreed(void);
bool32 SummaryScreen_TestGetState(struct SummaryScreenTestState *state);
#endif

#endif // GUARD_POKEMON_SUMMARY_SCREEN_H
