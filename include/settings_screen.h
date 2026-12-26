#ifndef GUARD_SETTINGS_SCREEN_H
#define GUARD_SETTINGS_SCREEN_H

#include "ui_kit.h"

// The screen the options (src/option_menu.c) and the challenges
// (src/challenge_menu.c) share: a page of rows, each a name and its choices,
// the description of the selected one below. The menus keep their values and
// rules; this file only knows how a page looks and where the cursor is.

#define SETTINGS_ROWS_SHOWN     6

// In pixels of the screen.
#define SETTINGS_NAME_X         12
#define SETTINGS_CHOICES_RIGHT  222 // where the last choice ends
#define SETTINGS_CYCLE_LEFT     118 // the "<" of a row that shows one choice at a time
#define SETTINGS_CHOICES_GAP    12  // between two choices
#define SETTINGS_TEXT_GAP       6   // between the name and the first of them
#define SETTINGS_DESC_X         14
#define SETTINGS_DESC_WIDTH     220
#define SETTINGS_FRAME_LEFT     184 // the sample of a window frame
#define SETTINGS_CONFIRM_LEFT   172 // Yes and No, in place of the description
#define SETTINGS_FONT           FONT_SMALL

struct SettingsItem
{
    const u8 *name;
    const u8 *const *descriptions; // one per value
    u8 numChoices;                 // 0: not a plain list of names, or a button
    const u8 *const *choiceNames;
};

struct SettingsTab
{
    const u8 *tabName;
    const struct SettingsItem *items;
    u8 count;
};

#define OPTION_MENU_TAB_COUNT       4
#define CHALLENGE_MENU_TAB_COUNT    5
extern const struct SettingsTab gOptionMenuTabs[OPTION_MENU_TAB_COUNT];
extern const struct SettingsTab gChallengeMenuTabs[CHALLENGE_MENU_TAB_COUNT];
extern const u8 gText_ConfirmChallenges[];

// A row as it is drawn: the choices in the order of the screen.
struct SettingsRow
{
    const u8 *name;
    const u8 *const *choices;
    const u8 *single; // what choices points at when it is made on the spot
    u8 choiceCount; // 0: only the name. 1: shown between "<" and ">"
    u8 chosen;
    bool8 locked;
};

// Fills in the row for an item of the current page. buffer (16 bytes) is
// there for a choice name made on the spot.
typedef void (*SettingsGetRowFunc)(u32 item, struct SettingsRow *row, u8 *buffer);

// Setting up, in steps for gMain.state; the last two are the fade in's.
void SettingsScreen_Init(SettingsGetRowFunc getRow);
void SettingsScreen_LoadGraphics(void);
void SettingsScreen_FadeIn(void);
void SettingsScreen_Free(void);

// A page: its cursor (kept by the menu, one per page), its header.
void SettingsScreen_OpenPage(struct UiKitList *cursor, const u8 *title, u32 page, u32 pageCount, const u8 *hints);
void SettingsScreen_DrawRows(void);
// Up and Down. TRUE if the cursor moved: the description is the menu's to change.
bool32 SettingsScreen_MoveCursor(void);
void SettingsScreen_SetHints(const u8 *hints);
void SettingsScreen_DrawDescription(const u8 *text);
// A sample of a window frame beside the description, until the next description.
void SettingsScreen_DrawFrameSample(u32 frameType);

// The question in place of the description, with Yes and No.
void SettingsScreen_AskYesNo(const u8 *question);
// MENU_NOTHING_CHOSEN until A (0 Yes, 1 No) or B (MENU_B_PRESSED).
s32 SettingsScreen_ProcessYesNo(void);

// Do all the names of the choices fit beside the row's own?
bool32 SettingsScreen_ChoicesFit(const struct SettingsRow *row);

#endif // GUARD_SETTINGS_SCREEN_H
