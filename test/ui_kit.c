#include "global.h"
#include "bag_screen.h"
#include "challenge_menu.h"
#include "decompress.h"
#include "dexnav.h"
#include "gpu_regs.h"
#include "item_menu_icons.h"
#include "main.h"
#include "malloc.h"
#include "option_menu.h"
#include "overworld.h"
#include "palette.h"
#include "quest_book.h"
#include "sprite.h"
#include "task.h"
#include "settings_screen.h"
#include "string_util.h"
#include "text.h"
#include "text_window.h"
#include "ui_kit.h"
#include "ui_theme.h"
#include "window.h"
#include "test/test.h"
#include "constants/rgb.h"
#include "contrast.h"

static const struct SettingsTab *GetTab(u32 i)
{
    return i < OPTION_MENU_TAB_COUNT ? &gOptionMenuTabs[i] : &gChallengeMenuTabs[i - OPTION_MENU_TAB_COUNT];
}

#define TAB_TOTAL (OPTION_MENU_TAB_COUNT + CHALLENGE_MENU_TAB_COUNT)

TEST("UI kit: in every color and mode the text can be read on what is behind it")
{
    static const struct { u8 text, behind, atLeast; } sPairs[] =
    {
        { UI_KIT_TEXT,     UI_KIT_PAGE,      45 },
        { UI_KIT_TEXT,     UI_KIT_LINE,      45 },
        { UI_KIT_TEXT,     UI_KIT_TAB_LIGHT, 45 },
        { UI_KIT_WHITE,    UI_KIT_BASE,      45 },
        { UI_KIT_WHITE,    UI_KIT_TAB,       45 },
        { UI_KIT_WHITE,    UI_KIT_GREY,      45 }, // the chosen value of a locked row
        { UI_KIT_BAND_LOW, UI_KIT_WHITE,     40 }, // the chosen value of the selected row: Gold's is 4.2
        { UI_KIT_ACCENT,   UI_KIT_PAGE,      30 },
        { UI_KIT_GLOW,     UI_KIT_BASE,      30 },
        { UI_KIT_WHITE,    UI_KIT_BAND_LOW,  30 }, // bands keep the strip's colors
        { UI_KIT_WHITE,    UI_KIT_BAND_LIT,  30 },
        { UI_KIT_DIM,      UI_KIT_PAGE,      30 }, // the values that are not chosen
        { UI_KIT_DIM,      UI_KIT_LINE,      25 },
        { UI_KIT_BAND_DIM, UI_KIT_BAND_LIT,  25 },
        { UI_KIT_BAND_DIM, UI_KIT_BASE,      45 }, // the labels of the panel of the calls
    };
    u32 theme = 0, dark = 0;
    u16 palette[UI_KIT_COLOR_COUNT];

    for (u32 i = 0; i < UI_THEME_COUNT * 2; i++)
        PARAMETRIZE { theme = i / 2; dark = i % 2; }

    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
    UiKit_GetPalette(palette);
    for (u32 i = 0; i < ARRAY_COUNT(sPairs); i++)
        EXPECT_GE(Contrast(palette[sPairs[i].text], palette[sPairs[i].behind]), sPairs[i].atLeast);
    // DARK UI is dark also with COLOR on DEFAULT.
    EXPECT_EQ(Luminance(palette[UI_KIT_PAGE]) < Luminance(palette[UI_KIT_TEXT]), dark);
}

TEST("UI kit: a list scrolls past its middle row and only a new press goes round")
{
    struct UiKitList list = { .count = 8, .shown = 6 };

    EXPECT(!UiKitList_Move(&list, FALSE, FALSE));
    for (u32 i = 1; i < 8; i++)
    {
        EXPECT(UiKitList_Move(&list, TRUE, FALSE));
        EXPECT_EQ(UiKitList_GetSelected(&list), i);
        // The cursor waits on the fourth row while there is more below.
        EXPECT_EQ(list.scroll, i <= 3 ? 0 : min(i - 3, 2));
    }
    EXPECT(!UiKitList_Move(&list, TRUE, FALSE));
    EXPECT_EQ(UiKitList_GetSelected(&list), 7);
    EXPECT(UiKitList_Move(&list, TRUE, TRUE));
    EXPECT_EQ(UiKitList_GetSelected(&list), 0);
    EXPECT(UiKitList_Move(&list, FALSE, TRUE));
    EXPECT_EQ(UiKitList_GetSelected(&list), 7);
    EXPECT_EQ(list.scroll, 2);
    for (u32 i = 7; i-- > 0;)
    {
        EXPECT(UiKitList_Move(&list, FALSE, FALSE));
        EXPECT_EQ(UiKitList_GetSelected(&list), i);
        EXPECT_EQ(list.scroll, i >= 4 ? 2 : i >= 2 ? i - 2 : 0);
    }
}

