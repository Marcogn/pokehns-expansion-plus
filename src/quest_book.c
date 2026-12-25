#include "global.h"
#include "bg.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "gpu_regs.h"
#include "item_icon.h"
#include "list_menu.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "option_menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon_icon.h"
#include "quest_book.h"
#include "quest_log.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "ui_kit.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// The quest book screen (docs/plans/quest-log.md, phase 2). Ported from
// PokemonSanFran's complex_quests branch (src/quests.c, itself the Unbound
// quest menu by ghoulslash and others). What changed:
//  - state comes from quest_log.c (a var, a function or the book's own bits)
//    instead of five bits per quest in SaveBlock2;
//  - every row string is bounded: PSF appended to 32-byte buffers unchecked;
//  - one allocation for the rows, made once: PSF reallocated the list items
//    on every filter change and never freed the old ones;
//  - the list is rebuilt in place, with no blend fade between lists;
//  - the list stops at its ends, as PSF's did not (it made every list in the
//    game wrap around);
//  - drawn with the kit (ui_kit.h, plan docs/plans/ui-restyle.md, phase 4),
//    with its own cursor instead of list_menu.c.

#define ROW_NAME_LEN        48
#define SPRITE_X            26
#define SPRITE_Y            123
#define ITEM_ICON_TAG       102

#define PAL_KIT             0   // its entry 0 is the page, so it has to be the backdrop
#define PAL_ROWS            1

// Tiles, from the character block the three BGs share. 0 stays empty.
#define TILE_PAGE           1   // to 12
#define TILE_HEADER         32  // to 91
#define TILE_ROWS           92  // to 391
#define TILE_BOTTOM         392 // to 631

// In the rows' window (it starts at y 16 of the screen).
#define ROW_Y               2
#define ROW_STEP            16
#define ROW_HEIGHT          14
#define ROW_LEFT            6
#define ROW_RIGHT           234
#define SCROLLBAR_X         236

// In the bottom window (it starts at y 96).
#define BAR_Y               3
#define BAR_BOTTOM          51
#define TAB_RIGHT           52
#define BALL_Y              27
#define BALL_RADIUS         21
#define PLACE_Y             3
#define DESC_Y              17
#define DESC_LINE_STEP      14
#define HINTS_Y             52

enum
{
    BG_ROWS,
    BG_BARS,  // header, footer, hints
    BG_PAGE = 3,
};

enum
{
    FILTER_ALL,
    FILTER_UNLOCKED, // PSF's "inactive": known, nothing done yet
    FILTER_ACTIVE,
    FILTER_REWARD,
    FILTER_COMPLETED,
    FILTER_COUNT,
};

enum
{
    WIN_HEADER,
    WIN_ROWS,
    WIN_BOTTOM,
};

struct QuestBook
{
    MainCallback savedCallback;
    u8 *tilemap;            // of the page
    u8 *rowNames;
    u8 *rowNew;             // whether each row still shows "New"
    u8 *order;              // the quests the list shows, in order
    u8 maxRows;             // capacity of rowNames, rowNew and order
    u8 numRows;             // rows in the list, "Close" included
    u8 filter;              // FILTER_*
    bool8 alpha;
    bool8 inSubquests;
    u8 parentQuest;
    u8 spriteSlot;
    u8 spriteId[2];
    u8 spriteType[2];
    u16 spriteGfx[2];
    struct UiKitList list;
    struct UiKitList parentList; // where the main list was left on entering a quest
    u8 states[QUEST_COUNT]; // QUEST_STATE_*, see ReadQuestStates
};

static EWRAM_DATA struct QuestBook *sBook = NULL;

static void QuestBook_Setup(void);
static void CB2_QuestBook(void);
static void VBlankCB_QuestBook(void);
static void Task_QuestBookWaitFadeIn(u8 taskId);
static void Task_QuestBookMain(u8 taskId);
static void Task_QuestBookClose(u8 taskId);
static void Task_OpenQuestBookFromScript(u8 taskId);
static void RebuildList(bool32 restoreCursor);
static void RebuildListOn(bool32 restoreCursor, s32 focusId);
static void ShowDetails(s32 id);

