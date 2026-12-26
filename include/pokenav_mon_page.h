#ifndef GUARD_POKENAV_MON_PAGE_H
#define GUARD_POKENAV_MON_PAGE_H

// The page of the Pokégear's two lists of Pokémon (the condition search and
// the ribbons): header, list of the UI kit on the right and a panel with the
// chosen Pokémon's icon on the left.

#define MON_PAGE_ROWS           8
#define MON_PAGE_LIST_WIDTH     152
#define MON_PAGE_NAME_X         6
#define MON_PAGE_NAME_WIDTH     68
#define MON_PAGE_GENDER_X       76
#define MON_PAGE_LEVEL_X        92
#define MON_PAGE_VALUE_RIGHT    146

struct PokenavListItem;

struct PokenavMonPage
{
    u16 headerWindowId;
    u16 panelWindowId;
    struct Sprite *icon;
    bool8 shown;
    u8 ALIGNED(4) bgTilemapBuffer[BG_SCREEN_SIZE]; // copied in words
};

// In steps: the BGs, then the list (wait for IsCreatePokenavListTaskActive),
// then the windows.
void PokenavMonPage_InitBgs(struct PokenavMonPage *page);
void PokenavMonPage_CreateList(const struct PokenavMonList *list, u32 startIndex, void (*drawRow)(u32, s32, u32, bool32));
void PokenavMonPage_Open(struct PokenavMonPage *page);
// The header and the panel for the chosen Pokémon; the two texts may be NULL.
void PokenavMonPage_Update(struct PokenavMonPage *page, const u8 *title, const u8 *right, const u8 *label, const u8 *value, const struct PokenavMonListItem *item);
void PokenavMonPage_ShowIcon(struct PokenavMonPage *page, const struct PokenavMonListItem *item);
void PokenavMonPage_Close(struct PokenavMonPage *page);
void PokenavMonPage_DrawRow(u32 windowId, s32 y, const struct PokenavMonListItem *item, s32 value, bool32 selected);

#endif // GUARD_POKENAV_MON_PAGE_H
