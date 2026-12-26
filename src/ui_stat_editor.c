#include "global.h"
#include "bg.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "option_menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "trainer_pokemon_sprites.h"
#include "ui_stat_editor.h"
#include "ui_kit.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// EV/IV editor (docs/plans/ev-editor.md, .claude/rules/ev_editor.md).
//
// Ported from Team Aqua's Hideout (TeamAquasHideout/pokeemerald, branch
// sandbox, src/ui_stat_editor.c, commit 969279d), with the 10-point steps of
// Pokemon Emerald Legacy Enhanced (Exclsior/Pokemon_Emerald_Legacy_Enhanced,
// commit e967f8b) rewritten on the game's caps. What differs from the source:
//
//  - No graphics of theirs: drawn with the UI kit (ui_kit.c) like the other
//    menus, so DEFAULT, COLOR and DARK UI come from its palette. The row
//    under the cursor is a band and the cell a light tab on it.
//  - IVs are edited and shown as the game uses them: a Hyper Trained stat
//    shows 31, and editing its IV turns the flag off (plan D7).
//  - Either column can be locked (VAR_0x8005 = STAT_EDITOR_LOCK_* bits): the
//    IVs for the PLAYER IVs challenge option (plan D6), the EVs for PLAYER
//    EVs = NO until Red is beaten, as battles and EV items. A locked column is
//    shown, dimmed, and the cursor cannot reach it.
//  - Lowering the max HP of a hurt Pokemon keeps the HP it had lost, as the
//    source does, but never faints it (the source floored the HP at 0).
//  - Eggs are skipped when cycling through the party.

enum
{
    WIN_HEADER,
    WIN_INFO,
    WIN_STATS,
    WIN_HINTS,
    WIN_COUNT,
};

// BG pal 15: the kit's palette. BG pal 14: the same with the two gender
// colors in entries the portrait draws nothing else with.
#define PAL_KIT             15
#define PAL_PORTRAIT        14
#define COLOR_FEMALE        UI_KIT_BAND_DIM
#define COLOR_MALE          UI_KIT_LINE

static const struct BgTemplate sStatEditorBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .priority = 1,
    },
};

static const struct WindowTemplate sStatEditorWindowTemplates[] =
{
    [WIN_HEADER] = { .bg = 0, .tilemapLeft = 0,  .tilemapTop = 0,  .width = 30, .height = 2,  .paletteNum = PAL_KIT,      .baseBlock = 1 },
    [WIN_INFO]   = { .bg = 0, .tilemapLeft = 0,  .tilemapTop = 2,  .width = 10, .height = 16, .paletteNum = PAL_PORTRAIT, .baseBlock = 61 },
    [WIN_STATS]  = { .bg = 0, .tilemapLeft = 10, .tilemapTop = 2,  .width = 20, .height = 16, .paletteNum = PAL_KIT,      .baseBlock = 221 },
    [WIN_HINTS]  = { .bg = 0, .tilemapLeft = 0,  .tilemapTop = 18, .width = 30, .height = 2,  .paletteNum = PAL_KIT,      .baseBlock = 541 },
    DUMMY_WIN_TEMPLATE,
};

// The ball behind the picture, in WIN_INFO (window origin 0,16 on screen).
#define BALL_X      40
#define BALL_Y      50
#define BALL_RADIUS 32
#define PIC_X       BALL_X
#define PIC_Y       (16 + BALL_Y)

// WIN_STATS columns and rows, in pixels inside the window (160x128).
#define ROW_H       16
#define LABEL_X     8
#define VALUE_RIGHT 86
#define EV_X        94
#define IV_X        126
#define CELL_W      28
#define CELL_LEAN   4
#define TOTAL_ROW   (NUM_STATS + 1)

#define COLUMN_EV   0
#define COLUMN_IV   1

// The editor's six rows in the summary's order; the values are the STAT_*
// indexes the MON_DATA_*_EV/IV/MAX_HP/HYPER_TRAINED ranges follow.
static const u8 sRowToStat[NUM_STATS] =
{
    STAT_HP, STAT_ATK, STAT_DEF, STAT_SPATK, STAT_SPDEF, STAT_SPEED,
};