static const u8 sText_AllHeader[] = _("All Quests");
static const u8 sText_UnlockedHeader[] = _("Not Started");
static const u8 sText_ActiveHeader[] = _("Active Quests");
static const u8 sText_RewardHeader[] = _("Reward Waiting");
static const u8 sText_CompletedHeader[] = _("Completed Quests");
static const u8 sText_AlphaSuffix[] = _(" A-Z");
static const u8 sText_Count[] = _("{STR_VAR_1}/{STR_VAR_2}");
static const u8 sText_Locked[] = _("??????");
static const u8 sText_Close[] = _("Close");
static const u8 sText_Back[] = _("Back");
static const u8 sText_DotSpace[] = _(". ");
const u8 gText_QuestBookNew[] = _("New");
const u8 gText_QuestBookActive[] = _("Active");
const u8 gText_QuestBookReward[] = _("Reward");
const u8 gText_QuestBookDone[] = _("Done");
const u8 gText_QuestBookSubquestButton[] = _(" {A_BUTTON}");
const u8 gText_QuestBookNothingYet[] = _("Nothing to do yet.");
const u8 gText_QuestBookReturnForReward[] = _("Your reward is waiting.\nGo to {STR_VAR_2}!");
const u8 gText_QuestBookHints[] = _("{A_BUTTON}Steps {R_BUTTON}Type {START_BUTTON}A-Z {SELECT_BUTTON}Favorite {B_BUTTON}Back");
const u8 gText_QuestBookHintsSubquests[] = _("{B_BUTTON}Back");

static const struct BgTemplate sBgTemplates[] =
{
    { .bg = BG_ROWS, .charBaseIndex = 1, .mapBaseIndex = 29, .priority = 2 },
    { .bg = BG_BARS, .charBaseIndex = 1, .mapBaseIndex = 30, .priority = 1 },
    { .bg = BG_PAGE, .charBaseIndex = 1, .mapBaseIndex = 31, .priority = 3 },
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_HEADER] =
    {
        .bg = BG_BARS,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 2,
        .paletteNum = PAL_KIT,
        .baseBlock = TILE_HEADER
    },
    [WIN_ROWS] =
    {
        .bg = BG_ROWS,
        .tilemapLeft = 0,
        .tilemapTop = 2,
        .width = 30,
        .height = 10,
        .paletteNum = PAL_ROWS,
        .baseBlock = TILE_ROWS
    },
    [WIN_BOTTOM] =
    {
        .bg = BG_BARS,
        .tilemapLeft = 0,
        .tilemapTop = 12,
        .width = 30,
        .height = 8,
        .paletteNum = PAL_KIT,
        .baseBlock = TILE_BOTTOM
    },
    DUMMY_WIN_TEMPLATE
};

static const u8 *const sFilterHeaders[FILTER_COUNT] =
{
    [FILTER_ALL] = sText_AllHeader,
    [FILTER_UNLOCKED] = sText_UnlockedHeader,
    [FILTER_ACTIVE] = sText_ActiveHeader,
    [FILTER_REWARD] = sText_RewardHeader,
    [FILTER_COMPLETED] = sText_CompletedHeader,
};

// The quest state each filter keeps; FILTER_ALL keeps all of them.
static const u8 sFilterStates[FILTER_COUNT] =
{
    [FILTER_UNLOCKED] = QUEST_STATE_UNLOCKED,
    [FILTER_ACTIVE] = QUEST_STATE_ACTIVE,
    [FILTER_REWARD] = QUEST_STATE_REWARD,
    [FILTER_COMPLETED] = QUEST_STATE_COMPLETED,
};

void QuestBook_GetRowPalette(u16 *palette)
{
    bool32 dark = IsDarkUiEnabled();

    UiKit_GetPalette(palette);
    palette[QUEST_COLOR_GREEN] = dark ? RGB(15, 28, 16) : RGB(3, 15, 6);
    palette[QUEST_COLOR_GREEN_BAND] = RGB(24, 31, 22);
}

// ---- Entry points ----

void QuestBook_Init(MainCallback callback)
{
    sBook = Alloc(sizeof(*sBook));
    if (sBook == NULL)
    {
        SetMainCallback2(callback);
        return;
    }
    memset(sBook, 0, sizeof(*sBook));
    sBook->savedCallback = callback;
    sBook->spriteId[0] = sBook->spriteId[1] = SPRITE_NONE;
    SetMainCallback2(QuestBook_Setup);
}

void Task_OpenQuestBookFromStartMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        CleanupOverworldWindowsAndTilemaps();
        QuestBook_Init(CB2_ReturnToFieldWithOpenMenu);
        DestroyTask(taskId);
    }
}

// questlog QUEST_LOG_OPEN. The script has to follow it with waitstate: the
// field resumes it through CB2_ReturnToFieldContinueScriptPlayMapMusic.
void QuestBook_OpenFromScript(void)
{
    LockPlayerFieldControls();
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_OpenQuestBookFromScript, 10);
}

static void Task_OpenQuestBookFromScript(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        CleanupOverworldWindowsAndTilemaps();
        QuestBook_Init(CB2_ReturnToFieldContinueScriptPlayMapMusic);
        DestroyTask(taskId);
    }
}

// ---- Setup ----

static void FreeBook(void)
{
    if (sBook == NULL)
        return;
    FreeAllWindowBuffers();
    UnsetBgTilemapBuffer(BG_PAGE);
    Free(sBook->tilemap);
    Free(sBook->rowNames);
    Free(sBook->rowNew);
    Free(sBook->order);
    Free(sBook);
    sBook = NULL;
}

