#include "global.h"
#include "hasep_symbols.h"
#include "battle_setup.h"
#include "event_data.h"
#include "menu.h"
#include "quest_book.h"
#include "quest_log.h"
#include "script.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "window.h"

// Quest book state (docs/plans/quest-log.md, phase 1). Most quests read the
// state the game already keeps - badges, Pokedex, legendaries, Red's Path,
// the TcloneR vars - so they work on old saves and cost no save space beyond
// their favourite and seen bits. Only quests the game has no state for keep
// one of their own, in gSaveBlock3Ptr->questLog. That one is full: the quests
// past QUEST_SAVE_BASE_QUESTS and the slots past QUEST_SAVE_BASE_OWN_SLOTS are in
// gSaveBlock2Ptr->pokedex.questLogMore, and only the helpers below know it.

// While the companion app's copy of a quest is made (QuestLog_PreparePiece).
static EWRAM_DATA bool8 sUsePrepared = FALSE;

#include "data/quests.h"

STATIC_ASSERT(QUEST_COUNT <= QUEST_SAVE_MAX_QUESTS, QuestLogQuestsFitSave);
STATIC_ASSERT(QUEST_OWN_SLOT_COUNT <= QUEST_SAVE_MAX_OWN_SLOTS + QUEST_SAVE_VAR_OWN_SLOTS, QuestLogOwnSlotsFitSave);
STATIC_ASSERT(QUEST_OWN_SUBQUEST_COUNT <= QUEST_SAVE_MAX_SUBQUESTS, QuestLogSubquestsFitSave);
// An own slot is a nibble.
STATIC_ASSERT(QUEST_STATE_COUNT <= 16, QuestLogStateFitsNibble);

static bool32 GetBit(const u8 *bits, u32 bit)
{
    return (bits[bit / 8] >> (bit % 8)) & 1;
}

static void SetBit(u8 *bits, u32 bit, bool32 set)
{
    if (set)
        bits[bit / 8] |= 1 << (bit % 8);
    else
        bits[bit / 8] &= ~(1 << (bit % 8));
}

// A per-quest bit: field is favorite, seen or seenHigh, in both structs.
#define GET_QUEST_BIT(field, quest)                                                      \
    ((quest) < QUEST_SAVE_BASE_QUESTS                                                    \
     ? GetBit(gSaveBlock3Ptr->questLog.field, quest)                                     \
     : GetBit(gSaveBlock2Ptr->pokedex.questLogMore.field, (quest) - QUEST_SAVE_BASE_QUESTS))

#define SET_QUEST_BIT(field, quest, set)                                                 \
do                                                                                       \
{                                                                                        \
    if ((quest) < QUEST_SAVE_BASE_QUESTS)                                                \
        SetBit(gSaveBlock3Ptr->questLog.field, quest, set);                              \
    else                                                                                 \
        SetBit(gSaveBlock2Ptr->pokedex.questLogMore.field, (quest) - QUEST_SAVE_BASE_QUESTS, set); \
} while (0)

// Seen levels: see QuestLog_IsNew.
enum
{
    SEEN_NEVER,
    SEEN_ACTIVE,    // unlocked or active
    SEEN_REWARD,
    SEEN_COMPLETED,
};

static void SetSeenLevel(u32 quest, u32 level);

static const struct QuestInfo *GetQuest(u32 quest)
{
    if (quest >= QUEST_COUNT)
        return NULL;
    return &sQuests[quest];
}

// The byte that holds an own slot's nibble.
static u8 *GetOwnStateByte(u32 slot)
{
    if (slot < QUEST_SAVE_BASE_OWN_SLOTS)
        return &gSaveBlock3Ptr->questLog.ownStates[slot / 2];
    if (slot >= QUEST_SAVE_MAX_OWN_SLOTS)
        return (u8 *)GetVarPointer(VAR_SQ_OWN_STATES) + (slot - QUEST_SAVE_MAX_OWN_SLOTS) / 2;
    return &gSaveBlock2Ptr->pokedex.questLogMore.ownStates[(slot - QUEST_SAVE_BASE_OWN_SLOTS) / 2];
}