static const u8 sText_TitleFull[]   = _("STAT EDITOR");
static const u8 sText_TitleEvOnly[] = _("EV EDITOR");
static const u8 sText_TitleIvOnly[] = _("IV EDITOR");
static const u8 sText_HintsSelect[] = _("{A_BUTTON}Edit  {L_BUTTON}{R_BUTTON}Party  {B_BUTTON}Exit");
static const u8 sText_HintsEdit[]   = _("{DPAD_LEFTRIGHT}1  {L_BUTTON}{R_BUTTON}10  {DPAD_UPDOWN}Max/0  {B_BUTTON}Done");
static const u8 sText_IvsLocked[]   = _("PLAYER IVs");
static const u8 sText_EvsLocked[]   = _("PLAYER EVs");
static const u8 sText_Stat[]        = _("Stat");
static const u8 sText_Value[]       = _("Value");
static const u8 sText_EV[]          = _("EV");
static const u8 sText_IV[]          = _("IV");
static const u8 sText_Total[]       = _("Total");
static const u8 sText_Level[]       = _("Lv. {STR_VAR_1}");

static const u8 *const sStatNames[NUM_STATS] =
{
    [STAT_HP]    = COMPOUND_STRING("HP"),
    [STAT_ATK]   = COMPOUND_STRING("Attack"),
    [STAT_DEF]   = COMPOUND_STRING("Defense"),
    [STAT_SPATK] = COMPOUND_STRING("Sp. Atk"),
    [STAT_SPDEF] = COMPOUND_STRING("Sp. Def"),
    [STAT_SPEED] = COMPOUND_STRING("Speed"),
};

struct StatEditor
{
    MainCallback savedCallback;
    u16 picSpriteId;
    u8 partyId;
    u8 row;
    u8 column;
    bool8 editing;
    bool8 ivLocked;
    bool8 evLocked;
    u8 loadState;
};

static EWRAM_DATA struct StatEditor *sStatEditor = NULL;

static void StatEditor_Init(MainCallback callback, u32 partyId, u32 locks);
static void CB2_StatEditorSetup(void);
static void CB2_StatEditor(void);
static void VBlankCB_StatEditor(void);
static void Task_StatEditorWaitFadeIn(u8 taskId);
static void Task_StatEditorSelect(u8 taskId);
static void Task_StatEditorEdit(u8 taskId);
static void Task_StatEditorExit(u8 taskId);
static void LoadStatEditorPalettes(void);
static void DrawStaticWindows(void);
static void PrintHints(void);
static void PrintMonInfo(void);
static void PrintStats(void);
static void DrawHeader(void);
static void CreateMonPic(void);

static struct Pokemon *GetEditedMon(void)
{
    return &gPlayerParty[sStatEditor->partyId];
}

static bool32 IsEditableSlot(u32 partyId)
{
    return partyId < gPlayerPartyCount
        && GetMonData(&gPlayerParty[partyId], MON_DATA_SPECIES) != SPECIES_NONE
        && !GetMonData(&gPlayerParty[partyId], MON_DATA_IS_EGG);
}

// ---------------------------------------------------------------------------
// Opening from a script

static void Task_OpenStatEditor(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        gFieldCallback = FieldCB_ContinueScriptHandleMusic;
        CleanupOverworldWindowsAndTilemaps();
        StatEditor_Init(CB2_ReturnToField, gSpecialVar_0x8004, gSpecialVar_0x8005);
        DestroyTask(taskId);
    }
}