static u32 GetMaxRows(void)
{
    u32 i, rows = QUEST_COUNT;

    for (i = 0; i < QUEST_COUNT; i++)
    {
        if (QuestLog_GetSubquestCount(i) > rows)
            rows = QuestLog_GetSubquestCount(i);
    }
    return rows;
}

static bool32 AllocRows(void)
{
    u32 rows = GetMaxRows();

    // One more for "Close". Never zero-sized, so a book with no quests
    // (QUEST_COUNT 0) still allocates.
    sBook->maxRows = rows + 1;
    sBook->rowNames = Alloc(ROW_NAME_LEN * sBook->maxRows);
    sBook->rowNew = Alloc(sBook->maxRows);
    sBook->order = Alloc(sBook->maxRows);
    return sBook->rowNames != NULL && sBook->rowNew != NULL && sBook->order != NULL;
}

static void BailOut(void)
{
    // Out of memory: back to where the player came from, as if nothing happened.
    MainCallback callback = sBook->savedCallback;

    FreeBook();
    SetMainCallback2(callback);
}

static void QuestBook_Setup(void)
{
    u32 i;
    u16 rowPalette[UI_KIT_COLOR_COUNT];

    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ClearScheduledBgCopiesToVram();
        ScanlineEffect_Stop();
        // The empty cells of the bars' BG draw tile 0 of the field's graphics.
        DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        FreeAllSpritePalettes();
        ResetPaletteFade();
        ResetSpriteData();
        ResetTasks();
        ResetAllBgsCoordinates();
        ResetBgsAndClearDma3BusyFlags(0);
        sBook->tilemap = Alloc(BG_SCREEN_SIZE);
        if (sBook->tilemap == NULL || !AllocRows())
        {
            BailOut();
            return;
        }
        memset(sBook->tilemap, 0, BG_SCREEN_SIZE);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        SetBgTilemapBuffer(BG_PAGE, sBook->tilemap);
        gMain.state++;
        break;
    case 1:
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        UiKit_LoadPalette(PAL_KIT);
        QuestBook_GetRowPalette(rowPalette);
        LoadPalette(rowPalette, BG_PLTT_ID(PAL_ROWS), sizeof(rowPalette));
        UiKit_LoadPage(BG_PAGE, TILE_PAGE, PAL_KIT);
        for (i = WIN_HEADER; i <= WIN_BOTTOM; i++)
        {
            FillWindowPixelBuffer(i, PIXEL_FILL(UI_KIT_PAGE));
            PutWindowTilemap(i);
        }
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        ShowBg(BG_ROWS);
        ShowBg(BG_BARS);
        ShowBg(BG_PAGE);
        ScheduleBgCopyTilemapToVram(BG_ROWS);
        ScheduleBgCopyTilemapToVram(BG_BARS);
        gMain.state++;
        break;
    case 2:
        CreateTask(Task_QuestBookWaitFadeIn, 0);
        QuestLog_SyncSeen();
        RebuildList(FALSE);
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_QuestBook);
        SetMainCallback2(CB2_QuestBook);
        gMain.state = 0;
        break;
    }
}

