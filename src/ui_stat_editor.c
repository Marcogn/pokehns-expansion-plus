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
#include "text_window.h"
#include "trainer_pokemon_sprites.h"
#include "ui_stat_editor.h"
#include "ui_theme.h"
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
//  - No graphics of theirs: the panels are the player's window frame and the
//    cursor is a highlighted cell, so the light, dark and COLOR themes come
//    from the same text_window.c loaders every other screen uses.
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

// BG pal 15: std_menu.pal and the text entries of the theme (1-9), plus the
// entries this screen adds (10-15, unused by std_menu.pal). BG pal 14: the
// player's window frame.
#define PAL_TEXT            15
#define PAL_FRAME           14
#define COLOR_FILL          1   // TEXT_COLOR_WHITE: window fill
#define COLOR_TEXT          2   // TEXT_COLOR_DARK_GRAY
#define COLOR_SHADOW        3   // TEXT_COLOR_LIGHT_GRAY
#define COLOR_SELECT        10  // fill of the cell under the cursor
#define COLOR_ACCENT        11  // the value being edited
#define COLOR_DIM           12  // locked IVs in the EV-only mode
#define COLOR_BAR           13  // fill of the top and bottom bars
#define COLOR_BAR_TEXT      14
#define COLOR_BAR_SHADOW    15

#define FRAME_TILE          485 // after the four windows (1 + 60 + 126 + 238 + 60)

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
    [WIN_HEADER] = { .bg = 0, .tilemapLeft = 0,  .tilemapTop = 0,  .width = 30, .height = 2,  .paletteNum = PAL_TEXT, .baseBlock = 1 },
    [WIN_INFO]   = { .bg = 0, .tilemapLeft = 1,  .tilemapTop = 3,  .width = 9,  .height = 14, .paletteNum = PAL_TEXT, .baseBlock = 61 },
    [WIN_STATS]  = { .bg = 0, .tilemapLeft = 12, .tilemapTop = 3,  .width = 17, .height = 14, .paletteNum = PAL_TEXT, .baseBlock = 187 },
    [WIN_HINTS]  = { .bg = 0, .tilemapLeft = 0,  .tilemapTop = 18, .width = 30, .height = 2,  .paletteNum = PAL_TEXT, .baseBlock = 425 },
    DUMMY_WIN_TEMPLATE,
};

// The Pokemon's picture sits in the top 64x64 pixels of WIN_INFO (window
// origin 8,24 on screen); the sprite is placed by its center.
#define PIC_X   (8 + 36)
#define PIC_Y   (24 + 32)

// WIN_STATS columns and rows, in pixels inside the window (136x112).
#define ROW_H       14
#define LABEL_X     2
#define VALUE_X     40
#define VALUE_W     30
#define EV_X        76
#define IV_X        106
#define CELL_W      28
#define TOTAL_ROW   (NUM_STATS + 1)

#define COLUMN_EV   0
#define COLUMN_IV   1

// The editor's six rows in the summary's order; the values are the STAT_*
// indexes the MON_DATA_*_EV/IV/MAX_HP/HYPER_TRAINED ranges follow.
static const u8 sRowToStat[NUM_STATS] =
{
    STAT_HP, STAT_ATK, STAT_DEF, STAT_SPATK, STAT_SPDEF, STAT_SPEED,
};

// Text colors: background, glyph, shadow. Background 0 prints over whatever
// the window already holds (the plain fill or the cursor's cell).
static const u8 sColorNormal[]   = { TEXT_COLOR_TRANSPARENT, COLOR_TEXT,         COLOR_SHADOW };
static const u8 sColorEditing[]  = { TEXT_COLOR_TRANSPARENT, COLOR_ACCENT,       COLOR_SHADOW };
static const u8 sColorDim[]      = { TEXT_COLOR_TRANSPARENT, COLOR_DIM,          COLOR_FILL };
static const u8 sColorTrained[]  = { TEXT_COLOR_TRANSPARENT, TEXT_COLOR_BLUE,    TEXT_COLOR_LIGHT_BLUE };
static const u8 sColorBar[]      = { TEXT_COLOR_TRANSPARENT, COLOR_BAR_TEXT,     COLOR_BAR_SHADOW };
static const u8 sColorMale[]     = { TEXT_COLOR_TRANSPARENT, TEXT_COLOR_BLUE,    TEXT_COLOR_LIGHT_BLUE };
static const u8 sColorFemale[]   = { TEXT_COLOR_TRANSPARENT, TEXT_COLOR_RED,     TEXT_COLOR_LIGHT_RED };

