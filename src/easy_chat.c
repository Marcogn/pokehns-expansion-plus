#include "global.h"
#include "malloc.h"
#include "bard_music.h"
#include "bg.h"
#include "data.h"
#include "decompress.h"
#include "dewford_trend.h"
#include "dynamic_placeholder_text_util.h"
#include "easy_chat.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_message_box.h"
#include "field_weather.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "international_string_util.h"
#include "main.h"
#include "mystery_gift.h"
#include "menu.h"
#include "move.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "random.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text_window.h"
#include "ui_kit.h"
#include "window.h"
#include "constants/event_objects.h"
#include "constants/lilycove_lady.h"
#include "constants/mauville_old_man.h"
#include "constants/songs.h"
#include "constants/rgb.h"

static EWRAM_DATA struct EasyChatScreen *sEasyChatScreen = NULL;
static EWRAM_DATA struct EasyChatScreenControl *sScreenControl = NULL;
static EWRAM_DATA struct EasyChatScreenWordData *sWordData = NULL;

static void Task_InitEasyChatScreen(u8);
static void CB2_EasyChatScreen(void);
static bool8 InitEasyChatScreen(u8);
static void Task_EasyChatScreen(u8);
static void ExitEasyChatScreen(MainCallback);
static bool32 IsFuncIdForQuizLadyScreen(u16);
static void EnterQuizLadyScreen(u16);
static bool8 InitEasyChatScreenStruct(u8, u16 *, u8);
static void FreeEasyChatScreenStruct(void);
static u16 HandleEasyChatInput(void);
static u16 HandleEasyChatInput_Phrase(void);
static u16 HandleEasyChatInput_MainScreenButtons(void);
static u16 HandleEasyChatInput_Keyboard(void);
static u16 HandleEasyChatInput_WordSelect(void);
static u16 HandleEasyChatInput_ExitPrompt(void);
static u16 HandleEasyChatInput_ConfirmWordsYesNo(void);
static u16 HandleEasyChatInput_DeleteAllYesNo(void);
static u16 HandleEasyChatInput_QuizQuestion(void);
static u16 HandleEasyChatInput_WaitForMsg(void);
static u16 HandleEasyChatInput_StartConfirmLyrics(void);
static u16 HandleEasyChatInput_ConfirmLyricsYesNo(void);
static u16 StartConfirmExitPrompt(void);
static u16 TryConfirmWords(void);
static u8 GetEasyChatScreenFrameId(void);
static u8 GetEachChatScreenTemplateId(u8);
static void GetQuizTitle(u8 *);
static void ClearUnusedField(void);
static bool8 InitEasyChatScreenControl(void);
static s32 ProcessYesNoInput(void);
static bool8 LoadEasyChatScreen(void);
static void FreeEasyChatScreenControl(void);
static void StartEasyChatFunction(u16);
static bool8 InitEasyChatScreenWordData(void);
static void FreeEasyChatScreenWordData(void);
static u8 GetNumUnlockedEasyChatGroups(void);
static int FooterHasFourOptions(void);
static int DoDeleteAllButton(void);
static int DoQuizButton(void);
static int ExitKeyboardToMainScreen(void);
static int SelectKeyboardGroup(void);
static int StartSwitchKeyboardMode(void);
static int DeleteSelectedWord(void);
static u16 MoveKeyboardCursor(int);
static u16 MoveWordSelectCursor(u32);
static int SelectNewWord(void);
static u8 GetEasyChatBackupState(void);
static void SaveCurrentPhrase(void);
static void SetSpecialEasyChatResult(void);
static bool32 GetEasyChatCompleted(void);
static void ResetCurrentPhrase(void);
static void ResetCurrentPhraseToSaved(void);
static int IsQuizQuestionEmpty(void);
static int IsQuizAnswerEmpty(void);
static bool32 IsCurrentPhraseFull(void);
static bool32 IsCurrentPhraseEmpty(void);
static u16 GetSelectedGroupIndex(void);
static u8 GetUnlockedEasyChatGroupId(u8);
static void SetSelectedWordGroup(bool32, u16);
static int GetSelectedAlphabetGroupId(void);
static u16 GetNumWordsInSelectedGroup(void);
static void SetSelectedWord(u16);
static u16 GetSelectedWordIndex(void);
static u16 GetWordFromSelectedGroup(u16);
static bool32 DummyWordCheck(int);
static u16 GetWordIndexToReplace(void);
static int MoveKeyboardCursor_GroupNames(u32);
static int MoveKeyboardCursor_Alphabet(u32);
static int MoveKeyboardCursor_ButtonWindow(u32);
static void ReduceToValidKeyboardColumn(void);
static void SetKeyboardCursorInButtonWindow(void);
static bool8 IsSelectedKeyboardIndexInvalid(void);
static void SetKeyboardCursorToLastColumn(void);
static u8 GetLastAlphabetColumn(u8);
static void ReduceToValidWordSelectColumn(void);
static bool8 IsSelectedWordIndexInvalid(void);
static int DidPlayerInputMysteryGiftPhrase(void);
static u16 DidPlayerInputABerryMasterWifePhrase(void);
static void TryAddInterviewObjectEvents(void);
static const u8 *GetEasyChatWordGroupName(u8);
static bool8 EasyChatIsNationalPokedexEnabled(void);
static u16 GetRandomUnlockedEasyChatPokemon(void);
static void SetUnlockedEasyChatGroups(void);
static void SetUnlockedWordsByAlphabet(void);
static u8 *CopyEasyChatWordPadded(u8 *, u16, u16);
static u8 IsEasyChatWordUnlocked(u16);
static u16 SetSelectedWordGroup_GroupMode(u16);
static u16 SetSelectedWordGroup_AlphabetMode(u16);
static bool8 IsEasyChatIndexAndGroupUnlocked(u16, u8);
static int IsRestrictedWordSpecies(u16);
static void DoQuizAnswerEasyChatScreen(void);
static void DoQuizQuestionEasyChatScreen(void);
static void DoQuizSetAnswerEasyChatScreen(void);
static void DoQuizSetQuestionEasyChatScreen(void);

// State values for sEasyChatScreen->inputState
// Control which input handler to use in HandleEasyChatInput
enum {
    INPUTSTATE_PHRASE,
    INPUTSTATE_MAIN_SCREEN_BUTTONS,
    INPUTSTATE_KEYBOARD,
    INPUTSTATE_WORD_SELECT,
    INPUTSTATE_EXIT_PROMPT,
    INPUTSTATE_DELETE_ALL_YES_NO,
    INPUTSTATE_CONFIRM_WORDS_YES_NO,
    INPUTSTATE_QUIZ_QUESTION,
    INPUTSTATE_WAIT_FOR_MSG,
    INPUTSTATE_START_CONFIRM_LYRICS,
    INPUTSTATE_CONFIRM_LYRICS_YES_NO,
};

// Task states for the 'main' task, Task_EasyChatScreen
enum {
    MAINSTATE_FADE_IN,
    MAINSTATE_HANDLE_INPUT,
    MAINSTATE_RUN_FUNC,
    MAINSTATE_TO_QUIZ_LADY,
    MAINSTATE_EXIT,
    MAINSTATE_WAIT_FADE_IN,
};

// IDs provided to PrintEasyChatStdMessage to print a standard message
enum {
    MSG_INSTRUCTIONS,
    MSG_CONFIRM_DELETE,
    MSG_CONFIRM_EXIT,
    MSG_CONFIRM,
    MSG_CREATE_QUIZ,
    MSG_SELECT_ANSWER,
    MSG_SONG_TOO_SHORT,
    MSG_CANT_DELETE_LYRICS,
    MSG_COMBINE_TWO_WORDS,
    MSG_CANT_QUIT,
    MSG_COUNT
};

// IDs for supplementary Easy Chat functions
// Returned by the input handler functions, and run
// in the main task (MAINSTATE_RUN_FUNC)
enum {
    ECFUNC_NONE,
    ECFUNC_REPRINT_PHRASE,
    ECFUNC_UPDATE_MAIN_CURSOR,
    ECFUNC_UPDATE_MAIN_CURSOR_ON_BUTTONS,
    ECFUNC_PROMPT_DELETE_ALL,
    ECFUNC_PROMPT_EXIT,
    ECFUNC_PROMPT_CONFIRM,
    ECFUNC_CLOSE_PROMPT,
    ECFUNC_CLOSE_PROMPT_AFTER_DELETE,
    ECFUNC_OPEN_KEYBOARD,
    ECFUNC_CLOSE_KEYBOARD,
    ECFUNC_OPEN_WORD_SELECT,
    ECFUNC_CLOSE_WORD_SELECT,
    ECFUNC_PROMPT_CONFIRM_LYRICS,
    ECFUNC_RETURN_TO_KEYBOARD,
    ECFUNC_UPDATE_KEYBOARD_CURSOR,
    ECFUNC_GROUP_NAMES_SCROLL_DOWN,
    ECFUNC_GROUP_NAMES_SCROLL_UP,
    ECFUNC_UPDATE_WORD_SELECT_CURSOR,
    ECFUNC_WORD_SELECT_SCROLL_UP,
    ECFUNC_WORD_SELECT_SCROLL_DOWN,
    ECFUNC_WORD_SELECT_PAGE_UP,
    ECFUNC_WORD_SELECT_PAGE_DOWN,
    ECFUNC_SWITCH_KEYBOARD_MODE,
    ECFUNC_EXIT,
    ECFUNC_QUIZ_QUESTION,
    ECFUNC_QUIZ_ANSWER,
    ECFUNC_SET_QUIZ_QUESTION,
    ECFUNC_SET_QUIZ_ANSWER,
    ECFUNC_MSG_CREATE_QUIZ,
    ECFUNC_MSG_SELECT_ANSWER,
    ECFUNC_MSG_SONG_TOO_SHORT,
    ECFUNC_MSG_CANT_DELETE_LYRICS,
    ECFUNC_MSG_COMBINE_TWO_WORDS,
    ECFUNC_MSG_CANT_EXIT,
};

#define NUM_ALPHABET_ROWS    4
#define NUM_GROUP_NAME_ROWS  4
#define NUM_WORD_SELECT_ROWS 4
#define NUM_BUTTON_ROWS      3

#define NUM_ALPHABET_COLUMNS    7
#define NUM_GROUP_NAME_COLUMNS  2
#define NUM_WORD_SELECT_COLUMNS 2

enum {
    FRAMEID_GENERAL_2x2,
    FRAMEID_GENERAL_2x3,
    FRAMEID_MAIL,
    FRAMEID_COMBINE_TWO_WORDS,
    FRAMEID_INTERVIEW_SHOW_PERSON,
    FRAMEID_INTERVIEW,
    FRAMEID_QUIZ_ANSWER,
    FRAMEID_QUIZ_QUESTION,
    FRAMEID_QUIZ_SET_QUESTION,
};

enum {
    INPUT_RIGHT,
    INPUT_LEFT,
    INPUT_UP,
    INPUT_DOWN,
    INPUT_START,
    INPUT_SELECT,
};

// Window IDs
enum {
    WIN_SCREEN,
};

struct
{
    u16 funcId;
    MainCallback callback;
} static const sQuizLadyEasyChatScreens[] = {
    {
        .funcId = ECFUNC_QUIZ_ANSWER,
        .callback = DoQuizAnswerEasyChatScreen,
    },
    {
        .funcId = ECFUNC_QUIZ_QUESTION,
        .callback = DoQuizQuestionEasyChatScreen,
    },
    {
        .funcId = ECFUNC_SET_QUIZ_ANSWER,
        .callback = DoQuizSetAnswerEasyChatScreen,
    },
    {
        .funcId = ECFUNC_SET_QUIZ_QUESTION,
        .callback = DoQuizSetQuestionEasyChatScreen,
    },
};

static const struct EasyChatScreenTemplate sEasyChatScreenTemplates[] = {
    {
        .type = EASY_CHAT_TYPE_PROFILE,
        .numColumns = 2,
        .numRows = 2,
        .frameId = FRAMEID_GENERAL_2x2,
        .fourFooterOptions = FALSE,
        .titleText = gText_Profile,
        .instructionsText1 = gText_CombineFourWordsOrPhrases,
        .instructionsText2 = gText_AndMakeYourProfile,
        .confirmText1 = gText_YourProfile,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_BATTLE_START,
        .numColumns = 2,
        .numRows = 3,
        .frameId = FRAMEID_GENERAL_2x3,
        .fourFooterOptions = FALSE,
        .titleText = gText_AtTheBattlesStart,
        .instructionsText1 = gText_CombineSixWordsOrPhrases,
        .instructionsText2 = gText_AndMakeAMessage,
        .confirmText1 = gText_YourFeelingAtTheBattlesStart,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_BATTLE_WON,
        .numColumns = 2,
        .numRows = 3,
        .frameId = FRAMEID_GENERAL_2x3,
        .fourFooterOptions = FALSE,
        .titleText = gText_UponWinningABattle,
        .instructionsText1 = gText_CombineSixWordsOrPhrases,
        .instructionsText2 = gText_AndMakeAMessage,
        .confirmText1 = gText_WhatYouSayIfYouWin,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_BATTLE_LOST,
        .numColumns = 2,
        .numRows = 3,
        .frameId = FRAMEID_GENERAL_2x3,
        .fourFooterOptions = FALSE,
        .titleText = gText_UponLosingABattle,
        .instructionsText1 = gText_CombineSixWordsOrPhrases,
        .instructionsText2 = gText_AndMakeAMessage,
        .confirmText1 = gText_WhatYouSayIfYouLose,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_MAIL,
        .numColumns = 2,
        .numRows = 5,
        .frameId = FRAMEID_MAIL,
        .fourFooterOptions = FALSE,
        .titleText = COMPOUND_STRING("Letter"),
        .instructionsText1 = gText_CombineNineWordsOrPhrases,
        .instructionsText2 = gText_AndMakeAMessage2,
        .confirmText1 = gText_TheMailMessage,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_INTERVIEW,
        .numColumns = 2,
        .numRows = 2,
        .frameId = FRAMEID_INTERVIEW,
        .fourFooterOptions = FALSE,
        .titleText = gText_Interview,
        .instructionsText1 = gText_CombineFourWordsOrPhrases,
        .instructionsText2 = gText_LetsReplyToTheInterview,
        .confirmText1 = gText_TheAnswer,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_BARD_SONG,
        .numColumns = 2,
        .numRows = 3,
        .frameId = FRAMEID_GENERAL_2x3,
        .fourFooterOptions = FALSE,
        .titleText = gText_TheBardsSong,
        .instructionsText1 = gText_ChangeJustOneWordOrPhrase,
        .instructionsText2 = gText_AndImproveTheBardsSong,
        .confirmText1 = gText_TheBardsSong2,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_FAN_CLUB,
        .numColumns = 1,
        .numRows = 1,
        .frameId = FRAMEID_INTERVIEW_SHOW_PERSON,
        .fourFooterOptions = FALSE,
        .titleText = gText_Interview,
        .instructionsText1 = gText_FindWordsThatDescribeYour,
        .instructionsText2 = gText_FeelingsRightNow,
        .confirmText1 = gText_TheAnswer,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_TRENDY_PHRASE,
        .numColumns = 2,
        .numRows = 1,
        .frameId = FRAMEID_COMBINE_TWO_WORDS,
        .fourFooterOptions = FALSE,
        .titleText = gText_WhatsHipAndHappening,
        .instructionsText1 = gText_CombineTwoWordsOrPhrases,
        .instructionsText2 = gText_AndMakeATrendySaying,
        .confirmText1 = gText_TheTrendySaying,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_QUIZ_QUESTION,
        .numColumns = 2,
        .numRows = 5,
        .frameId = FRAMEID_QUIZ_QUESTION,
        .fourFooterOptions = TRUE,
        .titleText = NULL,
        .instructionsText1 = gText_AfterYouHaveReadTheQuiz,
        .instructionsText2 = gText_QuestionPressTheAButton,
        .confirmText1 = NULL,
        .confirmText2 = NULL,
    },
    {
        .type = EASY_CHAT_TYPE_QUIZ_ANSWER,
        .numColumns = 1,
        .numRows = 1,
        .frameId = FRAMEID_QUIZ_ANSWER,
        .fourFooterOptions = TRUE,
        .titleText = gText_TheQuizAnswerIs,
        .instructionsText1 = gText_OutOfTheListedChoices,
        .instructionsText2 = gText_SelectTheAnswerToTheQuiz,
        .confirmText1 = gText_TheAnswerColon,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_QUIZ_SET_QUESTION,
        .numColumns = 2,
        .numRows = 5,
        .frameId = FRAMEID_QUIZ_SET_QUESTION,
        .fourFooterOptions = TRUE,
        .titleText = NULL,
        .instructionsText1 = gText_CombineNineWordsOrPhrases,
        .instructionsText2 = gText_AndCreateAQuiz,
        .confirmText1 = gText_IsThisQuizOK,
        .confirmText2 = NULL,
    },
    {
        .type = EASY_CHAT_TYPE_QUIZ_SET_ANSWER,
        .numColumns = 1,
        .numRows = 1,
        .frameId = FRAMEID_QUIZ_ANSWER,
        .fourFooterOptions = TRUE,
        .titleText = gText_TheQuizAnswerIs,
        .instructionsText1 = gText_PickAWordOrPhraseAnd,
        .instructionsText2 = gText_SetTheQuizAnswer,
        .confirmText1 = gText_IsThisQuizOK,
        .confirmText2 = NULL,
    },
    {
        .type = EASY_CHAT_TYPE_BARD_SONG,
        .numColumns = 2,
        .numRows = 3,
        .frameId = FRAMEID_GENERAL_2x3,
        .fourFooterOptions = FALSE,
        .titleText = gText_TheBardsSong,
        .instructionsText1 = gText_ChangeJustOneWordOrPhrase,
        .instructionsText2 = gText_AndImproveTheBardsSong,
        .confirmText1 = gText_TheBardsSong2,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_APPRENTICE,
        .numColumns = 2,
        .numRows = 3,
        .frameId = FRAMEID_GENERAL_2x3,
        .fourFooterOptions = FALSE,
        .titleText = gText_ApprenticesPhrase,
        .instructionsText1 = gText_FindWordsWhichFit,
        .instructionsText2 = gText_TheTrainersImage,
        .confirmText1 = gText_ApprenticePhrase,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_GOOD_SAYING,
        .numColumns = 2,
        .numRows = 1,
        .frameId = FRAMEID_COMBINE_TWO_WORDS,
        .fourFooterOptions = FALSE,
        .titleText = gText_GoodSaying,
        .instructionsText1 = gText_CombineTwoWordsOrPhrases2,
        .instructionsText2 = gText_ToTeachHerAGoodSaying,
        .confirmText1 = gText_TheAnswer,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_GABBY_AND_TY,
        .numColumns = 1,
        .numRows = 1,
        .frameId = FRAMEID_INTERVIEW_SHOW_PERSON,
        .fourFooterOptions = FALSE,
        .titleText = gText_Interview,
        .instructionsText1 = gText_FindWordsThatDescribeYour,
        .instructionsText2 = gText_FeelingsRightNow,
        .confirmText1 = gText_TheAnswer,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_BATTLE_TOWER_INTERVIEW,
        .numColumns = 1,
        .numRows = 1,
        .frameId = FRAMEID_INTERVIEW_SHOW_PERSON,
        .fourFooterOptions = FALSE,
        .titleText = gText_Interview,
        .instructionsText1 = gText_FindWordsThatDescribeYour,
        .instructionsText2 = gText_FeelingsRightNow,
        .confirmText1 = gText_TheAnswer,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_CONTEST_INTERVIEW,
        .numColumns = 1,
        .numRows = 1,
        .frameId = FRAMEID_INTERVIEW_SHOW_PERSON,
        .fourFooterOptions = FALSE,
        .titleText = gText_Interview,
        .instructionsText1 = gText_FindWordsThatDescribeYour,
        .instructionsText2 = gText_FeelingsRightNow,
        .confirmText1 = gText_TheAnswer,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_FAN_QUESTION,
        .numColumns = 1,
        .numRows = 1,
        .frameId = FRAMEID_INTERVIEW_SHOW_PERSON,
        .fourFooterOptions = FALSE,
        .titleText = gText_FansQuestion,
        .instructionsText1 = gText_FindWordsWhichFit,
        .instructionsText2 = gText_TheTrainersImage,
        .confirmText1 = gText_TheImage,
        .confirmText2 = gText_IsAsShownOkay,
    },
    {
        .type = EASY_CHAT_TYPE_QUESTIONNAIRE,
        .numColumns = 2,
        .numRows = 2,
        .frameId = FRAMEID_GENERAL_2x2,
        .fourFooterOptions = FALSE,
        .titleText = gText_Questionnaire,
        .instructionsText1 = gText_CombineFourWordsOrPhrases,
        .instructionsText2 = gText_AndFillOutTheQuestionnaire,
        .confirmText1 = gText_TheAnswer,
        .confirmText2 = gText_IsAsShownOkay,
    },
};

