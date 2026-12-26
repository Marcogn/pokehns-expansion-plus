#include "global.h"
#include "item_menu.h"
#include "shop.h"
#include "battle.h"
#include "battle_arena.h"
#include "bg.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "new_game.h"
#include "overworld.h"
#include "palette.h"
#include "text.h"
#include "text_window.h"
#include "ui_kit.h"
#include "ui_theme.h"
#include "window.h"
#include "test/test.h"
#include "constants/rgb.h"
#include "contrast.h"

// The save holds the number of the frame, one less than the TYPE on the
// screen: these are the values of the saves out there, written by hand.
#define TYPE_1  0
#define TYPE_21 20
#define TYPE_22 21

static const u8 sFrame1[] = INCBIN_U8("graphics/text_window/1.4bpp");
static const u8 sFrame20[] = INCBIN_U8("graphics/text_window/20.4bpp");
static const u8 sFrame21[] = INCBIN_U8("graphics/text_window/21.4bpp");
static const u8 sFrame22[] = INCBIN_U8("graphics/text_window/22.4bpp");

TEST("FRAME TYPE: the frames of older saves keep their number and 22 is the last")
{
    EXPECT_EQ(WINDOW_FRAMES_COUNT, 22);
    EXPECT_EQ(memcmp(GetWindowFrameTilesPal(TYPE_1)->tiles, sFrame1, sizeof(sFrame1)), 0);
    EXPECT_EQ(memcmp(GetWindowFrameTilesPal(19)->tiles, sFrame20, sizeof(sFrame20)), 0);
    EXPECT_EQ(memcmp(GetWindowFrameTilesPal(TYPE_21)->tiles, sFrame21, sizeof(sFrame21)), 0);
    EXPECT_EQ(memcmp(GetWindowFrameTilesPal(TYPE_22)->tiles, sFrame22, sizeof(sFrame22)), 0);
}

TEST("FRAME TYPE: a new game starts on 22")
{
    gSaveBlock2Ptr->optionsWindowFrameType = TYPE_1;
    Sav2_ClearSetDefault();
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsWindowFrameType, TYPE_22);
}

TEST("FRAME TYPE 22: in every color and mode the dialogue, the signs and the strips can be read")
{
    u32 theme = 0, dark = 0;
    u16 kit[UI_KIT_COLOR_COUNT];
    const u16 *box = &gPlttBufferUnfaded[BG_PLTT_ID(DLG_WINDOW_PALETTE_NUM)];
    const u16 *frame = &gPlttBufferUnfaded[BG_PLTT_ID(STD_WINDOW_PALETTE_NUM)];

    for (u32 i = 0; i < UI_THEME_COUNT * 2; i++)
        PARAMETRIZE { theme = i / 2; dark = i % 2; }

    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
    gSaveBlock2Ptr->optionsWindowFrameType = TYPE_22;
    UiKit_GetPalette(kit);

    LoadPalette(GetOverworldTextboxPalettePtr(), BG_PLTT_ID(DLG_WINDOW_PALETTE_NUM), PLTT_SIZE_4BPP);
    ApplyUiThemeMessageBoxPalette(BG_PLTT_ID(DLG_WINDOW_PALETTE_NUM));
    EXPECT_GE(Contrast(box[TEXT_COLOR_DARK_GRAY], box[TEXT_COLOR_WHITE]), 45);
    EXPECT_EQ(box[12], box[TEXT_COLOR_WHITE]); // the box behind the text's own ground
    EXPECT_EQ(box[11], kit[UI_KIT_BAND_LIT]);
    EXPECT_EQ(box[13], kit[UI_KIT_BASE]);

    // No one speaks from a sign: its ends are grey.
    ApplyUiThemeSignpostPalette(BG_PLTT_ID(DLG_WINDOW_PALETTE_NUM));
    EXPECT_GE(Contrast(box[TEXT_COLOR_DARK_GRAY], box[TEXT_COLOR_WHITE]), 45);
    EXPECT_EQ(box[12], box[TEXT_COLOR_WHITE]);
    EXPECT_EQ(box[11], kit[UI_KIT_RIM]);

    LoadPalette(GetWindowFrameTilesPal(TYPE_22)->pal, BG_PLTT_ID(STD_WINDOW_PALETTE_NUM), PLTT_SIZE_4BPP);
    ApplyUiThemeWindowFramePalette(BG_PLTT_ID(STD_WINDOW_PALETTE_NUM));
    EXPECT_EQ(frame[14], box[TEXT_COLOR_WHITE]); // the inside of a window
    EXPECT_GE(Contrast(frame[6], frame[14]), 45);
    EXPECT_GE(Contrast(frame[1], frame[12]), 30); // bands keep the strip's colors, see test/ui_kit.c
    EXPECT_GE(Contrast(frame[1], frame[13]), 30);
    EXPECT_EQ(frame[8], frame[12]);
}

