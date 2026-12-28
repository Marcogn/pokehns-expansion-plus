#include "global.h"
#include "challenge_menu.h"
#include "hasep_app.h"
#include "pokemon.h"
#include "quest_log.h"
#include "string_util.h"
#include "text.h"

// What the party menu does with a medicine used from the bag, for the app's USE:
// the challenge that blocks the EV items and the rule on Shedinja are the menu's,
// not the effect's (ItemUseCB_Medicine, party_menu.c). Four arguments, all in
// registers: the app calls between frames and has no stack of its own to put
// the effect's other two on. TRUE when it had no effect, like the effect itself.
bool32 HasepApp_UseItemOnMon(struct Pokemon *mon, u32 item, u32 slot, u32 moveIndex)
{
    if (!NotUsingHPEVItemOnShedinja(mon, item) || IsEVItemBlockedByChallenge(item))
        return TRUE;
    return ExecuteTableBasedItemEffect(mon, item, slot, moveIndex, TRUE, 1);
}

// The quest book for the companion app (PokeDaisy's MISSIONS). Most quests have
// no state of their own: they work it out from flags, vars, the Pokedex and the
// bag (data/quests.h), and what the player may see of them has rules of its own.
// The app only reads memory, so instead of a second copy of all that in its code
// the game leaves here what the book would show, secrets already taken out: a
// name, a place or a hint the book keeps back is not told here either.

EWRAM_DATA struct HasepQuest gHasepQuests[QUEST_COUNT] = {0};
EWRAM_DATA u8 gHasepQuestRows[HASEP_QUEST_ROWS] = {0};
EWRAM_DATA const u8 *gHasepQuestPlaces[HASEP_QUEST_PLACES] = {0};
EWRAM_DATA u8 gHasepQuestTexts[HASEP_QUEST_TEXTS][HASEP_QUEST_TEXT_SIZE] = {0};
// Set once every quest has been read since the game was started.
EWRAM_DATA u8 gHasepQuestsReady = FALSE;
// The challenge that gives every Pokémon the same base stats (0 = off): the app
// works out the stats of the ones in the PC itself.
EWRAM_DATA u16 gHasepEqualizedBaseStat = 0;

static EWRAM_DATA u8 sQuestsLeft = 0;
static EWRAM_DATA u8 sNextPiece = 0;
static EWRAM_DATA u16 sNextRow = 0;
static EWRAM_DATA u8 sNextPlace = 0;
static EWRAM_DATA u8 sNextText = 0;

// bufferText writes the game's own string buffers, and this runs while a
// dialogue may be about to print them.
static void CopyQuestText(const struct QuestInfo *info, u8 *dst)
{
    u8 var1[sizeof(gStringVar1)], var3[sizeof(gStringVar3)];
    u32 length;

    memcpy(var1, gStringVar1, sizeof(var1));
    memcpy(var3, gStringVar3, sizeof(var3));
    gStringVar1[0] = gStringVar3[0] = EOS;
    info->bufferText();

    memset(dst, EOS, HASEP_QUEST_TEXT_SIZE);
    length = min(StringLength(gStringVar1), HASEP_QUEST_TEXT_SIZE - 2);
    memcpy(dst, gStringVar1, length);
    dst += length + 1;
    length = min(StringLength(gStringVar3), HASEP_QUEST_TEXT_SIZE - 2 - length);
    memcpy(dst, gStringVar3, length);

    memcpy(gStringVar1, var1, sizeof(var1));
    memcpy(gStringVar3, var3, sizeof(var3));
}

static void CopySubquests(u32 quest, const struct QuestInfo *info, struct HasepQuest *copy)
{
    u32 count = info->numSubquests;
    bool32 listed = copy->state >= QUEST_STATE_ACTIVE;

    copy->firstRow = sNextRow;
    copy->firstPlace = HASEP_QUEST_NO_PLACES;
    if (count == 0 || sNextRow + count > HASEP_QUEST_ROWS)
        return;
    if (info->getSubquestMap != NULL)
    {
        if (sNextPlace + count > HASEP_QUEST_PLACES)
            return;
        copy->firstPlace = sNextPlace;
        sNextPlace += count;
    }
    sNextRow += count;
    if (listed)
        copy->flags |= HASEP_QUEST_LIST;

    for (u32 i = 0; i < count; i++)
    {
        const u8 *map = NULL, *desc;
        u32 row = 0;

        if (listed)
        {
            row = QuestLog_GetSubquestText(quest, i, &map, &desc);
            // QuestLog_GetSubquestName's rule, without asking again whether it is done.
            if (row == SUBQUEST_SHOWN_DONE || (row == SUBQUEST_SHOWN_HINT && !info->hideSubquestNames))
                row |= HASEP_QUEST_ROW_NAMED;
        }
        gHasepQuestRows[copy->firstRow + i] = row;
        if (copy->firstPlace != HASEP_QUEST_NO_PLACES)
            gHasepQuestPlaces[copy->firstPlace + i] = map;
    }
}

static void CopyQuest(u32 quest)
{
    const struct QuestInfo *info = QuestLog_GetInfo(quest);
    struct HasepQuest *copy = &gHasepQuests[quest];
    struct QuestProgress progress;

    QuestLog_GetProgress(quest, &progress);
    copy->state = progress.state;
    copy->step = progress.step;
    copy->storyRank = QuestLog_GetStoryRank(quest);
    copy->flags = 0;
    if (QuestLog_IsListed(quest))
        copy->flags |= HASEP_QUEST_LISTED;
    if (QuestLog_IsFavorite(quest))
        copy->flags |= HASEP_QUEST_FAVORITE;
    if (progress.state != QUEST_STATE_LOCKED && QuestLog_IsNew(quest, progress.state))
        copy->flags |= HASEP_QUEST_NEW;
    QuestLog_GetText(quest, &progress, &copy->map, &copy->desc);
    CopySubquests(quest, info, copy);

    copy->text = HASEP_QUEST_NO_TEXT;
    if (info->bufferText != NULL && sNextText < HASEP_QUEST_TEXTS)
    {
        copy->text = sNextText++;
        if (progress.state != QUEST_STATE_LOCKED)
            CopyQuestText(info, gHasepQuestTexts[copy->text]);
        else
            memset(gHasepQuestTexts[copy->text], EOS, HASEP_QUEST_TEXT_SIZE);
    }
}

// Whenever a quest, or a challenge, may have changed: where the marks over the
// NPCs are read again (SideQuestMarks_SetDirty).
void HasepQuests_SetDirty(void)
{
    sQuestsLeft = QUEST_COUNT;
    sNextPiece = sNextRow = sNextPlace = sNextText = 0;
    gHasepEqualizedBaseStat = GetBaseStatEqualizerValue();
}

// OverworldBasic, every frame in the field: one quest at a time, because all of
// them together count the Pokedex, the bag and the boxes and would skip frames.
// A few would by themselves: those first take as many frames as they need.
void HasepQuests_Update(void)
{
    u32 quest = QUEST_COUNT - sQuestsLeft;

    if (sQuestsLeft == 0)
        return;
    if (QuestLog_PreparePiece(quest, sNextPiece))
    {
        // The census keeps its own place, and can take more pieces than fit here.
        if (sNextPiece < 0xFF)
            sNextPiece++;
        return;
    }
    sNextPiece = 0;
    QuestLog_UsePrepared(TRUE);
    CopyQuest(quest);
    QuestLog_UsePrepared(FALSE);
    if (--sQuestsLeft == 0)
        gHasepQuestsReady = TRUE;
}