// IDs are used indirectly as indexes into gEasyChatWordsByLetterPointers
// 0 is 'Others', 1-26 are the letters A-Z
// This array maps the group IDs to the alphabet keyboard
static const u8 sAlphabetGroupIdMap[NUM_ALPHABET_ROWS][NUM_ALPHABET_COLUMNS] = {
    { 1,  2,  3,  4,  5,  6,  0},
    { 7,  8,  9, 10, 11, 12,  0},
    {13, 14, 15, 16, 17, 18, 19},
    {20, 21, 22, 23, 24, 25, 26},
};

static const u16 sMysteryGiftPhrase[NUM_QUESTIONNAIRE_WORDS] = {
    EC_WORD_LINK,
    EC_WORD_TOGETHER,
    EC_WORD_WITH,
    EC_WORD_ALL,
};

static const u16 sBerryMasterWifePhrases[][2] = {
    [PHRASE_GREAT_BATTLE - 1]        = {EC_WORD_GREAT, EC_WORD_BATTLE},
    [PHRASE_CHALLENGE_CONTEST - 1]   = {EC_WORD_CHALLENGE, EC_WORD_CONTEST},
    [PHRASE_OVERWHELMING_LATIAS - 1] = {EC_WORD_OVERWHELMING, EC_POKEMON(LATIAS)},
    [PHRASE_COOL_LATIOS - 1]         = {EC_WORD_COOL, EC_POKEMON(LATIOS)},
    [PHRASE_SUPER_HUSTLE - 1]        = {EC_WORD_SUPER, EC_WORD_HUSTLE},
};

#include "data/easy_chat/easy_chat_groups.h"
#include "data/easy_chat/easy_chat_words_by_letter.h"

static const u16 sDefaultProfileWords[EASY_CHAT_BATTLE_WORDS_COUNT - 2] = {
    EC_WORD_I_AM,
    EC_WORD_A,
    EC_WORD_POKEMON,
    EC_WORD_FRIEND,
};

static const u16 sDefaultBattleStartWords[EASY_CHAT_BATTLE_WORDS_COUNT] = {
    EC_WORD_ARE,
    EC_WORD_YOU,
    EC_WORD_READY,
    EC_WORD_QUES,
    EC_WORD_HERE_I_COME,
    EC_WORD_EXCL,
};

static const u16 sDefaultBattleWonWords[EASY_CHAT_BATTLE_WORDS_COUNT] = {
    EC_WORD_YAY,
    EC_WORD_YAY,
    EC_WORD_EXCL_EXCL,
    EC_WORD_I_VE,
    EC_WORD_WON,
    EC_WORD_EXCL_EXCL,
};

static const u16 sDefaultBattleLostWords[EASY_CHAT_BATTLE_WORDS_COUNT] = {
    EC_WORD_TOO,
    EC_WORD_BAD,
    EC_WORD_ELLIPSIS,
    EC_WORD_WE,
    EC_WORD_LOST,
    EC_WORD_ELLIPSIS,
};

static const u16 sRestrictedWordSpecies[] = {
    SPECIES_DEOXYS,
};

// In addition to the task defines below, these two elements
// have their indexes used explicitly because they are 4-byte
// pointers, and occupy the next data element as well.
// SetWordTaskArg/GetWordTaskArg use these defines to
// read the pointer from the two elements
#define TASKIDX_WORDS         2
#define TASKIDX_EXIT_CALLBACK 4

#define tState        data[0]
#define tType         data[1]
#define tWords        data[TASKIDX_WORDS] // Occupies 2 and 3
#define tExitCallback data[TASKIDX_EXIT_CALLBACK] // Occupies 4 and 5
#define tFuncId       data[6]
#define tPersonType   data[7]

void DoEasyChatScreen(u8 type, u16 *words, MainCallback exitCallback, u8 displayedPersonType)
{
    u8 taskId;

    ResetTasks();
    taskId = CreateTask(Task_InitEasyChatScreen, 0);
    gTasks[taskId].tType = type;
    gTasks[taskId].tPersonType = displayedPersonType;
    SetWordTaskArg(taskId, TASKIDX_WORDS, (u32)words);
    SetWordTaskArg(taskId, TASKIDX_EXIT_CALLBACK, (u32)exitCallback);
    SetMainCallback2(CB2_EasyChatScreen);
}

