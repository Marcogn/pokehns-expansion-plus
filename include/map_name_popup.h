#ifndef GUARD_MAP_NAME_POPUP_H
#define GUARD_MAP_NAME_POPUP_H

// Exported type declarations
// Where the corner of a place's picture goes on its sign.
struct MapSignArt
{
    s8 x;
    s8 y;
    bool8 flip;
};

#define MAP_SIGN_TILES_WIDE 18
#define MAP_SIGN_TILES_HIGH 4

// Exported RAM declarations

// Exported ROM declarations
void HideMapNamePopUpWindow(void);
bool32 IsMapNamePopupShown(void);
void ShowMapNamePopup(void);
const struct MapSignArt *MapSign_GetArt(u32 mapSec);
bool32 MapSign_HasOwnPicture(u32 mapSec);
const u8 *MapSign_GetRegionName(u32 mapSec);
u32 MapSign_GetEnd(const u8 *name);
u32 MapSign_GetNameFont(const u8 *name);
u32 MapSign_BuildPalette(u32 mapSec, u16 *palette, u8 *entries);

#endif //GUARD_MAP_NAME_POPUP_H
