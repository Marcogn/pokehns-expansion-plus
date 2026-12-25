#include "global.h"
#include "option_menu.h"
#include "quest_book.h"
#include "quest_log.h"
#include "string_util.h"
#include "text.h"
#include "ui_theme.h"
#include "constants/quests.h"
#include "test/test.h"
#include "contrast.h"

// The lines of a text that fill the two of the footer: {STR_VAR_2} is the map.
static void ExpectFooterText(const u8 *desc, const u8 *map)
{
    u32 lines = 1;

    if (desc == NULL)
        return;
    StringCopy(gStringVar2, map != NULL ? map : (const u8[]){EOS});
    StringExpandPlaceholders(gStringVar4, desc);
    for (u32 i = 0; gStringVar4[i] != EOS; i++)
        lines += gStringVar4[i] == CHAR_NEWLINE;
    EXPECT_LE(lines, 2);
    EXPECT_LE(GetStringWidth(QUEST_FONT, gStringVar4, 0), QUEST_TEXT_WIDTH);
}

static void ExpectPlace(const u8 *map)
{
    if (map != NULL)
        EXPECT_LE(GetStringWidth(QUEST_FONT, map, 0), QUEST_TEXT_WIDTH);
}

// The numbers a bufferText puts in the texts, at their widest: a new game has
// them all at zero.
static void WidenCounts(u32 quest, u8 *var)
{
    static const u8 sThree[] = _("999");
    static const u8 sThrowMaster[] = _("10/10, 5/5, 3/3");

    for (u32 i = 0; var[i] != EOS; i++)
    {
        if (var[i] < CHAR_0 || var[i] > CHAR_9)
        {
            if (quest != QUEST_THROW_MASTER)
                return;
        }
    }
    StringCopy(var, quest == QUEST_THROW_MASTER ? sThrowMaster : sThree);
}

TEST("Quest book: every text of a quest fits where the book puts it")
{
    u32 quest = 0;
    for (u32 i = 0; i < QUEST_COUNT; i++)
        PARAMETRIZE { quest = i; }

    const struct QuestInfo *info = QuestLog_GetInfo(quest);
    ASSUME(info != NULL && info->name != NULL);

    // The row: the name, the A button of a list, "New" and the widest state.
    StringCopy(gStringVar4, info->name);
    if (info->numSubquests != 0)
        StringAppend(gStringVar4, gText_QuestBookSubquestButton);
    EXPECT_LE(QUEST_NAME_X + GetStringWidth(QUEST_FONT, gStringVar4, 0)
              + QUEST_TAG_GAP + GetStringWidth(QUEST_FONT, gText_QuestBookNew, 0)
              + QUEST_TAG_GAP + GetStringWidth(QUEST_FONT, gText_QuestBookReward, 0), QUEST_TAG_RIGHT);
    ExpectPlace(info->startPlace);

    gStringVar1[0] = gStringVar3[0] = EOS;
    if (info->bufferText != NULL)
        info->bufferText();
    WidenCounts(quest, gStringVar1);
    WidenCounts(quest, gStringVar3);

    for (u32 i = 0; info->steps != NULL && i < info->numSteps; i++)
    {
        const u8 *map = info->steps[i].map != NULL ? info->steps[i].map : info->steps[0].map;

        ExpectPlace(map);
        // Throw Master's second step is the one with OVERWORLD CATCH off,
        // when only the first count is written.
        if (quest == QUEST_THROW_MASTER && i == 1)
            StringCopy(gStringVar1, (const u8[])_("10/10"));
        else if (quest == QUEST_THROW_MASTER)
            StringCopy(gStringVar1, (const u8[])_("10/10, 5/5, 3/3"));
        ExpectFooterText(info->steps[i].desc, map);
        ExpectFooterText(gText_QuestBookReturnForReward, map);
    }
    if (info->done != NULL)
    {
        ExpectPlace(info->done->map);
        ExpectFooterText(info->done->desc, info->done->map);
    }
    for (u32 i = 0; info->subquestInfo != NULL && i < info->numSubquests; i++)
    {
        const struct QuestSubquestInfo *sub = &info->subquestInfo[i];
        const u8 *map = info->getSubquestMap != NULL ? info->getSubquestMap(i) : sub->map;

        ExpectPlace(map);
        ExpectFooterText(sub->desc, map);
        ExpectFooterText(sub->hint, map);
        if (sub->name != NULL)
        {
            u8 *end = ConvertIntToDecimalStringN(gStringVar4, i + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
            *end++ = CHAR_PERIOD;
            *end++ = CHAR_SPACE;
            StringCopy(end, sub->name);
            EXPECT_LE(QUEST_NAME_X + GetStringWidth(QUEST_FONT, gStringVar4, 0)
                      + (sub->type != NULL ? QUEST_TAG_GAP + GetStringWidth(QUEST_FONT, sub->type, 0) : 0), QUEST_TAG_RIGHT);
        }
    }
}

TEST("Quest book: the texts of its own fit and the buttons too")
{
    ExpectFooterText(gText_QuestBookNothingYet, NULL);
    EXPECT_LE(GetStringWidth(QUEST_HINTS_FONT, gText_QuestBookHints, 0), DISPLAY_WIDTH - 4);
    EXPECT_LE(GetStringWidth(QUEST_HINTS_FONT, gText_QuestBookHintsSubquests, 0), DISPLAY_WIDTH - 4);
}

TEST("Quest book: favourites and done quests can be read, on the page and on the selected row")
{
    u32 theme = 0, dark = 0;
    u16 palette[UI_KIT_COLOR_COUNT];

    for (u32 i = 0; i < UI_THEME_COUNT * 2; i++)
        PARAMETRIZE { theme = i / 2; dark = i % 2; }

    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
    QuestBook_GetRowPalette(palette);
    EXPECT_GE(Contrast(palette[QUEST_COLOR_GREEN], palette[UI_KIT_PAGE]), 30);
    EXPECT_GE(Contrast(palette[QUEST_COLOR_GREEN], palette[UI_KIT_LINE]), 25);
    EXPECT_GE(Contrast(palette[QUEST_COLOR_GREEN_BAND], palette[UI_KIT_BAND_LIT]), 25);
}