static u32 GetOwnState(u32 slot)
{
    u32 state;

    if (slot >= QUEST_OWN_SLOT_COUNT)
        return QUEST_STATE_LOCKED;
    state = (*GetOwnStateByte(slot) >> ((slot % 2) * 4)) & 0xF;
    return state < QUEST_STATE_COUNT ? state : QUEST_STATE_LOCKED;
}

static void SetOwnState(u32 slot, u32 state)
{
    u8 *byte = GetOwnStateByte(slot);
    u32 shift = (slot % 2) * 4;

    *byte = (*byte & ~(0xF << shift)) | (state << shift);
}

// The own subquest bit of a quest's subquest, or QUEST_OWN_SUBQUEST_COUNT if
// it has none.
static u32 GetOwnSubquestBit(const struct QuestInfo *info, u32 subquest)
{
    u32 bit;

    if (info->subquestSource != QUEST_SOURCE_OWN || subquest >= info->numSubquests)
        return QUEST_OWN_SUBQUEST_COUNT;
    bit = info->subquestBitStart + subquest;
    return bit < QUEST_OWN_SUBQUEST_COUNT ? bit : QUEST_OWN_SUBQUEST_COUNT;
}

// Some quests cannot be read within a frame: whoever reads them while the
// player walks calls this once a frame, piece 0, 1..., until it is FALSE, then
// reads the quest between the two QuestLog_UsePrepared.
bool32 QuestLog_PreparePiece(u32 quest, u32 piece)
{
    if (quest == QUEST_FOREST)
        return SearchSpikyEaredPichu(piece);
    return SideQuests_PreparePiece(quest, piece);
}

void QuestLog_UsePrepared(bool32 use)
{
    sUsePrepared = use;
    SideQuests_UsePrepared(use);
}

void QuestLog_GetProgress(u32 quest, struct QuestProgress *progress)
{
    const struct QuestInfo *info = GetQuest(quest);
    u32 value;

    progress->state = QUEST_STATE_LOCKED;
    progress->step = 0;
    if (info == NULL)
        return;

    switch (info->source)
    {
    case QUEST_SOURCE_VAR:
        value = VarGet(info->var);
        if (value == 0)
            progress->state = QUEST_STATE_LOCKED;
        else if (value >= info->doneValue)
            progress->state = QUEST_STATE_COMPLETED;
        else
            progress->state = QUEST_STATE_ACTIVE;
        progress->step = min(value, 0xFF);
        break;
    case QUEST_SOURCE_FUNC:
        if (info->getProgress != NULL)
            info->getProgress(progress);
        break;
    case QUEST_SOURCE_OWN:
        progress->state = GetOwnState(info->ownSlot);
        // The step of an active one, for those that have more than one.
        if (progress->state == QUEST_STATE_ACTIVE && info->getProgress != NULL)
            info->getProgress(progress);
        // Their last step is the one to show while the prize is waiting.
        if (progress->state == QUEST_STATE_REWARD && info->numSteps != 0)
            progress->step = info->numSteps - 1;
        break;
    }

    // The texts are indexed by the step, and a var can hold anything: PSF
    // read desc[VarGet(...)] unchecked, past the end of its array.
    if (progress->state >= QUEST_STATE_COUNT)
        progress->state = QUEST_STATE_LOCKED;
    if (info->numSteps == 0)
        progress->step = 0;
    else if (progress->step >= info->numSteps)
        progress->step = info->numSteps - 1;
}

u32 QuestLog_GetState(u32 quest)
{
    struct QuestProgress progress;

    QuestLog_GetProgress(quest, &progress);
    return progress.state;
}