static const u8 sText_TitleFull[]   = _("STAT EDITOR");
static const u8 sText_TitleEvOnly[] = _("EV EDITOR");
static const u8 sText_TitleIvOnly[] = _("IV EDITOR");
static const u8 sText_HintsSelect[] = _("{A_BUTTON}Edit  {L_BUTTON}{R_BUTTON}Party  {B_BUTTON}Exit");
static const u8 sText_HintsEdit[]   = _("{DPAD_LEFTRIGHT}1  {L_BUTTON}{R_BUTTON}10  {DPAD_UPDOWN}Max/0  {B_BUTTON}Done");
static const u8 sText_IvsLocked[]   = _("IVs: PLAYER IVs");
static const u8 sText_EvsLocked[]   = _("EVs: PLAYER EVs");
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

// The eight roles of ui_theme.h for DEFAULT, which has no row in
// sUiThemeColors: values taken from the files this screen already loads, so
// the screen matches the menus around it.
static const u16 sDefaultRoles[2][UI_COLOR_COUNT] =
{
    [FALSE] = {
        [UI_COLOR_FRAME_DARK]  = RGB(5, 6, 6),    // FRAME TYPE 1 outline (text_window.c)
        [UI_COLOR_FRAME]       = RGB(14, 13, 16), // FRAME TYPE 1 body
        [UI_COLOR_FRAME_LIGHT] = RGB(27, 26, 27), // FRAME TYPE 1 highlight
        [UI_COLOR_BG]          = RGB(31, 31, 31), // std_menu.pal 1
        [UI_COLOR_TEXT]        = RGB(12, 12, 12), // std_menu.pal 2
        [UI_COLOR_SHADOW]      = RGB(26, 26, 25), // std_menu.pal 3
        [UI_COLOR_ACCENT]      = RGB(28, 1, 1),   // std_menu.pal 4, TEXT_COLOR_RED
        [UI_COLOR_SELECT]      = RGB(20, 24, 30), // std_menu.pal 9, TEXT_COLOR_LIGHT_BLUE
    },
    [TRUE] = {
        [UI_COLOR_FRAME_DARK]  = RGB(5, 6, 6),    // the frame keeps its colors in the dark UI
        [UI_COLOR_FRAME]       = RGB(14, 13, 16),
        [UI_COLOR_FRAME_LIGHT] = RGB(27, 26, 27),
        [UI_COLOR_BG]          = DARK_UI_BG_COLOR, // sDarkTextColors (text_window.c)
        [UI_COLOR_TEXT]        = RGB(28, 28, 28),
        [UI_COLOR_SHADOW]      = RGB(1, 1, 1),
        [UI_COLOR_ACCENT]      = RGB(31, 12, 12), // dark TEXT_COLOR_RED
        [UI_COLOR_SELECT]      = RGB(3, 5, 14),   // dark TEXT_COLOR_LIGHT_BLUE
    },
};

// Entries 10-15 of BG pal 15. The bars are the options menu's top bar
// (ui_theme.c, sOptionMenuTheme*: entry 15 and its text 9/10).
static const struct UiThemeEntry sExtraEntriesLight[] =
{
    UI_THEME_ENTRY(COLOR_SELECT, SELECT),
    UI_THEME_ENTRY(COLOR_ACCENT, ACCENT),
    UI_THEME_MIX(COLOR_DIM, TEXT, BG, 5),
    UI_THEME_MIX(COLOR_BAR, FRAME, FRAME_DARK, 5),
    UI_THEME_ENTRY(COLOR_BAR_TEXT, BG),
    UI_THEME_ENTRY(COLOR_BAR_SHADOW, FRAME_DARK),
};

static const struct UiThemeEntry sExtraEntriesDark[] =
{
    UI_THEME_ENTRY(COLOR_SELECT, SELECT),
    UI_THEME_ENTRY(COLOR_ACCENT, ACCENT),
    UI_THEME_MIX(COLOR_DIM, TEXT, BG, 5),
    UI_THEME_MIX(COLOR_BAR, FRAME, FRAME_DARK, 3),
    UI_THEME_ENTRY(COLOR_BAR_TEXT, TEXT),
    UI_THEME_ENTRY(COLOR_BAR_SHADOW, FRAME_DARK),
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
    const u16 *roles = GetUiThemeColors();
    bool32 dark = IsDarkUiEnabled() ? TRUE : FALSE;
    u16 backdrop;

    if (roles == NULL)
        roles = sDefaultRoles[dark];

    // Text entries 1-9 exactly as the other menus get them: std_menu.pal,
    // then the dark UI or the COLOR theme on top (nothing with light DEFAULT).
    LoadPalette(gStandardMenuPalette, BG_PLTT_ID(PAL_TEXT), PLTT_SIZE_4BPP);
    ApplyUiThemeTextPalette(BG_PLTT_ID(PAL_TEXT));
    if (dark)
        ApplyUiThemeToLoadedBgPalette(PAL_TEXT, roles, sExtraEntriesDark, ARRAY_COUNT(sExtraEntriesDark));
    else
        ApplyUiThemeToLoadedBgPalette(PAL_TEXT, roles, sExtraEntriesLight, ARRAY_COUNT(sExtraEntriesLight));

    LoadUserWindowBorderGfx(WIN_INFO, FRAME_TILE, BG_PLTT_ID(PAL_FRAME));
    ApplyUiThemeWindowFramePalette(BG_PLTT_ID(PAL_FRAME));

    // The options menu's backdrop (ApplyUiThemeOptionMenuPalettes).
    if (dark)
        backdrop = MixUiThemeColor(roles[UI_COLOR_FRAME_DARK], roles[UI_COLOR_FRAME], 2);
    else
        backdrop = roles[UI_COLOR_FRAME];
    LoadPalette(&backdrop, BG_PLTT_ID(0), PLTT_SIZEOF(1));
}

