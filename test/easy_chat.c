#include "global.h"
#include "easy_chat.h"
#include "main.h"
#include "palette.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "ui_kit.h"
#include "ui_theme.h"
#include "window.h"
#include "test/test.h"
#include "constants/easy_chat.h"

static void CB2_AfterEasyChat(void)
{
}

static void PressOn(u32 key, u32 frames)
{
    gMain.newKeys = gMain.newAndRepeatedKeys = key;
    for (u32 i = 0; i < frames && gMain.callback2 != CB2_AfterEasyChat; i++)
    {
        gMain.callback2();
        gMain.newKeys = gMain.newAndRepeatedKeys = 0;
        VBlankIntrWait(); // a fade waits for the palettes to be copied
    }
}

static u32 GetPixel(u32 x, u32 y)
{
    u32 pair = gWindows[0].tileData[(y / 8 * 30 + x / 8) * TILE_SIZE_4BPP + y % 8 * 4 + x % 8 / 2];
    return x % 2 ? pair >> 4 : pair & 0xF;
}

static bool32 IsBand(u32 color)
{
    return color == UI_KIT_BAND_LIT || color == UI_KIT_BAND_LOW;
}

struct Box
{
    s32 left, right, top, bottom;
};

static void Grow(struct Box *box, s32 x, s32 y)
{
    box->left = min(box->left, x);
    box->right = max(box->right, x);
    box->top = min(box->top, y);
    box->bottom = max(box->bottom, y);
}

// Where the selected letter is: the band, and the white of the letter in it.
static void FindLetter(struct Box *band, struct Box *letter)
{
    *band = *letter = (struct Box){.left = 240, .right = 0, .top = 160, .bottom = 0};
    for (u32 y = 92; y < 148; y++)
    {
        for (u32 x = 0; x < 178; x++)
        {
            u32 color = GetPixel(x, y);

            if (IsBand(color))
                Grow(band, x, y);
            else if (color == UI_KIT_WHITE)
                Grow(letter, x, y);
        }
    }
}

static bool32 IsBandInRows(u32 top, u32 bottom)
{
    for (u32 y = top; y <= bottom; y++)
        for (u32 x = 0; x < 240; x++)
            if (IsBand(GetPixel(x, y)))
                return TRUE;
    return FALSE;
}

TEST("Easy chat: every word fits in the phrase and in the list")
{
    u8 text[64];

    for (u32 group = 0; group < EC_NUM_GROUPS; group++)
    {
        for (u32 index = 0; index <= EC_MASK_INDEX; index++)
        {
            CopyEasyChatWord(text, EC_WORD(group, index));
            EXPECT_LE(GetStringWidth(GetFontIdToFit(text, FONT_SMALL, 0, EASY_CHAT_SLOT_TEXT_WIDTH), text, 0), EASY_CHAT_SLOT_TEXT_WIDTH);
            EXPECT_LE(GetStringWidth(GetFontIdToFit(text, FONT_SMALL, 0, EASY_CHAT_LIST_WORD_WIDTH), text, 0), EASY_CHAT_LIST_WORD_WIDTH);
        }
    }
}

TEST("Easy chat: the title and the messages of every type of screen fit, and the groups' names")
{
    const u8 *lines[EASY_CHAT_TEST_LINES];
    u8 title[64];
    u32 titles = 0;

    // The quiz is named after its author.
    StringCopy(gSaveBlock1Ptr->lilycoveLady.quiz.playerName, COMPOUND_STRING("WWWWWWW"));
    gSaveBlock1Ptr->lilycoveLady.quiz.language = GAME_LANGUAGE;
    for (u32 type = 0; type <= EASY_CHAT_TYPE_QUESTIONNAIRE; type++)
    {
        EasyChat_TestGetTexts(type, title, lines);
        titles += title[0] != EOS;
        EXPECT_LE(GetStringWidth(FONT_SMALL, title, 0), UI_KIT_HEADER_TITLE_WIDTH);
        EXPECT(lines[0] != NULL); // the instructions
        for (u32 i = 0; i < ARRAY_COUNT(lines); i++)
        {
            if (lines[i] != NULL)
                EXPECT_LE(GetStringWidth(FONT_NORMAL, lines[i], 0), EASY_CHAT_MESSAGE_WIDTH);
        }
    }
    EXPECT_EQ(titles, EASY_CHAT_TYPE_QUESTIONNAIRE); // all but the quiz being written

    for (u32 group = 0; group < EC_NUM_GROUPS; group++)
    {
        const u8 *name = EasyChat_TestGetGroupName(group);

        EXPECT_LE(GetStringWidth(GetFontIdToFit(name, FONT_SMALL, 0, EASY_CHAT_LIST_GROUP_WIDTH), name, 0), EASY_CHAT_LIST_GROUP_WIDTH);
    }
}