u32 QuestLog_GetStep(u32 quest)
{
    struct QuestProgress progress;

    QuestLog_GetProgress(quest, &progress);
    return progress.step;
}

// Only own quests have a state to set: the others follow the game's state.
// Any change shows the quest as new again, even one inside the same seen level.
bool32 QuestLog_SetState(u32 quest, u32 state)
{
    const struct QuestInfo *info = GetQuest(quest);

    if (info == NULL || info->source != QUEST_SOURCE_OWN
     || info->ownSlot >= QUEST_OWN_SLOT_COUNT || state >= QUEST_STATE_COUNT)
        return FALSE;
    if (GetOwnState(info->ownSlot) != state)
    {
        SetOwnState(info->ownSlot, state);
        SetSeenLevel(quest, SEEN_NEVER);
    }
    return TRUE;
}

u32 QuestLog_GetSubquestCount(u32 quest)
{
    const struct QuestInfo *info = GetQuest(quest);

    return info != NULL ? info->numSubquests : 0;
}

bool32 QuestLog_IsSubquestDone(u32 quest, u32 subquest)
{
    const struct QuestInfo *info = GetQuest(quest);
    u32 bit;

    if (info == NULL || subquest >= info->numSubquests)
        return FALSE;
    if (info->subquestSource == QUEST_SOURCE_FUNC)
        return info->isSubquestDone != NULL && info->isSubquestDone(subquest);
    bit = GetOwnSubquestBit(info, subquest);
    if (bit >= QUEST_OWN_SUBQUEST_COUNT)
        return FALSE;
    return GetBit(gSaveBlock3Ptr->questLog.subquests, bit);
}

bool32 QuestLog_SetSubquestDone(u32 quest, u32 subquest)
{
    const struct QuestInfo *info = GetQuest(quest);
    u32 bit;

    if (info == NULL)
        return FALSE;
    bit = GetOwnSubquestBit(info, subquest);
    if (bit >= QUEST_OWN_SUBQUEST_COUNT)
        return FALSE;
    SetBit(gSaveBlock3Ptr->questLog.subquests, bit, TRUE);
    return TRUE;
}

// The x of the x/y counter.
u32 QuestLog_CountSubquestsDone(u32 quest)
{
    u32 i, count = 0;

    for (i = 0; i < QuestLog_GetSubquestCount(quest); i++)
    {
        if (QuestLog_IsSubquestDone(quest, i))
            count++;
    }
    return count;
}

u32 QuestLog_GetStoryRank(u32 quest)
{
    u32 i;

    for (i = 0; i < NELEMS(sQuestStoryOrder); i++)
    {
        if (sQuestStoryOrder[i] == quest)
            return i;
    }
    return NELEMS(sQuestStoryOrder);
}

// A quest left out of the story order is never listed nor counted by the book
// (the badge quests The Journey replaced: story-quests.md, D6).
bool32 QuestLog_IsListed(u32 quest)
{
    return QuestLog_GetStoryRank(quest) < NELEMS(sQuestStoryOrder);
}

bool32 QuestLog_IsFavorite(u32 quest)
{
    if (quest >= QUEST_COUNT)
        return FALSE;
    return GET_QUEST_BIT(favorite, quest);
}

void QuestLog_SetFavorite(u32 quest, bool32 favorite)
{
    if (quest < QUEST_COUNT)
        SET_QUEST_BIT(favorite, quest, favorite);
}

// NEW is a seen level against the level of the quest's state: a quest is new
// when it has reached a level the player has not looked at yet. Stored as
// "seen", so that zero - a new game, or an old save after the migration -
// shows every quest the player can see as new. Two bits per quest: seen holds
// bit 0, seenHigh (SAVE_VERSION 13) bit 1.
static u32 GetSeenLevel(u32 quest)
{
    return GET_QUEST_BIT(seen, quest)
         | (GET_QUEST_BIT(seenHigh, quest) << 1);
}