#define MENU_WIDTH  6
#define PIXEL(x, y) ((((u8 *)gWindows[windowId].tileData)[((y) / 8 * MENU_WIDTH + (x) / 8) * TILE_SIZE_4BPP + (y) % 8 * 4 + (x) % 8 / 2] >> ((x) % 2 * 4)) & 0xF)

// Two answers printed as every menu does, black on white in a frame, each with
// one block of "letters" at x 10-12.
static u32 OpenTwoAnswersFramedAt(u16 *tilemap, u32 frameTile)
{
    static const struct BgTemplate sBg = { .bg = 0, .charBaseIndex = 2, .mapBaseIndex = 31 };
    static const struct WindowTemplate sWindows[] =
    {
        { .bg = 0, .tilemapLeft = 5, .tilemapTop = 5, .width = MENU_WIDTH, .height = 4, .paletteNum = DLG_WINDOW_PALETTE_NUM, .baseBlock = 0x125 },
        DUMMY_WIN_TEMPLATE,
    };

    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, &sBg, 1);
    SetBgTilemapBuffer(0, tilemap);
    InitWindows(sWindows);
    DrawStdFrameWithCustomTileAndPalette(0, FALSE, frameTile, STD_WINDOW_PALETTE_NUM);
    FillWindowPixelBuffer(0, PIXEL_FILL(TEXT_COLOR_WHITE));
    FillWindowPixelRect(0, PIXEL_FILL(TEXT_COLOR_DARK_GRAY), 10, 4, 3, 5);
    FillWindowPixelRect(0, PIXEL_FILL(TEXT_COLOR_DARK_GRAY), 10, 20, 3, 5);
    InitMenuInUpperLeftCornerNormal(0, 2, 0);
    return 0;
}

static u32 OpenTwoAnswers(u16 *tilemap)
{
    return OpenTwoAnswersFramedAt(tilemap, STD_WINDOW_BASE_TILE_NUM);
}

TEST("FRAME TYPE 22: on the field the answers are strips, and the letters survive the cursor")
{
    MainCallback callback = gMain.callback2;
    u16 *tilemap = AllocZeroed(BG_SCREEN_SIZE);
    u8 *before = Alloc(MENU_WIDTH * 4 * TILE_SIZE_4BPP);
    u32 windowId, corner, chosen, other, chosenAfter, otherAfter, ground, same, comingBack = 0;

    PARAMETRIZE { comingBack = FALSE; }
    PARAMETRIZE { comingBack = TRUE; } // the PC's menus, after a box or the bag

    gSaveBlock2Ptr->optionsWindowFrameType = TYPE_22;
    gMain.callback2 = comingBack ? CB2_ReturnToFieldLocal : CB2_Overworld;
    windowId = OpenTwoAnswers(tilemap);
    corner = PIXEL(0, 1);
    ground = PIXEL(20, 20);
    chosen = PIXEL(11, 5);
    other = PIXEL(11, 21);
    memcpy(before, gWindows[windowId].tileData, MENU_WIDTH * 4 * TILE_SIZE_4BPP);
    Menu_MoveCursor(1);
    chosenAfter = PIXEL(11, 21);
    otherAfter = PIXEL(11, 5);
    Menu_MoveCursor(-1);
    same = memcmp(before, gWindows[windowId].tileData, MENU_WIDTH * 4 * TILE_SIZE_4BPP) == 0;
    gMain.callback2 = callback;

    EXPECT_EQ(corner, 0);       // outside the oblique end there is the map
    EXPECT_EQ(ground, 14);
    EXPECT_EQ(chosen, 1);
    EXPECT_EQ(other, 6);
    EXPECT_EQ(chosenAfter, 1);
    EXPECT_EQ(otherAfter, 6);
    EXPECT(same);
    EXPECT_EQ(tilemap[4 * 32 + 4], 0); // the frame is gone
    EXPECT_EQ((u32)gWindows[windowId].window.paletteNum, STD_WINDOW_PALETTE_NUM);

    FreeAllWindowBuffers();
    Free(before);
    Free(tilemap);
}

