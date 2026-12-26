#ifndef GUARD_DEXNAV_H
#define GUARD_DEXNAV_H

#include "config/dexnav.h"

// GUI Info
enum RowGUIInfo
{
    ROW_WATER,
    ROW_LAND_TOP,
    ROW_LAND_BOT,
    ROW_HIDDEN,
    ROWS_COUNT
};

// Cells of the screen's rows: the centre of the first and the step between two
// (plan docs/plans/ui-restyle.md, phase 5). Icons sit 4 px above the centre.
#define DEXNAV_CELL_X           15
#define DEXNAV_CELL_STEP        25
#define ROW_WATER_Y             39
#define ROW_LAND_TOP_Y          72
#define ROW_LAND_BOT_Y          94
#define ROW_HIDDEN_Y            128

// The panel on the right: its values end at DEXNAV_VALUE_RIGHT and must not
// pass DEXNAV_VALUE_LEFT (screen pixels).
#define DEXNAV_PANEL_X          160
#define DEXNAV_VALUE_LEFT       168
#define DEXNAV_VALUE_RIGHT      236
#define DEXNAV_HINTS_FONT       FONT_SMALL_NARROWER

enum EncounterType
{
    ENCOUNTER_TYPE_LAND,
    ENCOUNTER_TYPE_WATER,
    ENCOUNTER_TYPE_HIDDEN // Get from species
};

#define COL_WATER_COUNT         5
#define COL_LAND_COUNT          6
#define COL_HIDDEN_COUNT        3

#define COL_WATER_MAX           (COL_WATER_COUNT - 1)
#define COL_LAND_MAX            (COL_LAND_COUNT - 1)
#define COL_HIDDEN_MAX          (COL_HIDDEN_COUNT - 1)

// SEARCH INFO
#define SCANSTART_X             0
#define SCANSTART_Y             0
#define SCANSIZE_X              12
#define SCANSIZE_Y              12

#define MON_LEVEL_NONEXISTENT   255 // If mon not in area GetEncounterLevel returns this to exit the search

// GUI tags
#define SELECTION_CURSOR_TAG    0x4005

// Search tags
#define OWNED_ICON_TAG          0x4003
#define HIDDEN_SEARCH_TAG       SELECTION_CURSOR_TAG
#define HIDDEN_MON_ICON_TAG     0x4006
#define LIT_STAR_TILE_TAG       0x4010
#define HELD_ITEM_TAG           0xd750

// DexNav search variable
#define DEXNAV_MASK_SPECIES         0x3FFF  // First 14 bits
#define DEXNAV_MASK_ENVIRONMENT     0xC000  // Last two bit

void EndDexNavSearch(void);
void Task_OpenDexNavFromStartMenu(u8 taskId);
bool32 TryStartDexNavSearch(void);
void TryIncrementSpeciesSearchLevel(void);
void ResetDexNavSearch(void);
bool32 TryFindHiddenPokemon(void);
u32 CalculateDexNavShinyRolls(void);
void IncrementDexNavChain(void);
bool32 OnStep_DexNavSearch(void);
// The widest of the small fonts in which the text fits.
u32 DexNav_FitFont(const u8 *text, u32 width);
// The buttons at the bottom of the screen; species SPECIES_NONE when none is
// registered. dst needs DEXNAV_HINTS_LENGTH bytes.
#define DEXNAV_HINTS_LENGTH     64
void DexNav_BuildHints(u8 *dst, u32 species);

extern u16 gDexNavSpecies;

#endif // GUARD_DEXNAV_H