static void CB2_EasyChatScreen(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_EasyChatScreen(void)
{
    TransferPlttBuffer();
    LoadOam();
    ProcessSpriteCopyRequests();
}

static void StartEasyChatScreen(u8 taskId, TaskFunc taskFunc)
{
    gTasks[taskId].func = taskFunc;
    gTasks[taskId].tState = MAINSTATE_FADE_IN;
}

static void Task_InitEasyChatScreen(u8 taskId)
{
    if (!IsOverworldLinkActive())
    {
        while (InitEasyChatScreen(taskId));
    }
    else
    {
        if (InitEasyChatScreen(taskId) == TRUE)
            return;
    }
    StartEasyChatScreen(taskId, Task_EasyChatScreen);
}

// After loading, this is the 'main' Easy Chat task
static void Task_EasyChatScreen(u8 taskId)
{
    u16 funcId;
    s16 *data;

    data = gTasks[taskId].data;
    switch (tState)
    {
    case MAINSTATE_FADE_IN:
        SetVBlankCallback(VBlankCB_EasyChatScreen);
        BlendPalettes(PALETTES_ALL, 16, 0);
        BeginNormalPaletteFade(PALETTES_ALL, -1, 16, 0, RGB_BLACK);
        tState = MAINSTATE_WAIT_FADE_IN;
        break;
    case MAINSTATE_HANDLE_INPUT:
        funcId = HandleEasyChatInput();
        if (IsFuncIdForQuizLadyScreen(funcId))
        {
            // Fade to Quiz Lady screen
            BeginNormalPaletteFade(PALETTES_ALL, -2, 0, 16, RGB_BLACK);
            tState = MAINSTATE_TO_QUIZ_LADY;
            tFuncId = funcId;
        }
        else if (funcId == ECFUNC_EXIT)
        {
            // Fade and exit Easy Chat
            BeginNormalPaletteFade(PALETTES_ALL, -1, 0, 16, RGB_BLACK);
            tState = MAINSTATE_EXIT;
        }
        else if (funcId != ECFUNC_NONE)
        {
            PlaySE(SE_SELECT);
            StartEasyChatFunction(funcId);
            tState++; // MAINSTATE_RUN_FUNC
        }
        break;
    case MAINSTATE_RUN_FUNC:
        if (!IsDma3ManagerBusyWithBgCopy())
            tState = MAINSTATE_HANDLE_INPUT;
        break;
    case MAINSTATE_TO_QUIZ_LADY:
        if (!gPaletteFade.active)
            EnterQuizLadyScreen(tFuncId);
        break;
    case MAINSTATE_EXIT:
        if (!gPaletteFade.active)
            ExitEasyChatScreen((MainCallback)GetWordTaskArg(taskId, TASKIDX_EXIT_CALLBACK));
        break;
    case MAINSTATE_WAIT_FADE_IN:
        if (!gPaletteFade.active)
            tState = MAINSTATE_HANDLE_INPUT;
        break;
    }
}

// Returns TRUE if still initializing, FALSE when finished
// If an allocation fails it will switch to the exit callback
static bool8 InitEasyChatScreen(u8 taskId)
{
    s16 *data;

    data = gTasks[taskId].data;
    switch (tState)
    {
    case 0:
        SetVBlankCallback(NULL);
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetPaletteFade();
        break;
    case 1:
        if (!InitEasyChatScreenWordData())
        {
            // Alloc failed, exit
            ExitEasyChatScreen((MainCallback)GetWordTaskArg(taskId, TASKIDX_EXIT_CALLBACK));
        }
        break;
    case 2:
        if (!InitEasyChatScreenStruct(tType, (u16 *)GetWordTaskArg(taskId, TASKIDX_WORDS), tPersonType))
        {
            // Alloc failed, exit
            ExitEasyChatScreen((MainCallback)GetWordTaskArg(taskId, TASKIDX_EXIT_CALLBACK));
        }
        break;
    case 3:
        if (!InitEasyChatScreenControl())
        {
            // Alloc failed, exit
            ExitEasyChatScreen((MainCallback)GetWordTaskArg(taskId, TASKIDX_EXIT_CALLBACK));
        }
        break;
    case 4:
        if (LoadEasyChatScreen())
        {
            return TRUE;
        }
        break;
    default:
        return FALSE;
    }
    tState++;
    return TRUE;
}

static void ExitEasyChatScreen(MainCallback callback)
{
    FreeEasyChatScreenControl();
    FreeEasyChatScreenStruct();
    FreeEasyChatScreenWordData();
    FreeAllWindowBuffers();
    SetMainCallback2(callback);
}

// HnS: Odd Egg interview passwords — 4 Easy Chat words → species index 1..7
static const u16 sInterviewPasswords[11][4] = {
    { EC_WORD_STATIC, EC_WORD_ELECTRIC, EC_WORD_WAAAH, EC_WORD_PLAY },
    { EC_WORD_CUTE_CHARM, EC_WORD_NORMAL, EC_WORD_EEK, EC_WORD_LOOKS },
    { EC_WORD_CUTE_CHARM, EC_WORD_NORMAL, EC_WORD_LALALA, EC_WORD_SLEEP },
    { EC_WORD_GUTS, EC_WORD_FIGHTING, EC_WORD_HIYAH, EC_WORD_TRAINS },
    { EC_WORD_OBLIVIOUS, EC_WORD_ICE, EC_WORD_EHEHE, EC_WORD_SHOW },
    { EC_WORD_STATIC, EC_WORD_ELECTRIC, EC_WORD_OI_OI_OI, EC_WORD_STORES },
    { EC_WORD_FLAME_BODY, EC_WORD_FIRE, EC_WORD_TCH, EC_WORD_ANGERS },
    { EC_WORD_SWIFT_SWIM, EC_WORD_WATER, EC_WORD_WAAAH, EC_WORD_SINK },
    { EC_WORD_STURDY, EC_WORD_ROCK, EC_WORD_URGH, EC_WORD_PRETEND },
    { EC_WORD_NATURAL_CURE, EC_WORD_NORMAL, EC_WORD_SIGH, EC_WORD_TRUST },
    { EC_WORD_SOUNDPROOF, EC_WORD_PSYCHIC, EC_WORD_HMM, EC_WORD_WORRY },
};

static u16 EvaluateInterviewPassword(const u16 *w)
{
    for (int i = 0; i < ARRAY_COUNT(sInterviewPasswords); i++) {
        bool8 ok = TRUE;
        for (int k = 0; k < 4; k++) {
            if (w[k] != sInterviewPasswords[i][k]) { ok = FALSE; break; }
        }
        if (ok) return (u16)(i + 1);
    }
    return 0;
}

void ShowEasyChatScreen(void)
{
    int i;
    u16 *words;
    struct MauvilleManBard *bard;
    u8 displayedPersonType = EASY_CHAT_PERSON_DISPLAY_NONE;
    switch (gSpecialVar_0x8004)
    {
    case EASY_CHAT_TYPE_PROFILE:
        words = gSaveBlock1Ptr->easyChatProfile;
        break;
    case EASY_CHAT_TYPE_BATTLE_START:
        words = gSaveBlock1Ptr->easyChatBattleStart;
        break;
    case EASY_CHAT_TYPE_BATTLE_WON:
        words = gSaveBlock1Ptr->easyChatBattleWon;
        break;
    case EASY_CHAT_TYPE_BATTLE_LOST:
        words = gSaveBlock1Ptr->easyChatBattleLost;
        break;
    case EASY_CHAT_TYPE_MAIL:
        words = gSaveBlock1Ptr->mail[gSpecialVar_0x8005].words;
        break;
    case EASY_CHAT_TYPE_BARD_SONG:
        bard = &gSaveBlock1Ptr->oldMan.bard;
        for (i = 0; i < NUM_BARD_SONG_WORDS; i ++)
            bard->newSongLyrics[i] = bard->songLyrics[i];

        words = bard->newSongLyrics;
        break;
    case EASY_CHAT_TYPE_INTERVIEW:
        words = gSaveBlock1Ptr->tvShows[gSpecialVar_0x8005].bravoTrainer.words;
        displayedPersonType = gSpecialVar_0x8006;
        break;
    case EASY_CHAT_TYPE_FAN_CLUB:
        words = &gSaveBlock1Ptr->tvShows[gSpecialVar_0x8005].fanclubOpinions.words[gSpecialVar_0x8006];
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_FEMALE;
        break;
    case EASY_CHAT_TYPE_DUMMY_SHOW:
        words = gSaveBlock1Ptr->tvShows[gSpecialVar_0x8005].dummy.words;
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_MALE;
        break;
    case EASY_CHAT_TYPE_TRENDY_PHRASE:
        words = (u16 *)gStringVar3;
        words[0] = gSaveBlock1Ptr->dewfordTrends[0].words[0];
        words[1] = gSaveBlock1Ptr->dewfordTrends[0].words[1];
        break;
    case EASY_CHAT_TYPE_GABBY_AND_TY:
        words = gSaveBlock1Ptr->gabbyAndTyData.quote;
        *words = EC_EMPTY_WORD;
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_FEMALE;
        break;
    case EASY_CHAT_TYPE_CONTEST_INTERVIEW:
        words = &gSaveBlock1Ptr->tvShows[gSpecialVar_0x8005].bravoTrainer.words[gSpecialVar_0x8006];
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_MALE;
        break;
    case EASY_CHAT_TYPE_BATTLE_TOWER_INTERVIEW:
        words = gSaveBlock1Ptr->tvShows[gSpecialVar_0x8005].bravoTrainerTower.words;
        displayedPersonType = EASY_CHAT_PERSON_REPORTER_FEMALE;
        break;
    case EASY_CHAT_TYPE_GOOD_SAYING:
        words = (u16 *)gStringVar3;
        InitializeEasyChatWordArray(words, 2);
        break;
    case EASY_CHAT_TYPE_FAN_QUESTION:
        words = gSaveBlock1Ptr->tvShows[gSpecialVar_0x8005].fanClubSpecial.words;
        words[0] = EC_EMPTY_WORD;
        displayedPersonType = EASY_CHAT_PERSON_BOY;
        break;
    case EASY_CHAT_TYPE_QUIZ_ANSWER:
        words = &gSaveBlock1Ptr->lilycoveLady.quiz.playerAnswer;
        break;
    case EASY_CHAT_TYPE_QUIZ_QUESTION:
        return;
    case EASY_CHAT_TYPE_QUIZ_SET_QUESTION:
        words = gSaveBlock1Ptr->lilycoveLady.quiz.question;
        break;
    case EASY_CHAT_TYPE_QUIZ_SET_ANSWER:
        words = &gSaveBlock1Ptr->lilycoveLady.quiz.correctAnswer;
        break;
    case EASY_CHAT_TYPE_APPRENTICE:
        words = gSaveBlock2Ptr->apprentices[0].speechWon;
        break;
    case EASY_CHAT_TYPE_QUESTIONNAIRE:
        words = GetQuestionnaireWordsPtr();
        break;
    default:
        return;
    }

    CleanupOverworldWindowsAndTilemaps();
    DoEasyChatScreen(gSpecialVar_0x8004, words, CB2_ReturnToFieldContinueScript, displayedPersonType);
}

static void CB2_QuizLadyQuestion(void)
{
    LilycoveLady *lilycoveLady;

    UpdatePaletteFade();
    switch (gMain.state)
    {
    case 0:
        FadeScreen(FADE_TO_BLACK, 0);
        break;
    case 1:
        if (!gPaletteFade.active)
        {
            lilycoveLady = &gSaveBlock1Ptr->lilycoveLady;
            lilycoveLady->quiz.playerAnswer = EC_EMPTY_WORD;
            CleanupOverworldWindowsAndTilemaps();
            DoQuizQuestionEasyChatScreen();
        }
        return;
    }
    gMain.state ++;
}

void QuizLadyShowQuizQuestion(void)
{
    SetMainCallback2(CB2_QuizLadyQuestion);
}

static int GetQuizLadyScreenByFuncId(u16 funcId)
{
    int i;

    for (i = 0; i < ARRAY_COUNT(sQuizLadyEasyChatScreens); i ++)
    {
        if (funcId == sQuizLadyEasyChatScreens[i].funcId)
            return i;
    }
    return -1;
}

static bool32 IsFuncIdForQuizLadyScreen(u16 funcId)
{
    return GetQuizLadyScreenByFuncId(funcId) == -1 ? FALSE : TRUE;
}

static void EnterQuizLadyScreen(u16 funcId)
{
    int i;

    i = GetQuizLadyScreenByFuncId(funcId);
    ResetTasks();
    ExitEasyChatScreen(sQuizLadyEasyChatScreens[i].callback);
}

static void DoQuizAnswerEasyChatScreen(void)
{
    DoEasyChatScreen(
        EASY_CHAT_TYPE_QUIZ_ANSWER,
        &gSaveBlock1Ptr->lilycoveLady.quiz.playerAnswer,
        CB2_ReturnToFieldContinueScript,
        EASY_CHAT_PERSON_DISPLAY_NONE);
}

static void DoQuizQuestionEasyChatScreen(void)
{
    DoEasyChatScreen(EASY_CHAT_TYPE_QUIZ_QUESTION,
        gSaveBlock1Ptr->lilycoveLady.quiz.question,
        CB2_ReturnToFieldContinueScript,
        EASY_CHAT_PERSON_DISPLAY_NONE);
}

static void DoQuizSetAnswerEasyChatScreen(void)
{
    DoEasyChatScreen(EASY_CHAT_TYPE_QUIZ_SET_ANSWER,
        &gSaveBlock1Ptr->lilycoveLady.quiz.correctAnswer,
        CB2_ReturnToFieldContinueScript,
        EASY_CHAT_PERSON_DISPLAY_NONE);
}

static void DoQuizSetQuestionEasyChatScreen(void)
{
    DoEasyChatScreen(EASY_CHAT_TYPE_QUIZ_SET_QUESTION,
        gSaveBlock1Ptr->lilycoveLady.quiz.question,
        CB2_ReturnToFieldContinueScript,
        EASY_CHAT_PERSON_DISPLAY_NONE);
}

static bool8 InitEasyChatScreenStruct(u8 type, u16 *words, u8 displayedPersonType)
{
    u8 templateId;
    int i;

    sEasyChatScreen = Alloc(sizeof(*sEasyChatScreen));
    if (sEasyChatScreen == NULL)
        return FALSE;

    sEasyChatScreen->type = type;
    sEasyChatScreen->savedPhrase = words;
    sEasyChatScreen->mainCursorColumn = 0;
    sEasyChatScreen->mainCursorRow = 0;
    sEasyChatScreen->inAlphabetMode = FALSE;
    sEasyChatScreen->displayedPersonType = displayedPersonType;
    sEasyChatScreen->unused = 0;
    templateId = GetEachChatScreenTemplateId(type);
    if (type == EASY_CHAT_TYPE_QUIZ_QUESTION)
    {
        GetQuizTitle(sEasyChatScreen->quizTitle);
        sEasyChatScreen->titleText = sEasyChatScreen->quizTitle;
        sEasyChatScreen->inputState = INPUTSTATE_QUIZ_QUESTION;
    }
    else
    {
        sEasyChatScreen->inputState = INPUTSTATE_PHRASE;
        sEasyChatScreen->titleText = sEasyChatScreenTemplates[templateId].titleText;
    }

    sEasyChatScreen->numColumns = sEasyChatScreenTemplates[templateId].numColumns;
    sEasyChatScreen->numRows = sEasyChatScreenTemplates[templateId].numRows;
    sEasyChatScreen->maxWords = sEasyChatScreen->numColumns * sEasyChatScreen->numRows;
    sEasyChatScreen->templateId = templateId;
    if (sEasyChatScreen->maxWords > ARRAY_COUNT(sEasyChatScreen->currentPhrase))
        sEasyChatScreen->maxWords = ARRAY_COUNT(sEasyChatScreen->currentPhrase);

    if (words != NULL)
    {
        // Phrase starts with words filled in, copy to current phrase
        CpuCopy16(words, sEasyChatScreen->currentPhrase, sEasyChatScreen->maxWords * sizeof(u16));
    }
    else
    {
        // Phrase starts with no words, fill with empty words and save
        for (i = 0; i < sEasyChatScreen->maxWords; i ++)
            sEasyChatScreen->currentPhrase[i] = EC_EMPTY_WORD;

        sEasyChatScreen->savedPhrase = sEasyChatScreen->currentPhrase;
    }

    sEasyChatScreen->keyboardLastRow = (GetNumUnlockedEasyChatGroups() - 1) / 2 + 1;
    return TRUE;
}

static void FreeEasyChatScreenStruct(void)
{
    TRY_FREE_AND_SET_NULL(sEasyChatScreen);
}

// Returns the function ID of the action to take as a result of player's input.
// If no action is needed, returns ECFUNC_NONE
static u16 HandleEasyChatInput(void)
{
    switch (sEasyChatScreen->inputState)
    {
    case INPUTSTATE_PHRASE:
        return HandleEasyChatInput_Phrase();
    case INPUTSTATE_MAIN_SCREEN_BUTTONS:
        return HandleEasyChatInput_MainScreenButtons();
    case INPUTSTATE_KEYBOARD:
        return HandleEasyChatInput_Keyboard();
    case INPUTSTATE_WORD_SELECT:
        return HandleEasyChatInput_WordSelect();
    case INPUTSTATE_EXIT_PROMPT:
        return HandleEasyChatInput_ExitPrompt();
    case INPUTSTATE_DELETE_ALL_YES_NO:
        return HandleEasyChatInput_DeleteAllYesNo();
    case INPUTSTATE_CONFIRM_WORDS_YES_NO:
        return HandleEasyChatInput_ConfirmWordsYesNo();
    case INPUTSTATE_QUIZ_QUESTION:
        return HandleEasyChatInput_QuizQuestion();
    case INPUTSTATE_WAIT_FOR_MSG:
        return HandleEasyChatInput_WaitForMsg();
    case INPUTSTATE_START_CONFIRM_LYRICS:
        return HandleEasyChatInput_StartConfirmLyrics();
    case INPUTSTATE_CONFIRM_LYRICS_YES_NO:
        return HandleEasyChatInput_ConfirmLyricsYesNo();
    }
    return ECFUNC_NONE;
}

static bool32 IsCurrentFrame2x5(void)
{
    switch (GetEasyChatScreenFrameId())
    {
    case FRAMEID_MAIL:
    case FRAMEID_QUIZ_QUESTION:
    case FRAMEID_QUIZ_SET_QUESTION:
        return TRUE;
    }
    return FALSE;
}

// Handles main screen input while cursor is on a word in the phrase
static u16 HandleEasyChatInput_Phrase(void)
{
    do
    {
        if (JOY_NEW(A_BUTTON))
        {
            ClearUnusedField();
            sEasyChatScreen->inputState = INPUTSTATE_KEYBOARD;
            sEasyChatScreen->keyboardColumn = 0;
            sEasyChatScreen->keyboardRow = 0;
            sEasyChatScreen->keyboardScrollOffset = 0;
            return ECFUNC_OPEN_KEYBOARD;
        }
        else if (JOY_NEW(B_BUTTON))
        {
            return StartConfirmExitPrompt();
        }
        else if (JOY_NEW(START_BUTTON))
        {
            return TryConfirmWords();
        }
        else if (JOY_NEW(DPAD_UP))
        {
            sEasyChatScreen->mainCursorRow--;
            break;
        }
        else if (JOY_NEW(DPAD_LEFT))
        {
            sEasyChatScreen->mainCursorColumn--;
            break;
        }
        else if (JOY_NEW(DPAD_DOWN))
        {
            sEasyChatScreen->mainCursorRow++;
            break;
        }
        else if (JOY_NEW(DPAD_RIGHT))
        {
            sEasyChatScreen->mainCursorColumn++;
            break;
        }

        return ECFUNC_NONE;
    } while (0);

    // Handle D-Pad input

    // Wrap row
    if (sEasyChatScreen->mainCursorRow < 0)
        sEasyChatScreen->mainCursorRow = sEasyChatScreenTemplates[sEasyChatScreen->templateId].numRows;
    if (sEasyChatScreen->mainCursorRow > sEasyChatScreenTemplates[sEasyChatScreen->templateId].numRows)
        sEasyChatScreen->mainCursorRow = 0;

    if (sEasyChatScreen->mainCursorRow == sEasyChatScreenTemplates[sEasyChatScreen->templateId].numRows)
    {
        // Moved onto bottom row (buttons)
        if (sEasyChatScreen->mainCursorColumn > 2)
            sEasyChatScreen->mainCursorColumn = 2;

        sEasyChatScreen->inputState = INPUTSTATE_MAIN_SCREEN_BUTTONS;
        return ECFUNC_UPDATE_MAIN_CURSOR_ON_BUTTONS;
    }

    // Wrap column
    if (sEasyChatScreen->mainCursorColumn < 0)
        sEasyChatScreen->mainCursorColumn = sEasyChatScreenTemplates[sEasyChatScreen->templateId].numColumns - 1;
    if (sEasyChatScreen->mainCursorColumn >= sEasyChatScreenTemplates[sEasyChatScreen->templateId].numColumns)
        sEasyChatScreen->mainCursorColumn = 0;

    // All 2x5 phrases are only 9 words long, exclude the bottom right (10th) position
    if (IsCurrentFrame2x5() && sEasyChatScreen->mainCursorColumn == 1 && sEasyChatScreen->mainCursorRow == 4)
        sEasyChatScreen->mainCursorColumn = 0;

    return ECFUNC_UPDATE_MAIN_CURSOR;
}

// Handles main screen input while cursor is below the phrase on one of the buttons, e.g. Del. All or Cancel
static u16 HandleEasyChatInput_MainScreenButtons(void)
{
    do
    {
        if (JOY_NEW(A_BUTTON))
        {
            switch (sEasyChatScreen->mainCursorColumn)
            {
            case 0: // Del. All button
                return DoDeleteAllButton();
            case 1: // Cancel button
                return StartConfirmExitPrompt();
            case 2: // OK button
                return TryConfirmWords();
            case 3: // Quiz/Answer button
                return DoQuizButton();
            }
        }

        if (JOY_NEW(B_BUTTON))
        {
            return StartConfirmExitPrompt();
        }
        else if (JOY_NEW(START_BUTTON))
        {
            return TryConfirmWords();
        }
        else if (JOY_NEW(DPAD_UP))
        {
            sEasyChatScreen->mainCursorRow--;
            break;
        }
        else if (JOY_NEW(DPAD_LEFT))
        {
            sEasyChatScreen->mainCursorColumn--;
            break;
        }
        else if (JOY_NEW(DPAD_DOWN))
        {
            sEasyChatScreen->mainCursorRow = 0;
            break;
        }
        else if (JOY_NEW(DPAD_RIGHT))
        {
            sEasyChatScreen->mainCursorColumn++;
            break;
        }

        return ECFUNC_NONE;
    } while (0);

    if (sEasyChatScreen->mainCursorRow == sEasyChatScreenTemplates[sEasyChatScreen->templateId].numRows)
    {
        int numFooterColumns = FooterHasFourOptions() ? 4 : 3;
        if (sEasyChatScreen->mainCursorColumn < 0)
            sEasyChatScreen->mainCursorColumn = numFooterColumns - 1;

        if (sEasyChatScreen->mainCursorColumn >= numFooterColumns)
            sEasyChatScreen->mainCursorColumn = 0;

        return ECFUNC_UPDATE_MAIN_CURSOR_ON_BUTTONS;
    }

    if (sEasyChatScreen->mainCursorColumn >= sEasyChatScreenTemplates[sEasyChatScreen->templateId].numColumns)
        sEasyChatScreen->mainCursorColumn = sEasyChatScreenTemplates[sEasyChatScreen->templateId].numColumns - 1;

    // All 2x5 phrases are only 9 words long, exclude the bottom right (10th) position
    if (IsCurrentFrame2x5() && sEasyChatScreen->mainCursorColumn == 1 && sEasyChatScreen->mainCursorRow == 4)
        sEasyChatScreen->mainCursorColumn = 0;

    sEasyChatScreen->inputState = INPUTSTATE_PHRASE;
    return ECFUNC_UPDATE_MAIN_CURSOR;
}

static u16 HandleEasyChatInput_Keyboard(void)
{
    if (JOY_NEW(B_BUTTON))
        return ExitKeyboardToMainScreen();

    if (JOY_NEW(A_BUTTON))
    {
        if (sEasyChatScreen->keyboardColumn != -1)
            return SelectKeyboardGroup();

        // Cursor is in button window
        switch (sEasyChatScreen->keyboardRow)
        {
        case 0: // Mode button
            return StartSwitchKeyboardMode();
        case 1: // Delete button
            return DeleteSelectedWord();
        case 2: // Cancel button
            return ExitKeyboardToMainScreen();
        }
    }

    if (JOY_NEW(SELECT_BUTTON))
        return StartSwitchKeyboardMode();

    if (JOY_REPEAT(DPAD_UP))
        return MoveKeyboardCursor(INPUT_UP);

    if (JOY_REPEAT(DPAD_DOWN))
        return MoveKeyboardCursor(INPUT_DOWN);

    if (JOY_REPEAT(DPAD_LEFT))
        return MoveKeyboardCursor(INPUT_LEFT);

    if (JOY_REPEAT(DPAD_RIGHT))
        return MoveKeyboardCursor(INPUT_RIGHT);

    return ECFUNC_NONE;
}

// Input handling for the lower window after a word group has been selected
static u16 HandleEasyChatInput_WordSelect(void)
{
    if (JOY_NEW(B_BUTTON))
    {
        sEasyChatScreen->inputState = INPUTSTATE_KEYBOARD;
        return ECFUNC_RETURN_TO_KEYBOARD;
    }

    if (JOY_NEW(A_BUTTON))
        return SelectNewWord();

    if (JOY_NEW(START_BUTTON))
        return MoveWordSelectCursor(INPUT_START);

    if (JOY_NEW(SELECT_BUTTON))
        return MoveWordSelectCursor(INPUT_SELECT);

    if (JOY_REPEAT(DPAD_UP))
        return MoveWordSelectCursor(INPUT_UP);

    if (JOY_REPEAT(DPAD_DOWN))
        return MoveWordSelectCursor(INPUT_DOWN);

    if (JOY_REPEAT(DPAD_LEFT))
        return MoveWordSelectCursor(INPUT_LEFT);

    if (JOY_REPEAT(DPAD_RIGHT))
        return MoveWordSelectCursor(INPUT_RIGHT);

    return ECFUNC_NONE;
}

static u16 HandleEasyChatInput_ExitPrompt(void)
{
    switch (ProcessYesNoInput())
    {
    case MENU_B_PRESSED:
    case 1: // No (Continue)
        sEasyChatScreen->inputState = GetEasyChatBackupState();
        return ECFUNC_CLOSE_PROMPT;
    case 0: // Yes (Exit)
        gSpecialVar_Result = 0;
        if (sEasyChatScreen->type == EASY_CHAT_TYPE_QUIZ_SET_QUESTION
         || sEasyChatScreen->type == EASY_CHAT_TYPE_QUIZ_SET_ANSWER)
            SaveCurrentPhrase();

        return ECFUNC_EXIT;
    default:
        return ECFUNC_NONE;
    }
}

static u16 HandleEasyChatInput_ConfirmWordsYesNo(void)
{
    switch (ProcessYesNoInput())
    {
    case MENU_B_PRESSED:
    case 1: // No
        sEasyChatScreen->inputState = GetEasyChatBackupState();
        return ECFUNC_CLOSE_PROMPT;
    case 0: // Yes
        SetSpecialEasyChatResult();
        gSpecialVar_Result = (sEasyChatScreen->type == EASY_CHAT_TYPE_INTERVIEW)
                        ? gSpecialVar_0x8004
                        : GetEasyChatCompleted();
        SaveCurrentPhrase();
        return ECFUNC_EXIT;
    default:
        return ECFUNC_NONE;
    }
}

static u16 HandleEasyChatInput_DeleteAllYesNo(void)
{
    switch (ProcessYesNoInput())
    {
    case MENU_B_PRESSED:
    case 1: // No
        sEasyChatScreen->inputState = INPUTSTATE_MAIN_SCREEN_BUTTONS;
        return ECFUNC_CLOSE_PROMPT;
    case 0: // Yes
        ResetCurrentPhrase();
        sEasyChatScreen->inputState = INPUTSTATE_MAIN_SCREEN_BUTTONS;
        return ECFUNC_CLOSE_PROMPT_AFTER_DELETE;
    default:
        return ECFUNC_NONE;
    }
}

static u16 HandleEasyChatInput_QuizQuestion(void)
{
    if (JOY_NEW(A_BUTTON))
        return ECFUNC_QUIZ_ANSWER;

    if (JOY_NEW(B_BUTTON))
        return StartConfirmExitPrompt();

    return ECFUNC_NONE;
}

// A message has been printed. Wait for player to
// press A or B, then return to previous state
static u16 HandleEasyChatInput_WaitForMsg(void)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        sEasyChatScreen->inputState = GetEasyChatBackupState();
        return ECFUNC_CLOSE_PROMPT;
    }

    return ECFUNC_NONE;
}

