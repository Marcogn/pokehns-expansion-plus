#ifndef GUARD_QUEST_BOOK_H
#define GUARD_QUEST_BOOK_H

// The quest book screen (docs/plans/quest-log.md, phase 2). Ported from
// PokemonSanFran's complex_quests branch (Unbound quest menu); the state it
// shows comes from quest_log.c. Drawn with the kit (ui_kit.h, plan
// docs/plans/ui-restyle.md).

#include "main.h"
#include "ui_kit.h"

// Horizontal layout, in pixels, shared with test/quest_book.c: every text of
// the book has to fit in these.
#define QUEST_FONT              FONT_SMALL
#define QUEST_HINTS_FONT        FONT_SMALL_NARROWER
#define QUEST_ROWS_SHOWN        5
#define QUEST_NAME_X            12
#define QUEST_TAG_RIGHT         226
#define QUEST_TAG_GAP           6
#define QUEST_TEXT_X            58  // right of the ball with the picture
#define QUEST_TEXT_WIDTH        (DISPLAY_WIDTH - QUEST_TEXT_X)

// The rows are drawn with the kit's palette but for these entries, whose
// roles no row uses (QuestBook_GetRowPalette).
#define QUEST_COLOR_GREEN       UI_KIT_BASE // favourites and done, on the page
#define QUEST_COLOR_GREEN_BAND  UI_KIT_TAB  // a favourite on the selected row

extern const u8 gText_QuestBookNew[];
extern const u8 gText_QuestBookHints[];
extern const u8 gText_QuestBookHintsSubquests[];
extern const u8 gText_QuestBookDone[];
extern const u8 gText_QuestBookActive[];
extern const u8 gText_QuestBookReward[];
extern const u8 gText_QuestBookSubquestButton[];
extern const u8 gText_QuestBookReturnForReward[];
extern const u8 gText_QuestBookNothingYet[];

void QuestBook_GetRowPalette(u16 *palette);
void QuestBook_Init(MainCallback callback);
void Task_OpenQuestBookFromStartMenu(u8 taskId);
void QuestBook_OpenFromScript(void);

#endif // GUARD_QUEST_BOOK_H