static void SetSeenLevel(u32 quest, u32 level)
{
    SET_QUEST_BIT(seen, quest, level & 1);
    SET_QUEST_BIT(seenHigh, quest, level >> 1);
}

static u32 GetStateLevel(u32 state)
{
    switch (state)
    {
    case QUEST_STATE_LOCKED:
        return SEEN_NEVER;
    case QUEST_STATE_REWARD:
        return SEEN_REWARD;
    case QUEST_STATE_COMPLETED:
        return SEEN_COMPLETED;
    default:
        return SEEN_ACTIVE;
    }
}

// Only a step up is new. A quest can step down - the TcloneR goes back from
// Reward to Active once the prize is collected - and that is not news;
// QuestLog_SyncSeen lowers the stored level so that the next Reward is.
// state is the quest's QuestLog_GetState, which the book already has: a
// function quest would run its progress function again for it.
bool32 QuestLog_IsNew(u32 quest, u32 state)
{
    if (quest >= QUEST_COUNT)
        return FALSE;
    return GetStateLevel(state) > GetSeenLevel(quest);
}

void QuestLog_MarkSeen(u32 quest)
{
    if (quest < QUEST_COUNT)
        SetSeenLevel(quest, GetStateLevel(QuestLog_GetState(quest)));
}

// Called when the book opens. A Reward collected and the next one due before
// the book is opened again stays at the same level, and shows no NEW.
void QuestLog_SyncSeen(void)
{
    u32 quest, level;

    for (quest = 0; quest < QUEST_COUNT; quest++)
    {
        level = GetStateLevel(QuestLog_GetState(quest));
        if (level < GetSeenLevel(quest))
            SetSeenLevel(quest, level);
    }
}

const u8 *QuestLog_GetName(u32 quest)
{
    const struct QuestInfo *info = GetQuest(quest);

    if (info == NULL || info->name == NULL)
        return gText_EmptyString2;
    return info->name;
}

bool32 QuestLog_IsSubquestHintShown(u32 quest, u32 subquest)
{
    const struct QuestInfo *info = GetQuest(quest);

    if (info == NULL || info->subquestInfo == NULL || subquest >= info->numSubquests
     || info->subquestInfo[subquest].hint == NULL)
        return FALSE;
    for (u32 i = 0; info->oneHintAtATime && i < subquest; i++)
    {
        if (!QuestLog_IsSubquestDone(quest, i))
            return FALSE;
    }
    return TRUE;
}

const u8 *QuestLog_GetSubquestName(u32 quest, u32 subquest)
{
    const struct QuestInfo *info = GetQuest(quest);

    if (info == NULL || info->subquestInfo == NULL || subquest >= info->numSubquests)
        return NULL;
    if (QuestLog_IsSubquestDone(quest, subquest)
     || (QuestLog_IsSubquestHintShown(quest, subquest) && !info->hideSubquestNames))
        return info->subquestInfo[subquest].name;
    return NULL;
}

const u8 *QuestLog_GetStartPlace(u32 quest)
{
    const struct QuestInfo *info = GetQuest(quest);

    if (info == NULL || info->startPlace == NULL || QuestLog_GetState(quest) != QUEST_STATE_LOCKED
     || GetStoryTier() < info->startTier)
        return NULL;
    return info->startPlace;
}

const struct QuestInfo *QuestLog_GetInfo(u32 quest)
{
    return GetQuest(quest);
}