void OpenStatEditor(void)
{
    LockPlayerFieldControls();
    CreateTask(Task_OpenStatEditor, 10);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

// ---------------------------------------------------------------------------
// Setup and teardown

static void StatEditor_Init(MainCallback callback, u32 partyId, u32 locks)
{
    u32 i;

    CalculatePlayerPartyCount();
    // The script hands over the chosen slot; an egg or an empty slot moves
    // to the first Pokemon that can be edited, and with none there is
    // nothing to open.
    for (i = 0; i < PARTY_SIZE && !IsEditableSlot(partyId); i++)
        partyId = (partyId + 1) % PARTY_SIZE;

    if (!IsEditableSlot(partyId)
     || (sStatEditor = AllocZeroed(sizeof(*sStatEditor))) == NULL)
    {
        SetMainCallback2(callback);
        return;
    }

    sStatEditor->savedCallback = callback;
    sStatEditor->partyId = partyId;
    sStatEditor->ivLocked = (locks & STAT_EDITOR_LOCK_IVS) != 0;
    sStatEditor->evLocked = (locks & STAT_EDITOR_LOCK_EVS) != 0;
    // Both locked: the script refuses before opening; if it did not, the
    // screen still only shows.
    sStatEditor->column = sStatEditor->evLocked && !sStatEditor->ivLocked ? COLUMN_IV : COLUMN_EV;
    sStatEditor->picSpriteId = SPRITE_NONE;
    gMain.state = 0;
    SetMainCallback2(CB2_StatEditorSetup);
}

static void CB2_StatEditorSetup(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ResetVramOamAndBgCntRegs();
        ClearScheduledBgCopiesToVram();
        DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        ResetPaletteFade();
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetTasks();
        ResetAllPicSprites();
        gMain.state++;
        break;
    case 2:
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sStatEditorBgTemplates, ARRAY_COUNT(sStatEditorBgTemplates));
        ResetAllBgsCoordinates();
        InitWindows(sStatEditorWindowTemplates);
        DeactivateAllTextPrinters();
        gMain.state++;
        break;
    case 3:
        // Palettes go in while the screen has no VBlank callback, so nothing
        // reaches the hardware before BlendPalettes below has blacked them
        // out (CLAUDE.md §6: LoadPalette also writes the faded buffer).
        LoadStatEditorPalettes();
        gMain.state++;
        break;
    case 4:
        DrawStaticWindows();
        DrawHeader();
        PrintHints();
        PrintMonInfo();
        PrintStats();
        CreateMonPic();
        gMain.state++;
        break;
    case 5:
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        CreateTask(Task_StatEditorWaitFadeIn, 0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        gMain.state++;
        break;
    default:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_StatEditor);
        SetMainCallback2(CB2_StatEditor);
        break;
    }
}

static void CB2_StatEditor(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    RunTextPrinters();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlankCB_StatEditor(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void LoadStatEditorPalettes(void)
{
    u16 palette[UI_KIT_COLOR_COUNT];
    bool32 dark = IsDarkUiEnabled();

    UiKit_GetPalette(palette);
    LoadPalette(palette, BG_PLTT_ID(PAL_KIT), sizeof(palette));
    // The page is the backdrop.
    LoadPalette(&palette[UI_KIT_PAGE], BG_PLTT_ID(0), PLTT_SIZEOF(1));
    palette[COLOR_FEMALE] = dark ? RGB(31, 15, 17) : RGB(27, 7, 10);
    palette[COLOR_MALE] = dark ? RGB(15, 20, 31) : RGB(6, 11, 27);
    LoadPalette(palette, BG_PLTT_ID(PAL_PORTRAIT), sizeof(palette));
}

static void DrawStaticWindows(void)
{
    u32 i;

    for (i = 0; i < WIN_COUNT; i++)
        PutWindowTilemap(i);
    ScheduleBgCopyTilemapToVram(0);
}

// The pips are the Pokemon L and R go through.
static void DrawHeader(void)
{
    const u8 *title = sText_TitleFull;
    const u8 *locked = NULL;
    u32 i, page = 0, count = 0;

    if (sStatEditor->ivLocked && !sStatEditor->evLocked)
        title = sText_TitleEvOnly;
    else if (sStatEditor->evLocked && !sStatEditor->ivLocked)
        title = sText_TitleIvOnly;
    if (sStatEditor->ivLocked)
        locked = sText_IvsLocked;
    else if (sStatEditor->evLocked)
        locked = sText_EvsLocked;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (!IsEditableSlot(i))
            continue;
        if (i == sStatEditor->partyId)
            page = count;
        count++;
    }

    FillWindowPixelBuffer(WIN_HEADER, PIXEL_FILL(UI_KIT_PAGE));
    UiKit_DrawHeader(WIN_HEADER, title, page, count, locked);
    CopyWindowToVram(WIN_HEADER, COPYWIN_GFX);
}

static void Task_StatEditorWaitFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_StatEditorSelect;
}