// Odd, could have been skipped. Just passes to HandleEasyChatInput_ConfirmLyricsYesNo
static u16 HandleEasyChatInput_StartConfirmLyrics(void)
{
    sEasyChatScreen->inputState = INPUTSTATE_CONFIRM_LYRICS_YES_NO;
    return ECFUNC_PROMPT_CONFIRM;
}

static u16 HandleEasyChatInput_ConfirmLyricsYesNo(void)
{
    switch (ProcessYesNoInput())
    {
    case MENU_B_PRESSED:
    case 1: // No
        ResetCurrentPhraseToSaved();
        sEasyChatScreen->inputStateBackup = INPUTSTATE_PHRASE;
        sEasyChatScreen->inputState = INPUTSTATE_WAIT_FOR_MSG;
        return ECFUNC_MSG_SONG_TOO_SHORT;
    case 0: // Yes
        gSpecialVar_Result = GetEasyChatCompleted();
        SaveCurrentPhrase();
        return ECFUNC_EXIT;
    default:
        return ECFUNC_NONE;
    }
}

static u16 StartConfirmExitPrompt(void)
{
    if (sEasyChatScreen->type == EASY_CHAT_TYPE_APPRENTICE
     || sEasyChatScreen->type == EASY_CHAT_TYPE_CONTEST_INTERVIEW)
    {
        sEasyChatScreen->inputStateBackup = sEasyChatScreen->inputState;
        sEasyChatScreen->inputState = INPUTSTATE_WAIT_FOR_MSG;
        return ECFUNC_MSG_CANT_EXIT;
    }
    else
    {
        sEasyChatScreen->inputStateBackup = sEasyChatScreen->inputState;
        sEasyChatScreen->inputState = INPUTSTATE_EXIT_PROMPT;
        return ECFUNC_PROMPT_EXIT;
    }
}

static int DoDeleteAllButton(void)
{
    sEasyChatScreen->inputStateBackup = sEasyChatScreen->inputState;
    if (sEasyChatScreen->type != EASY_CHAT_TYPE_BARD_SONG)
    {
        // Show Delete yes/no
        sEasyChatScreen->inputState = INPUTSTATE_DELETE_ALL_YES_NO;
        return ECFUNC_PROMPT_DELETE_ALL;
    }
    else
    {
        // Cannot delete lyrics when setting Bard's song
        sEasyChatScreen->inputStateBackup = sEasyChatScreen->inputState;
        sEasyChatScreen->inputState = INPUTSTATE_WAIT_FOR_MSG;
        return ECFUNC_MSG_CANT_DELETE_LYRICS;
    }
}

static u16 TryConfirmWords(void)
{
    sEasyChatScreen->inputStateBackup = sEasyChatScreen->inputState;
    if (sEasyChatScreen->type == EASY_CHAT_TYPE_QUIZ_SET_QUESTION)
    {
        if (IsQuizQuestionEmpty())
        {
            sEasyChatScreen->inputState = INPUTSTATE_WAIT_FOR_MSG;
            return ECFUNC_MSG_CREATE_QUIZ;
        }

        if (IsQuizAnswerEmpty())
        {
            sEasyChatScreen->inputState = INPUTSTATE_WAIT_FOR_MSG;
            return ECFUNC_MSG_SELECT_ANSWER;
        }

        sEasyChatScreen->inputState = INPUTSTATE_CONFIRM_WORDS_YES_NO;
        return ECFUNC_PROMPT_CONFIRM;
    }
    else if (sEasyChatScreen->type == EASY_CHAT_TYPE_QUIZ_SET_ANSWER)
    {
        if (IsQuizAnswerEmpty())
        {
            sEasyChatScreen->inputState = INPUTSTATE_WAIT_FOR_MSG;
            return ECFUNC_MSG_SELECT_ANSWER;
        }

        if (IsQuizQuestionEmpty())
        {
            sEasyChatScreen->inputState = INPUTSTATE_WAIT_FOR_MSG;
            return ECFUNC_MSG_CREATE_QUIZ;
        }

        sEasyChatScreen->inputState = INPUTSTATE_CONFIRM_WORDS_YES_NO;
        return ECFUNC_PROMPT_CONFIRM;
    }
    else if (sEasyChatScreen->type == EASY_CHAT_TYPE_TRENDY_PHRASE
          || sEasyChatScreen->type == EASY_CHAT_TYPE_GOOD_SAYING)
    {
        if (!IsCurrentPhraseFull())
        {
            sEasyChatScreen->inputState = INPUTSTATE_WAIT_FOR_MSG;
            return ECFUNC_MSG_COMBINE_TWO_WORDS;
        }

        sEasyChatScreen->inputState = INPUTSTATE_CONFIRM_WORDS_YES_NO;
        return ECFUNC_PROMPT_CONFIRM;
    }
    else if (sEasyChatScreen->type == EASY_CHAT_TYPE_APPRENTICE
          || sEasyChatScreen->type == EASY_CHAT_TYPE_CONTEST_INTERVIEW)
    {
        if (IsCurrentPhraseEmpty())
        {
            sEasyChatScreen->inputState = INPUTSTATE_WAIT_FOR_MSG;
            return ECFUNC_MSG_CANT_EXIT;
        }

        sEasyChatScreen->inputState = INPUTSTATE_CONFIRM_WORDS_YES_NO;
        return ECFUNC_PROMPT_CONFIRM;
    }
    else if (sEasyChatScreen->type == EASY_CHAT_TYPE_QUESTIONNAIRE)
    {
        sEasyChatScreen->inputState = INPUTSTATE_CONFIRM_WORDS_YES_NO;
        return ECFUNC_PROMPT_CONFIRM;
    }
    else
    {
        if (IsCurrentPhraseEmpty() == TRUE || !GetEasyChatCompleted())
        {
            sEasyChatScreen->inputState = INPUTSTATE_EXIT_PROMPT;
            return ECFUNC_PROMPT_EXIT;
        }

        sEasyChatScreen->inputState = INPUTSTATE_CONFIRM_WORDS_YES_NO;
        return ECFUNC_PROMPT_CONFIRM;
    }
}

static int DoQuizButton(void)
{
    sEasyChatScreen->inputStateBackup = sEasyChatScreen->inputState;
    switch (sEasyChatScreen->type)
    {
    case EASY_CHAT_TYPE_QUIZ_ANSWER:
        return ECFUNC_QUIZ_QUESTION;
    case EASY_CHAT_TYPE_QUIZ_SET_QUESTION:
        SaveCurrentPhrase();
        return ECFUNC_SET_QUIZ_ANSWER;
    case EASY_CHAT_TYPE_QUIZ_SET_ANSWER:
        SaveCurrentPhrase();
        return ECFUNC_SET_QUIZ_QUESTION;
    default:
        return ECFUNC_NONE;
    }
}

static u8 GetEasyChatBackupState(void)
{
    return sEasyChatScreen->inputStateBackup;
}

static int SelectKeyboardGroup(void)
{
    u16 numWords;

    if (!sEasyChatScreen->inAlphabetMode)
    {
        u8 groupId = GetUnlockedEasyChatGroupId(GetSelectedGroupIndex());
        SetSelectedWordGroup(FALSE, groupId);
    }
    else
    {
        SetSelectedWordGroup(TRUE, GetSelectedAlphabetGroupId());
    }

    numWords = GetNumWordsInSelectedGroup();
    if (numWords == 0)
        return ECFUNC_NONE;

    sEasyChatScreen->wordSelectLastRow = (numWords - 1) / 2;
    sEasyChatScreen->wordSelectScrollOffset = 0;
    sEasyChatScreen->wordSelectColumn = 0;
    sEasyChatScreen->wordSelectRow = 0;
    sEasyChatScreen->inputState = INPUTSTATE_WORD_SELECT;
    return ECFUNC_OPEN_WORD_SELECT;
}

static int ExitKeyboardToMainScreen(void)
{
    sEasyChatScreen->inputState = INPUTSTATE_PHRASE;
    return ECFUNC_CLOSE_KEYBOARD;
}

static int StartSwitchKeyboardMode(void)
{
    sEasyChatScreen->keyboardColumn = 0;
    sEasyChatScreen->keyboardRow = 0;
    sEasyChatScreen->keyboardScrollOffset = 0;
    if (!sEasyChatScreen->inAlphabetMode)
        sEasyChatScreen->inAlphabetMode = TRUE;
    else
        sEasyChatScreen->inAlphabetMode = FALSE;

    return ECFUNC_SWITCH_KEYBOARD_MODE;
}

static int DeleteSelectedWord(void)
{
    if (sEasyChatScreen->type == EASY_CHAT_TYPE_BARD_SONG)
    {
        PlaySE(SE_FAILURE);
        return ECFUNC_NONE;
    }
    else
    {
        SetSelectedWord(EC_EMPTY_WORD);
        return ECFUNC_REPRINT_PHRASE;
    }
}

static int SelectNewWord(void)
{
    u16 easyChatWord = GetWordFromSelectedGroup(GetSelectedWordIndex());
    if (DummyWordCheck(easyChatWord))
    {
        // Never reached. Would disallow selecting certain words
        PlaySE(SE_FAILURE);
        return ECFUNC_NONE;
    }
    else
    {
        SetSelectedWord(easyChatWord);
        if (sEasyChatScreen->type != EASY_CHAT_TYPE_BARD_SONG)
        {
            sEasyChatScreen->inputState = INPUTSTATE_PHRASE;
            return ECFUNC_CLOSE_WORD_SELECT;
        }
        else
        {
            sEasyChatScreen->inputState = INPUTSTATE_START_CONFIRM_LYRICS;
            return ECFUNC_PROMPT_CONFIRM_LYRICS;
        }
    }
}

static void SaveCurrentPhrase(void)
{
    int i;
    for (i = 0; i < sEasyChatScreen->maxWords; i++)
        sEasyChatScreen->savedPhrase[i] = sEasyChatScreen->currentPhrase[i];
}

static void ResetCurrentPhrase(void)
{
    int i;
    for (i = 0; i < sEasyChatScreen->maxWords; i++)
        sEasyChatScreen->currentPhrase[i] = EC_EMPTY_WORD;
}

static void ResetCurrentPhraseToSaved(void)
{
    int i;
    for (i = 0; i < sEasyChatScreen->maxWords; i++)
        sEasyChatScreen->currentPhrase[i] = sEasyChatScreen->savedPhrase[i];
}

static void SetSelectedWord(u16 easyChatWord)
{
    u16 index = GetWordIndexToReplace();
    sEasyChatScreen->currentPhrase[index] = easyChatWord;
}

// Compare current phrase to the original saved phrase
static bool8 DidPhraseChange(void)
{
    u16 i;
    for (i = 0; i < sEasyChatScreen->maxWords; i++)
    {
        if (sEasyChatScreen->currentPhrase[i] != sEasyChatScreen->savedPhrase[i])
            return TRUE;
    }

    return FALSE;
}

// 'Completed' if the phrase was changed, or in the case of making a quiz, the question and answer were filled out
static bool32 GetEasyChatCompleted(void)
{
    if (sEasyChatScreen->type == EASY_CHAT_TYPE_QUIZ_SET_QUESTION
     || sEasyChatScreen->type == EASY_CHAT_TYPE_QUIZ_SET_ANSWER)
    {
        if (IsQuizQuestionEmpty())
            return FALSE;

        if (IsQuizAnswerEmpty())
            return FALSE;

        return TRUE;
    }
    else
    {
        return DidPhraseChange();
    }
}

static u16 MoveKeyboardCursor(int input)
{
    if (sEasyChatScreen->keyboardColumn != -1)
    {
        if (!sEasyChatScreen->inAlphabetMode)
            return MoveKeyboardCursor_GroupNames(input);
        else
            return MoveKeyboardCursor_Alphabet(input);
    }
    else
    {
        return MoveKeyboardCursor_ButtonWindow(input);
    }
}

static int MoveKeyboardCursor_GroupNames(u32 input)
{
    switch (input)
    {
    case INPUT_UP:
        if (sEasyChatScreen->keyboardRow != -sEasyChatScreen->keyboardScrollOffset)
        {
            if (sEasyChatScreen->keyboardRow)
            {
                sEasyChatScreen->keyboardRow--;
                return ECFUNC_UPDATE_KEYBOARD_CURSOR;
            }
            else
            {
                sEasyChatScreen->keyboardScrollOffset--;
                return ECFUNC_GROUP_NAMES_SCROLL_UP;
            }
        }
        break;
    case INPUT_DOWN:
        if (sEasyChatScreen->keyboardRow + sEasyChatScreen->keyboardScrollOffset < sEasyChatScreen->keyboardLastRow - 1)
        {
            int funcId;
            if (sEasyChatScreen->keyboardRow < NUM_GROUP_NAME_ROWS - 1)
            {
                sEasyChatScreen->keyboardRow++;
                funcId = ECFUNC_UPDATE_KEYBOARD_CURSOR;
            }
            else
            {
                sEasyChatScreen->keyboardScrollOffset++;
                funcId = ECFUNC_GROUP_NAMES_SCROLL_DOWN;
            }

            ReduceToValidKeyboardColumn();
            return funcId;
        }
        break;
    case INPUT_LEFT:
        if (sEasyChatScreen->keyboardColumn)
            sEasyChatScreen->keyboardColumn--;
        else
            SetKeyboardCursorInButtonWindow();

        return ECFUNC_UPDATE_KEYBOARD_CURSOR;
    case INPUT_RIGHT:
        if (sEasyChatScreen->keyboardColumn < 1)
        {
            sEasyChatScreen->keyboardColumn++;
            if (IsSelectedKeyboardIndexInvalid())
                SetKeyboardCursorInButtonWindow();
        }
        else
        {
            SetKeyboardCursorInButtonWindow();
        }
        return ECFUNC_UPDATE_KEYBOARD_CURSOR;
    }

    return ECFUNC_NONE;
}

static int MoveKeyboardCursor_Alphabet(u32 input)
{
    switch (input)
    {
    case INPUT_UP:
        if (sEasyChatScreen->keyboardRow > 0)
            sEasyChatScreen->keyboardRow--;
        else
            sEasyChatScreen->keyboardRow = NUM_ALPHABET_ROWS - 1;

        ReduceToValidKeyboardColumn();
        return ECFUNC_UPDATE_KEYBOARD_CURSOR;
    case INPUT_DOWN:
        if (sEasyChatScreen->keyboardRow < NUM_ALPHABET_ROWS - 1)
            sEasyChatScreen->keyboardRow++;
        else
            sEasyChatScreen->keyboardRow = 0;

        ReduceToValidKeyboardColumn();
        return ECFUNC_UPDATE_KEYBOARD_CURSOR;
    case INPUT_RIGHT:
        sEasyChatScreen->keyboardColumn++;
        if (IsSelectedKeyboardIndexInvalid())
            SetKeyboardCursorInButtonWindow();

        return ECFUNC_UPDATE_KEYBOARD_CURSOR;
    case INPUT_LEFT:
        sEasyChatScreen->keyboardColumn--;
        if (sEasyChatScreen->keyboardColumn < 0)
            SetKeyboardCursorInButtonWindow();

        return ECFUNC_UPDATE_KEYBOARD_CURSOR;
    }

    return ECFUNC_NONE;
}

static int MoveKeyboardCursor_ButtonWindow(u32 input)
{
    switch (input)
    {
    case INPUT_UP:
        if (sEasyChatScreen->keyboardRow)
            sEasyChatScreen->keyboardRow--;
        else
            sEasyChatScreen->keyboardRow = NUM_BUTTON_ROWS - 1;

        return ECFUNC_UPDATE_KEYBOARD_CURSOR;
    case INPUT_DOWN:
        if (sEasyChatScreen->keyboardRow < NUM_BUTTON_ROWS - 1)
            sEasyChatScreen->keyboardRow++;
        else
            sEasyChatScreen->keyboardRow = 0;

        return ECFUNC_UPDATE_KEYBOARD_CURSOR;
    case INPUT_LEFT:
        sEasyChatScreen->keyboardRow++;
        SetKeyboardCursorToLastColumn();
        return ECFUNC_UPDATE_KEYBOARD_CURSOR;
    case INPUT_RIGHT:
        sEasyChatScreen->keyboardColumn = 0;
        sEasyChatScreen->keyboardRow++;
        return ECFUNC_UPDATE_KEYBOARD_CURSOR;
    }

    return ECFUNC_NONE;
}

