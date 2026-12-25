#ifndef GUARD_SWSH_PARTY_MENU_H
#define GUARD_SWSH_PARTY_MENU_H

#include "text.h"

// How a slot looks. The window's pixels are always drawn with the same
// SLOT_COLOR_* entries: the state is only in the slot's own palette.
enum SlotState
{
    SLOT_NORMAL,
    SLOT_SELECTED,
    SLOT_FAINTED,
    SLOT_FAINTED_SELECTED,
    SLOT_PARTNER,       // the partner's Pokémon; one that lost in the Battle Arena
    SLOT_PICKED,        // the first of the two of Switch, Move Item, Fusion and Soft-Boiled
    SLOT_EMPTY,
    SLOT_STATE_COUNT,
};

// 2 and 3 are the text and its shadow in sFontColorTable[0].
enum SlotColor
{
    SLOT_COLOR_TRANSPARENT,
    SLOT_COLOR_TROUGH = 1,
    SLOT_COLOR_TEXT = TEXT_COLOR_DARK_GRAY,
    SLOT_COLOR_SHADOW = TEXT_COLOR_LIGHT_GRAY,
    SLOT_COLOR_LEFT,
    SLOT_COLOR_RIGHT,
    SLOT_COLOR_HP_GREEN,
    SLOT_COLOR_HP_YELLOW,
    SLOT_COLOR_HP_RED,
    SLOT_COLOR_MALE,
    SLOT_COLOR_FEMALE,
    SLOT_COLOR_COUNT,
};

#if TESTING
void SwShPartyMenu_TestGetSlotPalette(u16 *palette, u32 state);
u32 SwShPartyMenu_TestGetSlotState(u32 slot, bool32 selected);
void SwShPartyMenu_TestGetButtonHints(u8 *text, bool32 chooseHalf);
u32 SwShPartyMenu_TestGetNextPopupRow(u32 cursor, u32 count, bool32 down, bool32 wrap);
u32 SwShPartyMenu_TestGetPopupRowHeight(u32 count);
void SwShPartyMenu_TestDrawNumbers(u32 windowId, u32 hpBefore, u32 hpAfter, u32 maxhp, bool32 wholeSlot);
u32 SwShPartyMenu_TestGetPortraitSpecies(void);
u32 SwShPartyMenu_TestCountFieldActions(u32 slot, bool32 *fit);
#endif

#endif // GUARD_SWSH_PARTY_MENU_H