static void Task_StatEditorExit(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(sStatEditor->savedCallback);
        if (sStatEditor->picSpriteId != SPRITE_NONE)
            FreeAndDestroyMonPicSprite(sStatEditor->picSpriteId);
        FREE_AND_SET_NULL(sStatEditor);
        FreeAllWindowBuffers();
        DestroyTask(taskId);
    }
}

// ---------------------------------------------------------------------------
// Drawing

static void PrintHints(void)
{
    const u8 *hints = sStatEditor->editing ? sText_HintsEdit : sText_HintsSelect;

    FillWindowPixelBuffer(WIN_HINTS, PIXEL_FILL(UI_KIT_BASE));
    UiKit_DrawHints(WIN_HINTS, 2, hints);
    CopyWindowToVram(WIN_HINTS, COPYWIN_GFX);
}

static void CreateMonPic(void)
{
    struct Pokemon *mon = GetEditedMon();

    sStatEditor->picSpriteId = CreateMonPicSprite(GetMonData(mon, MON_DATA_SPECIES),
                                                  GetMonData(mon, MON_DATA_IS_SHINY),
                                                  GetMonData(mon, MON_DATA_PERSONALITY),
                                                  TRUE, PIC_X, PIC_Y, 0, TAG_NONE);
    if (sStatEditor->picSpriteId != SPRITE_NONE)
        gSprites[sStatEditor->picSpriteId].oam.priority = 0;
}