static void SetKeyboardCursorInButtonWindow(void)
{
    sEasyChatScreen->keyboardColumn = -1;
    if (sEasyChatScreen->keyboardRow)
        sEasyChatScreen->keyboardRow--;
}

static void SetKeyboardCursorToLastColumn(void)
{
    if (!sEasyChatScreen->inAlphabetMode)
    {
        sEasyChatScreen->keyboardColumn = 1;
        ReduceToValidKeyboardColumn();
    }
    else
    {
        sEasyChatScreen->keyboardColumn = GetLastAlphabetColumn(sEasyChatScreen->keyboardRow);
    }
}

static u16 MoveWordSelectCursor(u32 input)
{
    u16 funcId;
    switch (input)
    {
    case INPUT_UP:
        if (sEasyChatScreen->wordSelectRow + sEasyChatScreen->wordSelectScrollOffset > 0)
        {
            if (sEasyChatScreen->wordSelectRow > 0)
            {
                sEasyChatScreen->wordSelectRow--;
                funcId = ECFUNC_UPDATE_WORD_SELECT_CURSOR;
            }
            else
            {
                sEasyChatScreen->wordSelectScrollOffset--;
                funcId = ECFUNC_WORD_SELECT_SCROLL_UP;
            }

            ReduceToValidWordSelectColumn();
            return funcId;
        }
        break;
    case INPUT_DOWN:
        if (sEasyChatScreen->wordSelectRow + sEasyChatScreen->wordSelectScrollOffset < sEasyChatScreen->wordSelectLastRow)
        {
            if (sEasyChatScreen->wordSelectRow < NUM_WORD_SELECT_ROWS - 1)
            {
                sEasyChatScreen->wordSelectRow++;
                funcId = ECFUNC_UPDATE_WORD_SELECT_CURSOR;
            }
            else
            {
                sEasyChatScreen->wordSelectScrollOffset++;
                funcId = ECFUNC_WORD_SELECT_SCROLL_DOWN;
            }

            ReduceToValidWordSelectColumn();
            return funcId;
        }
        break;
    case INPUT_LEFT:
        if (sEasyChatScreen->wordSelectColumn > 0)
            sEasyChatScreen->wordSelectColumn--;
        else
            sEasyChatScreen->wordSelectColumn = 1;

        ReduceToValidWordSelectColumn();
        return ECFUNC_UPDATE_WORD_SELECT_CURSOR;
    case INPUT_RIGHT:
        if (sEasyChatScreen->wordSelectColumn < 1)
        {
            sEasyChatScreen->wordSelectColumn++;
            if (IsSelectedWordIndexInvalid())
                sEasyChatScreen->wordSelectColumn = 0;
        }
        else
        {
            sEasyChatScreen->wordSelectColumn = 0;
        }
        return ECFUNC_UPDATE_WORD_SELECT_CURSOR;
    case INPUT_START:
        // Page scroll up
        if (sEasyChatScreen->wordSelectScrollOffset)
        {
            if (sEasyChatScreen->wordSelectScrollOffset >= NUM_WORD_SELECT_ROWS)
                sEasyChatScreen->wordSelectScrollOffset -= NUM_WORD_SELECT_ROWS;
            else
                sEasyChatScreen->wordSelectScrollOffset = 0;

            return ECFUNC_WORD_SELECT_PAGE_UP;
        }
        break;
    case INPUT_SELECT:
        // Page scroll down
        if (sEasyChatScreen->wordSelectScrollOffset <= sEasyChatScreen->wordSelectLastRow - NUM_WORD_SELECT_ROWS)
        {
            sEasyChatScreen->wordSelectScrollOffset += NUM_WORD_SELECT_ROWS;
            if (sEasyChatScreen->wordSelectScrollOffset > sEasyChatScreen->wordSelectLastRow - NUM_WORD_SELECT_ROWS + 1)
                sEasyChatScreen->wordSelectScrollOffset = sEasyChatScreen->wordSelectLastRow - NUM_WORD_SELECT_ROWS + 1;

            ReduceToValidWordSelectColumn();
            return ECFUNC_WORD_SELECT_PAGE_DOWN;
        }
        break;
    }

    return ECFUNC_NONE;
}

static u16 GetWordIndexToReplace(void)
{
    return (sEasyChatScreen->mainCursorRow * sEasyChatScreen->numColumns) + sEasyChatScreen->mainCursorColumn;
}

static u16 GetSelectedGroupIndex(void)
{
    return NUM_GROUP_NAME_COLUMNS * (sEasyChatScreen->keyboardRow + sEasyChatScreen->keyboardScrollOffset) + sEasyChatScreen->keyboardColumn;
}

static int GetSelectedAlphabetGroupId(void)
{
    int column = (u8)sEasyChatScreen->keyboardColumn < NUM_ALPHABET_COLUMNS ? sEasyChatScreen->keyboardColumn : 0;
    int row = (u8)sEasyChatScreen->keyboardRow < NUM_ALPHABET_ROWS ? sEasyChatScreen->keyboardRow : 0;
    return sAlphabetGroupIdMap[row][column];
}

static u16 GetSelectedWordIndex(void)
{
    return NUM_WORD_SELECT_COLUMNS * (sEasyChatScreen->wordSelectRow + sEasyChatScreen->wordSelectScrollOffset) + sEasyChatScreen->wordSelectColumn;
}

// Get the index of the last column in the alphabet keyboard, depending on current row
static u8 GetLastAlphabetColumn(u8 row)
{
    switch (row)
    {
    case 0:
    default:
        return NUM_ALPHABET_COLUMNS - 1;
    case 1:
        return NUM_ALPHABET_COLUMNS - 2; // At 6 letters, only the 2nd row (index 1) has less than the max columns
                                         // The 3rd and 4th row have 7 letters, the 1st row has 6 letters and 'Others'
    }
}

static void ReduceToValidKeyboardColumn(void)
{
    while (IsSelectedKeyboardIndexInvalid())
    {
        if (sEasyChatScreen->keyboardColumn)
            sEasyChatScreen->keyboardColumn--;
        else
            break;
    }
}

static void ReduceToValidWordSelectColumn(void)
{
    while (IsSelectedWordIndexInvalid())
    {
        if (sEasyChatScreen->wordSelectColumn)
            sEasyChatScreen->wordSelectColumn--;
        else
            break;
    }
}

static bool8 IsSelectedKeyboardIndexInvalid(void)
{
    if (!sEasyChatScreen->inAlphabetMode)
        return GetSelectedGroupIndex() >= GetNumUnlockedEasyChatGroups() ? TRUE : FALSE;
    else
        return sEasyChatScreen->keyboardColumn > GetLastAlphabetColumn(sEasyChatScreen->keyboardRow) ? TRUE : FALSE;
}

static bool8 IsSelectedWordIndexInvalid(void)
{
    return GetSelectedWordIndex() >= GetNumWordsInSelectedGroup() ? TRUE : FALSE;
}

static int FooterHasFourOptions(void)
{
    return sEasyChatScreenTemplates[sEasyChatScreen->templateId].fourFooterOptions;
}

static u8 GetEasyChatScreenFrameId(void)
{
    return sEasyChatScreenTemplates[sEasyChatScreen->templateId].frameId;
}

const u8 *GetTitleText(void)
{
    return sEasyChatScreen->titleText;
}

static void GetEasyChatInstructionsText(const u8 **str1, const u8 **str2)
{
    *str1 = sEasyChatScreenTemplates[sEasyChatScreen->templateId].instructionsText1;
    *str2 = sEasyChatScreenTemplates[sEasyChatScreen->templateId].instructionsText2;
}

static void GetEasyChatConfirmText(const u8 **str1, const u8 **str2)
{
    *str1 = sEasyChatScreenTemplates[sEasyChatScreen->templateId].confirmText1;
    *str2 = sEasyChatScreenTemplates[sEasyChatScreen->templateId].confirmText2;
}

static void GetEasyChatConfirmExitText(const u8 **str1, const u8 **str2)
{
    switch (sEasyChatScreen->type)
    {
    case EASY_CHAT_TYPE_MAIL:
        *str1 = gText_StopGivingPkmnMail;
        *str2 = NULL;
        break;
    case EASY_CHAT_TYPE_QUIZ_ANSWER:
    case EASY_CHAT_TYPE_QUIZ_QUESTION:
        *str1 = gText_LikeToQuitQuiz;
        *str2 = gText_ChallengeQuestionMark;
        break;
    default:
        *str1 = gText_QuitEditing;
        *str2 = NULL;
        break;
    }

}

static void GetEasyChatConfirmDeletionText(const u8 **str1, const u8 **str2)
{
    *str1 = gText_AllTextBeingEditedWill;
    *str2 = gText_BeDeletedThatOkay;
}

static u8 UNUSED UnusedDummy(void)
{
    return FALSE;
}

static bool8 IsPhraseDifferentThanPlayerInput(const u16 *phrase, u8 phraseLength)
{
    u8 i;

    for (i = 0; i < phraseLength; i++)
    {
        if (phrase[i] != sEasyChatScreen->currentPhrase[i])
            return TRUE;
    }

    return FALSE;
}

static u8 GetDisplayedPersonType(void)
{
    return sEasyChatScreen->displayedPersonType;
}

static u8 GetEachChatScreenTemplateId(u8 type)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sEasyChatScreenTemplates); i++)
    {
        if (sEasyChatScreenTemplates[i].type == type)
            return i;
    }

    return 0;
}

static bool32 IsCurrentPhraseEmpty(void)
{
    int i;

    for (i = 0; i < sEasyChatScreen->maxWords; i++)
    {
        if (sEasyChatScreen->currentPhrase[i] != EC_EMPTY_WORD)
            return FALSE;
    }

    return TRUE;
}

static bool32 IsCurrentPhraseFull(void)
{
    int i;

    for (i = 0; i < sEasyChatScreen->maxWords; i++)
    {
        if (sEasyChatScreen->currentPhrase[i] == EC_EMPTY_WORD)
            return FALSE;
    }

    return TRUE;
}

static int IsQuizQuestionEmpty(void)
{
    int i;
    struct SaveBlock1 *saveBlock1;

    if (sEasyChatScreen->type == EASY_CHAT_TYPE_QUIZ_SET_QUESTION)
        return IsCurrentPhraseEmpty();

    saveBlock1 = gSaveBlock1Ptr;
    for (i = 0; i < QUIZ_QUESTION_LEN; i++)
    {
        if (saveBlock1->lilycoveLady.quiz.question[i] != EC_EMPTY_WORD)
            return FALSE;
    }

    return TRUE;
}

static int IsQuizAnswerEmpty(void)
{
    struct LilycoveLadyQuiz *quiz;
    if (sEasyChatScreen->type == EASY_CHAT_TYPE_QUIZ_SET_ANSWER)
        return IsCurrentPhraseEmpty();

    quiz = &gSaveBlock1Ptr->lilycoveLady.quiz;
    return quiz->correctAnswer == EC_EMPTY_WORD ? TRUE : FALSE;
}

static void GetQuizTitle(u8 *dst)
{
    u8 name[32];
    struct SaveBlock1 *saveBlock1 = gSaveBlock1Ptr;
    DynamicPlaceholderTextUtil_Reset();

    // Buffer author's name
    if (StringLength(saveBlock1->lilycoveLady.quiz.playerName) != 0)
    {
        TVShowConvertInternationalString(name, saveBlock1->lilycoveLady.quiz.playerName, saveBlock1->lilycoveLady.quiz.language);
        DynamicPlaceholderTextUtil_SetPlaceholderPtr(0, name);
    }
    else
    {
        DynamicPlaceholderTextUtil_SetPlaceholderPtr(0, gText_Lady);
    }

    // "<author>'s Quiz"
    DynamicPlaceholderTextUtil_ExpandPlaceholders(dst, gText_F700sQuiz);
}

static void BufferCurrentPhraseToStringVar2(void)
{
    int i;
    u16 *phrase;
    u8 *str;

    phrase = sEasyChatScreen->currentPhrase;
    str = gStringVar2;
    i = 0;
    while (i < sEasyChatScreen->maxWords)
    {
        str = CopyEasyChatWordPadded(str, *phrase, 0);
        *str = 0;
        str++;
        phrase++;
        i++;
    }

    str--;
    str[0] = EOS;
}

static void SetSpecialEasyChatResult(void)
{
    switch (sEasyChatScreen->type)
    {
    case EASY_CHAT_TYPE_INTERVIEW:
        gSpecialVar_0x8004 = EvaluateInterviewPassword(sEasyChatScreen->currentPhrase);
        break;
    case EASY_CHAT_TYPE_PROFILE:
        FlagSet(FLAG_SYS_CHAT_USED);
        break;
    case EASY_CHAT_TYPE_QUESTIONNAIRE:
        if (DidPlayerInputMysteryGiftPhrase())
            gSpecialVar_0x8004 = 2;
        else
            gSpecialVar_0x8004 = 0;
        break;
    case EASY_CHAT_TYPE_TRENDY_PHRASE:
        BufferCurrentPhraseToStringVar2();
        gSpecialVar_0x8004 = TrySetTrendyPhrase(sEasyChatScreen->currentPhrase);
        break;
    case EASY_CHAT_TYPE_GOOD_SAYING:
        gSpecialVar_0x8004 = DidPlayerInputABerryMasterWifePhrase();
        break;
    }
}

static int DidPlayerInputMysteryGiftPhrase(void)
{
    return !IsPhraseDifferentThanPlayerInput(sMysteryGiftPhrase, ARRAY_COUNT(sMysteryGiftPhrase));
}

static u16 DidPlayerInputABerryMasterWifePhrase(void)
{
    int i;
    for (i = 0; i < (int)ARRAY_COUNT(sBerryMasterWifePhrases); i++)
    {
        if (!IsPhraseDifferentThanPlayerInput(sBerryMasterWifePhrases[i], ARRAY_COUNT(*sBerryMasterWifePhrases)))
            return i + 1;
    }

    return 0;
}

static void ClearUnusedField(void)
{
    sEasyChatScreen->unused = 0;
}

static bool32 DummyWordCheck(int easyChatWord)
{
    return FALSE;
}

// =============================================================================
// Display, in the look of the UI kit: one window for the whole screen, on which
// only what changed is drawn again
// =============================================================================

#define SCREEN_TILES_WIDE   30

// The phrase: slanted slots, two to a row
#define SLOT_X              16
#define SLOT_X_SINGLE       71
#define SLOT_COLUMN_STEP    110
#define SLOT_WIDTH          98
#define SLOT_HEIGHT         12
#define SLOT_ROW_STEP       14
#define PHRASE_TOP          19
#define PHRASE_HEIGHT       72
#define PHRASE_BOTTOM       93  // last row of its area
#define PHRASE_BELOW_PERSON 66
#define PHRASE_ROWS_ABOVE_LIST 4 // the list covers the fifth

#define FOOTER_TOP          94
#define MESSAGE_TOP         111

// The list of groups, letters or words
#define LIST_TOP            78
#define LIST_ROWS_TOP       92
#define LIST_ROW_STEP       14
#define LIST_ROWS           4
#define LIST_ROWS_BOTTOM    (LIST_ROWS_TOP + LIST_ROWS * LIST_ROW_STEP - 1)
#define HINTS_TOP           148

STATIC_ASSERT(LIST_ROWS == NUM_GROUP_NAME_ROWS && LIST_ROWS == NUM_WORD_SELECT_ROWS && LIST_ROWS == NUM_ALPHABET_ROWS, EasyChatListRows);

// What a cursor is on. Up: a word of the phrase, by its index, or a button of
// the footer. Down: a cell of the list, or a button beside it.
#define CURSOR_BUTTONS      0x80
#define CURSOR_NONE         0xFF

static const struct BgTemplate sEasyChatBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .priority = 0,
    },
};

static const struct WindowTemplate sEasyChatWindowTemplates[] =
{
    [WIN_SCREEN] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = SCREEN_TILES_WIDE,
        .height = 20,
        .paletteNum = 0, // its entry 0, the page, is the backdrop too
        .baseBlock = 1,
    },
    DUMMY_WIN_TEMPLATE,
};

static const u8 *const sFooterTextOptions[] = {gText_DelAll, gText_Cancel5, gText_Ok2};

static const u8 sText_EmptySlot[] = _("---");
static const u8 sText_Yes[] = _("Yes");
static const u8 sText_No[] = _("No");
static const u8 sText_Groups[] = _("Groups");
static const u8 sText_ModeAlphabet[] = _("A-Z");
static const u8 sText_ModeGroups[] = _("GROUPS");
static const u8 sText_Delete[] = _("DELETE");
static const u8 sText_Others[] = _("others");
static const u8 sText_HintsGroups[] = _("{A_BUTTON}Open {SELECT_BUTTON}A-Z {B_BUTTON}Back");
static const u8 sText_HintsAlphabet[] = _("{A_BUTTON}Open {SELECT_BUTTON}Groups {B_BUTTON}Back");
static const u8 sText_HintsWords[] = _("{A_BUTTON}Choose {START_BUTTON}Up {SELECT_BUTTON}Down {B_BUTTON}Back");

struct Strip
{
    s16 x0, x1; // at the top row
    s16 y0, y1;
};

static void CopyRows(s32 y0, s32 y1)
{
    CopyWindowRectToVram(WIN_SCREEN, COPYWIN_GFX, 0, y0 / 8, SCREEN_TILES_WIDE, y1 / 8 - y0 / 8 + 1);
}

static void DrawStrip(const struct Strip *strip, bool32 chosen, u32 color)
{
    if (chosen)
        UiKit_DrawBand(WIN_SCREEN, strip->x0, strip->y0, strip->x1, strip->y1);
    else
        UiKit_FillLean(WIN_SCREEN, strip->x0, strip->y0, strip->x1, strip->y1, color, UI_KIT_LEAN_BOTH);
}

