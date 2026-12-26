#ifndef GUARD_MOVE_RELEARNER_SCREEN_H
#define GUARD_MOVE_RELEARNER_SCREEN_H

#include "ui_kit.h"

// The drawing of the move relearner (ui-restyle plan, phase 9): the moves
// pages of the summary, with five plates for the list and the box of a move.

// Rows of the list: four plates of the page and the one under them.
#define RELEARNER_ROWS  5

struct RelearnerScreenView
{
    const u16 *moves;       // LIST_CANCEL included, last
    struct UiKitList list;  // over moves
    const u8 *title;
    u32 page;               // of the categories that have moves
    u32 pageCount;
    bool32 contest;         // contest data instead of battle data
};

void RelearnerScreen_Init(struct BoxPokemon *boxMon);
void RelearnerScreen_Free(void);
void RelearnerScreen_Draw(const struct RelearnerScreenView *view);

void RelearnerScreen_PrintMessage(const u8 *text);
bool32 RelearnerScreen_RunTextPrinters(void);
void RelearnerScreen_CreateYesNoMenu(void);
void RelearnerScreen_HideMessage(void);

#if TESTING
struct RelearnerScreenTestState
{
    u16 chosenMove;             // LIST_CANCEL for the last row
    bool32 messageShown;
    bool32 contest;
    u32 page, pageCount;
    u32 cursorRow;              // of the plates on screen
};
bool32 RelearnerScreen_TestGetState(struct RelearnerScreenTestState *state);
#endif

#endif // GUARD_MOVE_RELEARNER_SCREEN_H