TEST("UI kit: a list shorter than the screen never scrolls")
{
    struct UiKitList list = { .count = 3, .shown = 6 };

    for (u32 i = 1; i <= 3; i++)
    {
        EXPECT(UiKitList_Move(&list, TRUE, TRUE));
        EXPECT_EQ(list.row, i % 3);
        EXPECT_EQ(list.scroll, 0);
    }
    EXPECT(UiKitList_Move(&list, FALSE, TRUE));
    EXPECT_EQ(list.row, 2);
    EXPECT_EQ(list.scroll, 0);
}

TEST("UI kit: an oblique band moves a pixel left every two rows and stays in its window")
{
    // The runner sets up no windows: one of 4x2 tiles, by hand.
    const u32 windowId = 0;
    struct Window before = gWindows[windowId];
    u8 *tiles = AllocZeroed(4 * 2 * TILE_SIZE_4BPP);

    gWindows[windowId] = (struct Window){ .window = { .width = 4, .height = 2 }, .tileData = tiles };
    UiKit_FillLean(windowId, 5, 2, 18, 20, 7, UI_KIT_LEAN_BOTH); // past the bottom and the left edge
    for (s32 y = 0; y < 16; y++)
    {
        s32 shift = (y - 2) / 2;
        for (s32 x = 0; x < 32; x++)
        {
            u32 pixels = tiles[((y / 8) * 4 + x / 8) * TILE_SIZE_4BPP + (y % 8) * 4 + (x % 8) / 2];
            u32 pixel = x % 2 ? pixels >> 4 : pixels & 0xF;
            EXPECT_EQ(pixel, (y >= 2 && x >= 5 - shift && x <= 18 - shift) ? 7 : 0);
        }
    }
    gWindows[windowId] = before;
    Free(tiles);
}

// Pixels of a color in a window, as they are drawn.
static u32 CountPixels(u32 windowId, u32 color)
{
    const struct Window *window = &gWindows[windowId];
    u32 count = 0;

    for (u32 i = 0; i < window->window.width * window->window.height * TILE_SIZE_4BPP; i++)
        count += ((window->tileData[i] & 0xF) == color) + ((window->tileData[i] >> 4) == color);
    return count;
}

static void CB2_ScreenClosed(void)
{
}

// Runs the real screen with a key pressed on the first frame.
static void PressOnScreen(u32 key, u32 frames)
{
    gMain.newKeys = gMain.newAndRepeatedKeys = key;
    for (u32 i = 0; i < frames && gMain.callback2 != CB2_ScreenClosed; i++)
    {
        gMain.callback2();
        gMain.newKeys = gMain.newAndRepeatedKeys = 0;
        VBlankIntrWait(); // a fade waits for the palettes to be copied
    }
}

TEST("UI kit: the page behind a list is plain, and its rows have no ground of their own")
{
    // Oblique stripes and grey rows together made a checkerboard, and tired the eyes.
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback, testSaved = gMain.savedCallback;
    u32 testState = gMain.state;
    u32 screen = 0, line[2] = {0}, text[2] = {0};
    bool32 closed, pageLayer;

    PARAMETRIZE { screen = 0; }
    PARAMETRIZE { screen = 1; }

    gMain.savedCallback = CB2_ScreenClosed;
    gMain.state = 0;
    if (screen == 0)
        SetMainCallback2(CB2_InitOptionMenu);
    else
        QuestBook_Init(CB2_ScreenClosed);
    PressOnScreen(0, 60);
    pageLayer = (GetGpuReg(REG_OFFSET_DISPCNT) & DISPCNT_BG3_ON) != 0; // the stripes' own
    line[0] = CountPixels(1, UI_KIT_LINE); // WIN_ROWS, in both
    text[0] = CountPixels(1, UI_KIT_TEXT) + CountPixels(1, UI_KIT_DIM); // a new game's quests are locked
    for (u32 i = 0; i < 5; i++) // far enough for the list to scroll
        PressOnScreen(DPAD_DOWN, 10);
    line[1] = CountPixels(1, UI_KIT_LINE);
    text[1] = CountPixels(1, UI_KIT_TEXT) + CountPixels(1, UI_KIT_DIM);
    PressOnScreen(B_BUTTON, 90);
    closed = gMain.callback2 == CB2_ScreenClosed;

    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.savedCallback = testSaved;
    gMain.state = testState;
    gMain.newKeys = gMain.newAndRepeatedKeys = 0;

    EXPECT(closed);
    EXPECT(!pageLayer);
    for (u32 i = 0; i < 2; i++)
    {
        EXPECT_GT(text[i], 100);
        EXPECT_EQ(line[i], 0);
    }
}