static void DrawStaticWindows(void)
{
    const u8 *title = sText_TitleFull;
    const u8 *locked = NULL;

    if (sStatEditor->ivLocked && !sStatEditor->evLocked)
        title = sText_TitleEvOnly;
    else if (sStatEditor->evLocked && !sStatEditor->ivLocked)
        title = sText_TitleIvOnly;
    if (sStatEditor->ivLocked)
        locked = sText_IvsLocked;
    else if (sStatEditor->evLocked)
        locked = sText_EvsLocked;

    FillWindowPixelBuffer(WIN_HEADER, PIXEL_FILL(COLOR_BAR));
    AddTextPrinterParameterized4(WIN_HEADER, FONT_NORMAL, 4, 1, 0, 0, sColorBar, TEXT_SKIP_DRAW, title);
    if (locked != NULL)
    {
        u32 x = GetStringRightAlignXOffset(FONT_SMALL, locked, 30 * 8 - 4);
        AddTextPrinterParameterized4(WIN_HEADER, FONT_SMALL, x, 2, 0, 0, sColorBar, TEXT_SKIP_DRAW, locked);
    }
    PutWindowTilemap(WIN_HEADER);
    CopyWindowToVram(WIN_HEADER, COPYWIN_FULL);

    DrawStdFrameWithCustomTileAndPalette(WIN_INFO, FALSE, FRAME_TILE, PAL_FRAME);
    DrawStdFrameWithCustomTileAndPalette(WIN_STATS, FALSE, FRAME_TILE, PAL_FRAME);
    PutWindowTilemap(WIN_INFO);
    PutWindowTilemap(WIN_STATS);
    PutWindowTilemap(WIN_HINTS);
    ScheduleBgCopyTilemapToVram(0);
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

    FillWindowPixelBuffer(WIN_HINTS, PIXEL_FILL(COLOR_BAR));
    AddTextPrinterParameterized4(WIN_HINTS, FONT_SMALL, 4, 2, 0, 0, sColorBar, TEXT_SKIP_DRAW, hints);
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

    FillWindowPixelBuffer(WIN_INFO, PIXEL_FILL(COLOR_FILL));

    GetMonData(mon, MON_DATA_NICKNAME, gStringVar3);
    AddTextPrinterParameterized4(WIN_INFO, FONT_NARROW, 2, 64, 0, 0, sColorNormal, TEXT_SKIP_DRAW, gStringVar3);

    ConvertIntToDecimalStringN(gStringVar1, GetMonData(mon, MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(gStringVar3, sText_Level);
    AddTextPrinterParameterized4(WIN_INFO, FONT_SMALL_NARROW, 2, 76, 0, 0, sColorNormal, TEXT_SKIP_DRAW, gStringVar3);
    if (gender == MON_MALE)
        AddTextPrinterParameterized4(WIN_INFO, FONT_SMALL, 62, 76, 0, 0, sColorMale, TEXT_SKIP_DRAW, gText_MaleSymbol);
    else if (gender == MON_FEMALE)
        AddTextPrinterParameterized4(WIN_INFO, FONT_SMALL, 62, 76, 0, 0, sColorFemale, TEXT_SKIP_DRAW, gText_FemaleSymbol);

    // The nature the stats use: a mint changes the hidden nature (summary
    // screen, mintNature).
    AddTextPrinterParameterized4(WIN_INFO, FONT_SMALL_NARROW, 2, 88, 0, 0, sColorNormal, TEXT_SKIP_DRAW,
                                 gNaturesInfo[GetMonData(mon, MON_DATA_HIDDEN_NATURE)].name);
    AddTextPrinterParameterized4(WIN_INFO, FONT_SMALL_NARROW, 2, 100, 0, 0, sColorNormal, TEXT_SKIP_DRAW,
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

static void PrintNumber(u32 windowId, u32 value, u32 x, u32 width, u32 y, const u8 *colors)
{
    ConvertIntToDecimalStringN(gStringVar1, value, STR_CONV_MODE_LEFT_ALIGN, 4);
    x += GetStringRightAlignXOffset(FONT_NORMAL, gStringVar1, width);
    AddTextPrinterParameterized4(windowId, FONT_NORMAL, x, y, 0, 0, colors, TEXT_SKIP_DRAW, gStringVar1);
}

static void PrintStats(void)
{
    struct Pokemon *mon = GetEditedMon();
    u32 i, statTotal = 0, evTotal = 0, ivTotal = 0;

    FillWindowPixelBuffer(WIN_STATS, PIXEL_FILL(COLOR_FILL));

    AddTextPrinterParameterized4(WIN_STATS, FONT_NARROW, LABEL_X, 0, 0, 0, sColorNormal, TEXT_SKIP_DRAW, sText_Stat);
    AddTextPrinterParameterized4(WIN_STATS, FONT_NARROW, VALUE_X + VALUE_W - GetStringWidth(FONT_NARROW, sText_Value, 0), 0, 0, 0, sColorNormal, TEXT_SKIP_DRAW, sText_Value);
    AddTextPrinterParameterized4(WIN_STATS, FONT_NARROW, EV_X + CELL_W - 2 - GetStringWidth(FONT_NARROW, sText_EV, 0), 0, 0, 0,
                                 sStatEditor->evLocked ? sColorDim : sColorNormal, TEXT_SKIP_DRAW, sText_EV);
    AddTextPrinterParameterized4(WIN_STATS, FONT_NARROW, IV_X + CELL_W - 2 - GetStringWidth(FONT_NARROW, sText_IV, 0), 0, 0, 0,
                                 sStatEditor->ivLocked ? sColorDim : sColorNormal, TEXT_SKIP_DRAW, sText_IV);

    for (i = 0; i < NUM_STATS; i++)
    {
        u32 stat = sRowToStat[i];
        u32 y = ROW_H * (i + 1);
        u32 value = GetMonData(mon, MON_DATA_MAX_HP + stat);
        u32 ev = GetMonData(mon, MON_DATA_HP_EV + stat);
        u32 iv = GetEffectiveIV(mon, stat);
        const u8 *evColors = sColorNormal;
        const u8 *ivColors = sColorNormal;

        if (GetMonData(mon, MON_DATA_HYPER_TRAINED_HP + stat))
            ivColors = sColorTrained;
        if (sStatEditor->ivLocked)
            ivColors = sColorDim;
        if (sStatEditor->evLocked)
            evColors = sColorDim;

        if (sStatEditor->row == i)
        {
            u32 x = (sStatEditor->column == COLUMN_EV) ? EV_X : IV_X;

            FillWindowPixelRect(WIN_STATS, PIXEL_FILL(COLOR_SELECT), x, y, CELL_W, ROW_H);
            if (sStatEditor->editing)
            {
                if (sStatEditor->column == COLUMN_EV)
                    evColors = sColorEditing;
                else
                    ivColors = sColorEditing;
            }
        }

        statTotal += value;
        evTotal += ev;
        ivTotal += iv;

        AddTextPrinterParameterized4(WIN_STATS, FONT_NARROW, LABEL_X, y, 0, 0, sColorNormal, TEXT_SKIP_DRAW, sStatNames[stat]);
        PrintNumber(WIN_STATS, value, VALUE_X, VALUE_W, y, sColorNormal);
        PrintNumber(WIN_STATS, ev, EV_X, CELL_W - 2, y, evColors);
        PrintNumber(WIN_STATS, iv, IV_X, CELL_W - 2, y, ivColors);
    }

    AddTextPrinterParameterized4(WIN_STATS, FONT_NARROW, LABEL_X, ROW_H * TOTAL_ROW, 0, 0, sColorNormal, TEXT_SKIP_DRAW, sText_Total);
    PrintNumber(WIN_STATS, statTotal, VALUE_X, VALUE_W, ROW_H * TOTAL_ROW, sColorNormal);
    PrintNumber(WIN_STATS, evTotal, EV_X, CELL_W - 2, ROW_H * TOTAL_ROW, sStatEditor->evLocked ? sColorDim : sColorNormal);
    PrintNumber(WIN_STATS, ivTotal, IV_X, CELL_W - 2, ROW_H * TOTAL_ROW, sStatEditor->ivLocked ? sColorDim : sColorNormal);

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