// The place and the text the book shows for a quest, and the step they come
// from (its picture), NULL for none. The rule of the screen and of the copy
// the companion app reads (src/hasep_app.c): neither may say more of a
// quest than the other.
const struct QuestStep *QuestLog_GetText(u32 quest, const struct QuestProgress *progress, const u8 **map, const u8 **desc)
{
    const struct QuestInfo *info = GetQuest(quest);
    const struct QuestStep *step = NULL;

    *map = *desc = NULL;
    if (info == NULL)
        return NULL;
    if (progress->state == QUEST_STATE_LOCKED)
    {
        // Far enough in the story, where it starts, and nothing else.
        *map = QuestLog_GetStartPlace(quest);
        return NULL;
    }
    // A quest with no texts yet is shown, just empty.
    if (progress->state == QUEST_STATE_COMPLETED && info->done != NULL)
        step = info->done;
    else if (info->steps != NULL && progress->step < info->numSteps)
        step = &info->steps[progress->step];
    *map = step != NULL ? step->map : NULL;
    if (*map == NULL && step != info->done && info->steps != NULL)
        *map = info->steps[0].map;

    *desc = step != NULL ? step->desc : NULL;
    // The step's own text if it has one: where to collect may not be a
    // place ("any TcloneR scientist").
    if (progress->state == QUEST_STATE_REWARD && *desc == NULL)
        *desc = gText_QuestBookReturnForReward;
    else if (progress->state != QUEST_STATE_COMPLETED && step == NULL)
        *desc = gText_QuestBookNothingYet;
    return step;
}

// The same for a line of its list: SUBQUEST_SHOWN_*.
u32 QuestLog_GetSubquestText(u32 quest, u32 subquest, const u8 **map, const u8 **desc)
{
    const struct QuestInfo *info = GetQuest(quest);
    const struct QuestSubquestInfo *sub;

    *map = *desc = NULL;
    if (info == NULL || info->subquestInfo == NULL || subquest >= info->numSubquests)
        return SUBQUEST_SHOWN_NOTHING;
    sub = &info->subquestInfo[subquest];

    if (QuestLog_IsSubquestDone(quest, subquest))
    {
        *map = info->getSubquestMap != NULL ? info->getSubquestMap(subquest) : sub->map;
        *desc = sub->desc;
        return SUBQUEST_SHOWN_DONE;
    }
    if (!QuestLog_IsSubquestHintShown(quest, subquest))
        return SUBQUEST_SHOWN_NOTHING;
    // Not done, but the place is the clue (Rocket infiltrators).
    *map = info->getSubquestMap != NULL ? info->getSubquestMap(subquest) : sub->map;
    if (info->getSubquestMap == NULL || *map == NULL)
        *desc = sub->hint;
    return SUBQUEST_SHOWN_HINT;
}

// questlog action, quest, arg (asm/macros/event.inc). Quest and arg may be vars.
bool8 ScrCmd_questlog(struct ScriptContext *ctx)
{
    u32 action = ScriptReadByte(ctx);
    u32 quest = VarGet(ScriptReadHalfword(ctx));
    u32 arg = VarGet(ScriptReadHalfword(ctx));

    switch (action)
    {
    case QUEST_LOG_SET_STATE:
    case QUEST_LOG_SET_SUBQUEST:
        Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);
        break;
    case QUEST_LOG_OPEN:
        // Fades the screen and switches to the book, like fadescreen.
        Script_RequestEffects(SCREFF_V1 | SCREFF_HARDWARE);
        break;
    default:
        Script_RequestEffects(SCREFF_V1);
        break;
    }

    switch (action)
    {
    case QUEST_LOG_GET_STATE:
        gSpecialVar_Result = QuestLog_GetState(quest);
        break;
    case QUEST_LOG_SET_STATE:
        gSpecialVar_Result = QuestLog_SetState(quest, arg);
        break;
    case QUEST_LOG_GET_STEP:
        gSpecialVar_Result = QuestLog_GetStep(quest);
        break;
    case QUEST_LOG_GET_SUBQUEST:
        gSpecialVar_Result = QuestLog_IsSubquestDone(quest, arg);
        break;
    case QUEST_LOG_SET_SUBQUEST:
        gSpecialVar_Result = QuestLog_SetSubquestDone(quest, arg);
        break;
    case QUEST_LOG_BUFFER_NAME:
        StringCopy(gStringVar1, QuestLog_GetName(quest));
        break;
    case QUEST_LOG_OPEN:
        QuestBook_OpenFromScript();
        break;
    }
    return FALSE;
}