TEST("FRAME TYPE: with the other frames, or outside the field, a choice stays in its box")
{
    MainCallback callback = gMain.callback2;
    u16 *tilemap = AllocZeroed(BG_SCREEN_SIZE);
    u32 windowId, corner, letter, frameType = 0, field = 0;

    PARAMETRIZE { frameType = TYPE_1;  field = TRUE; }
    PARAMETRIZE { frameType = TYPE_21; field = TRUE; }
    PARAMETRIZE { frameType = TYPE_22; field = FALSE; }

    gSaveBlock2Ptr->optionsWindowFrameType = frameType;
    if (field)
        gMain.callback2 = CB2_Overworld;
    windowId = OpenTwoAnswers(tilemap);
    Menu_MoveCursor(1);
    corner = PIXEL(0, 1);
    letter = PIXEL(11, 21);
    gMain.callback2 = callback;

    EXPECT_EQ(corner, TEXT_COLOR_WHITE);
    EXPECT_EQ(letter, TEXT_COLOR_DARK_GRAY);
    EXPECT_EQ(tilemap[4 * 32 + 4], STD_WINDOW_BASE_TILE_NUM | (STD_WINDOW_PALETTE_NUM << 12));
    EXPECT_EQ((u32)gWindows[windowId].window.paletteNum, DLG_WINDOW_PALETTE_NUM);

    FreeAllWindowBuffers();
    Free(tilemap);
}

TEST("FRAME TYPE 22: the referee of the Battle Arena has the box in the order of its tiles")
{
    static const struct BgTemplate sBg = { .bg = 0, .charBaseIndex = 2, .mapBaseIndex = 31 };
    u16 *tilemap = AllocZeroed(BG_SCREEN_SIZE);
    u32 frameType = 0, left = 0, edge = 0, inside = 0, bottomRight = 0;

    // First tile of the box, of the top edge, behind the text, last corner.
    PARAMETRIZE { frameType = TYPE_1;  left = 1; edge = 4; inside = 9; bottomRight = BG_TILE_V_FLIP(6); }
    PARAMETRIZE { frameType = TYPE_22; left = 0; edge = 6; inside = 9; bottomRight = 13; }

    gSaveBlock2Ptr->optionsWindowFrameType = frameType;
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, &sBg, 1);
    SetBgTilemapBuffer(0, tilemap);
    DrawArenaRefereeTextBox();
    EXPECT_EQ(tilemap[14 * 32], (0x30 + left) | (7 << 12));
    EXPECT_EQ(tilemap[14 * 32 + 10], (0x30 + edge) | (7 << 12));
    EXPECT_EQ(tilemap[16 * 32 + 10], (0x30 + inside) | (7 << 12));
    EXPECT_EQ(tilemap[19 * 32 + 29], (0x30 + bottomRight) | (7 << 12));
    Free(tilemap);
}

TEST("The Bag's and the buy menu's choices are strips with any FRAME TYPE")
{
    MainCallback callback = gMain.callback2;
    u16 *tilemap = AllocZeroed(BG_SCREEN_SIZE);
    u32 windowId, corner, chosen, frameType = 0, shop = 0;

    PARAMETRIZE { frameType = TYPE_1;  shop = FALSE; }
    PARAMETRIZE { frameType = TYPE_22; shop = FALSE; }
    PARAMETRIZE { frameType = TYPE_1;  shop = TRUE; }

    gSaveBlock2Ptr->optionsWindowFrameType = frameType;
    gMain.callback2 = shop ? CB2_BuyMenu : CB2_BagMenuRun;
    windowId = OpenTwoAnswersFramedAt(tilemap, 1); // the Bag's frame tiles
    corner = PIXEL(0, 1);
    chosen = PIXEL(11, 5);
    gMain.callback2 = callback;

    EXPECT_EQ(corner, 0);  // outside the oblique end
    EXPECT_EQ(chosen, 1);  // the chosen answer's letters are white
    EXPECT_EQ(tilemap[4 * 32 + 4], 0); // the frame is gone

    FreeAllWindowBuffers();
    Free(tilemap);
}

