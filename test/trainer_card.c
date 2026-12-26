#include "global.h"
#include "money.h"
#include "mom_savings.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "trainer_card.h"
#include "test/test.h"

// The column of the values of the card, with the narrowest font it can fall to.
static void ExpectInValueColumn(const u8 *text)
{
    EXPECT_LE(GetStringWidth(GetFontIdToFit(text, FONT_NORMAL, 0, TRAINER_CARD_VALUE_WIDTH), text, 0), TRAINER_CARD_VALUE_WIDTH);
}

TEST("Trainer Card: the money and the savings of Mom fit at their most")
{
    u8 text[32];

    TrainerCard_BufferMoney(text, MAX_MONEY, MOM_MAX_MONEY);
    EXPECT_EQ(StringCompare(text, COMPOUND_STRING("¥9999999/999999")), 0);
    ExpectInValueColumn(text);
}

TEST("Trainer Card: the play time is capped, and its colon blinks")
{
    u8 text[16];

    TrainerCard_BufferTime(text, 5, 7, TRUE);
    EXPECT_EQ(StringCompare(text, COMPOUND_STRING("5:07")), 0);
    TrainerCard_BufferTime(text, 5000, 99, FALSE);
    EXPECT_EQ(StringCompare(text, COMPOUND_STRING("999 59")), 0);
    ExpectInValueColumn(text);
}

TEST("Trainer Card: the widest name fits")
{
    u8 name[PLAYER_NAME_LENGTH + 1];
    u32 i;

    for (i = 0; i < PLAYER_NAME_LENGTH; i++)
        name[i] = CHAR_W;
    name[PLAYER_NAME_LENGTH] = EOS;
    ExpectInValueColumn(name);
}
