#ifndef GUARD_MATCH_CALL_PAGE_H
#define GUARD_MATCH_CALL_PAGE_H

// Room of the texts in the page of the calls and in a call's box, shared with
// the tests.

#define CALL_LIST_ROWS          8
#define CALL_LIST_WIDTH         160
#define CALL_CLASS_X            6
#define CALL_CLASS_WIDTH        72
#define CALL_NAME_X             82
#define CALL_NAME_WIDTH         54
#define CALL_BALL_X             142
#define CALL_PANEL_TEXT_WIDTH   71  // OLIVINE LIGHTHOUSE; place, rematch, battles

// Beside the Pokégear of the message box: 27 tiles from the third column.
#define MATCH_CALL_TEXT_X       24
#define MATCH_CALL_TEXT_WIDTH   (27 * 8 - MATCH_CALL_TEXT_X)

// The name of the place, in dest if it is not a constant.
const u8 *GetMatchCallPlaceName(mapsec_s32_t mapSec, u8 *dest);

#endif // GUARD_MATCH_CALL_PAGE_H