static void PrintMonInfo(void)
{
    struct Pokemon *mon = GetEditedMon();
    u8 gender = GetMonGender(mon);

    FillWindowPixelBuffer(WIN_INFO, PIXEL_FILL(UI_KIT_PAGE));

    UiKit_FillLean(WIN_INFO, 0, 0, 77, 15, UI_KIT_BASE, UI_KIT_LEAN_RIGHT);
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar3);
    UiKit_Print(WIN_INFO, FONT_NARROW, 4, 0, UI_KIT_WHITE, UI_KIT_GREY, gStringVar3);

    UiKit_DrawBall(WIN_INFO, BALL_X, BALL_Y, BALL_RADIUS, TRUE, UI_KIT_PAGE);

    ConvertIntToDecimalStringN(gStringVar1, GetMonData(mon, MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(gStringVar3, sText_Level);
    UiKit_Print(WIN_INFO, FONT_SMALL, 6, 84, UI_KIT_TEXT, UI_KIT_SHADOW, gStringVar3);
    if (gender == MON_MALE)
        UiKit_Print(WIN_INFO, FONT_SMALL, 62, 84, COLOR_MALE, UI_KIT_SHADOW, gText_MaleSymbol);
    else if (gender == MON_FEMALE)
        UiKit_Print(WIN_INFO, FONT_SMALL, 62, 84, COLOR_FEMALE, UI_KIT_SHADOW, gText_FemaleSymbol);

    // The nature the stats use: a mint changes the hidden nature (summary
    // screen, mintNature).
    UiKit_Print(WIN_INFO, FONT_SMALL_NARROW, 6, 99, UI_KIT_TEXT, UI_KIT_SHADOW,
                gNaturesInfo[GetMonData(mon, MON_DATA_HIDDEN_NATURE)].name);
    UiKit_Print(WIN_INFO, FONT_SMALL_NARROW, 6, 112, UI_KIT_TEXT, UI_KIT_SHADOW,
                gAbilitiesInfo[GetMonAbility(mon)].name);

    CopyWindowToVram(WIN_INFO, COPYWIN_GFX);
}

// The IV the game uses: a Hyper Trained stat counts as 31 (CalculateMonStats).
static u32 GetEffectiveIV(struct Pokemon *mon, u32 stat)
{
    if (GetMonData(mon, MON_DATA_HYPER_TRAINED_HP + stat))
        return MAX_PER_STAT_IVS;
    return GetMonData(mon, MON_DATA_HP_IV + stat);
}

static void PrintNumber(u32 value, u32 right, u32 y, u32 color, u32 shadow)
{
    ConvertIntToDecimalStringN(gStringVar1, value, STR_CONV_MODE_LEFT_ALIGN, 4);
    UiKit_Print(WIN_STATS, FONT_NARROW, right - GetStringWidth(FONT_NARROW, gStringVar1, 0), y, color, shadow, gStringVar1);
}

static void PrintRight(const u8 *text, u32 right, u32 y, u32 color, u32 shadow)
{
    UiKit_Print(WIN_STATS, FONT_NARROW, right - GetStringWidth(FONT_NARROW, text, 0), y, color, shadow, text);
}

static void PrintStats(void)
{
    struct Pokemon *mon = GetEditedMon();
    u32 i, statTotal = 0, evTotal = 0, ivTotal = 0;

    FillWindowPixelBuffer(WIN_STATS, PIXEL_FILL(UI_KIT_PAGE));

    UiKit_Print(WIN_STATS, FONT_NARROW, LABEL_X, 0, UI_KIT_ACCENT, UI_KIT_SHADOW, sText_Stat);
    PrintRight(sText_Value, VALUE_RIGHT, 0, UI_KIT_ACCENT, UI_KIT_SHADOW);
    PrintRight(sText_EV, EV_X + CELL_W - 4, 0, sStatEditor->evLocked ? UI_KIT_DIM : UI_KIT_ACCENT, UI_KIT_SHADOW);
    PrintRight(sText_IV, IV_X + CELL_W - 4, 0, sStatEditor->ivLocked ? UI_KIT_DIM : UI_KIT_ACCENT, UI_KIT_SHADOW);

    for (i = 0; i < NUM_STATS; i++)
    {
        u32 stat = sRowToStat[i];
        u32 y = ROW_H * (i + 1);
        u32 value = GetMonData(mon, MON_DATA_MAX_HP + stat);
        u32 ev = GetMonData(mon, MON_DATA_HP_EV + stat);
        u32 iv = GetEffectiveIV(mon, stat);
        bool32 selected = sStatEditor->row == i;
        u32 text = selected ? UI_KIT_WHITE : UI_KIT_TEXT;
        u32 shadow = selected ? UI_KIT_GREY : UI_KIT_SHADOW;
        u32 dim = selected ? UI_KIT_BAND_DIM : UI_KIT_DIM;
        u32 colors[2], shadows[2] = {shadow, shadow};

        colors[COLUMN_EV] = sStatEditor->evLocked ? dim : text;
        colors[COLUMN_IV] = sStatEditor->ivLocked ? dim
                          : GetMonData(mon, MON_DATA_HYPER_TRAINED_HP + stat) ? (selected ? UI_KIT_GLOW : UI_KIT_ACCENT)
                          : text;

        if (selected)
        {
            u32 x = (sStatEditor->column == COLUMN_EV) ? EV_X : IV_X;

            UiKit_DrawBand(WIN_STATS, 4, y, 158, y + ROW_H - 2);
            // The cell under the cursor: light to move it, dark to change it.
            // Shifted right: the cell leans 7 px by its bottom row, and the
            // number stays where it was.
            UiKit_FillLean(WIN_STATS, x + CELL_LEAN, y, x + CELL_LEAN + CELL_W - 1, y + ROW_H - 2,
                           sStatEditor->editing ? UI_KIT_BASE : UI_KIT_TAB_LIGHT, UI_KIT_LEAN_BOTH);
            colors[sStatEditor->column] = sStatEditor->editing ? UI_KIT_GLOW : UI_KIT_TEXT;
            shadows[sStatEditor->column] = sStatEditor->editing ? UI_KIT_GREY : UI_KIT_SHADOW;
        }

        statTotal += value;
        evTotal += ev;
        ivTotal += iv;

        UiKit_Print(WIN_STATS, FONT_NARROW, LABEL_X, y, text, shadow, sStatNames[stat]);
        PrintNumber(value, VALUE_RIGHT, y, text, shadow);
        PrintNumber(ev, EV_X + CELL_W - 4, y, colors[COLUMN_EV], shadows[COLUMN_EV]);
        PrintNumber(iv, IV_X + CELL_W - 4, y, colors[COLUMN_IV], shadows[COLUMN_IV]);
    }

    UiKit_FillRect(WIN_STATS, 4, ROW_H * TOTAL_ROW, 156, ROW_H * TOTAL_ROW, UI_KIT_BAND_LIT);
    UiKit_Print(WIN_STATS, FONT_NARROW, LABEL_X, ROW_H * TOTAL_ROW + 1, UI_KIT_TEXT, UI_KIT_SHADOW, sText_Total);
    PrintNumber(statTotal, VALUE_RIGHT, ROW_H * TOTAL_ROW + 1, UI_KIT_TEXT, UI_KIT_SHADOW);
    PrintNumber(evTotal, EV_X + CELL_W - 4, ROW_H * TOTAL_ROW + 1, sStatEditor->evLocked ? UI_KIT_DIM : UI_KIT_TEXT, UI_KIT_SHADOW);
    PrintNumber(ivTotal, IV_X + CELL_W - 4, ROW_H * TOTAL_ROW + 1, sStatEditor->ivLocked ? UI_KIT_DIM : UI_KIT_TEXT, UI_KIT_SHADOW);

    CopyWindowToVram(WIN_STATS, COPYWIN_GFX);
}

// ---------------------------------------------------------------------------
// Editing

enum
{
    STEP_DOWN_1,
    STEP_UP_1,
    STEP_DOWN_10,
    STEP_UP_10,
    STEP_MIN,
    STEP_MAX,
};

static u32 GetEvTotal(struct Pokemon *mon)
{
    u32 i, total = 0;

    for (i = 0; i < NUM_STATS; i++)
        total += GetMonData(mon, MON_DATA_HP_EV + i);
    return total;
}

// The highest value the cell under the cursor may take: 31 for an IV; for
// an EV 252 (MAX_PER_STAT_EVS), and never past 510 in all
// (MAX_TOTAL_EVS) counting the other five.
static u32 GetCellMax(struct Pokemon *mon, u32 stat)
{
    u32 others;

    if (sStatEditor->column == COLUMN_IV)
        return MAX_PER_STAT_IVS;

    others = GetEvTotal(mon) - GetMonData(mon, MON_DATA_HP_EV + stat);
    if (others >= MAX_TOTAL_EVS)
        return 0;
    return min(MAX_PER_STAT_EVS, MAX_TOTAL_EVS - others);
}

// Writes the new value and recomputes the stats. Like the source, the HP a
// hurt Pokemon had lost stays lost when its max HP changes; unlike it, a
// Pokemon that was standing keeps at least 1 HP.
static void SetCellValue(struct Pokemon *mon, u32 stat, u32 value)
{
    s32 hp = GetMonData(mon, MON_DATA_HP);
    s32 lost = (s32)GetMonData(mon, MON_DATA_MAX_HP) - hp;

    if (sStatEditor->column == COLUMN_EV)
    {
        SetMonData(mon, MON_DATA_HP_EV + stat, &value);
    }
    else
    {
        // Plan D7: the IV shown is the one the game uses, so a Hyper Trained
        // stat loses its flag as soon as its IV is set by hand.
        bool32 trained = FALSE;

        SetMonData(mon, MON_DATA_HP_IV + stat, &value);
        SetMonData(mon, MON_DATA_HYPER_TRAINED_HP + stat, &trained);
    }
    CalculateMonStats(mon);

    if (stat == STAT_HP && hp != 0)
    {
        hp = (s32)GetMonData(mon, MON_DATA_MAX_HP) - lost;
        if (hp < 1)
            hp = 1;
        SetMonData(mon, MON_DATA_HP, &hp);
    }
}

static void StepCell(u32 step)
{
    struct Pokemon *mon = GetEditedMon();
    u32 stat = sRowToStat[sStatEditor->row];
    s32 max = GetCellMax(mon, stat);
    s32 old, value;

    if (sStatEditor->column == COLUMN_EV)
        old = GetMonData(mon, MON_DATA_HP_EV + stat);
    else
        old = GetEffectiveIV(mon, stat);

    switch (step)
    {
    case STEP_DOWN_1:  value = old - 1;  break;
    case STEP_UP_1:    value = old + 1;  break;
    case STEP_DOWN_10: value = old - 10; break;
    case STEP_UP_10:   value = old + 10; break;
    case STEP_MIN:     value = 0;        break;
    default:           value = max;      break;
    }
    if (value < 0)
        value = 0;
    if (value > max)
        value = max;

    if (value == old)
    {
        PlaySE(SE_FAILURE);
        return;
    }
    PlaySE(SE_SELECT);
    SetCellValue(mon, stat, value);
    PrintStats();
}

static void ChangeMon(s32 delta)
{
    u32 i, partyId = sStatEditor->partyId;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        partyId = (partyId + PARTY_SIZE + delta) % PARTY_SIZE;
        if (IsEditableSlot(partyId))
            break;
    }
    if (partyId == sStatEditor->partyId)
        return;

    PlaySE(SE_SELECT);
    sStatEditor->partyId = partyId;
    if (sStatEditor->picSpriteId != SPRITE_NONE)
        FreeAndDestroyMonPicSprite(sStatEditor->picSpriteId);
    CreateMonPic();
    DrawHeader();
    PrintMonInfo();
    PrintStats();
}