// In the middle of the strip as it is seen: halfway down, its ends have
// already moved to the left.
static void PrintCentered(const struct Strip *strip, u32 color, u32 shadow, const u8 *text)
{
    s32 lean = (strip->y1 - strip->y0) / 4;
    s32 width = GetStringWidth(FONT_SMALL, text, 0) - 1; // without the gap after the last letter
    s32 x = (strip->x0 + strip->x1 + 1 - width) / 2 - lean;

    UiKit_Print(WIN_SCREEN, FONT_SMALL, x, (strip->y0 + strip->y1 + 1) / 2 - 8, color, shadow, text);
}

// The phrase and the buttons under it

static u32 GetPhraseCursor(void)
{
    u32 state = sEasyChatScreen->inputState;

    switch (state)
    {
    case INPUTSTATE_EXIT_PROMPT:
    case INPUTSTATE_DELETE_ALL_YES_NO:
    case INPUTSTATE_CONFIRM_WORDS_YES_NO:
    case INPUTSTATE_WAIT_FOR_MSG:
        state = GetEasyChatBackupState();
        break;
    }
    if (state == INPUTSTATE_QUIZ_QUESTION)
        return CURSOR_NONE;
    if (state == INPUTSTATE_MAIN_SCREEN_BUTTONS)
        return CURSOR_BUTTONS + sEasyChatScreen->mainCursorColumn;
    return GetWordIndexToReplace();
}

static bool32 IsListOpen(void)
{
    return sEasyChatScreen->inputState == INPUTSTATE_KEYBOARD || sEasyChatScreen->inputState == INPUTSTATE_WORD_SELECT;
}

// With the list open the fifth row is under it: when the word to replace is
// there, the phrase goes up by a row.
static u32 GetFirstPhraseRow(void)
{
    return IsListOpen() && sEasyChatScreen->mainCursorRow >= PHRASE_ROWS_ABOVE_LIST;
}

static bool32 GetSlotStrip(u32 index, struct Strip *strip)
{
    u32 column = index % sEasyChatScreen->numColumns;
    s32 row = index / sEasyChatScreen->numColumns - GetFirstPhraseRow();
    s32 top = PHRASE_TOP + (PHRASE_HEIGHT - sEasyChatScreen->numRows * SLOT_ROW_STEP) / 2;

    if (index >= sEasyChatScreen->maxWords || row < 0 || (IsListOpen() && row >= PHRASE_ROWS_ABOVE_LIST))
        return FALSE;
    if (GetEasyChatScreenFrameId() == FRAMEID_INTERVIEW_SHOW_PERSON)
        top = PHRASE_BELOW_PERSON;
    strip->x0 = (sEasyChatScreen->numColumns == 1 ? SLOT_X_SINGLE : SLOT_X + column * SLOT_COLUMN_STEP) - row * 2;
    strip->x1 = strip->x0 + SLOT_WIDTH;
    strip->y0 = top + row * SLOT_ROW_STEP;
    strip->y1 = strip->y0 + SLOT_HEIGHT;
    return TRUE;
}

static void DrawSlot(u32 index)
{
    bool32 chosen = GetPhraseCursor() == index;
    u16 word = sEasyChatScreen->currentPhrase[index];
    u8 *text = sScreenControl->textBuffer;
    struct Strip strip;

    if (!GetSlotStrip(index, &strip))
        return;
    if (word == EC_EMPTY_WORD)
    {
        if (sEasyChatScreen->type == EASY_CHAT_TYPE_QUIZ_QUESTION)
            return; // only read
        StringCopy(text, chosen ? sText_EmptySlot : gText_EmptyString2);
    }
    else
    {
        CopyEasyChatWord(text, word);
    }
    DrawStrip(&strip, chosen, word == EC_EMPTY_WORD ? UI_KIT_TAB_LIGHT : UI_KIT_TAB);
    UiKit_Print(WIN_SCREEN, GetFontIdToFit(text, FONT_SMALL, 0, EASY_CHAT_SLOT_TEXT_WIDTH), strip.x0 + 7, strip.y0 - 2,
                UI_KIT_WHITE, chosen ? UI_KIT_BAND_LOW : UI_KIT_GREY, text);
}

static void DrawPhrase(void)
{
    s32 bottom = IsListOpen() ? LIST_TOP - 1 : PHRASE_BOTTOM;

    UiKit_FillRect(WIN_SCREEN, 0, UI_KIT_HEADER_HEIGHT, DISPLAY_WIDTH - 1, bottom, UI_KIT_PAGE);
    for (u32 i = 0; i < sEasyChatScreen->maxWords; i++)
        DrawSlot(i);
    CopyRows(UI_KIT_HEADER_HEIGHT, bottom);
}

static void DrawFooterButton(u32 option)
{
    u32 count = FooterHasFourOptions() ? 4 : 3;
    bool32 chosen = GetPhraseCursor() == CURSOR_BUTTONS + option;
    const u8 *text;
    struct Strip strip;

    if (option < ARRAY_COUNT(sFooterTextOptions))
        text = sFooterTextOptions[option];
    else
        text = sEasyChatScreen->type == EASY_CHAT_TYPE_QUIZ_SET_QUESTION ? gText_Answer : gText_Quiz;
    strip.x0 = 12 + option * (228 / count);
    strip.x1 = strip.x0 + 228 / count - 10;
    strip.y0 = FOOTER_TOP + 2;
    strip.y1 = FOOTER_TOP + 14;
    DrawStrip(&strip, chosen, UI_KIT_TAB);
    PrintCentered(&strip, UI_KIT_WHITE, chosen ? UI_KIT_BAND_LOW : UI_KIT_GREY, text);
}

static void DrawFooter(void)
{
    UiKit_FillRect(WIN_SCREEN, 0, FOOTER_TOP, DISPLAY_WIDTH - 1, MESSAGE_TOP - 1, UI_KIT_BASE);
    if (sEasyChatScreen->type != EASY_CHAT_TYPE_QUIZ_QUESTION)
    {
        for (u32 i = 0; i < (FooterHasFourOptions() ? 4 : 3); i++)
            DrawFooterButton(i);
    }
    CopyRows(FOOTER_TOP, MESSAGE_TOP - 1);
}

static void UpdatePhraseCursor(void)
{
    u32 cursors[2] = {sScreenControl->phraseCursor, GetPhraseCursor()};

    sScreenControl->phraseCursor = cursors[1];
    for (u32 i = 0; i < ARRAY_COUNT(cursors); i++)
    {
        struct Strip strip;

        if (cursors[i] == CURSOR_NONE)
            continue;
        if (cursors[i] >= CURSOR_BUTTONS)
        {
            DrawFooterButton(cursors[i] - CURSOR_BUTTONS);
            CopyRows(FOOTER_TOP, MESSAGE_TOP - 1);
        }
        else if (GetSlotStrip(cursors[i], &strip))
        {
            DrawSlot(cursors[i]);
            CopyRows(strip.y0, strip.y1);
        }
    }
}

// Messages

static void GetEasyChatStdMessage(u32 msgId, const u8 **text1, const u8 **text2)
{
    *text1 = NULL;
    *text2 = NULL;
    switch (msgId)
    {
    case MSG_INSTRUCTIONS:
        GetEasyChatInstructionsText(text1, text2);
        break;
    case MSG_CONFIRM_EXIT:
        GetEasyChatConfirmExitText(text1, text2);
        break;
    case MSG_CONFIRM:
        GetEasyChatConfirmText(text1, text2);
        break;
    case MSG_CONFIRM_DELETE:
        GetEasyChatConfirmDeletionText(text1, text2);
        break;
    case MSG_CREATE_QUIZ:
        *text1 = gText_CreateAQuiz;
        break;
    case MSG_SELECT_ANSWER:
        *text1 = gText_SelectTheAnswer;
        break;
    case MSG_SONG_TOO_SHORT:
        *text1 = gText_OnlyOnePhrase;
        *text2 = gText_OriginalSongWillBeUsed;
        break;
    case MSG_CANT_DELETE_LYRICS:
        *text1 = gText_LyricsCantBeDeleted;
        break;
    case MSG_COMBINE_TWO_WORDS:
        *text1 = gText_CombineTwoWordsOrPhrases3;
        break;
    case MSG_CANT_QUIT:
        *text1 = gText_YouCannotQuitHere;
        *text2 = gText_SectionMustBeCompleted;
        break;
    }
}

static void DrawMessage(u32 msgId)
{
    const u8 *text1, *text2;

    GetEasyChatStdMessage(msgId, &text1, &text2);
    UiKit_FillRect(WIN_SCREEN, 0, MESSAGE_TOP, DISPLAY_WIDTH - 1, DISPLAY_HEIGHT - 1, UI_KIT_BASE);
    UiKit_FillLeanBy(WIN_SCREEN, 9, 114, EASY_CHAT_MESSAGE_X + EASY_CHAT_MESSAGE_WIDTH + 10, 157, UI_KIT_PAGE, UI_KIT_LEAN_BOTH, 7);
    UiKit_FillLeanBy(WIN_SCREEN, 0, 114, 6, 157, UI_KIT_BAND_LIT, UI_KIT_LEAN_RIGHT, 7);
    if (text1 != NULL)
        UiKit_Print(WIN_SCREEN, FONT_NORMAL, EASY_CHAT_MESSAGE_X, 117, UI_KIT_TEXT, UI_KIT_SHADOW, text1);
    if (text2 != NULL)
        UiKit_Print(WIN_SCREEN, FONT_NORMAL, EASY_CHAT_MESSAGE_X, 133, UI_KIT_TEXT, UI_KIT_SHADOW, text2);
    CopyRows(MESSAGE_TOP, DISPLAY_HEIGHT - 1);
}

static void DrawYesNo(u32 cursor)
{
    sScreenControl->yesNoCursor = cursor;
    for (u32 i = 0; i < 2; i++)
    {
        struct Strip strip = {.x0 = 184 - i * 6, .x1 = 230 - i * 6, .y0 = 74 + i * 18, .y1 = 89 + i * 18};

        UiKit_FillLean(WIN_SCREEN, strip.x0 - 1, strip.y0 - 1, strip.x1 + 1, strip.y1 + 1, UI_KIT_BASE, UI_KIT_LEAN_BOTH);
        DrawStrip(&strip, i == cursor, UI_KIT_TAB);
        PrintCentered(&strip, UI_KIT_WHITE, i == cursor ? UI_KIT_BAND_LOW : UI_KIT_GREY, i == 0 ? sText_Yes : sText_No);
    }
    CopyRows(73, 108);
}

// 0 for Yes, 1 for No, MENU_B_PRESSED or MENU_NOTHING_CHOSEN. The box goes
// away with what is drawn next.
static s32 ProcessYesNoInput(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return sScreenControl->yesNoCursor;
    }
    if (JOY_NEW(B_BUTTON))
        return MENU_B_PRESSED;
    if ((JOY_NEW(DPAD_UP) && sScreenControl->yesNoCursor != 0) || (JOY_NEW(DPAD_DOWN) && sScreenControl->yesNoCursor == 0))
    {
        PlaySE(SE_SELECT);
        DrawYesNo(!sScreenControl->yesNoCursor);
    }
    return MENU_NOTHING_CHOSEN;
}

// The list

static u32 GetListCursor(void)
{
    if (sEasyChatScreen->inputState == INPUTSTATE_WORD_SELECT)
        return sEasyChatScreen->wordSelectRow * NUM_WORD_SELECT_COLUMNS + sEasyChatScreen->wordSelectColumn;
    if (sEasyChatScreen->keyboardColumn < 0)
        return CURSOR_BUTTONS + sEasyChatScreen->keyboardRow;
    if (sEasyChatScreen->inAlphabetMode)
        return sEasyChatScreen->keyboardRow * NUM_ALPHABET_COLUMNS + sEasyChatScreen->keyboardColumn;
    return sEasyChatScreen->keyboardRow * NUM_GROUP_NAME_COLUMNS + sEasyChatScreen->keyboardColumn;
}

static void PrintLetterName(u8 *text, u32 row, u32 column)
{
    if (sAlphabetGroupIdMap[row][column] == 0)
    {
        StringCopy(text, sText_Others);
    }
    else
    {
        text[0] = CHAR_A + sAlphabetGroupIdMap[row][column] - 1;
        text[1] = EOS;
    }
}

static void DrawLetter(u32 cell)
{
    u32 row = cell / NUM_ALPHABET_COLUMNS, column = cell % NUM_ALPHABET_COLUMNS;
    bool32 chosen = GetListCursor() == cell;
    struct Strip strip;

    if (column > GetLastAlphabetColumn(row))
        return;
    PrintLetterName(sScreenControl->textBuffer, row, column);
    strip.x0 = column < 3 ? 11 + column * 15 : 69 + (column - 3) * 15;
    strip.x1 = strip.x0 + 14;
    if (sAlphabetGroupIdMap[row][column] == 0)
    {
        strip.x0 = 130;
        strip.x1 = 172;
    }
    strip.y0 = LIST_ROWS_TOP + row * LIST_ROW_STEP;
    strip.y1 = strip.y0 + LIST_ROW_STEP - 1;
    DrawStrip(&strip, chosen, UI_KIT_PAGE);
    PrintCentered(&strip, chosen ? UI_KIT_WHITE : UI_KIT_TEXT, chosen ? UI_KIT_BAND_LOW : UI_KIT_SHADOW, sScreenControl->textBuffer);
}

// A group or a word; past the last one the cell is only cleared.
static void DrawListItem(u32 cell)
{
    bool32 inWords = sEasyChatScreen->inputState == INPUTSTATE_WORD_SELECT;
    bool32 chosen = GetListCursor() == cell;
    u32 x = 14 + (cell % 2) * (inWords ? 110 : 82), width = inWords ? EASY_CHAT_LIST_WORD_WIDTH : EASY_CHAT_LIST_GROUP_WIDTH;
    struct Strip strip = {.x0 = x - 6, .x1 = x + width + 8, .y0 = LIST_ROWS_TOP + cell / 2 * LIST_ROW_STEP};
    u8 *text = sScreenControl->textBuffer;

    text[0] = EOS;
    if (inWords)
    {
        CopyEasyChatWord(text, GetWordFromSelectedGroup(cell + sEasyChatScreen->wordSelectScrollOffset * 2));
    }
    else
    {
        u32 groupId = GetUnlockedEasyChatGroupId(cell + sEasyChatScreen->keyboardScrollOffset * 2);

        if (groupId != EC_NUM_GROUPS)
            StringCopy(text, GetEasyChatWordGroupName(groupId));
    }
    strip.y1 = strip.y0 + LIST_ROW_STEP - 1;
    DrawStrip(&strip, chosen, UI_KIT_PAGE);
    UiKit_Print(WIN_SCREEN, GetFontIdToFit(text, FONT_SMALL, 0, width), x, strip.y0 - 1,
                chosen ? UI_KIT_WHITE : UI_KIT_TEXT, chosen ? UI_KIT_BAND_LOW : UI_KIT_SHADOW, text);
}

static void DrawListButton(u32 button)
{
    bool32 chosen = GetListCursor() == CURSOR_BUTTONS + button;
    struct Strip strip = {.x0 = 188, .x1 = 234, .y0 = 94 + button * 18, .y1 = 109 + button * 18};
    const u8 *text;

    if (button == 0)
        text = sEasyChatScreen->inAlphabetMode ? sText_ModeGroups : sText_ModeAlphabet;
    else
        text = button == 1 ? sText_Delete : gText_Cancel5;
    DrawStrip(&strip, chosen, UI_KIT_TAB);
    PrintCentered(&strip, UI_KIT_WHITE, chosen ? UI_KIT_BAND_LOW : UI_KIT_GREY, text);
}

static void DrawListCursor(u32 cursor)
{
    if (cursor >= CURSOR_BUTTONS)
        DrawListButton(cursor - CURSOR_BUTTONS);
    else if (sEasyChatScreen->inputState == INPUTSTATE_KEYBOARD && sEasyChatScreen->inAlphabetMode)
        DrawLetter(cursor);
    else
        DrawListItem(cursor);
}

static void DrawListBar(void)
{
    const s32 top = LIST_ROWS_TOP + 1, height = LIST_ROWS_BOTTOM - LIST_ROWS_TOP - 1;
    bool32 inWords = sEasyChatScreen->inputState == INPUTSTATE_WORD_SELECT;
    s32 x = inWords ? 236 : 174;
    s32 rows = inWords ? sEasyChatScreen->wordSelectLastRow + 1 : sEasyChatScreen->keyboardLastRow;
    s32 scroll = inWords ? sEasyChatScreen->wordSelectScrollOffset : sEasyChatScreen->keyboardScrollOffset;

    if (rows <= LIST_ROWS)
        return;
    UiKit_FillRect(WIN_SCREEN, x, top, x + 1, top + height - 1, UI_KIT_LINE);
    UiKit_FillRect(WIN_SCREEN, x, top + height * scroll / rows, x + 1, top + height * (scroll + LIST_ROWS) / rows - 1, UI_KIT_BAND_LIT);
}

