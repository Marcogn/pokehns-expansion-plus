#ifndef GUARD_BATTLE_HEALTHBOX_H
#define GUARD_BATTLE_HEALTHBOX_H

#include "constants/battle.h"

// The HP boxes of the battle in the look of the UI kit: an oblique page that
// comes out of the screen's edge, painted by software on the tiles of its two
// sprites. The HP and experience bars are painted there too, so a box is two
// sprites and one palette. When to redraw is up to battle_interface.c.

// Palette of the boxes. 10 and 11 are the DYNAMIC_COLORs of the gender signs
// in gText_HealthboxGender_*; 2 and 6 are what AnimTask_FlashHealthboxOnLevelUp
// lights up; BASE is also the shadow under the opponents (enemy_mon_shadow).
enum HealthboxColor
{
    HEALTHBOX_WHITE = 1,
    HEALTHBOX_PAGE,
    HEALTHBOX_SHADOW,
    HEALTHBOX_TEXT,
    HEALTHBOX_BASE,
    HEALTHBOX_LIT,
    HEALTHBOX_RED,
    HEALTHBOX_GREEN,
    HEALTHBOX_YELLOW,
    HEALTHBOX_FEMALE,
    HEALTHBOX_BLUE,         // male and experience
    HEALTHBOX_STATUS,       // one entry for each battler
    HEALTHBOX_COLOR_COUNT = HEALTHBOX_STATUS + MAX_BATTLERS_COUNT
};

enum HealthboxKind
{
    HEALTHBOX_KIND_PLAYER,
    HEALTHBOX_KIND_OPPONENT,
    HEALTHBOX_KIND_PLAYER_LEFT,
    HEALTHBOX_KIND_PLAYER_RIGHT,
    HEALTHBOX_KIND_OPPONENT_LEFT,
    HEALTHBOX_KIND_OPPONENT_RIGHT,
    HEALTHBOX_KIND_SAFARI,
    HEALTHBOX_KIND_COUNT
};

#define HEALTHBOX_SPRITE_WIDTH  64
#define HEALTHBOX_WIDTH         (2 * HEALTHBOX_SPRITE_WIDTH)
#define HEALTHBOX_PAGE_TOP      3
#define HEALTHBOX_OUTLINE       2   // columns of BASE past the oblique edge
// "Lv100", or the indicator of a gimmick and three digits, and a gap.
#define HEALTHBOX_LEVEL_WIDTH   28
#define HEALTHBOX_POP_UP_TEXT_WIDTH 84

struct HealthboxLayout
{
    s16 x, y;           // center of the first sprite on the screen
    u8 tiles;           // of one of the two sprites
    u8 edge;            // of the page's first row; it goes left a pixel every two rows
    u8 rows;            // of the page
    u8 nameX;
    u8 levelRight;
    bool8 ownSide;      // the oblique edge is the left one
};

enum HealthboxMark
{
    HEALTHBOX_MARK_CAUGHT    = 1 << 0,
    HEALTHBOX_MARK_CAUGHT_DIM = 1 << 1, // caught, and it can be taken with the TcloneR
    HEALTHBOX_MARK_FIRST     = 1 << 2, // Nuzlocke: first encounter of the zone
    HEALTHBOX_MARK_SHINY     = 1 << 3,
};

enum HealthboxStatus
{
    HEALTHBOX_STATUS_PSN,
    HEALTHBOX_STATUS_PAR,
    HEALTHBOX_STATUS_SLP,
    HEALTHBOX_STATUS_FRZ,
    HEALTHBOX_STATUS_BRN,
    HEALTHBOX_STATUS_FRB,
    HEALTHBOX_STATUS_NONE
};

extern const struct HealthboxLayout gHealthboxLayouts[HEALTHBOX_KIND_COUNT];

void Healthbox_GetPalette(u16 *palette, bool32 shiny);
u16 Healthbox_GetStatusColor(enum HealthboxStatus status);
enum HealthboxStatus Healthbox_GetStatus(u32 status1);
u32 Healthbox_GetBarPixels(s32 value, s32 maxValue, u32 width);
u32 Healthbox_GetNameWidth(enum HealthboxKind kind);
u32 Healthbox_GetNameFont(enum HealthboxKind kind, const u8 *name);

void Healthbox_DrawPage(u32 spriteId, enum HealthboxKind kind);
void Healthbox_DrawName(u32 spriteId, enum HealthboxKind kind, const u8 *name);
// Returns where the digits begin.
u32 Healthbox_DrawLevel(u32 spriteId, enum HealthboxKind kind, u32 level, bool32 hasIndicator);
// Second row: marks, status and what is left for the bar, or for the numbers.
// Returns where the bar begins.
u32 Healthbox_DrawMarks(u32 spriteId, enum HealthboxKind kind, u32 marks, enum HealthboxStatus status, u32 statusColor);
void Healthbox_DrawHpBar(u32 spriteId, enum HealthboxKind kind, u32 left, u32 pixels, u32 color);
void Healthbox_DrawHpNumbers(u32 spriteId, enum HealthboxKind kind, u32 left, s32 hp, s32 maxHp);
void Healthbox_DrawExpBar(u32 spriteId, enum HealthboxKind kind, u32 pixels);
u32 Healthbox_GetExpBarWidth(enum HealthboxKind kind);
void Healthbox_DrawSafari(u32 spriteId, const u8 *title, const u8 *left);

// The ability pop-up: whose it is over the ability, on two 64x32 sprites
// joined like those of a box, in the same palette.
void Healthbox_DrawPopUp(u32 spriteId, bool32 ownSide);
u32 Healthbox_GetPopUpFont(const u8 *text);
void Healthbox_DrawPopUpOwner(u32 spriteId, bool32 ownSide, const u8 *owner);
void Healthbox_DrawPopUpAbility(u32 spriteId, bool32 ownSide, const u8 *ability);

void Healthbox_LoadBlankTiles(u16 tag, u32 tiles);

#endif // GUARD_BATTLE_HEALTHBOX_H
