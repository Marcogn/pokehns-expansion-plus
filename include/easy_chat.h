#ifndef GUARD_EASYCHAT_H
#define GUARD_EASYCHAT_H

#include "main.h"

struct EasyChatScreenTemplate
{
    u8 type;
    u8 numColumns;
    u8 numRows;
    u8 frameId:7;
    u8 fourFooterOptions:1;
    const u8 *titleText;
    const u8 *instructionsText1;
    const u8 *instructionsText2;
    const u8 *confirmText1;
    const u8 *confirmText2;
};

struct EasyChatScreen
{
    /*0x00*/ u8 type;
    /*0x01*/ u8 templateId;
    /*0x02*/ u8 numColumns;
    /*0x03*/ u8 numRows;
    /*0x04*/ u8 inputState;
    /*0x05*/ s8 mainCursorColumn;
    /*0x06*/ s8 mainCursorRow;
    /*0x07*/ u8 maxWords;
    /*0x08*/ u8 inputStateBackup;
    /*0x09*/ bool8 inAlphabetMode;
    /*0x0A*/ s8 keyboardColumn;
    /*0x0B*/ s8 keyboardRow;
    /*0x0C*/ u8 keyboardScrollOffset;
    /*0x0D*/ u8 keyboardLastRow;
    /*0x0E*/ u8 wordSelectScrollOffset;
    /*0x0F*/ u8 wordSelectLastRow;
    /*0x10*/ s8 wordSelectColumn;
    /*0x11*/ s8 wordSelectRow;
    /*0x12*/ u8 displayedPersonType;
    /*0x13*/ u8 unused; // Set to 0, never read
    /*0x14*/ u8 quizTitle[32];
    /*0x34*/ const u8 *titleText;
    /*0x38*/ u16 *savedPhrase;
    /*0x3C*/ u16 currentPhrase[9];
};

struct EasyChatScreenControl
{
    u16 funcState;      // of LoadEasyChatScreen
    u8 phraseCursor;    // where the two cursors are drawn
    u8 listCursor;
    u8 yesNoCursor;
    u8 textBuffer[64];
};

// Room for the text in a slot of the phrase and in the two kinds of list
#define EASY_CHAT_SLOT_TEXT_WIDTH   84
#define EASY_CHAT_LIST_GROUP_WIDTH  64
#define EASY_CHAT_LIST_WORD_WIDTH   90
// The two lines of a message. Its page leans: on the last row of the second line
// the right edge is 4 pixels further left, and 6 are left empty.
#define EASY_CHAT_MESSAGE_X         16
#define EASY_CHAT_MESSAGE_WIDTH     212

struct EasyChatWordInfo
{
    const u8 *text;
    int alphabeticalOrder;
    int enabled;
};

typedef union
{
    const u16 *valueList;
    const struct EasyChatWordInfo *words;
} EasyChatGroupWordData;

struct EasyChatGroup
{
    const u8 *name;
    EasyChatGroupWordData wordData;
    u16 numWords;
    u16 numEnabledWords;
};

struct EasyChatScreenWordData
{
    u16 numUnlockedGroups;
    u16 unlockedGroupIds[EC_NUM_GROUPS];
    u16 numUnlockedAlphabetWords[EC_NUM_ALPHABET_GROUPS];
    u16 unlockedAlphabetWords[EC_NUM_ALPHABET_GROUPS][EC_MAX_WORDS_IN_GROUP];
    u8 unused[44];
    u16 selectedGroupWords[EC_MAX_WORDS_IN_GROUP];
    u16 numSelectedGroupWords;
}; /*size = 0x3BA4*/

struct EasyChatWordsByLetter
{
    const u16 *words;
    int numWords;
};

void InitEasyChatPhrases(void);
void ShowEasyChatScreen(void);
u8 *CopyEasyChatWord(u8 *dest, u16 easyChatWord);
bool32 IsEasyChatAnswerUnlocked(int easyChatWord);
void InitializeEasyChatWordArray(u16 *words, u16 length);
u8 *ConvertEasyChatWordsToString(u8 *dest, const u16 *src, u16 columns, u16 rows);
bool8 IsBardWordInvalid(u16 easyChatWord);
u16 GetRandomEasyChatWordFromGroup(u16 groupId);
u16 UnlockRandomTrendySaying(void);
u16 EasyChat_GetNumWordsInGroup(u8 groupId);
u16 GetRandomEasyChatWordFromUnlockedGroup(u16 groupId);
void DoEasyChatScreen(u8 type, u16 *words, MainCallback exitCallback, u8 displayedPersonType);
void InitQuestionnaireWords(void);
void UnlockTrendySaying(u8 wordIndex);
#if TESTING
// Every text of a type of screen, as the screen itself picks it: the title
// (empty if it has none) and the lines of each message (NULL: no such line).
#define EASY_CHAT_TEST_LINES 20
void EasyChat_TestGetTexts(u32 type, u8 *title, const u8 *lines[EASY_CHAT_TEST_LINES]);
const u8 *EasyChat_TestGetGroupName(u32 group);
#endif

#endif // GUARD_EASYCHAT_H