static void DrawList(void)
{
    const u8 *title, *hints;
    u32 cells = LIST_ROWS * 2;
    u8 letter[8];

    if (sEasyChatScreen->inputState == INPUTSTATE_WORD_SELECT)
    {
        hints = sText_HintsWords;
        if (sEasyChatScreen->inAlphabetMode)
        {
            PrintLetterName(letter, sEasyChatScreen->keyboardRow, sEasyChatScreen->keyboardColumn);
            title = letter;
        }
        else
        {
            title = GetEasyChatWordGroupName(GetUnlockedEasyChatGroupId(GetSelectedGroupIndex()));
        }
    }
    else if (sEasyChatScreen->inAlphabetMode)
    {
        title = sText_ModeAlphabet;
        hints = sText_HintsAlphabet;
        cells = LIST_ROWS * NUM_ALPHABET_COLUMNS;
    }
    else
    {
        title = sText_Groups;
        hints = sText_HintsGroups;
    }

    UiKit_FillRect(WIN_SCREEN, 0, LIST_TOP, DISPLAY_WIDTH - 1, LIST_ROWS_TOP - 2, UI_KIT_BASE);
    UiKit_FillLean(WIN_SCREEN, 0, LIST_TOP, GetStringWidth(FONT_SMALL, title, 0) + 20, LIST_ROWS_TOP - 2, UI_KIT_BAND_LIT, UI_KIT_LEAN_RIGHT);
    UiKit_Print(WIN_SCREEN, FONT_SMALL, 8, LIST_TOP - 2, UI_KIT_WHITE, UI_KIT_BAND_LOW, title);
    UiKit_FillRect(WIN_SCREEN, 0, LIST_ROWS_TOP - 1, DISPLAY_WIDTH - 1, HINTS_TOP - 1, UI_KIT_PAGE);
    for (u32 i = 0; i < cells; i++)
        DrawListCursor(i);
    if (sEasyChatScreen->inputState == INPUTSTATE_KEYBOARD)
    {
        for (u32 i = 0; i < NUM_BUTTON_ROWS; i++)
            DrawListButton(i);
    }
    if (sEasyChatScreen->inputState == INPUTSTATE_WORD_SELECT || !sEasyChatScreen->inAlphabetMode)
        DrawListBar();
    UiKit_DrawHints(WIN_SCREEN, HINTS_TOP, hints);
    sScreenControl->listCursor = GetListCursor();
    CopyRows(LIST_TOP, DISPLAY_HEIGHT - 1);
}

static void UpdateListCursor(void)
{
    u32 before = sScreenControl->listCursor;

    sScreenControl->listCursor = GetListCursor();
    DrawListCursor(before);
    DrawListCursor(sScreenControl->listCursor);
    CopyRows(LIST_ROWS_TOP, LIST_ROWS_BOTTOM);
}

// By one row: the pixels move, and only the row that comes in and the one that
// had the cursor are drawn again, since the text is what takes time.
static void ScrollList(bool32 down)
{
    const s32 count = LIST_ROW_STEP * (LIST_ROWS - 1);
    // Not the buttons beside the groups.
    u32 tiles = sEasyChatScreen->inputState == INPUTSTATE_WORD_SELECT ? SCREEN_TILES_WIDE : 22;
    u32 first = down ? (LIST_ROWS - 2) * 2 : 0;

    for (s32 i = 0; i < count; i++)
    {
        s32 to = down ? LIST_ROWS_TOP + i : LIST_ROWS_BOTTOM - i;
        s32 from = down ? to + LIST_ROW_STEP : to - LIST_ROW_STEP;
        u32 *pixels = (u32 *)gWindows[WIN_SCREEN].tileData;
        u32 *dest = &pixels[to / 8 * SCREEN_TILES_WIDE * 8 + to % 8];
        const u32 *src = &pixels[from / 8 * SCREEN_TILES_WIDE * 8 + from % 8];

        for (u32 tile = 0; tile < tiles; tile++)
            dest[tile * 8] = src[tile * 8];
    }
    for (u32 i = first; i < first + 4; i++)
        DrawListItem(i);
    DrawListBar();
    sScreenControl->listCursor = GetListCursor();
    CopyRows(LIST_ROWS_TOP, LIST_ROWS_BOTTOM);
}

static void DrawMainScreen(u32 msgId)
{
    DrawPhrase();
    DrawFooter();
    DrawMessage(msgId);
    sScreenControl->phraseCursor = GetPhraseCursor();
}

// What the Yes/No box covered, and the message.
static void DrawClosedPrompt(void)
{
    struct Strip strip;

    UiKit_FillRect(WIN_SCREEN, 168, 73, DISPLAY_WIDTH - 1, PHRASE_BOTTOM, UI_KIT_PAGE);
    for (u32 i = 0; i < sEasyChatScreen->maxWords; i++)
    {
        if (GetSlotStrip(i, &strip) && strip.y1 >= 73 && strip.x1 >= 168)
            DrawSlot(i);
    }
    CopyRows(72, PHRASE_BOTTOM);
    DrawFooter();
    DrawMessage(MSG_INSTRUCTIONS);
}

static bool8 InitEasyChatScreenControl(void)
{
    sScreenControl = AllocZeroed(sizeof(*sScreenControl));
    return sScreenControl != NULL;
}

static void FreeEasyChatScreenControl(void)
{
    TRY_FREE_AND_SET_NULL(sScreenControl);
}

// Returns TRUE until the screen is ready
static bool8 LoadEasyChatScreen(void)
{
    switch (sScreenControl->funcState)
    {
    case 0:
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sEasyChatBgTemplates, ARRAY_COUNT(sEasyChatBgTemplates));
        ChangeBgX(0, 0, BG_COORD_SET);
        ChangeBgY(0, 0, BG_COORD_SET);
        InitWindows(sEasyChatWindowTemplates);
        DeactivateAllTextPrinters();
        ResetPaletteFade();
        UiKit_LoadPalette(0);
        CpuFastFill(0, (void *)OAM, OAM_SIZE);
        // The field leaves its weather's blending behind.
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        break;
    case 1:
        UiKit_DrawHeader(WIN_SCREEN, sEasyChatScreen->titleText, 0, 0, NULL);
        DrawMainScreen(MSG_INSTRUCTIONS);
        FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, 32, 32);
        PutWindowTilemap(WIN_SCREEN);
        CopyWindowToVram(WIN_SCREEN, COPYWIN_FULL);
        break;
    case 2:
        if (IsDma3ManagerBusyWithBgCopy())
            return TRUE;
        ShowBg(0);
        TryAddInterviewObjectEvents();
        break;
    default:
        return FALSE;
    }

    sScreenControl->funcState++;
    return TRUE;
}

static void StartEasyChatFunction(u16 funcId)
{
    switch (funcId)
    {
    case ECFUNC_REPRINT_PHRASE:
        DrawPhrase();
        break;
    case ECFUNC_UPDATE_MAIN_CURSOR:
    case ECFUNC_UPDATE_MAIN_CURSOR_ON_BUTTONS:
        UpdatePhraseCursor();
        break;
    case ECFUNC_PROMPT_DELETE_ALL:
        DrawMessage(MSG_CONFIRM_DELETE);
        DrawYesNo(1);
        break;
    case ECFUNC_PROMPT_EXIT:
        DrawMessage(MSG_CONFIRM_EXIT);
        DrawYesNo(1);
        break;
    case ECFUNC_PROMPT_CONFIRM:
        DrawMessage(MSG_CONFIRM);
        DrawYesNo(0);
        break;
    case ECFUNC_CLOSE_PROMPT:
        DrawClosedPrompt();
        break;
    case ECFUNC_CLOSE_PROMPT_AFTER_DELETE:
    case ECFUNC_CLOSE_KEYBOARD:
    case ECFUNC_CLOSE_WORD_SELECT:
        DrawMainScreen(MSG_INSTRUCTIONS);
        break;
    case ECFUNC_PROMPT_CONFIRM_LYRICS:
        DrawMainScreen(MSG_CONFIRM);
        break;
    case ECFUNC_OPEN_KEYBOARD:
        if (sEasyChatScreen->numRows > PHRASE_ROWS_ABOVE_LIST)
            DrawPhrase();
        DrawList();
        break;
    case ECFUNC_OPEN_WORD_SELECT:
    case ECFUNC_RETURN_TO_KEYBOARD:
    case ECFUNC_SWITCH_KEYBOARD_MODE:
    case ECFUNC_WORD_SELECT_PAGE_UP:
    case ECFUNC_WORD_SELECT_PAGE_DOWN:
        DrawList();
        break;
    case ECFUNC_UPDATE_KEYBOARD_CURSOR:
    case ECFUNC_UPDATE_WORD_SELECT_CURSOR:
        UpdateListCursor();
        break;
    case ECFUNC_GROUP_NAMES_SCROLL_DOWN:
    case ECFUNC_WORD_SELECT_SCROLL_DOWN:
        ScrollList(TRUE);
        break;
    case ECFUNC_GROUP_NAMES_SCROLL_UP:
    case ECFUNC_WORD_SELECT_SCROLL_UP:
        ScrollList(FALSE);
        break;
    case ECFUNC_MSG_CREATE_QUIZ:
        DrawMessage(MSG_CREATE_QUIZ);
        break;
    case ECFUNC_MSG_SELECT_ANSWER:
        DrawMessage(MSG_SELECT_ANSWER);
        break;
    case ECFUNC_MSG_SONG_TOO_SHORT:
        DrawMainScreen(MSG_SONG_TOO_SHORT); // the song is the old one again
        break;
    case ECFUNC_MSG_CANT_DELETE_LYRICS:
        DrawMessage(MSG_CANT_DELETE_LYRICS);
        break;
    case ECFUNC_MSG_COMBINE_TWO_WORDS:
        DrawMessage(MSG_COMBINE_TWO_WORDS);
        break;
    case ECFUNC_MSG_CANT_EXIT:
        DrawMessage(MSG_CANT_QUIT);
        break;
    }
}

static void TryAddInterviewObjectEvents(void)
{
    int graphicsId;
    u8 spriteId;

    switch (GetDisplayedPersonType())
    {
    case EASY_CHAT_PERSON_REPORTER_MALE:
        graphicsId = OBJ_EVENT_GFX_REPORTER_M;
        break;
    case EASY_CHAT_PERSON_REPORTER_FEMALE:
        graphicsId = OBJ_EVENT_GFX_REPORTER_F;
        break;
    case EASY_CHAT_PERSON_BOY:
        graphicsId = OBJ_EVENT_GFX_BOY_1;
        break;
    default:
        return;
    }

    if (GetEasyChatScreenFrameId() != FRAMEID_INTERVIEW_SHOW_PERSON)
        return;

    // Add object for reporter/interviewing fan (facing left)
    spriteId = CreateObjectGraphicsSprite(graphicsId, SpriteCallbackDummy, 136, 40, 0);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].oam.priority = 0;
        StartSpriteAnim(&gSprites[spriteId], 2);
    }

    // Add object for player (facing right)
    spriteId = CreateObjectGraphicsSprite(
        gSaveBlock2Ptr->playerGender == MALE ? OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL : OBJ_EVENT_GFX_RIVAL_MAY_NORMAL,
        SpriteCallbackDummy,
        104,
        40,
        0);

    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].oam.priority = 0;
        StartSpriteAnim(&gSprites[spriteId], 3);
    }
}

static bool8 IsEasyChatGroupUnlocked(u8 groupId)
{
    switch (groupId)
    {
    case EC_GROUP_TRENDY_SAYING:
        return FlagGet(FLAG_UNLOCKED_TRENDY_SAYINGS);
    case EC_GROUP_EVENTS:
    case EC_GROUP_MOVE_1:
    case EC_GROUP_MOVE_2:
        return FlagGet(FLAG_SYS_GAME_CLEAR);
    case EC_GROUP_POKEMON_NATIONAL:
        return EasyChatIsNationalPokedexEnabled();
    default:
        return TRUE;
    }
}

u16 EasyChat_GetNumWordsInGroup(u8 groupId)
{
    if (groupId == EC_GROUP_POKEMON)
        return GetNationalPokedexCount(FLAG_GET_SEEN);

    if (IsEasyChatGroupUnlocked(groupId))
        return gEasyChatGroups[groupId].numEnabledWords;

    return 0;
}

static bool8 IsEasyChatWordInvalid(u16 easyChatWord)
{
    u16 i;
    u8 groupId;
    u32 index;
    u16 numWords;
    const u16 *list;
    if (easyChatWord == EC_EMPTY_WORD)
        return FALSE;

    groupId = EC_GROUP(easyChatWord);
    index = EC_INDEX(easyChatWord);
    if (groupId >= EC_NUM_GROUPS)
        return TRUE;

    numWords = gEasyChatGroups[groupId].numWords;
    switch (groupId)
    {
    case EC_GROUP_POKEMON:
    case EC_GROUP_POKEMON_NATIONAL:
    case EC_GROUP_MOVE_1:
    case EC_GROUP_MOVE_2:
        list = gEasyChatGroups[groupId].wordData.valueList;
        for (i = 0; i < numWords; i++)
        {
            if (index == list[i])
                return FALSE;
        }
        return TRUE;
    }

    if (index >= numWords)
        return TRUE;
    else
        return FALSE;
}

bool8 IsBardWordInvalid(u16 easyChatWord)
{
    int numWordsInGroup;
    u8 groupId = EC_GROUP(easyChatWord);
    u32 index = EC_INDEX(easyChatWord);
    if (groupId >= EC_NUM_GROUPS)
        return TRUE;

    switch (groupId)
    {
    case EC_GROUP_POKEMON:
    case EC_GROUP_POKEMON_NATIONAL:
        numWordsInGroup = gNumBardWords_Species;
        break;
    case EC_GROUP_MOVE_1:
    case EC_GROUP_MOVE_2:
        numWordsInGroup = gNumBardWords_Moves;
        break;
    default:
        numWordsInGroup = gEasyChatGroups[groupId].numWords;
        break;
    }

    if (numWordsInGroup <= index)
        return TRUE;
    else
        return FALSE;
}

static const u8 *GetEasyChatWord(u8 groupId, u16 index)
{
    switch (groupId)
    {
    case EC_GROUP_POKEMON:
    case EC_GROUP_POKEMON_NATIONAL:
        return GetSpeciesName(index);
    case EC_GROUP_MOVE_1:
    case EC_GROUP_MOVE_2:
        return GetMoveName(index);
    default:
        return gEasyChatGroups[groupId].wordData.words[index].text;
    }
}

u8 *CopyEasyChatWord(u8 *dest, u16 easyChatWord)
{
    u8 *resultStr;
    if (IsEasyChatWordInvalid(easyChatWord))
    {
        resultStr = StringCopy(dest, gText_ThreeQuestionMarks);
    }
    else if (easyChatWord != EC_EMPTY_WORD)
    {
        u16 index = EC_INDEX(easyChatWord);
        u8 groupId = EC_GROUP(easyChatWord);
        resultStr = StringCopyUppercase(dest, GetEasyChatWord(groupId, index));
    }
    else
    {
        *dest = EOS;
        resultStr = dest;
    }

    return resultStr;
}

u8 *ConvertEasyChatWordsToString(u8 *dest, const u16 *src, u16 columns, u16 rows)
{
    u16 i, j;
    u16 numColumns = columns - 1;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < numColumns; j++)
        {
            dest = CopyEasyChatWord(dest, *src);
            if (*src != EC_EMPTY_WORD)
            {
                *dest = CHAR_SPACE;
                dest++;
            }

            src++;
        }

        dest = CopyEasyChatWord(dest, *(src++));
        *dest = CHAR_NEWLINE;
        dest++;
    }

    dest--;
    *dest = EOS;
    return dest;
}

static u8 UNUSED *UnusedConvertEasyChatWordsToString(u8 *dest, const u16 *src, u16 columns, u16 rows)
{
    u16 i, j, k;
    u16 numColumns;
    int notEmpty, lineNumber;

    numColumns = columns;
    lineNumber = 0;
    columns--;
    for (i = 0; i < rows; i++)
    {
        const u16 *str = src;
        notEmpty = FALSE;
        for (j = 0; j < numColumns; j++)
        {
            if (str[j] != EC_EMPTY_WORD)
                notEmpty = TRUE;
        }

        if (!notEmpty)
        {
            src += numColumns;
            continue;
        }

        for (k = 0; k < columns; k++)
        {
            dest = CopyEasyChatWord(dest, *src);
            if (*src != EC_EMPTY_WORD)
            {
                *dest = CHAR_SPACE;
                dest++;
            }

            src++;
        }

        dest = CopyEasyChatWord(dest, *(src++));
        if (lineNumber == 0)
            *dest = CHAR_NEWLINE;
        else
            *dest = CHAR_PROMPT_SCROLL;

        dest++;
        lineNumber++;
    }

    dest--;
    *dest = EOS;
    return dest;
}

static u16 GetEasyChatWordStringLength(u16 easyChatWord)
{
    if (easyChatWord == EC_EMPTY_WORD)
        return 0;

    if (IsEasyChatWordInvalid(easyChatWord))
    {
        return StringLength(gText_ThreeQuestionMarks);
    }
    else
    {
        u16 index = EC_INDEX(easyChatWord);
        u8 groupId = EC_GROUP(easyChatWord);
        return StringLength(GetEasyChatWord(groupId, index));
    }
}

static bool8 CanPhraseFitInXRowsYCols(const u16 *easyChatWords, u8 numRows, u8 numColumns, u16 maxLength)
{
    u8 i, j;

    for (i = 0; i < numColumns; i++)
    {
        u16 totalLength = numRows - 1;
        for (j = 0; j < numRows; j++)
            totalLength += GetEasyChatWordStringLength(*(easyChatWords++));

        if (totalLength > maxLength)
            return TRUE;
    }

    return FALSE;
}

u16 GetRandomEasyChatWordFromGroup(u16 groupId)
{
    u16 index = Random() % gEasyChatGroups[groupId].numWords;
    if (groupId == EC_GROUP_POKEMON
     || groupId == EC_GROUP_POKEMON_NATIONAL
     || groupId == EC_GROUP_MOVE_1
     || groupId == EC_GROUP_MOVE_2)
    {
        index = gEasyChatGroups[groupId].wordData.valueList[index];
    }

    return EC_WORD(groupId, index);
}

u16 GetRandomEasyChatWordFromUnlockedGroup(u16 groupId)
{
    if (!IsEasyChatGroupUnlocked(groupId))
        return EC_EMPTY_WORD;

    if (groupId == EC_GROUP_POKEMON)
        return GetRandomUnlockedEasyChatPokemon();

    return GetRandomEasyChatWordFromGroup(groupId);
}