TEST("The Bag's menu windows take the slanted frame and its colors with any FRAME TYPE")
{
    static const struct BgTemplate sBg = { .bg = 0, .charBaseIndex = 2, .mapBaseIndex = 31 };
    static const struct WindowTemplate sWindows[] =
    {
        { .bg = 0, .tilemapLeft = 5, .tilemapTop = 5, .width = 6, .height = 4, .paletteNum = 15, .baseBlock = 0x125 },
        DUMMY_WIN_TEMPLATE,
    };
    const u16 *frame = &gPlttBufferUnfaded[BG_PLTT_ID(STD_WINDOW_PALETTE_NUM)];
    u16 kit[UI_KIT_COLOR_COUNT];

    gSaveBlock2Ptr->optionsWindowFrameType = TYPE_1;
    // Not the colors the frame's own file has.
    gSaveBlock3Ptr->extraOptions.uiTheme = UI_THEME_GOLD;
    gSaveBlock3Ptr->challengeSettings.darkUi = TRUE;
    UiKit_GetPalette(kit);
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, &sBg, 1);
    InitWindows(sWindows);
    LoadSlantWindowBorderGfx(0, 1, BG_PLTT_ID(STD_WINDOW_PALETTE_NUM));

    EXPECT_EQ(frame[13], kit[13]);
    EXPECT_EQ(frame[8], kit[12]); // LoadSlantFrameEntries: 8 is the second BAND_LOW

    FreeAllWindowBuffers();
}

TEST("Strips in two columns touch: one slanted line between them")
{
    static const struct BgTemplate sBg = { .bg = 0, .charBaseIndex = 2, .mapBaseIndex = 31 };
    static const struct WindowTemplate sWindows[] =
    {
        { .bg = 0, .tilemapLeft = 15, .tilemapTop = 9, .width = 14, .height = 4, .paletteNum = 15, .baseBlock = 0x125 },
        DUMMY_WIN_TEMPLATE,
    };
    static const u8 sLetter[] = _("A");
    static const struct MenuAction sAnswers[] =
    {
        {sLetter, {NULL}}, {sLetter, {NULL}}, {sLetter, {NULL}}, {sLetter, {NULL}},
    };
    MainCallback callback = gMain.callback2;
    u16 *tilemap = AllocZeroed(BG_SCREEN_SIZE);
    u32 reach, before, next, top, chosenReach;

#define GRID_PIXEL(x, y) ((((u8 *)gWindows[0].tileData)[((y) / 8 * 14 + (x) / 8) * TILE_SIZE_4BPP + (y) % 8 * 4 + (x) % 8 / 2] >> ((x) % 2 * 4)) & 0xF)

    gMain.callback2 = CB2_BagMenuRun;
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, &sBg, 1);
    SetBgTilemapBuffer(0, tilemap);
    InitWindows(sWindows);
    DrawStdFrameWithCustomTileAndPalette(0, FALSE, 1, STD_WINDOW_PALETTE_NUM);
    FillWindowPixelBuffer(0, PIXEL_FILL(TEXT_COLOR_WHITE));
    PrintMenuActionGrid(0, FONT_NARROW, 8, 1, 56, 2, 2, sAnswers, (const u8[]){0, 1, 2, 3});
    InitMenuActionGrid(0, 56, 2, 2, 0);
    reach = GRID_PIXEL(58, 3); // past the middle of the window, still the first strip
    before = GRID_PIXEL(61, 3);
    next = GRID_PIXEL(62, 3);
    top = GRID_PIXEL(56, 17);  // the same, second row
    ChangeMenuGridCursorPosition(1, 0);
    chosenReach = GRID_PIXEL(58, 3);
    gMain.callback2 = callback;

    EXPECT_EQ(reach, 12);  // the chosen strip's right part
    EXPECT_EQ(before, 12); // no hole and one line:
    EXPECT_EQ(next, 10);   // the next strip's edge
    EXPECT_NE(top, 0);
    EXPECT_EQ(chosenReach, 14); // drawn back to white when the cursor leaves
#undef GRID_PIXEL

    FreeAllWindowBuffers();
    Free(tilemap);
}