static void CB2_QuestBook(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlankCB_QuestBook(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void Task_QuestBookWaitFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_QuestBookMain;
}

// ---- The list ----

// Every quest's state, read once per list rebuild: a function quest runs its
// progress function on each read, and the sort, the rows, the header and the
// state tags all ask.
static void ReadQuestStates(void)
{
    u32 quest;

    for (quest = 0; quest < QUEST_COUNT; quest++)
        sBook->states[quest] = QuestLog_GetState(quest);
}

static bool32 HasSubquestList(u32 quest)
{
    return QuestLog_GetSubquestCount(quest) != 0 && sBook->states[quest] >= QUEST_STATE_ACTIVE;
}

// Favourites first; then A-Z (quests still locked last, so the order does not
// give their names away) or in story order.
static bool32 QuestComesBefore(u32 a, u32 b)
{
    bool32 favA = QuestLog_IsFavorite(a);
    bool32 favB = QuestLog_IsFavorite(b);

    if (favA != favB)
        return favA;
    if (sBook->alpha)
    {
        bool32 lockedA = sBook->states[a] == QUEST_STATE_LOCKED;
        bool32 lockedB = sBook->states[b] == QUEST_STATE_LOCKED;

        if (lockedA != lockedB)
            return lockedB;
        if (!lockedA)
        {
            s32 compare = StringCompare(QuestLog_GetName(a), QuestLog_GetName(b));

            if (compare != 0)
                return compare < 0;
        }
    }
    return QuestLog_GetStoryRank(a) < QuestLog_GetStoryRank(b);
}

static u32 CollectQuests(void)
{
    u32 quest, i, count = 0;

    for (quest = 0; quest < QUEST_COUNT; quest++)
    {
        if (!QuestLog_IsListed(quest))
            continue;
        if (sBook->filter == FILTER_ALL || sBook->states[quest] == sFilterStates[sBook->filter])
            sBook->order[count++] = quest;
    }
    // Insertion sort: QUEST_COUNT is small.
    for (quest = 1; quest < count; quest++)
    {
        u8 value = sBook->order[quest];

        for (i = quest; i > 0 && QuestComesBefore(value, sBook->order[i - 1]); i--)
            sBook->order[i] = sBook->order[i - 1];
        sBook->order[i] = value;
    }
    return count;
}

static void AppendBounded(u8 *dst, const u8 *src)
{
    u32 length = StringLength(dst);

    if (length < ROW_NAME_LEN - 1)
        StringAppendN(dst, src, ROW_NAME_LEN - 1 - length);
}

static u8 *GetRowName(u32 row)
{
    return &sBook->rowNames[row * ROW_NAME_LEN];
}

static void BuildQuestRowName(u8 *dst, u32 quest)
{
    dst[0] = EOS;
    if (sBook->states[quest] == QUEST_STATE_LOCKED)
    {
        AppendBounded(dst, sText_Locked);
        return;
    }
    AppendBounded(dst, QuestLog_GetName(quest));
    if (HasSubquestList(quest))
        AppendBounded(dst, gText_QuestBookSubquestButton);
}

static void BuildSubquestRowName(u8 *dst, u32 quest, u32 subquest)
{
    const u8 *name = QuestLog_GetSubquestName(quest, subquest);

    ConvertIntToDecimalStringN(dst, subquest + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
    AppendBounded(dst, sText_DotSpace);
    AppendBounded(dst, name != NULL ? name : sText_Locked);
}

static void BuildItems(void)
{
    u32 i, count;

    if (sBook->inSubquests)
    {
        count = QuestLog_GetSubquestCount(sBook->parentQuest);
        for (i = 0; i < count; i++)
        {
            BuildSubquestRowName(GetRowName(i), sBook->parentQuest, i);
            sBook->rowNew[i] = FALSE;
        }
    }
    else
    {
        count = CollectQuests();
        for (i = 0; i < count; i++)
        {
            u32 quest = sBook->order[i];

            BuildQuestRowName(GetRowName(i), quest);
            // Read once here: the cursor marks the quest seen, the row keeps
            // its "New" until the list is built again.
            sBook->rowNew[i] = sBook->states[quest] != QUEST_STATE_LOCKED && QuestLog_IsNew(quest, sBook->states[quest]);
        }
    }
    StringCopy(GetRowName(count), sBook->inSubquests ? sText_Back : sText_Close);
    sBook->rowNew[count] = FALSE;
    sBook->numRows = count + 1;
}

// The quest or subquest of a row, LIST_CANCEL for the last one.
static s32 GetRowId(u32 row)
{
    if (row == sBook->numRows - 1)
        return LIST_CANCEL;
    return sBook->inSubquests ? (s32)row : sBook->order[row];
}

static s32 GetSelectedId(void)
{
    return GetRowId(UiKitList_GetSelected(&sBook->list));
}

// ---- Drawing ----

static void PrintHeader(void)
{
    u32 total, shown, i;
    const u8 *context;

    if (sBook->inSubquests)
    {
        total = QuestLog_GetSubquestCount(sBook->parentQuest);
        shown = QuestLog_CountSubquestsDone(sBook->parentQuest);
        context = QuestLog_GetName(sBook->parentQuest);
    }
    else
    {
        total = 0;
        shown = 0;
        for (i = 0; i < QUEST_COUNT; i++)
        {
            u32 state = sBook->states[i];

            if (!QuestLog_IsListed(i))
                continue;
            total++;
            if (sBook->filter == FILTER_ALL ? state != QUEST_STATE_LOCKED : state == sFilterStates[sBook->filter])
                shown++;
        }
        context = sFilterHeaders[sBook->filter];
    }

    StringCopy(gStringVar3, context);
    if (!sBook->inSubquests && sBook->alpha)
        StringAppend(gStringVar3, sText_AlphaSuffix);
    ConvertIntToDecimalStringN(gStringVar1, shown, STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, total, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(gStringVar4, sText_Count);
    UiKit_DrawHeader(WIN_HEADER, gStringVar3, 0, 1, gStringVar4);
    CopyWindowToVram(WIN_HEADER, COPYWIN_GFX);
}

// The right-hand tag of a row: the state of a quest, what a done subquest was.
static const u8 *GetRowTag(s32 id, u32 *color)
{
    if (id == LIST_CANCEL)
        return NULL;
    if (sBook->inSubquests)
    {
        const struct QuestInfo *info = QuestLog_GetInfo(sBook->parentQuest);

        *color = QUEST_COLOR_GREEN;
        if (QuestLog_IsSubquestDone(sBook->parentQuest, id) && info->subquestInfo != NULL)
            return info->subquestInfo[id].type;
        return NULL;
    }
    switch (sBook->states[id])
    {
    case QUEST_STATE_COMPLETED:
        *color = QUEST_COLOR_GREEN;
        return gText_QuestBookDone;
    case QUEST_STATE_REWARD:
        *color = UI_KIT_ACCENT;
        return gText_QuestBookReward;
    case QUEST_STATE_ACTIVE:
        *color = UI_KIT_TEXT;
        return gText_QuestBookActive;
    }
    return NULL;
}

static void DrawRow(u32 slot)
{
    bool32 selected = slot == sBook->list.row;
    u32 row = sBook->list.scroll + slot;
    s32 y = ROW_Y + slot * ROW_STEP;
    s32 x = QUEST_TAG_RIGHT, id;
    u32 color, shadow, tagColor = UI_KIT_TEXT;
    const u8 *tag;

    UiKit_FillRect(WIN_ROWS, 0, y, ROW_RIGHT, y + ROW_HEIGHT - 1, UI_KIT_PAGE);
    if (slot >= sBook->list.shown)
        return;
    id = GetRowId(row);

    if (selected)
        UiKit_DrawBand(WIN_ROWS, ROW_LEFT, y, ROW_RIGHT, y + ROW_HEIGHT - 1);
    else if (slot % 2 == 0) // of the place, not of the item: the page stays still while the list scrolls
        UiKit_FillLean(WIN_ROWS, ROW_LEFT, y, ROW_RIGHT, y + ROW_HEIGHT - 1, UI_KIT_LINE, UI_KIT_LEAN_BOTH);

    shadow = selected ? UI_KIT_BAND_LOW : UI_KIT_SHADOW;
    color = selected ? UI_KIT_WHITE : UI_KIT_TEXT;
    if (!sBook->inSubquests && id != LIST_CANCEL)
    {
        if (sBook->states[id] == QUEST_STATE_LOCKED)
            color = selected ? UI_KIT_BAND_DIM : UI_KIT_DIM;
        else if (QuestLog_IsFavorite(id))
            color = selected ? QUEST_COLOR_GREEN_BAND : QUEST_COLOR_GREEN;
    }
    UiKit_Print(WIN_ROWS, QUEST_FONT, QUEST_NAME_X, y - 1, color, shadow, GetRowName(row));

    tag = GetRowTag(id, &tagColor);
    if (tag != NULL)
    {
        x -= GetStringWidth(QUEST_FONT, tag, 0);
        UiKit_Print(WIN_ROWS, QUEST_FONT, x, y - 1, selected ? UI_KIT_WHITE : tagColor, shadow, tag);
        x -= QUEST_TAG_GAP;
    }
    if (sBook->rowNew[row])
    {
        x -= GetStringWidth(QUEST_FONT, gText_QuestBookNew, 0);
        UiKit_Print(WIN_ROWS, QUEST_FONT, x, y - 1, selected ? UI_KIT_WHITE : UI_KIT_ACCENT, shadow, gText_QuestBookNew);
    }
}

static void DrawScrollbar(void)
{
    s32 height = QUEST_ROWS_SHOWN * ROW_STEP - 2;
    s32 thumb, top;

    UiKit_FillRect(WIN_ROWS, SCROLLBAR_X, ROW_Y, SCROLLBAR_X + 2, ROW_Y + height - 1, UI_KIT_PAGE);
    if (sBook->list.count <= sBook->list.shown)
        return;
    thumb = max(height * sBook->list.shown / sBook->list.count, 4);
    top = ROW_Y + (height - thumb) * sBook->list.scroll / (sBook->list.count - sBook->list.shown);
    UiKit_FillRect(WIN_ROWS, SCROLLBAR_X, ROW_Y, SCROLLBAR_X + 2, ROW_Y + height - 1, UI_KIT_SHADOW);
    UiKit_FillRect(WIN_ROWS, SCROLLBAR_X, top, SCROLLBAR_X + 2, top + thumb - 1, UI_KIT_BAND_LIT);
}

static void DrawRows(void)
{
    u32 i;

    for (i = 0; i < QUEST_ROWS_SHOWN; i++)
        DrawRow(i);
    DrawScrollbar();
    CopyWindowToVram(WIN_ROWS, COPYWIN_GFX);
}

// One step of the list under a still cursor, as in settings_screen.c: the
// pixels move and only the rows that change are drawn.
static void ScrollRows(bool32 down)
{
    const u32 step = sWindowTemplates[WIN_ROWS].width * TILE_SIZE_4BPP * ROW_STEP / 8;
    const u32 size = sWindowTemplates[WIN_ROWS].width * TILE_SIZE_4BPP * sWindowTemplates[WIN_ROWS].height - step;
    u8 *pixels = gWindows[WIN_ROWS].tileData;
    u32 row = sBook->list.row, before = down ? row - 1 : row + 1, incoming = down ? QUEST_ROWS_SHOWN - 1 : 0;
    u32 i;

    if (down)
        memmove(pixels, pixels + step, size);
    else
        memmove(pixels + step, pixels, size);
    for (i = 0; i < QUEST_ROWS_SHOWN; i++)
    {
        s32 y = ROW_Y + i * ROW_STEP;

        if (i == row || i == before || i == incoming)
            DrawRow(i);
        else
            UiKit_SetStripe(WIN_ROWS, ROW_LEFT, y, ROW_RIGHT, y + ROW_HEIGHT - 1, i % 2 == 0);
    }
    DrawScrollbar();
    CopyWindowToVram(WIN_ROWS, COPYWIN_GFX);
}

static void RebuildList(bool32 restoreCursor)
{
    RebuildListOn(restoreCursor, LIST_NOTHING_CHOSEN);
}

// With a focus id, the cursor lands on that row (after Select the quest has
// moved, favourites go first), scrolling as little as possible.
static void RebuildListOn(bool32 restoreCursor, s32 focusId)
{
    u32 i, shown;
    struct UiKitList *list = &sBook->list;

    ReadQuestStates();
    BuildItems();
    shown = min(sBook->numRows, QUEST_ROWS_SHOWN);

    if (restoreCursor)
        *list = sBook->parentList;
    else
        list->scroll = list->row = 0;
    list->count = sBook->numRows;
    list->shown = shown;
    for (i = 0; focusId != LIST_NOTHING_CHOSEN && i < sBook->numRows; i++)
    {
        if (GetRowId(i) == focusId)
        {
            list->scroll = i < shown ? 0 : i - (shown - 1);
            list->row = i - list->scroll;
            break;
        }
    }
    // The cursor of a list that has shrunk, or of a different one, has to
    // land on a row that exists.
    if (list->scroll + shown > sBook->numRows)
        list->scroll = sBook->numRows - shown;
    if (list->row >= shown)
        list->row = shown - 1;

    PrintHeader();
    DrawRows();
    ShowDetails(GetSelectedId());
}

// ---- The picture and the text under the list ----

static void DestroyPicture(u32 slot)
{
    u8 spriteId = sBook->spriteId[slot];

    if (spriteId == SPRITE_NONE)
        return;
    switch (sBook->spriteType[slot])
    {
    case QUEST_SPRITE_OBJECT:
        // Frees the sheet and palette the sprite loaded: with OW_GFX_COMPRESS
        // they stay in VRAM otherwise, one more for every quest browsed.
        DestroySpriteAndFreeResources(&gSprites[spriteId]);
        break;
    case QUEST_SPRITE_ITEM:
        DestroySprite(&gSprites[spriteId]);
        FreeSpriteTilesByTag(ITEM_ICON_TAG + slot);
        FreeSpritePaletteByTag(ITEM_ICON_TAG + slot);
        break;
    case QUEST_SPRITE_MON:
        FreeAndDestroyMonIconSprite(&gSprites[spriteId]);
        break;
    }
    sBook->spriteId[slot] = SPRITE_NONE;
}

// Built in the other slot and the old one dropped after, so that the item
// icon's tile and palette tags never collide.
static void ShowPicture(u32 sprite, u32 type)
{
    u32 slot = sBook->spriteSlot ^ 1;
    u8 spriteId = SPRITE_NONE;

    // The same picture as the one shown stays: destroying it after creating
    // the "new" one would free the sheet and palette they share.
    if (sBook->spriteId[sBook->spriteSlot] != SPRITE_NONE
     && sBook->spriteType[sBook->spriteSlot] == type
     && sBook->spriteGfx[sBook->spriteSlot] == sprite)
        return;
    if (sBook->spriteId[sBook->spriteSlot] == SPRITE_NONE && type == QUEST_SPRITE_NONE)
        return;
    DestroyPicture(slot);
    // Two object pictures can share a palette (Pryce and Falkner do):
    // destroying the old one after creating the new one would free the
    // palette out from under it and draw it magenta. Objects go one at a time.
    if (type == QUEST_SPRITE_OBJECT && sBook->spriteType[sBook->spriteSlot] == QUEST_SPRITE_OBJECT)
    {
        DestroyPicture(sBook->spriteSlot);
        slot = sBook->spriteSlot;
    }
    switch (type)
    {
    case QUEST_SPRITE_OBJECT:
        spriteId = CreateObjectGraphicsSprite(sprite, SpriteCallbackDummy, SPRITE_X, SPRITE_Y, 0);
        break;
    case QUEST_SPRITE_ITEM:
        spriteId = AddItemIconSprite(ITEM_ICON_TAG + slot, ITEM_ICON_TAG + slot, sprite);
        if (spriteId != MAX_SPRITES)
        {
            // The icon is 24x24 in the corner of its 32x32 sprite.
            gSprites[spriteId].x = SPRITE_X + 4;
            gSprites[spriteId].y = SPRITE_Y + 4;
        }
        break;
    case QUEST_SPRITE_MON:
        LoadMonIconPalettes();
        spriteId = CreateMonIcon(sprite, SpriteCallbackDummy, SPRITE_X, SPRITE_Y, 0, 0);
        break;
    }
    // A picture that could not be made is just not shown: the text is the point.
    if (spriteId == MAX_SPRITES)
        spriteId = SPRITE_NONE;
    else if (spriteId != SPRITE_NONE)
        gSprites[spriteId].oam.priority = 0;
    sBook->spriteId[slot] = spriteId;
    sBook->spriteType[slot] = type;
    sBook->spriteGfx[slot] = sprite;
    if (slot != sBook->spriteSlot)
        DestroyPicture(sBook->spriteSlot);
    sBook->spriteSlot = slot;
}

// The place where to go, two lines of what to do, the picture's ball and the
// buttons.
static void DrawFooter(const u8 *map, const u8 *desc, void (*bufferText)(void), bool32 withPicture)
{
    bool32 dark = IsDarkUiEnabled();
    u8 colors[3] = {TEXT_COLOR_TRANSPARENT, UI_KIT_WHITE, UI_KIT_GREY};
    u32 lineSpacing = DESC_LINE_STEP - GetFontAttribute(QUEST_FONT, FONTATTR_MAX_LETTER_HEIGHT);

    UiKit_FillRect(WIN_BOTTOM, 0, 0, DISPLAY_WIDTH - 1, BAR_Y - 1, UI_KIT_PAGE);
    UiKit_FillRect(WIN_BOTTOM, 0, BAR_Y, DISPLAY_WIDTH - 1, BAR_BOTTOM, UI_KIT_BASE);
    UiKit_FillLean(WIN_BOTTOM, 0, BAR_Y, TAB_RIGHT, BAR_BOTTOM, UI_KIT_TAB, UI_KIT_LEAN_RIGHT);
    if (withPicture)
        UiKit_DrawBall(WIN_BOTTOM, SPRITE_X, BALL_Y, BALL_RADIUS, TRUE, dark ? UI_KIT_BASE : UI_KIT_WHITE);
    if (bufferText != NULL)
        bufferText();
    if (map != NULL)
        UiKit_Print(WIN_BOTTOM, QUEST_FONT, QUEST_TEXT_X, PLACE_Y, UI_KIT_GLOW, UI_KIT_GREY, map);
    if (desc != NULL)
    {
        StringCopy(gStringVar2, map != NULL ? map : gText_EmptyString2);
        StringExpandPlaceholders(gStringVar4, desc);
        AddTextPrinterParameterized4(WIN_BOTTOM, QUEST_FONT, QUEST_TEXT_X, DESC_Y, 0, lineSpacing, colors, TEXT_SKIP_DRAW, gStringVar4);
    }
    UiKit_DrawHints(WIN_BOTTOM, HINTS_Y, sBook->inSubquests ? gText_QuestBookHintsSubquests : gText_QuestBookHints);
    CopyWindowToVram(WIN_BOTTOM, COPYWIN_GFX);
}

static void ShowFooter(const u8 *map, const u8 *desc, void (*bufferText)(void), u32 sprite, u32 type)
{
    DrawFooter(map, desc, bufferText, type != QUEST_SPRITE_NONE);
    ShowPicture(sprite, type);
}

static void ShowSubquestDetails(u32 subquest)
{
    const struct QuestInfo *info = QuestLog_GetInfo(sBook->parentQuest);
    const u8 *map = NULL;

    if (info->getSubquestMap != NULL)
        map = info->getSubquestMap(subquest);
    else if (info->subquestInfo != NULL)
        map = info->subquestInfo[subquest].map;

    if (QuestLog_IsSubquestDone(sBook->parentQuest, subquest) && info->subquestInfo != NULL)
    {
        const struct QuestSubquestInfo *sub = &info->subquestInfo[subquest];

        ShowFooter(map, sub->desc, info->bufferText, sub->sprite, sub->spriteType);
    }
    else if (info->subquestInfo != NULL && info->subquestInfo[subquest].hint != NULL)
    {
        // Not done, but the place is the clue (Rocket infiltrators): no picture,
        // it would show the disguise.
        const u8 *hint = info->subquestInfo[subquest].hint;

        if (info->getSubquestMap != NULL && map != NULL)
            hint = NULL;
        ShowFooter(map, hint, info->bufferText, 0, QUEST_SPRITE_NONE);
    }
    else
    {
        ShowFooter(NULL, NULL, NULL, 0, QUEST_SPRITE_NONE);
    }
}

static void ShowQuestDetails(u32 quest)
{
    const struct QuestInfo *info = QuestLog_GetInfo(quest);
    u32 state = sBook->states[quest];
    const struct QuestStep *step = NULL;
    const u8 *map, *desc;

    if (state == QUEST_STATE_LOCKED)
    {
        // Far enough in the story, where it starts, and nothing else.
        ShowFooter(QuestLog_GetStartPlace(quest), NULL, NULL, 0, QUEST_SPRITE_NONE);
        return;
    }
    // A quest with no texts yet is shown, just empty.
    if (state == QUEST_STATE_COMPLETED && info->done != NULL)
        step = info->done;
    else if (info->steps != NULL && info->numSteps != 0)
        step = &info->steps[QuestLog_GetStep(quest)];
    map = step != NULL ? step->map : NULL;
    if (map == NULL && step != info->done && info->steps != NULL)
        map = info->steps[0].map;

    switch (state)
    {
    case QUEST_STATE_COMPLETED:
        desc = step != NULL ? step->desc : NULL;
        break;
    case QUEST_STATE_REWARD:
        // The step's own text if it has one: where to collect may not be a
        // place ("any TcloneR scientist").
        desc = step != NULL && step->desc != NULL ? step->desc : gText_QuestBookReturnForReward;
        break;
    default:
        desc = step != NULL ? step->desc : gText_QuestBookNothingYet;
        break;
    }
    ShowFooter(map, desc, info->bufferText,
               step != NULL ? step->sprite : 0, step != NULL ? step->spriteType : QUEST_SPRITE_NONE);
}

static void ShowDetails(s32 id)
{
    if (id == LIST_CANCEL)
    {
        ShowFooter(NULL, NULL, NULL, 0, QUEST_SPRITE_NONE);
    }
    else if (sBook->inSubquests)
    {
        ShowSubquestDetails(id);
    }
    else
    {
        QuestLog_MarkSeen(id);
        ShowQuestDetails(id);
    }
}

// ---- Input ----

// Up and down a row, left and right a screen, as list_menu.c's lists did: no
// going round from one end to the other.
static void MoveCursor(bool32 down, u32 steps)
{
    struct UiKitList *list = &sBook->list;
    struct UiKitList before = *list;
    bool32 moved = FALSE;

    while (steps-- > 0 && UiKitList_Move(list, down, FALSE))
        moved = TRUE;
    if (!moved)
        return;

    PlaySE(SE_RG_BAG_CURSOR);
    if (list->scroll == before.scroll)
    {
        DrawRow(before.row);
        DrawRow(list->row);
        CopyWindowToVram(WIN_ROWS, COPYWIN_GFX);
    }
    else if (abs(list->scroll - before.scroll) == 1 && abs(list->row - before.row) == 0)
    {
        ScrollRows(list->scroll > before.scroll);
    }
    else
    {
        DrawRows();
    }
    ShowDetails(GetSelectedId());
}

static void CloseList(u8 taskId)
{
    PlaySE(SE_SELECT);
    if (sBook->inSubquests)
    {
        sBook->inSubquests = FALSE;
        RebuildList(TRUE);
    }
    else
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_QuestBookClose;
    }
}

static void Task_QuestBookMain(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(A_BUTTON))
    {
        s32 id = GetSelectedId();

        if (id == LIST_CANCEL)
        {
            CloseList(taskId);
        }
        else if (!sBook->inSubquests && HasSubquestList(id))
        {
            // A on a quest with a subquest list opens it.
            PlaySE(SE_SELECT);
            sBook->parentList = sBook->list;
            sBook->parentQuest = id;
            sBook->inSubquests = TRUE;
            RebuildList(FALSE);
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        CloseList(taskId);
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        MoveCursor(FALSE, 1);
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        MoveCursor(TRUE, 1);
    }
    else if (JOY_REPEAT(DPAD_LEFT))
    {
        MoveCursor(FALSE, sBook->list.shown);
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
    {
        MoveCursor(TRUE, sBook->list.shown);
    }
    else if (sBook->inSubquests)
    {
        return;
    }
    else if (JOY_NEW(R_BUTTON))
    {
        PlaySE(SE_SELECT);
        sBook->filter = (sBook->filter + 1) % FILTER_COUNT;
        RebuildList(FALSE);
    }
    else if (JOY_NEW(START_BUTTON))
    {
        PlaySE(SE_SELECT);
        sBook->alpha ^= TRUE;
        RebuildList(FALSE);
    }
    else if (JOY_NEW(SELECT_BUTTON))
    {
        s32 id = GetSelectedId();

        if (id != LIST_CANCEL)
        {
            PlaySE(SE_SELECT);
            QuestLog_SetFavorite(id, !QuestLog_IsFavorite(id));
            RebuildListOn(FALSE, id);
        }
    }
}

static void Task_QuestBookClose(u8 taskId)
{
    MainCallback callback;

    if (gPaletteFade.active)
        return;

    DestroyPicture(0);
    DestroyPicture(1);
    callback = sBook->savedCallback;
    FreeBook();
    SetMainCallback2(callback);
    DestroyTask(taskId);
}
