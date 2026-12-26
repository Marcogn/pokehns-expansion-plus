#ifndef GUARD_TYPE_ICONS_H
#define GUARD_TYPE_ICONS_H

#include "battle_healthbox.h"

void LoadTypeIcons(enum BattlerId battler);
void GetTypeTagPalette(u16 *palette);
void GetTypeTagRest(enum HealthboxKind kind, u32 typeNum, s32 *x, s32 *y);

#define TYPE_ICON_TAG 0x2720
#define NUM_FRAMES_HIDE_TYPE_ICON 10
#define TYPE_TAG_SLIDE  20  // hides the whole tag under the box
#define TYPE_TAG_FIRST  7   // column of a tag's picture that touches the box's outline
#define TYPE_TAG_ROWS   11  // of its plate
#define TYPE_TAG_BASE   15  // palette entry of the outline

#define tMonPosition        data[0]
#define tBattlerId          data[1]
#define tHideIconTimer      data[2]
#define tVerticalPosition   data[3]
#define tHorizontalPosition data[4]


#endif // GUARD_TYPE_ICONS_H