TEST("The Bag and the buy menu have the slanted message box with any FRAME TYPE")
{
    static const struct BgTemplate sBg = { .bg = 0, .charBaseIndex = 2, .mapBaseIndex = 31 };
    static const struct WindowTemplate sWindows[] =
    {
        { .bg = 0, .tilemapLeft = 2, .tilemapTop = 15, .width = 27, .height = 4, .paletteNum = 15, .baseBlock = 0x125 },
        DUMMY_WIN_TEMPLATE,
    };
    const u16 *box = &gPlttBufferUnfaded[BG_PLTT_ID(13)];
    MainCallback callback = gMain.callback2;
    u16 *tilemap = AllocZeroed(BG_SCREEN_SIZE);
    u16 kit[UI_KIT_COLOR_COUNT];
    u32 shop = 0, corner;

    PARAMETRIZE { shop = FALSE; }
    PARAMETRIZE { shop = TRUE; }

    gSaveBlock2Ptr->optionsWindowFrameType = TYPE_1;
    gSaveBlock3Ptr->extraOptions.uiTheme = UI_THEME_GOLD;
    UiKit_GetPalette(kit);
    gMain.callback2 = shop ? CB2_BuyMenu : CB2_BagMenuRun;
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, &sBg, 1);
    SetBgTilemapBuffer(0, tilemap);
    InitWindows(sWindows);
    LoadSlantMessageBoxGfx(0, 10, BG_PLTT_ID(13));
    DrawDialogFrameWithCustomTileAndPalette(0, FALSE, 10, 13);
    corner = tilemap[14 * 32];
    gMain.callback2 = callback;

    EXPECT_EQ(corner, 10 | (13 << 12)); // the other boxes start at tile 11
    EXPECT_EQ(box[11], kit[UI_KIT_BAND_LIT]);
    EXPECT_EQ(box[13], kit[UI_KIT_BASE]);

    FreeAllWindowBuffers();
    Free(tilemap);
}

TEST("Strips: a gap or a missing answer in a grid has no strip, and the ones around it are closed")
{
    static const struct BgTemplate sBg = { .bg = 0, .charBaseIndex = 2, .mapBaseIndex = 31 };
    static const struct WindowTemplate sWindows[] =
    {
        { .bg = 0, .tilemapLeft = 15, .tilemapTop = 9, .width = 14, .height = 4, .paletteNum = 15, .baseBlock = 0x125 },
        DUMMY_WIN_TEMPLATE,
    };
    static const u8 sLetter[] = _("A");
    static const u8 sNothing[] = _("");
    struct MenuAction answers[4];
    MainCallback callback = gMain.callback2;
    u16 *tilemap = AllocZeroed(BG_SCREEN_SIZE);
    u32 blank = 0, inBlank, i;

    PARAMETRIZE { blank = 2; } // TMs in the Bag: nothing beside CANCEL
    PARAMETRIZE { blank = 3; }

#define GRID_PIXEL(x, y) ((((u8 *)gWindows[0].tileData)[((y) / 8 * 14 + (x) / 8) * TILE_SIZE_4BPP + (y) % 8 * 4 + (x) % 8 / 2] >> ((x) % 2 * 4)) & 0xF)

    for (i = 0; i < 4; i++)
        answers[i] = (struct MenuAction){i == blank ? sNothing : sLetter, {NULL}};
    gMain.callback2 = CB2_BagMenuRun;
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, &sBg, 1);
    SetBgTilemapBuffer(0, tilemap);
    InitWindows(sWindows);
    DrawStdFrameWithCustomTileAndPalette(0, FALSE, 1, STD_WINDOW_PALETTE_NUM);
    FillWindowPixelBuffer(0, PIXEL_FILL(TEXT_COLOR_WHITE));
    PrintMenuActionGrid(0, FONT_NARROW, 8, 1, 56, 2, 2, answers, (const u8[]){0, 1, 2, 3});
    InitMenuActionGrid(0, 56, 2, 2, 0);
    gMain.callback2 = callback;

    inBlank = GRID_PIXEL(blank == 2 ? 30 : 86, 24);
    EXPECT_EQ(inBlank, 0);
    if (blank == 2)
    {
        EXPECT_EQ(GRID_PIXEL(57, 24), 0);  // before CANCEL's slant
        EXPECT_EQ(GRID_PIXEL(59, 24), 10); // its own left edge
    }
    else
    {
        EXPECT_EQ(GRID_PIXEL(51, 24), 10); // the last strip has a right edge
        EXPECT_EQ(GRID_PIXEL(60, 24), 0);
    }
#undef GRID_PIXEL

    FreeAllWindowBuffers();
    Free(tilemap);
}