// "A quest was added" banner: a framed note at the top of the screen, over the
// map, while the field's message box stays free below it. The quest's name is
// in gStringVar1 (questlog QUEST_LOG_BUFFER_NAME); Common_EventScript_QuestAdded
// plays the fanfare and waits for A or B. Field window tiles and palettes, as the
// money box: the dark theme recolours them already (dark_ui.md).
static const u8 sText_QuestAdded[] = _("“{STR_VAR_1}” was added\nto the Quest Book!");
static EWRAM_DATA u8 sQuestAddedWindowId = 0;

void QuestLog_ShowAddedBanner(struct ScriptContext *ctx)
{
    struct WindowTemplate template;

    Script_RequestEffects(SCREFF_V1 | SCREFF_HARDWARE);
    SetWindowTemplateFields(&template, 0, 2, 1, 26, 4, 15, 8);
    sQuestAddedWindowId = AddWindow(&template);
    if (sQuestAddedWindowId == WINDOW_NONE)
        return;
    // A quest given by phone: the call leaves its own colors in the two palettes.
    LoadMessageBoxAndBorderGfx();
    StringExpandPlaceholders(gStringVar4, sText_QuestAdded);
    FillWindowPixelBuffer(sQuestAddedWindowId, PIXEL_FILL(1));
    PutWindowTilemap(sQuestAddedWindowId);
    DrawStdWindowFrame(sQuestAddedWindowId, FALSE);
    AddTextPrinterParameterized(sQuestAddedWindowId, FONT_NORMAL, gStringVar4, 0, 1, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(sQuestAddedWindowId, COPYWIN_FULL);
}

void QuestLog_HideAddedBanner(struct ScriptContext *ctx)
{
    Script_RequestEffects(SCREFF_V1 | SCREFF_HARDWARE);
    if (sQuestAddedWindowId == WINDOW_NONE)
        return;
    ClearStdWindowAndFrameToTransparent(sQuestAddedWindowId, FALSE);
    CopyWindowToVram(sQuestAddedWindowId, COPYWIN_FULL);
    RemoveWindow(sQuestAddedWindowId);
    sQuestAddedWindowId = WINDOW_NONE;
}

// The companion app's MISSIONS: the names and the subquests' texts, by offset
// (include/hasep_symbols.h). What of them may be shown is in src/hasep_app.c.
HASEP_EXPORT(sQuests);
STATIC_ASSERT(sizeof(struct QuestInfo) == 0x34, HasepLayoutQuestInfo);
STATIC_ASSERT(offsetof(struct QuestInfo, name) == 0x00, HasepLayoutQuestInfoName);
STATIC_ASSERT(offsetof(struct QuestInfo, numSubquests) == 0x11, HasepLayoutQuestInfoNumSubquests);
STATIC_ASSERT(offsetof(struct QuestInfo, subquestInfo) == 0x20, HasepLayoutQuestInfoSubquests);
STATIC_ASSERT(offsetof(struct QuestInfo, getSubquestMap) == 0x24, HasepLayoutQuestInfoSubquestMap);
STATIC_ASSERT(sizeof(struct QuestSubquestInfo) == 0x18, HasepLayoutQuestSubquestInfo);
STATIC_ASSERT(offsetof(struct QuestSubquestInfo, name) == 0x00, HasepLayoutQuestSubquestName);
STATIC_ASSERT(offsetof(struct QuestSubquestInfo, desc) == 0x04, HasepLayoutQuestSubquestDesc);
STATIC_ASSERT(offsetof(struct QuestSubquestInfo, map) == 0x08, HasepLayoutQuestSubquestMap);
STATIC_ASSERT(offsetof(struct QuestSubquestInfo, hint) == 0x14, HasepLayoutQuestSubquestHint);