// L and R are read before A in both tasks: with BUTTON MODE L=A, ReadKeys
// (main.c) adds A to newKeys whenever L is pressed, and A first would turn
// every L into "edit" or "done".
static void Task_StatEditorSelect(u8 taskId)
{
    if (JOY_NEW(L_BUTTON))
    {
        ChangeMon(-1);
    }
    else if (JOY_NEW(R_BUTTON))
    {
        ChangeMon(1);
    }
    else if (JOY_NEW(A_BUTTON) && !(sStatEditor->ivLocked && sStatEditor->evLocked))
    {
        PlaySE(SE_SELECT);
        sStatEditor->editing = TRUE;
        PrintHints();
        PrintStats();
        gTasks[taskId].func = Task_StatEditorEdit;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_PC_OFF);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_StatEditorExit;
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        sStatEditor->row = (sStatEditor->row == 0) ? NUM_STATS - 1 : sStatEditor->row - 1;
        PlaySE(SE_SELECT);
        PrintStats();
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        sStatEditor->row = (sStatEditor->row == NUM_STATS - 1) ? 0 : sStatEditor->row + 1;
        PlaySE(SE_SELECT);
        PrintStats();
    }
    else if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT) && !sStatEditor->ivLocked && !sStatEditor->evLocked)
    {
        sStatEditor->column ^= 1;
        PlaySE(SE_SELECT);
        PrintStats();
    }
}

static void Task_StatEditorEdit(u8 taskId)
{
    if (JOY_REPEAT(L_BUTTON))
    {
        StepCell(STEP_DOWN_10);
    }
    else if (JOY_REPEAT(R_BUTTON))
    {
        StepCell(STEP_UP_10);
    }
    else if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        PlaySE(SE_SELECT);
        sStatEditor->editing = FALSE;
        PrintHints();
        PrintStats();
        gTasks[taskId].func = Task_StatEditorSelect;
    }
    else if (JOY_REPEAT(DPAD_LEFT))
    {
        StepCell(STEP_DOWN_1);
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
    {
        StepCell(STEP_UP_1);
    }
    else if (JOY_NEW(DPAD_UP))
    {
        StepCell(STEP_MAX);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        StepCell(STEP_MIN);
    }
}