TEST("Easy chat: it wears COLOR and DARK UI, letters sit in the middle of the cursor, the phrase is saved")
{
    MainCallback testCallback = gMain.callback2, testVBlank = gMain.vblankCallback;
    u32 theme = 0, dark = 0;
    s32 across = 0, down = 0;
    u16 kit[UI_KIT_COLOR_COUNT], shown[UI_KIT_COLOR_COUNT], words[9];
    bool32 fifthRowShown, left;

    PARAMETRIZE { theme = UI_THEME_DEFAULT; dark = 1; }
    PARAMETRIZE { theme = UI_THEME_CRYSTAL; dark = 0; }

    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
    ResetPaletteFade();
    InitializeEasyChatWordArray(words, ARRAY_COUNT(words));

    DoEasyChatScreen(EASY_CHAT_TYPE_MAIL, words, CB2_AfterEasyChat, EASY_CHAT_PERSON_DISPLAY_NONE);
    PressOn(0, 80);
    UiKit_GetPalette(kit);
    memcpy(shown, gPlttBufferUnfaded, sizeof(shown));

    // The first word: every letter gets the cursor, row by row.
    PressOn(A_BUTTON, 10);
    PressOn(SELECT_BUTTON, 10);
    for (u32 row = 0; row < 4; row++)
    {
        u32 letters = row < 2 ? 6 : 7;

        for (u32 column = 0; column < letters; column++)
        {
            struct Box band, letter;

            if (column != 0)
                PressOn(DPAD_RIGHT, 5);
            FindLetter(&band, &letter);
            // Twice the distance of the two middles, which are half pixels.
            across = max(across, abs((band.left + band.right) - (letter.left + letter.right)));
            down = max(down, abs((band.top + band.bottom) - (letter.top + letter.bottom)));
        }
        for (u32 column = 1; column < letters; column++)
            PressOn(DPAD_LEFT, 5);
        PressOn(DPAD_DOWN, 5);
    }
    PressOn(A_BUTTON, 10); // the letter A, after a whole turn
    PressOn(A_BUTTON, 10); // its first word

    // The ninth word is on the fifth row, which the list would cover.
    for (u32 i = 0; i < 4; i++)
        PressOn(DPAD_DOWN, 6);
    PressOn(A_BUTTON, 10);
    fifthRowShown = IsBandInRows(62, 76);
    PressOn(B_BUTTON, 10);

    PressOn(START_BUTTON, 10);
    PressOn(A_BUTTON, 60);
    left = gMain.callback2 == CB2_AfterEasyChat;
    ResetTasks();

    SetVBlankCallback(testVBlank);
    gMain.callback2 = testCallback;
    gMain.newKeys = gMain.newAndRepeatedKeys = 0;

    EXPECT(left);
    EXPECT_NE(words[0], EC_EMPTY_WORD);
    EXPECT_EQ(words[1], EC_EMPTY_WORD);
    EXPECT(fifthRowShown);
    EXPECT_LE(across, 1); // half a pixel
    EXPECT_LE(down, 1);
    for (u32 i = 0; i < UI_KIT_COLOR_COUNT; i++)
        EXPECT_EQ(shown[i], kit[i]);
}