TEST("Bag screen: the rows have no ground of their own")
{
    const u32 windowId = 0;
    struct Window before = gWindows[windowId];
    u8 *tiles = AllocZeroed(20 * 13 * TILE_SIZE_4BPP);

    gWindows[windowId] = (struct Window){ .window = { .width = 20, .height = 13 }, .tileData = tiles };
    for (s32 row = 0; row < BAG_ROWS_SHOWN; row++) // the band leaves nothing behind either
    {
        BagScreen_DrawRowBand(windowId, row);
        EXPECT_GT(CountPixels(windowId, UI_KIT_BAND_LIT), 100);
        EXPECT_EQ(CountPixels(windowId, UI_KIT_LINE), 0);
    }
    gWindows[windowId] = before;
    Free(tiles);
}

TEST("Bag screen: the bag stays on the dark panel in every pocket")
{
    const struct CompressedSpriteSheet *sheet = NULL;
    u8 *tiles = Alloc(0x3000);
    s32 margin = DISPLAY_WIDTH, top = DISPLAY_HEIGHT, bottom = 0;

    PARAMETRIZE { sheet = &gBagMaleSpriteSheet; }
    PARAMETRIZE { sheet = &gBagFemaleSpriteSheet; }

    DecompressDataWithHeaderWram(sheet->data, tiles);
    for (u32 i = 0; i < 0x3000 * 2; i++) // pixels of the 64x64 pictures, one after the other
    {
        u32 tile = i / 64;
        s32 x = BAG_SPRITE_X + ((s32)((tile % 8) * 8 + i % 8) - 32) * BAG_SPRITE_SCALE / 256;
        s32 y = BAG_SPRITE_Y + ((s32)((tile / 8 % 8) * 8 + i / 8 % 8) - 32) * BAG_SPRITE_SCALE / 256;

        if (((tiles[i / 2] >> (i % 2 * 4)) & 0xF) == 0)
            continue;
        margin = min(margin, x);
        margin = min(margin, BAG_PANEL_RIGHT - (y - BAG_LIST_TOP) / 2 - x);
        top = min(top, y);
        bottom = max(bottom, y);
    }
    Free(tiles);
    EXPECT_GE(margin, 8);
    // In the middle of the panel's height; hers is a little shorter at the top.
    EXPECT_LE(abs((top - BAG_LIST_TOP) - (BAG_BAR_TOP - 1 - bottom)), 8);
}

TEST("DexNav: the labels of the panel stay on its dark ground")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    u32 testState = gMain.state, page, white, header;
    bool32 closed;

    gMain.state = 0;
    ResetPaletteFade(); // the task waits for a fade, and another test may have left one
    CreateTask(Task_OpenDexNavFromStartMenu, 0);
    RunTasks();
    PressOnScreen(0, 60);
    page = CountPixels(2, UI_KIT_PAGE); // WINDOW_PANEL
    white = CountPixels(2, UI_KIT_WHITE);
    header = GetGpuReg(REG_OFFSET_BG0CNT) >> 8 & 0x1F; // the BG of all the windows
    gMain.newKeys = B_BUTTON;
    for (u32 i = 0; i < 90 && gMain.callback2 != CB2_ReturnToFieldWithOpenMenu; i++)
    {
        gMain.callback2();
        gMain.newKeys = 0;
        VBlankIntrWait();
    }
    closed = gMain.callback2 == CB2_ReturnToFieldWithOpenMenu;
    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.state = testState;

    EXPECT(closed);
    EXPECT_GT(white, 100);
    EXPECT_EQ(page, 0);
    EXPECT_EQ(header, 31);
}

