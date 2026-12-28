#ifndef GUARD_HASEP_APP_H
#define GUARD_HASEP_APP_H

#include "constants/quests.h"

// What the companion app (the PokeDaisy fork) needs from the game beyond
// addresses: src/hasep_symbols.c has the table that names these.

// What the quest book shows, kept in RAM for the companion app
// (src/hasep_app.c). The app reads these by offset: src/hasep_symbols.c
// pins the layout.

enum
{
    HASEP_QUEST_LISTED   = 1 << 0,
    HASEP_QUEST_FAVORITE = 1 << 1,
    HASEP_QUEST_NEW      = 1 << 2,
    HASEP_QUEST_LIST     = 1 << 3, // its subquests can be opened
};

struct HasepQuest
{
    u8 state;       // QUEST_STATE_*
    u8 step;
    u8 flags;       // HASEP_QUEST_*
    u8 storyRank;   // the book's order, after the favorites
    const u8 *map;  // where, NULL for none. Of a locked quest: where it starts, once revealed
    const u8 *desc; // what to do, with its placeholders; NULL for none
    u16 firstRow;   // of its subquests in gHasepQuestRows
    u8 firstPlace;  // of its subquests in gHasepQuestPlaces, HASEP_QUEST_NO_PLACES
    u8 text;        // its row of gHasepQuestTexts, HASEP_QUEST_NO_TEXT
};

#define HASEP_QUEST_NO_PLACES 0xFF
#define HASEP_QUEST_NO_TEXT   0xFF

// A byte per subquest: SUBQUEST_SHOWN_*, and whether its name is told.
#define HASEP_QUEST_ROW_SHOWN 0x03
#define HASEP_QUEST_ROW_NAMED 0x80

// Room for what data/quests.h has and a few quests more; what does not fit is
// left out, and a test (test/hasep_app.c) says so before a release does.
#define HASEP_QUEST_ROWS      320
#define HASEP_QUEST_PLACES    48
#define HASEP_QUEST_TEXTS     36
#define HASEP_QUEST_TEXT_SIZE 72 // {STR_VAR_1} and {STR_VAR_3}, one after the other

extern struct HasepQuest gHasepQuests[QUEST_COUNT];
extern u8 gHasepQuestRows[HASEP_QUEST_ROWS];
extern const u8 *gHasepQuestPlaces[HASEP_QUEST_PLACES];
extern u8 gHasepQuestTexts[HASEP_QUEST_TEXTS][HASEP_QUEST_TEXT_SIZE];
extern u8 gHasepQuestsReady;
extern u16 gHasepEqualizedBaseStat;

bool32 HasepApp_UseItemOnMon(struct Pokemon *mon, u32 item, u32 slot, u32 moveIndex);
void HasepQuests_SetDirty(void);
void HasepQuests_Update(void);

#endif // GUARD_HASEP_APP_H