void ShowEasyChatProfile(void)
{
    u16 *easyChatWords;
    int columns, rows;
    switch (gSpecialVar_0x8004)
    {
    case 0:
        easyChatWords = gSaveBlock1Ptr->easyChatProfile;
        columns = 2;
        rows = 2;
        break;
    case 1:
        easyChatWords = gSaveBlock1Ptr->easyChatBattleStart;
        if (CanPhraseFitInXRowsYCols(gSaveBlock1Ptr->easyChatBattleStart, 3, 2, 18))
        {
            columns = 2;
            rows = 3;
        }
        else
        {
            columns = 3;
            rows = 2;
        }
        break;
    case 2:
        easyChatWords = gSaveBlock1Ptr->easyChatBattleWon;
        columns = 3;
        rows = 2;
        break;
    case 3:
        easyChatWords = gSaveBlock1Ptr->easyChatBattleLost;
        columns = 3;
        rows = 2;
        break;
    default:
        return;
    }

    ConvertEasyChatWordsToString(gStringVar4, easyChatWords, columns, rows);
    ShowFieldAutoScrollMessage(gStringVar4);
}

// The phrase that a man in Dewford Hall suggests has a "deep link" to the current trendy phrase
void BufferDeepLinkPhrase(void)
{
    int groupId = Random() & 1 ? EC_GROUP_HOBBIES : EC_GROUP_LIFESTYLE;
    u16 easyChatWord = GetRandomEasyChatWordFromUnlockedGroup(groupId);
    CopyEasyChatWord(gStringVar2, easyChatWord);
}

/*
    ### Trendy Sayings

    Not to be confused with Dewford Town's "trendy phrase".

    This is a group of easy chat words (EC_GROUP_TRENDY_SAYING) that are normally inaccessible.
    They can be unlocked either through Mystery Event (where they're referred to as "rare" words)
    or from the "Hipster" variety of the Mauville Old Man. The Hipster can unlock one word each
    time he is received via record mixing (and once if he is the player's default Old Man).

    Which words have been unlocked is saved in the unlockedTrendySayings bitfield in SaveBlock1

    Unlocked trendy saying words are only accessible if the flag FLAG_UNLOCKED_TRENDY_SAYINGS is set.
    It's set any time the player talks to the Hipster, but is not apparently set by Mystery Event,
    meaning trendy saying words unlocked via Mystery Event may not be available until the player has
    talked to the Hipster.
*/
static bool8 IsTrendySayingUnlocked(u8 wordIndex)
{
    int byteOffset = wordIndex / 8;
    int shift = wordIndex % 8;
    return (gSaveBlock1Ptr->unlockedTrendySayings[byteOffset] >> shift) & 1;
}

void UnlockTrendySaying(u8 wordIndex)
{
    if (wordIndex < NUM_TRENDY_SAYINGS)
    {
        int byteOffset = wordIndex / 8;
        int shift = wordIndex % 8;
        gSaveBlock1Ptr->unlockedTrendySayings[byteOffset] |= 1 << shift;
    }
}

static u8 GetNumTrendySayingsUnlocked(void)
{
    u8 i;
    u8 numUnlocked;

    for (i = 0, numUnlocked = 0; i < NUM_TRENDY_SAYINGS; i++)
    {
        if (IsTrendySayingUnlocked(i))
            numUnlocked++;
    }

    return numUnlocked;
}

u16 UnlockRandomTrendySaying(void)
{
    u16 i;
    u16 numToSkip;
    u8 numUnlocked = GetNumTrendySayingsUnlocked();
    if (numUnlocked == NUM_TRENDY_SAYINGS)
        return EC_EMPTY_WORD;

    numToSkip = Random() % (NUM_TRENDY_SAYINGS - numUnlocked);
    for (i = 0; i < NUM_TRENDY_SAYINGS; i++)
    {
        if (!IsTrendySayingUnlocked(i))
        {
            if (numToSkip)
            {
                // Skip the first n locked words, as determined by the Random call above.
                numToSkip--;
            }
            else
            {
                UnlockTrendySaying(i);
                return EC_WORD(EC_GROUP_TRENDY_SAYING, i);
            }
        }
    }

    // Would only be reached if there are no new words to teach, which is handled at the start.
    return EC_EMPTY_WORD;
}

static u16 UNUSED GetRandomUnlockedTrendySaying(void)
{
    u16 i;
    u16 n = GetNumTrendySayingsUnlocked();
    if (n == 0)
        return EC_EMPTY_WORD;

    n = Random() % n;
    for (i = 0; i < NUM_TRENDY_SAYINGS; i++)
    {
        if (IsTrendySayingUnlocked(i))
        {
            if (n)
                n--;
            else
                return EC_WORD(EC_GROUP_TRENDY_SAYING, i);
        }
    }

    return EC_EMPTY_WORD;
}

static bool8 EasyChatIsNationalPokedexEnabled(void)
{
    return IsNationalPokedexEnabled();
}

static u16 GetRandomUnlockedEasyChatPokemon(void)
{
    u16 i;
    u16 numWords;
    const u16 *species;
    u16 index = EasyChat_GetNumWordsInGroup(EC_GROUP_POKEMON);
    if (index == 0)
        return EC_EMPTY_WORD;

    index = Random() % index;
    species = gEasyChatGroups[EC_GROUP_POKEMON].wordData.valueList;
    numWords = gEasyChatGroups[EC_GROUP_POKEMON].numWords;
    for (i = 0; i < numWords; i++)
    {
        enum NationalDexOrder dexNum = SpeciesToNationalPokedexNum(*species);
        if (GetSetPokedexFlag(dexNum, FLAG_GET_SEEN))
        {
            if (index)
                index--;
            else
                return EC_WORD(EC_GROUP_POKEMON, *species);
        }

        species++;
    }

    return EC_EMPTY_WORD;
}

void InitEasyChatPhrases(void)
{
    u16 i, j;

    for (i = 0; i < ARRAY_COUNT(sDefaultProfileWords); i++)
        gSaveBlock1Ptr->easyChatProfile[i] = sDefaultProfileWords[i];

    for (i = 0; i < EASY_CHAT_BATTLE_WORDS_COUNT; i++)
        gSaveBlock1Ptr->easyChatBattleStart[i] = sDefaultBattleStartWords[i];

    for (i = 0; i < EASY_CHAT_BATTLE_WORDS_COUNT; i++)
        gSaveBlock1Ptr->easyChatBattleWon[i] = sDefaultBattleWonWords[i];

    for (i = 0; i < EASY_CHAT_BATTLE_WORDS_COUNT; i++)
        gSaveBlock1Ptr->easyChatBattleLost[i] = sDefaultBattleLostWords[i];

    for (i = 0; i < MAIL_COUNT; i++)
    {
        for (j = 0; j < MAIL_WORDS_COUNT; j++)
            gSaveBlock1Ptr->mail[i].words[j] = EC_EMPTY_WORD;
    }

#ifndef UBFIX
    // BUG: This is supposed to clear 64 bits, but this loop is clearing 64 bytes.
    // However, this bug has no resulting effect on gameplay because only the
    // Mauville old man data is corrupted, which is initialized directly after
    // this function is called when starting a new game.
    for (i = 0; i < 64; i++)
        gSaveBlock1Ptr->unlockedTrendySayings[i] = 0;
#else
    for (i = 0; i < ARRAY_COUNT(gSaveBlock1Ptr->unlockedTrendySayings); i++)
        gSaveBlock1Ptr->unlockedTrendySayings[i] = 0;
#endif
}

static bool8 InitEasyChatScreenWordData(void)
{
    sWordData = Alloc(sizeof(*sWordData));
    if (!sWordData)
        return FALSE;

    SetUnlockedEasyChatGroups();
    SetUnlockedWordsByAlphabet();
    return TRUE;
}

static void FreeEasyChatScreenWordData(void)
{
    TRY_FREE_AND_SET_NULL(sWordData);
}

static void SetUnlockedEasyChatGroups(void)
{
    int i;

    sWordData->numUnlockedGroups = 0;
    if (GetNationalPokedexCount(FLAG_GET_SEEN))
        sWordData->unlockedGroupIds[sWordData->numUnlockedGroups++] = EC_GROUP_POKEMON;

    // These groups are unlocked automatically
    for (i = EC_GROUP_TRAINER; i <= EC_GROUP_ADJECTIVES; i++)
        sWordData->unlockedGroupIds[sWordData->numUnlockedGroups++] = i;

    if (FlagGet(FLAG_SYS_GAME_CLEAR))
    {
        sWordData->unlockedGroupIds[sWordData->numUnlockedGroups++] = EC_GROUP_EVENTS;
        sWordData->unlockedGroupIds[sWordData->numUnlockedGroups++] = EC_GROUP_MOVE_1;
        sWordData->unlockedGroupIds[sWordData->numUnlockedGroups++] = EC_GROUP_MOVE_2;
    }

    if (FlagGet(FLAG_UNLOCKED_TRENDY_SAYINGS))
        sWordData->unlockedGroupIds[sWordData->numUnlockedGroups++] = EC_GROUP_TRENDY_SAYING;

    if (IsNationalPokedexEnabled())
        sWordData->unlockedGroupIds[sWordData->numUnlockedGroups++] = EC_GROUP_POKEMON_NATIONAL;
}

static u8 GetNumUnlockedEasyChatGroups(void)
{
    return sWordData->numUnlockedGroups;
}

static u8 GetUnlockedEasyChatGroupId(u8 index)
{
    if (index >= sWordData->numUnlockedGroups)
        return EC_NUM_GROUPS;
    else
        return sWordData->unlockedGroupIds[index];
}

static u8 UNUSED *BufferEasyChatWordGroupName(u8 *dest, u8 groupId, u16 totalChars)
{
    u16 i;
    u8 *str = StringCopy(dest, gEasyChatGroups[groupId].name);
    for (i = str - dest; i < totalChars; i++)
    {
        *str = CHAR_SPACE;
        str++;
    }

    *str = EOS;
    return str;
}

static const u8 *GetEasyChatWordGroupName(u8 groupId)
{
    return gEasyChatGroups[groupId].name;
}

static u8 *CopyEasyChatWordPadded(u8 *dest, u16 easyChatWord, u16 totalChars)
{
    u16 i;
    u8 *str = CopyEasyChatWord(dest, easyChatWord);
    for (i = str - dest; i < totalChars; i++)
    {
        *str = CHAR_SPACE;
        str++;
    }

    *str = EOS;
    return str;
}

static void SetUnlockedWordsByAlphabet(void)
{
    int i, j, k;
    int numWords;
    const u16 *words;
    u16 numToProcess;
    int index;

    for (i = 0; i < EC_NUM_ALPHABET_GROUPS; i++)
    {
        numWords = gEasyChatWordsByLetterPointers[i].numWords;
        words = gEasyChatWordsByLetterPointers[i].words;
        sWordData->numUnlockedAlphabetWords[i] = 0;
        index = 0;
        for (j = 0; j < numWords; j++)
        {
            if (*words == EC_EMPTY_WORD)
            {
                words++;
                numToProcess = *words;
                words++;
                j += 1 + numToProcess;
            }
            else
            {
                numToProcess = 1;
            }

            for (k = 0; k < numToProcess; k++)
            {
                if (IsEasyChatWordUnlocked(words[k]))
                {
                    sWordData->unlockedAlphabetWords[i][index++] = words[k];
                    sWordData->numUnlockedAlphabetWords[i]++;
                    break;
                }
            }

            words += numToProcess;
        }
    }
}

static void SetSelectedWordGroup(bool32 inAlphabetMode, u16 groupId)
{
    if (!inAlphabetMode)
        sWordData->numSelectedGroupWords = SetSelectedWordGroup_GroupMode(groupId);
    else
        sWordData->numSelectedGroupWords = SetSelectedWordGroup_AlphabetMode(groupId);
}

static u16 GetWordFromSelectedGroup(u16 index)
{
    if (index >= sWordData->numSelectedGroupWords)
        return EC_EMPTY_WORD;
    else
        return sWordData->selectedGroupWords[index];
}

static u16 GetNumWordsInSelectedGroup(void)
{
    return sWordData->numSelectedGroupWords;
}

static u16 SetSelectedWordGroup_GroupMode(u16 groupId)
{
    u32 i;
    int totalWords;
    const u16 *list;
    const struct EasyChatWordInfo *wordInfo;
    u16 numWords = gEasyChatGroups[groupId].numWords;

    if (groupId == EC_GROUP_POKEMON || groupId == EC_GROUP_POKEMON_NATIONAL
     || groupId == EC_GROUP_MOVE_1  || groupId == EC_GROUP_MOVE_2)
    {
        list = gEasyChatGroups[groupId].wordData.valueList;
        for (i = 0, totalWords = 0; i < numWords; i++)
        {
            if (IsEasyChatIndexAndGroupUnlocked(list[i], groupId))
                sWordData->selectedGroupWords[totalWords++] = EC_WORD(groupId, list[i]);
        }

        return totalWords;
    }
    else
    {
        wordInfo = gEasyChatGroups[groupId].wordData.words;
        for (i = 0, totalWords = 0; i < numWords; i++)
        {
            u16 alphabeticalOrder = wordInfo[i].alphabeticalOrder;
            if (IsEasyChatIndexAndGroupUnlocked(alphabeticalOrder, groupId))
                sWordData->selectedGroupWords[totalWords++] = EC_WORD(groupId, alphabeticalOrder);
        }

        return totalWords;
    }
}

static u16 SetSelectedWordGroup_AlphabetMode(u16 groupId)
{
    u16 i;
    u16 totalWords;

    for (i = 0, totalWords = 0; i < sWordData->numUnlockedAlphabetWords[groupId]; i++)
        sWordData->selectedGroupWords[totalWords++] = sWordData->unlockedAlphabetWords[groupId][i];

    return totalWords;
}

static bool8 IsEasyChatGroupUnlocked2(u8 groupId)
{
    int i;
    for (i = 0; i < sWordData->numUnlockedGroups; i++)
    {
        if (sWordData->unlockedGroupIds[i] == groupId)
            return TRUE;
    }

    return FALSE;
}

static bool8 IsEasyChatIndexAndGroupUnlocked(u16 wordIndex, u8 groupId)
{
    switch (groupId)
    {
    case EC_GROUP_POKEMON:
        return GetSetPokedexFlag(SpeciesToNationalPokedexNum(wordIndex), FLAG_GET_SEEN);
    case EC_GROUP_POKEMON_NATIONAL:
        if (IsRestrictedWordSpecies(wordIndex))
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(wordIndex), FLAG_GET_SEEN);
        return TRUE;
    case EC_GROUP_MOVE_1:
    case EC_GROUP_MOVE_2:
        return TRUE;
    case EC_GROUP_TRENDY_SAYING:
        return IsTrendySayingUnlocked(wordIndex);
    default:
        return gEasyChatGroups[groupId].wordData.words[wordIndex].enabled;
    }
}

// Pokémon words in EC_GROUP_POKEMON_NATIONAL are always allowed (assuming the group is unlocked)
// unless they are in this group. If they are in this group (just Deoxys), they must also have been seen.
static int IsRestrictedWordSpecies(u16 species)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sRestrictedWordSpecies); i++)
    {
        if (sRestrictedWordSpecies[i] == species)
            return TRUE;
    }

    return FALSE;
}

static u8 IsEasyChatWordUnlocked(u16 easyChatWord)
{
    u8 groupId = EC_GROUP(easyChatWord);
    u32 index = EC_INDEX(easyChatWord);
    if (!IsEasyChatGroupUnlocked2(groupId))
        return FALSE;
    else
        return IsEasyChatIndexAndGroupUnlocked(index, groupId);
}

void InitializeEasyChatWordArray(u16 *words, u16 length)
{
    u16 i;
    if (words != NULL)
    {
        for (i = length - 1; i != EC_EMPTY_WORD; i--)
            *(words++) = EC_EMPTY_WORD;
    }
}

void InitQuestionnaireWords(void)
{
    int i;
    u16 *words = GetQuestionnaireWordsPtr();

    if (words != NULL)
    {
        for (i = 0; i < NUM_QUESTIONNAIRE_WORDS; i++)
            words[i] = EC_EMPTY_WORD;
    }
}

bool32 IsEasyChatAnswerUnlocked(int easyChatWord)
{
    int groupId = EC_GROUP(easyChatWord);
    int mask = EC_MASK_GROUP;
    int index = EC_INDEX(easyChatWord);
    if (!IsEasyChatGroupUnlocked(groupId & mask))
        return FALSE;
    else
        return IsEasyChatIndexAndGroupUnlocked(index, groupId & mask);
}

#if TESTING
STATIC_ASSERT(EASY_CHAT_TEST_LINES == MSG_COUNT * 2, EasyChatTestLinesHoldEveryMessage);

void EasyChat_TestGetTexts(u32 type, u8 *title, const u8 *lines[EASY_CHAT_TEST_LINES])
{
    title[0] = EOS;
    if (!InitEasyChatScreenWordData())
        return;
    if (InitEasyChatScreenStruct(type, NULL, EASY_CHAT_PERSON_DISPLAY_NONE))
    {
        if (sEasyChatScreen->titleText != NULL)
            StringCopy(title, sEasyChatScreen->titleText);
        for (u32 i = 0; i < MSG_COUNT; i++)
            GetEasyChatStdMessage(i, &lines[i * 2], &lines[i * 2 + 1]);
        FreeEasyChatScreenStruct();
    }
    FreeEasyChatScreenWordData();
}

const u8 *EasyChat_TestGetGroupName(u32 group)
{
    return GetEasyChatWordGroupName(group);
}
#endif