TEST("Options and challenges: every description fits its two lines")
{
    u32 tab = 0;
    for (u32 i = 0; i < TAB_TOTAL; i++)
        PARAMETRIZE { tab = i; }

    for (u32 i = 0; i < GetTab(tab)->count; i++)
    {
        const struct SettingsItem *item = &GetTab(tab)->items[i];
        // The rows without a list of names (the frame, Next, Save) have one.
        for (u32 j = 0; j < max(item->numChoices, 1); j++)
        {
            const u8 *text = item->descriptions[j];
            u32 lines = 1;
            for (u32 k = 0; text[k] != EOS; k++)
                lines += text[k] == CHAR_NEWLINE;
            EXPECT_LE(lines, 2);
            EXPECT_LE(GetStringWidth(SETTINGS_FONT, text, 0), SETTINGS_DESC_WIDTH);
        }
    }
}

TEST("Options and challenges: the choices never touch the name of their row")
{
    u32 tab = 0;
    for (u32 i = 0; i < TAB_TOTAL; i++)
        PARAMETRIZE { tab = i; }

    for (u32 i = 0; i < GetTab(tab)->count; i++)
    {
        const struct SettingsItem *item = &GetTab(tab)->items[i];
        struct SettingsRow row = { .name = item->name, .choices = item->choiceNames, .choiceCount = item->numChoices };
        u32 nameEnd = SETTINGS_NAME_X + GetStringWidth(SETTINGS_FONT, item->name, 0);

        if (item->numChoices == 0 || (item->choiceNames != NULL && SettingsScreen_ChoicesFit(&row)))
            continue;
        // One at a time, between "<" and ">".
        EXPECT_LE(nameEnd + SETTINGS_TEXT_GAP, SETTINGS_CYCLE_LEFT);
        for (u32 j = 0; j < item->numChoices; j++)
        {
            const u8 *text = item->choiceNames != NULL ? item->choiceNames[j] : ChallengeMenu_GetOneTypeName(j);
            // Two arrows of 6 px and the slanted sides of the tab.
            EXPECT_LE(GetStringWidth(SETTINGS_FONT, text, 0) + 2 * 6 + 2 * 11, SETTINGS_CHOICES_RIGHT - SETTINGS_CYCLE_LEFT);
        }
    }
}

TEST("Options: the text beside the sample of a frame, and the question beside Yes and No, leave them room")
{
    const struct SettingsItem *frame = NULL;

    for (u32 i = 0; i < gOptionMenuTabs[0].count; i++)
    {
        if (gOptionMenuTabs[0].items[i].choiceNames == NULL)
            frame = &gOptionMenuTabs[0].items[i];
    }
    EXPECT(frame != NULL);
    EXPECT_LE(SETTINGS_DESC_X + GetStringWidth(SETTINGS_FONT, frame->descriptions[0], 0), SETTINGS_FRAME_LEFT);
    EXPECT_LE(SETTINGS_DESC_X + GetStringWidth(SETTINGS_FONT, gText_ConfirmChallenges, 0), SETTINGS_CONFIRM_LEFT - 8);
}

TEST("UI kit: a ball is a ring of the band's colors around its inside, grey when off")
{
    const u32 windowId = 0;
    struct Window before = gWindows[windowId];
    u8 *tiles = AllocZeroed(4 * 4 * TILE_SIZE_4BPP);
    static const u8 sOn[] = { UI_KIT_BASE, UI_KIT_BAND_LIT, UI_KIT_GLOW, UI_KIT_ACCENT };
    static const u8 sOff[] = { UI_KIT_BASE, UI_KIT_GREY, UI_KIT_RIM, UI_KIT_ACCENT };

    gWindows[windowId] = (struct Window){ .window = { .width = 4, .height = 4 }, .tileData = tiles };
    for (u32 on = 0; on < 2; on++)
    {
        UiKit_DrawBall(windowId, 16, 16, 10, on, UI_KIT_ACCENT);
        // From the edge in, along the row through the middle: both sides.
        for (u32 i = 0; i < 4; i++)
        {
            u32 left = 6 + i, right = 26 - i;
            const u8 *row = &tiles[2 * 4 * TILE_SIZE_4BPP];
            EXPECT_EQ((row[left / 8 * TILE_SIZE_4BPP + left % 8 / 2] >> (left % 2 * 4)) & 0xF, on ? sOn[i] : sOff[i]);
            EXPECT_EQ((row[right / 8 * TILE_SIZE_4BPP + right % 8 / 2] >> (right % 2 * 4)) & 0xF, on ? sOn[i] : sOff[i]);
        }
        EXPECT_EQ(tiles[0], 0); // the corner is not the ball's
    }
    gWindows[windowId] = before;
    Free(tiles);
}
