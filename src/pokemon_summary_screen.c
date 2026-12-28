#include "global.h"
#include "hasep_symbols.h"
#include "main.h"
#include "battle.h"
#include "battle_anim.h"
#include "frontier_util.h"
#include "battle_message.h"
#include "option_menu.h"
#include "ui_theme.h"
#include "text_window.h"
#include "battle_tent.h"
#include "battle_factory.h"
#include "bg.h"
#include "contest.h"
#include "contest_effect.h"
#include "data.h"
#include "daycare.h"
#include "decompress.h"
#include "dynamic_placeholder_text_util.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "international_string_util.h"
#include "item.h"
#include "link.h"
#include "m4a.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "mon_markings.h"
#include "move_relearner.h"
#include "naming_screen.h"
#include "party_menu.h"
#include "palette.h"
#include "pokeball.h"
#include "pokemon.h"
#include "pokemon_sprite_visualizer.h"
#include "pokemon_storage_system.h"
#include "pokemon_summary_screen.h"
#include "pokedex_plus_hgss.h"
#include "pokerus.h"
#include "region_map.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "line_break.h"
#include "ui_kit.h"
#include "tv.h"
#include "window.h"
#include "constants/battle_move_effects.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/party_menu.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "nuzlocke.h"

// Windows of every page.
#define PSS_WINDOW_TITLE    0   // upper left
#define PSS_WINDOW_HINT     1   // upper right: a button that works here
#define PSS_WINDOW_PORTRAIT 2   // name, gender and level above the picture
#define PSS_WINDOW_COUNT    3

// Dynamic windows of the Pokémon Info page
#define PSS_DATA_WINDOW_INFO_VALUES 0   // the six rows next to the labels
#define PSS_DATA_WINDOW_INFO_MEMO 1

// Dynamic windows of the Pokémon Skills page
#define PSS_DATA_WINDOW_SKILLS_STATS 0  // HP to Speed, and the ribbons
#define PSS_DATA_WINDOW_SKILLS_EXP 1    // the L, R and START keys, Exp, next level
#define PSS_DATA_WINDOW_SKILLS_ABILITY 2

// Dynamic windows of the Battle Moves and Contest Moves pages
#define PSS_DATA_WINDOW_MOVE_LIST 0     // names and PP, on the plates
#define PSS_DATA_WINDOW_MOVE_DETAILS 1  // what is written on the popup

// The rows are where graphics/summary_screen/bw/tiles.png has its labels.
#define INFO_ROW_Y(i)   (7 + (i) * 12)  // in the values window
#define STAT_ROW_Y(i)   (19 + (i) * 12) // Attack is 0; HP is at 0
#define MOVE_ROW_Y(i)   ((i) * 28)      // of a plate; also in the list window, from 2

#define MOVE_SELECTOR_SPRITES_COUNT 2
#define TYPE_ICON_SPRITE_COUNT (MAX_MON_MOVES + 1)
// for the spriteIds field in PokemonSummaryScreenData
enum
{
    SPRITE_ARR_ID_MON,
    SPRITE_ARR_ID_SHADOW,
    SPRITE_ARR_ID_BALL,
    SPRITE_ARR_ID_STATUS,
    SPRITE_ARR_ID_FRIENDSHIP,
    SPRITE_ARR_ID_POKERUS,
    SPRITE_ARR_ID_TYPE, // 2 for mon types, 5 for move types(4 moves and 1 to learn), used interchangeably, because mon types and move types aren't shown on the same screen
    SPRITE_ARR_ID_MOVE_SELECTOR1 = SPRITE_ARR_ID_TYPE + TYPE_ICON_SPRITE_COUNT, // the two halves of the plate
    SPRITE_ARR_ID_MOVE_SELECTOR2 = SPRITE_ARR_ID_MOVE_SELECTOR1 + MOVE_SELECTOR_SPRITES_COUNT,
    SPRITE_ARR_ID_COUNT = SPRITE_ARR_ID_MOVE_SELECTOR2 + MOVE_SELECTOR_SPRITES_COUNT
};

// What stands behind the pages, on BG 1 and 2.
enum
{
    PSS_POPUP_BATTLE,
    PSS_POPUP_CONTEST,
    PSS_POPUP_COUNT,
};

// BG palettes
#define PSS_PAL_PAGE    0
#define PSS_PAL_HP_BAR  1   // the page's, with another PSS_COLOR_FILL
#define PSS_PAL_EXP_BAR 2
#define PSS_PAL_HEARTS  3
#define PSS_PAL_TEXT    6

// Tiles the game places by itself (docs/plans/ui-restyle/summary.py).
#define TILE_HEADER             1
#define TILE_DOT_ON             2
#define TILE_DOT_OFF            3
#define TILE_EXP_BAR            (4 | PSS_PAL_EXP_BAR << 12)     // 0 to 8 pixels
#define TILE_HP_BAR_TOP         (13 | PSS_PAL_HP_BAR << 12)
#define TILE_HP_BAR_BOTTOM      (22 | PSS_PAL_HP_BAR << 12)
#define TILE_HEARTS_FULL        (31 | PSS_PAL_HEARTS << 12)     // appeal, then the two rows of jam
#define TILE_HEARTS_EMPTY       (34 | PSS_PAL_HEARTS << 12)
#define TILE_VFLIP              0x800

static EWRAM_DATA struct PokemonSummaryScreenData
{
    /*0x00*/ union {
        struct Pokemon *mons;
        struct BoxPokemon *boxMons;
    } monList;
    /*0x04*/ MainCallback callback;
    /*0x08*/ struct Sprite *markingsSprite;
    /*0x0C*/ struct Pokemon currentMon;
    /*0x70*/ struct PokeSummary
    {
        u16 species; // 0x0
        u16 species2; // 0x2
        u8 isEgg:1; // 0x4
        u8 isShiny:1;
        u8 padding:6;
        u8 level; // 0x5
        u8 ribbonCount; // 0x6
        u8 ailment; // 0x7
        u8 abilityNum; // 0x8
        metloc_u8_t metLocation; // 0x9
        u8 metLevel; // 0xA
        u8 metGame; // 0xB
        u32 pid; // 0xC
        u32 exp; // 0x10
        enum Move moves[MAX_MON_MOVES]; // 0x14
        u8 pp[MAX_MON_MOVES]; // 0x1C
        u16 currentHP; // 0x20
        u16 maxHP; // 0x22
        u16 atk; // 0x24
        u16 def; // 0x26
        u16 spatk; // 0x28
        u16 spdef; // 0x2A
        u16 speed; // 0x2C
        enum Item item; // 0x2E
        u16 friendship; // 0x30
        u8 OTGender; // 0x32
        u8 nature; // 0x33
        u8 ppBonuses; // 0x34
        u8 sanity; // 0x35
        u8 OTName[17]; // 0x36
        u32 OTID; // 0x48
        enum Type teraType;
        u8 mintNature;
    } summary;
    u16 pageTilemaps[PSS_PAGE_COUNT][0x400];
    u16 popupTilemaps[PSS_POPUP_COUNT][0x400];
    u16 backgroundTilemap[0x400];
    u8 mode;
    u8 skillsPageMode;
    bool8 isBoxMon;
    u8 curMonIndex;
    u8 maxMonIndex;
    u8 currPageIndex;
    u8 minPageIndex;
    u8 maxPageIndex;
    bool8 lockMonFlag; // This is used to prevent the player from changing Pokémon in the move deleter select, etc, but it is not needed because the input is handled differently there
    u16 newMove;
    u8 firstMoveIndex;
    u8 secondMoveIndex;
    bool8 lockMovesFlag; // This is used to prevent the player from changing position of moves in a battle or when trading.
    bool8 choosingMove; // A was pressed on a moves page
    bool8 popupShown;
    bool8 cryPlayed;
    u16 idleTimer;
    bool8 hasRelearnableMoves;
    // Filled once per loaded mon by UpdateRelearnAvailability(). Recomputing it
    // per page flip means a CheckBagHasItem() for every machine, four times
    // over, which is what made the pages crawl. Ported from Soulgold.
    bool8 hasRelearnableMovesByState[MOVE_RELEARNER_COUNT];
    u8 windowIds[8];
    u8 spriteIds[SPRITE_ARR_ID_COUNT];
    s16 switchCounter; // Used for various switch statement cases that decompress/load graphics or Pokémon data
    u8 categoryIconSpriteId;
} *sMonSummaryScreen = NULL;

EWRAM_DATA u8 gLastViewedMonIndex = 0;
static EWRAM_DATA u8 sMoveSlotToReplace = 0;
ALIGNED(4) static EWRAM_DATA u8 sAnimDelayTaskId = 0;
EWRAM_DATA MainCallback gInitialSummaryScreenCallback = NULL; // stores callback from the first time the screen is opened from the party or PC menu

// Temporary storage for returning from Pokedex
static EWRAM_DATA u8 sSavedSummaryMode = 0;
static EWRAM_DATA void *sSavedMonList = NULL;
static EWRAM_DATA u8 sSavedCurMonIndex = 0;
static EWRAM_DATA u8 sSavedMaxMonIndex = 0;
static EWRAM_DATA MainCallback sSavedCallback = NULL;

// forward declarations
static bool8 LoadGraphics(void);
static void CB2_InitSummaryScreen(void);
static void CB2_ReturnToSummaryFromPokedex(void);
static void Task_ShowPokedexEntryFromSummary(u8 taskId);
static void Task_OpenPokedexFromSummary(u8);
static void InitBGs(void);
static bool8 DecompressGraphics(void);
static void CopyMonToSummaryStruct(struct Pokemon *);
static bool8 ExtractMonDataToSummaryStruct(struct Pokemon *);
static void SetDefaultTilemaps(void);
static void CloseSummaryScreen(u8);
static void Task_HandleInput(u8);
static void ChangeSummaryPokemon(u8, s8);
static void Task_ChangeSummaryMon(u8);
static s8 AdvanceMonIndex(s8);
static s8 AdvanceMultiBattleMonIndex(s8);
static bool8 IsValidToViewInMulti(struct Pokemon *);
static void ChangePage(u8, s8);
static void SwitchToMoveSelection(u8);
static void Task_HandleInput_MoveSelect(u8);
static bool8 HasMoreThanOneMove(void);
static void ChangeSelectedMove(s16 *, s8, u8 *);
static void CloseMoveSelectMode(u8);
static void SwitchToMovePositionSwitchMode(u8);
static void Task_HandleInput_MovePositionSwitch(u8);
static void ExitMovePositionSwitchMode(u8, bool8);
static void SwapMonMoves(struct Pokemon *, u8, u8);
static void SwapBoxMonMoves(struct BoxPokemon *, u8, u8);
static void Task_SetHandleReplaceMoveInput(u8);
static void Task_HandleReplaceMoveInput(u8);
static bool8 CanReplaceMove(void);
static void ShowCantForgetHMsWindow(u8);
static void Task_HandleInputCantForgetHMsMoves(u8);
static void DrawPagination(void);
static void DrawExperienceProgressBar(void);
static void DrawHPBar(void);
static void PssScroll(u8);
static u32 GetPopupOfPage(void);
static void FinishMovePopup(void);
static void ShowMovePopup(void);
static void HideMovePopup(void);
static void DrawFifthMovePlate(bool32 show);
static void PrintHeader(void);
static const u8 *GetHeaderHint(void);
static void PrintMonDexNumberAndSpecies(void);
static void PrintMonOTNameAndID(void);
static void PrintMonAbility(void);
static void PrintStats(void);
static void PrintSkillsKeysAndExp(void);
static void PrintMovesPageHint(void);
static enum Move GetMoveUnderCursor(void);
static void CreateMonShadowSprite(void);
static void SetInfoPageIcons(void);
static bool8 CanShowPokedexForCurrentMon(void);
static void DrawContestMoveHearts(enum Move move);
static void ResetWindows(void);
static void PrintMonInfo(void);
static void PrintEggInfo(void);
static void PrintGenderSymbol(struct Pokemon *, u16);
static void PutPageWindowTilemaps(u8);
static void ClearPageWindowTilemaps(u8);
static void RemoveWindowByIndex(u8);
static void PrintPageSpecificText(u8);
static void CreateTextPrinterTask(u8);
static void PrintInfoPageText(void);
static void Task_PrintInfoPage(u8);
static void BufferMonTrainerMemo(void);
static void PrintMonTrainerMemo(void);
static void BufferNatureString(void);
static void GetMetLevelString(u8 *);
static bool8 DoesMonOTMatchOwner(void);
static bool8 DidMonComeFromGBAGames(void);
static bool8 IsInGamePartnerMon(void);
static void PrintEggMemo(void);
static void Task_PrintSkillsPage(u8);
static void PrintHeldItemName(void);
static void PrintSkillsPageText(void);
static void PrintMovesPageText(void);
static void Task_PrintMovesPage(u8);
static void PrintMoveNameAndPP(u8);
static void PrintMoveDetails(enum Move move);
static void PrintNewMoveDetailsOrCancelText(void);
static void SwapMovesNamesPP(u8, u8);
static void PrintHMMovesCantBeForgotten(void);
static void ResetSpriteIds(void);
static void SetSpriteInvisibility(u8, bool8);
static void HidePageSpecificSprites(void);
static void SetTypeIcons(void);
static void CreateMoveTypeIcons(void);
static void SetMonTypeIcons(void);
static void SetMoveTypeIcons(void);
static void SetContestMoveTypeIcons(void);
static void SetNewMoveTypeIcon(void);
static void SwapMovesTypeSprites(u8, u8);
static u8 LoadMonGfxAndSprite(struct Pokemon *, s16 *);
static u8 CreateMonSprite(struct Pokemon *);
static void SpriteCB_Pokemon(struct Sprite *);
static void StopPokemonAnimations(void);
static void CreateMonMarkingsSprite(struct Pokemon *);
static void RemoveAndCreateMonMarkingsSprite(struct Pokemon *);
static void CreateCaughtBallSprite(struct Pokemon *);
static void CreateShinyStarObj(u16 tileTag, u16 palTag);
static void DestroyShinyStarObj(void);
static void ShowShinyStarObjIfMonShiny(void);
static void SetFriendshipSprite(void);
static void CreateSetStatusSprite(void);
static void CreateMoveSelectorSprites(u8);
static void SpriteCB_MoveSelector(struct Sprite *);
static void DestroyMoveSelectorSprites(u8);
static void SetMainMoveSelectorColor(u8);
static void SummaryScreen_DestroyAnimDelayTask(void);
static bool32 ShouldShowMoveRelearner(void);
static void ShowMonSkillsInfo(u8 taskId, s16 mode);
void ExtractMonSkillStatsData(struct Pokemon *mon, struct PokeSummary *sum);
void ExtractMonSkillIvData(struct Pokemon *mon, struct PokeSummary *sum);
void ExtractMonSkillEvData(struct Pokemon *mon, struct PokeSummary *sum);
static void PrintTextOnWindow(u8 windowId, const u8 *string, u8 x, u8 y, u8 colorId);
static const u8 *GetLetterGrade(u32 stat);
static u8 AddWindowFromTemplateList(const struct WindowTemplate *template, u8 templateId);
u32 GetAdjustedIvData(struct Pokemon *mon, u32 stat);
static void TryUpdateRelearnType(enum IncrDecrUpdateValues delta);
static void UpdateRelearnAvailability(void);
static bool32 IsOnRelearnerMovesPage(void);
static void OpenMoveRelearnerFromSummary(u8 taskId);
static bool32 HasCachedRelearnableMoves(enum MoveRelearnerStates state);
static struct BoxPokemon *GetCurrentBoxmon(void);

// 0 text, 1 the popup of a move, 2 the page, 3 the squares behind it.
static const struct BgTemplate sBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 28,
        .priority = 0,
    },
    {
        .bg = 1,
        .charBaseIndex = 2,
        .mapBaseIndex = 29,
        .priority = 1,
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 30,
        .priority = 2,
    },
    {
        .bg = 3,
        .charBaseIndex = 2,
        .mapBaseIndex = 31,
        .priority = 3,
    },
};

static const s8 sMultiBattleOrder[] = {0, 2, 3, 1, 4, 5};
static const struct WindowTemplate sSummaryTemplate[] =
{
    [PSS_WINDOW_TITLE] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 13,
        .height = 2,
        .paletteNum = PSS_PAL_TEXT,
        .baseBlock = 1,
    },
    [PSS_WINDOW_HINT] = {
        .bg = 0,
        .tilemapLeft = 20,
        .tilemapTop = 0,
        .width = 10,
        .height = 2,
        .paletteNum = PSS_PAL_TEXT,
        .baseBlock = 27,
    },
    [PSS_WINDOW_PORTRAIT] = {
        .bg = 0,
        .tilemapLeft = 20,
        .tilemapTop = 2,
        .width = 10,
        .height = 3,
        .paletteNum = PSS_PAL_TEXT,
        .baseBlock = 47,
    },
    [PSS_WINDOW_COUNT] = DUMMY_WIN_TEMPLATE
};
static const struct WindowTemplate sPageInfoTemplate[] =
{
    [PSS_DATA_WINDOW_INFO_VALUES] = {
        .bg = 0,
        .tilemapLeft = 8,
        .tilemapTop = 2,
        .width = 12,
        .height = 11,
        .paletteNum = PSS_PAL_TEXT,
        .baseBlock = 77,
    },
    [PSS_DATA_WINDOW_INFO_MEMO] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 13,
        .width = 27,
        .height = 7,
        .paletteNum = PSS_PAL_TEXT,
        .baseBlock = 209,
    },
};
static const struct WindowTemplate sPageSkillsTemplate[] =
{
    [PSS_DATA_WINDOW_SKILLS_STATS] = {
        .bg = 0,
        .tilemapLeft = 8,
        .tilemapTop = 2,
        .width = 12,
        .height = 10,
        .paletteNum = PSS_PAL_TEXT,
        .baseBlock = 77,
    },
    [PSS_DATA_WINDOW_SKILLS_EXP] = {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 12,
        .width = 26,
        .height = 3,
        .paletteNum = PSS_PAL_TEXT,
        .baseBlock = 197,
    },
    [PSS_DATA_WINDOW_SKILLS_ABILITY] = {
        .bg = 0,
        .tilemapLeft = 4,
        .tilemapTop = 15,
        .width = 23,
        .height = 5,
        .paletteNum = PSS_PAL_TEXT,
        .baseBlock = 275,
    },
};
static const struct WindowTemplate sPageMovesTemplate[] = // This is used for both battle and contest moves
{
    [PSS_DATA_WINDOW_MOVE_LIST] = {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 2,
        .width = 14,
        .height = 18,
        .paletteNum = PSS_PAL_TEXT,
        .baseBlock = 77,
    },
    [PSS_DATA_WINDOW_MOVE_DETAILS] = {
        .bg = 0,
        .tilemapLeft = 15,
        .tilemapTop = 10,
        .width = 15,
        .height = 10,
        .paletteNum = PSS_PAL_TEXT,
        .baseBlock = 329,
    },
};

enum
{
    TEXT_ON_PAPER,
    TEXT_ON_PANEL,
    TEXT_ACCENT,
    TEXT_MALE,
    TEXT_FEMALE,
    TEXT_PP,    // in the order of GetCurrentPpToMaxPpState
};

static const u8 sTextColors[][3] =
{
    [TEXT_ON_PAPER] = {0, UI_KIT_TEXT, UI_KIT_SHADOW},
    [TEXT_ON_PANEL] = {0, UI_KIT_WHITE, UI_KIT_GREY},
    [TEXT_ACCENT]   = {0, UI_KIT_ACCENT, UI_KIT_SHADOW},
    [TEXT_MALE]     = {0, SUMMARY_TEXT_BLUE, UI_KIT_SHADOW},
    [TEXT_FEMALE]   = {0, SUMMARY_TEXT_RED, UI_KIT_SHADOW},
    [TEXT_PP + 0]   = {0, SUMMARY_TEXT_PP_HALF, UI_KIT_GREY},
    [TEXT_PP + 1]   = {0, SUMMARY_TEXT_PP_FEW, UI_KIT_GREY},
    [TEXT_PP + 2]   = {0, SUMMARY_TEXT_PP_NONE, UI_KIT_GREY},
    [TEXT_PP + 3]   = {0, UI_KIT_WHITE, UI_KIT_GREY},
};

static const struct CompressedSpriteSheet sMoveSelectorSpriteSheet;
static const struct SpriteTemplate sMoveSelectorSpriteTemplate;
static const u32 sTiles_Gfx[] = INCBIN_U32("graphics/summary_screen/bw/tiles.4bpp.smol");
static const u32 sBackground_Tilemap[] = INCBIN_U32("graphics/summary_screen/bw/background.bin.smolTM");
static const u32 *const sPageTilemaps[PSS_PAGE_COUNT] =
{
    [PSS_PAGE_INFO] = (const u32[])INCBIN_U32("graphics/summary_screen/bw/page_info.bin.smolTM"),
    [PSS_PAGE_SKILLS] = (const u32[])INCBIN_U32("graphics/summary_screen/bw/page_skills.bin.smolTM"),
    [PSS_PAGE_BATTLE_MOVES] = (const u32[])INCBIN_U32("graphics/summary_screen/bw/page_battle_moves.bin.smolTM"),
    [PSS_PAGE_CONTEST_MOVES] = (const u32[])INCBIN_U32("graphics/summary_screen/bw/page_contest_moves.bin.smolTM"),
};
static const u32 *const sPopupTilemaps[PSS_POPUP_COUNT] =
{
    [PSS_POPUP_BATTLE] = (const u32[])INCBIN_U32("graphics/summary_screen/bw/effect_battle.bin.smolTM"),
    [PSS_POPUP_CONTEST] = (const u32[])INCBIN_U32("graphics/summary_screen/bw/effect_contest.bin.smolTM"),
};

// Plate of the fifth move (the one to learn, or CANCEL): 16x4 tiles, from
// row 16 of the moves pages.
#define FIFTH_MOVE_TILE_WIDTH   16
#define FIFTH_MOVE_TILE_TOP     16
static const u16 sFifthMove_Tilemap[] = INCBIN_U16("graphics/summary_screen/bw/fifth_move.bin");

void SummaryScreen_GetMovesGfx(struct SummaryScreenMovesGfx *gfx)
{
    gfx->tiles = sTiles_Gfx;
    gfx->background = sBackground_Tilemap;
    gfx->page[0] = sPageTilemaps[PSS_PAGE_BATTLE_MOVES];
    gfx->page[1] = sPageTilemaps[PSS_PAGE_CONTEST_MOVES];
    gfx->popup[0] = sPopupTilemaps[PSS_POPUP_BATTLE];
    gfx->popup[1] = sPopupTilemaps[PSS_POPUP_CONTEST];
    gfx->fifthMove = sFifthMove_Tilemap;
    gfx->selectorSheet = &sMoveSelectorSpriteSheet;
    gfx->selector = &sMoveSelectorSpriteTemplate;
}

static void (*const sTextPrinterFunctions[])(void) =
{
    [PSS_PAGE_INFO] = PrintInfoPageText,
    [PSS_PAGE_SKILLS] = PrintSkillsPageText,
    [PSS_PAGE_BATTLE_MOVES] = PrintMovesPageText,
    [PSS_PAGE_CONTEST_MOVES] = PrintMovesPageText
};

static const TaskFunc sTextPrinterTasks[] =
{
    [PSS_PAGE_INFO] = Task_PrintInfoPage,
    [PSS_PAGE_SKILLS] = Task_PrintSkillsPage,
    [PSS_PAGE_BATTLE_MOVES] = Task_PrintMovesPage,
    [PSS_PAGE_CONTEST_MOVES] = Task_PrintMovesPage
};

// START opens the relearner on the first category with moves (LEVEL, TUTOR,
// EGG, TM) and its screen cycles them itself, so L/R on this page do nothing.

// The numbers are entries of the text palette: UI_KIT_ACCENT, SUMMARY_TEXT_BLUE and
// UI_KIT_TEXT. The shadow stays the paper's.
static const u8 sMemoNatureTextColor[] = _("{COLOR}{04}");
static const u8 sMemoHiddenNatureTextColor[] = _(" ({COLOR}{09}");
static const u8 sText_EndParentheses[] = _("{COLOR}{06})");
static const u8 sMemoMiscTextColor[] = _("{COLOR}{06}");
STATIC_ASSERT(UI_KIT_ACCENT == 4 && SUMMARY_TEXT_BLUE == 9 && UI_KIT_TEXT == 6, SummaryMemoTextColors);

#define TAG_MOVE_SELECTOR 30000
#define TAG_MON_STATUS 30001
#define TAG_MOVE_TYPES 30002
#define TAG_MON_MARKINGS 30003
#define TAG_CATEGORY_ICONS 30004
#define TAG_SHINY_STAR_PAL  30005
#define TAG_SHINY_STAR_TILE 30006
#define TAG_ALPHA_MARK_TILE 30008
#define TAG_FRIENDSHIP_ICON 30007
#define TAG_POKERUS_CURED 30009
#define TAG_MON_SHADOW SUMMARY_TAG_MON_SHADOW

enum
{
    FRIENDSHIP_LEVEL_0,
    FRIENDSHIP_LEVEL_1,
    FRIENDSHIP_LEVEL_2,
    FRIENDSHIP_LEVEL_3,
    FRIENDSHIP_LEVEL_4,
    FRIENDSHIP_LEVEL_5,
    FRIENDSHIP_LEVEL_6,
    FRIENDSHIP_LEVEL_COUNT
};

static const struct OamData sOamData_CategoryIcons =
{
    .size = SPRITE_SIZE(16x16),
    .shape = SPRITE_SHAPE(16x16),
    .priority = 0,
};

const struct CompressedSpriteSheet gSpriteSheet_CategoryIcons =
{
    .data = gCategoryIcons_Gfx,
    .size = 16*16*3/2,
    .tag = TAG_CATEGORY_ICONS,
};

const struct SpritePalette gSpritePal_CategoryIcons =
{
    .data = gCategoryIcons_Pal,
    .tag = TAG_CATEGORY_ICONS
};

static const union AnimCmd sSpriteAnim_CategoryIcon0[] =
{
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_CategoryIcon1[] =
{
    ANIMCMD_FRAME(4, 0),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_CategoryIcon2[] =
{
    ANIMCMD_FRAME(8, 0),
    ANIMCMD_END
};

static const union AnimCmd *const sSpriteAnimTable_CategoryIcons[] =
{
    sSpriteAnim_CategoryIcon0,
    sSpriteAnim_CategoryIcon1,
    sSpriteAnim_CategoryIcon2,
};

const struct SpriteTemplate gSpriteTemplate_CategoryIcons =
{
    .tileTag = TAG_CATEGORY_ICONS,
    .paletteTag = TAG_CATEGORY_ICONS,
    .oam = &sOamData_CategoryIcons,
    .anims = sSpriteAnimTable_CategoryIcons,
};

static const struct OamData sOamData_MoveTypes =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x16),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};
static const union AnimCmd sSpriteAnim_TypeNone[] = {
    ANIMCMD_FRAME(TYPE_NONE * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeNormal[] = {
    ANIMCMD_FRAME(TYPE_NORMAL * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeFighting[] = {
    ANIMCMD_FRAME(TYPE_FIGHTING * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeFlying[] = {
    ANIMCMD_FRAME(TYPE_FLYING * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypePoison[] = {
    ANIMCMD_FRAME(TYPE_POISON * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeGround[] = {
    ANIMCMD_FRAME(TYPE_GROUND * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeRock[] = {
    ANIMCMD_FRAME(TYPE_ROCK * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeBug[] = {
    ANIMCMD_FRAME(TYPE_BUG * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeGhost[] = {
    ANIMCMD_FRAME(TYPE_GHOST * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeSteel[] = {
    ANIMCMD_FRAME(TYPE_STEEL * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeMystery[] = {
    ANIMCMD_FRAME(TYPE_MYSTERY * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeFire[] = {
    ANIMCMD_FRAME(TYPE_FIRE * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeWater[] = {
    ANIMCMD_FRAME(TYPE_WATER * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeGrass[] = {
    ANIMCMD_FRAME(TYPE_GRASS * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeElectric[] = {
    ANIMCMD_FRAME(TYPE_ELECTRIC * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypePsychic[] = {
    ANIMCMD_FRAME(TYPE_PSYCHIC * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeIce[] = {
    ANIMCMD_FRAME(TYPE_ICE * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeDragon[] = {
    ANIMCMD_FRAME(TYPE_DRAGON * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeDark[] = {
    ANIMCMD_FRAME(TYPE_DARK * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeFairy[] = {
    ANIMCMD_FRAME(TYPE_FAIRY * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeStellar[] = {
    ANIMCMD_FRAME(TYPE_STELLAR * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategoryCool[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_COOL + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategoryBeauty[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_BEAUTY + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategoryCute[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_CUTE + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategorySmart[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_SMART + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategoryTough[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_TOUGH + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd *const sSpriteAnimTable_MoveTypes[NUMBER_OF_MON_TYPES + CONTEST_CATEGORIES_COUNT] = {
    [TYPE_NONE] = sSpriteAnim_TypeNone,
    [TYPE_NORMAL] = sSpriteAnim_TypeNormal,
    [TYPE_FIGHTING] = sSpriteAnim_TypeFighting,
    [TYPE_FLYING] = sSpriteAnim_TypeFlying,
    [TYPE_POISON] = sSpriteAnim_TypePoison,
    [TYPE_GROUND] = sSpriteAnim_TypeGround,
    [TYPE_ROCK] = sSpriteAnim_TypeRock,
    [TYPE_BUG] = sSpriteAnim_TypeBug,
    [TYPE_GHOST] = sSpriteAnim_TypeGhost,
    [TYPE_STEEL] = sSpriteAnim_TypeSteel,
    [TYPE_MYSTERY] = sSpriteAnim_TypeMystery,
    [TYPE_FIRE] = sSpriteAnim_TypeFire,
    [TYPE_WATER] = sSpriteAnim_TypeWater,
    [TYPE_GRASS] = sSpriteAnim_TypeGrass,
    [TYPE_ELECTRIC] = sSpriteAnim_TypeElectric,
    [TYPE_PSYCHIC] = sSpriteAnim_TypePsychic,
    [TYPE_ICE] = sSpriteAnim_TypeIce,
    [TYPE_DRAGON] = sSpriteAnim_TypeDragon,
    [TYPE_DARK] = sSpriteAnim_TypeDark,
    [TYPE_FAIRY] = sSpriteAnim_TypeFairy,
    [TYPE_STELLAR] = sSpriteAnim_TypeStellar,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_COOL] = sSpriteAnim_CategoryCool,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_BEAUTY] = sSpriteAnim_CategoryBeauty,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_CUTE] = sSpriteAnim_CategoryCute,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_SMART] = sSpriteAnim_CategorySmart,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_TOUGH] = sSpriteAnim_CategoryTough,
};

const struct CompressedSpriteSheet gSpriteSheet_MoveTypes =
{
    .data = gMoveTypes_Gfx,
    .size = (NUMBER_OF_MON_TYPES + CONTEST_CATEGORIES_COUNT) * 0x100,
    .tag = TAG_MOVE_TYPES
};
const struct SpriteTemplate gSpriteTemplate_MoveTypes =
{
    .tileTag = TAG_MOVE_TYPES,
    .paletteTag = TAG_MOVE_TYPES,
    .oam = &sOamData_MoveTypes,
    .anims = sSpriteAnimTable_MoveTypes,
};

// The plate of the chosen move, filled: a 64x32 half, the other is flipped.
static const struct OamData sOamData_MoveSelector =
{
    .shape = SPRITE_SHAPE(64x32),
    .size = SPRITE_SIZE(64x32),
    .priority = 1,
};
static const union AnimCmd sSpriteAnim_MoveSelectorCursor[] = {
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_MoveSelectorMoved[] = {
    ANIMCMD_FRAME(32, 0),
    ANIMCMD_END
};
static const union AnimCmd *const sSpriteAnimTable_MoveSelector[] = {
    sSpriteAnim_MoveSelectorCursor,
    sSpriteAnim_MoveSelectorMoved,
};
static const u32 sMoveSelector_Gfx[] = INCBIN_U32("graphics/summary_screen/bw/move_select.4bpp.smol");
static const struct CompressedSpriteSheet sMoveSelectorSpriteSheet =
{
    .data = sMoveSelector_Gfx,
    .size = 2 * 64 * 32 / 2,
    .tag = TAG_MOVE_SELECTOR
};
static const struct SpriteTemplate sMoveSelectorSpriteTemplate =
{
    .tileTag = TAG_MOVE_SELECTOR,
    .paletteTag = TAG_MOVE_SELECTOR,
    .oam = &sOamData_MoveSelector,
    .anims = sSpriteAnimTable_MoveSelector,
};
static const struct OamData sOamData_StatusCondition =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x8),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};
static const union AnimCmd sSpriteAnim_StatusPoison[] = {
    ANIMCMD_FRAME(0, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusParalyzed[] = {
    ANIMCMD_FRAME(4, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusSleep[] = {
    ANIMCMD_FRAME(8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusFrozen[] = {
    ANIMCMD_FRAME(12, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusBurn[] = {
    ANIMCMD_FRAME(16, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusPokerus[] = {
    ANIMCMD_FRAME(20, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusFaint[] = {
    ANIMCMD_FRAME(24, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusFrostbite[] = {
    ANIMCMD_FRAME(28, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd *const sSpriteAnimTable_StatusCondition[] = {
    sSpriteAnim_StatusPoison,
    sSpriteAnim_StatusParalyzed,
    sSpriteAnim_StatusSleep,
    sSpriteAnim_StatusFrozen,
    sSpriteAnim_StatusBurn,
    sSpriteAnim_StatusPokerus,
    sSpriteAnim_StatusFaint,
    sSpriteAnim_StatusFrostbite,
};
static const struct CompressedSpriteSheet sStatusIconsSpriteSheet =
{
    .data = gStatusGfx_Icons,
    .size = 0x400,
    .tag = TAG_MON_STATUS
};
static const struct SpritePalette sStatusIconsSpritePalette =
{
    .data = gStatusPal_Icons,
    .tag = TAG_MON_STATUS
};
static const struct SpriteTemplate sSpriteTemplate_StatusCondition =
{
    .tileTag = TAG_MON_STATUS,
    .paletteTag = TAG_MON_STATUS,
    .oam = &sOamData_StatusCondition,
    .anims = sSpriteAnimTable_StatusCondition,
};
#if IS_HNS
static const u16 sMarkings_Pal[] = INCBIN_U16("graphics/summary_screen/hns/markings.gbapal");
#else
static const u16 sMarkings_Pal[] = INCGFX_U16("graphics/summary_screen/markings.pal", ".gbapal");
#endif

static const u32 sShinyStarObjTiles[] = INCBIN_U32("graphics/summary_screen/shiny_icon.4bpp.smol");
static const u16 sShinyStarObjPal[] = INCBIN_U16("graphics/summary_screen/heart.gbapal");

static const struct OamData sShinyStarObjOamData =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 1,
};

static const union AnimCmd sShinyStarObjAnim0[] = {
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END,
};

static const union AnimCmd *const sShinyStarObjAnimTable[] = {
    sShinyStarObjAnim0,
};

// The alpha mark (plan overworld-catch D9, phase 14) lives with the shiny
// star: same palette (its red 4 and dark 5), created, shown and destroyed
// together. Along the diagonal line, at the top left of the picture.
static const u32 sAlphaMarkObjTiles[] = INCBIN_U32("graphics/summary_screen/alpha_icon.4bpp");

#define SHINY_STAR_X 158
#define SHINY_STAR_Y 38
#define ALPHA_MARK_X 172
#define ALPHA_MARK_Y 49

struct ShinyStarObjData {
    struct Sprite *sprite;
    struct Sprite *alphaSprite;
    u16 tileTag, palTag;
};
static EWRAM_DATA struct ShinyStarObjData *sShinyStarObjData = NULL;

static const u32 sFriendshipIcon_Gfx[] = INCBIN_U32("graphics/summary_screen/heart.4bpp.smol");

static const u16 sFriendshipLevelToThreshold[FRIENDSHIP_LEVEL_COUNT] = { 0, 42, 85, 128, 170, 212, 250 };

static const struct OamData sOamData_FriendshipIcon =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 0, // in front of the mon sprite (mon uses subpriority 5, heart 0)
};

static const union AnimCmd sAnim_Friendship_0[] = { ANIMCMD_FRAME(0, 0), ANIMCMD_END };
static const union AnimCmd sAnim_Friendship_1[] = { ANIMCMD_FRAME(1, 0), ANIMCMD_END };
static const union AnimCmd sAnim_Friendship_2[] = { ANIMCMD_FRAME(2, 0), ANIMCMD_END };
static const union AnimCmd sAnim_Friendship_3[] = { ANIMCMD_FRAME(3, 0), ANIMCMD_END };
static const union AnimCmd sAnim_Friendship_4[] = { ANIMCMD_FRAME(4, 0), ANIMCMD_END };
static const union AnimCmd sAnim_Friendship_5[] = { ANIMCMD_FRAME(5, 0), ANIMCMD_END };
static const union AnimCmd sAnim_Friendship_6[] = { ANIMCMD_FRAME(6, 0), ANIMCMD_END };

static const union AnimCmd *const sAnimTable_FriendshipIcon[] =
{
    sAnim_Friendship_0,
    sAnim_Friendship_1,
    sAnim_Friendship_2,
    sAnim_Friendship_3,
    sAnim_Friendship_4,
    sAnim_Friendship_5,
    sAnim_Friendship_6,
};

static const struct SpriteTemplate sSpriteTemplate_FriendshipIcon =
{
    .tileTag = TAG_FRIENDSHIP_ICON,
    .paletteTag = TAG_FRIENDSHIP_ICON,
    .oam = &sOamData_FriendshipIcon,
    .anims = sAnimTable_FriendshipIcon,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_FriendshipIcon =
{
    .data = sFriendshipIcon_Gfx,
    .size = 7 * 32,
    .tag = TAG_FRIENDSHIP_ICON
};

static const struct SpritePalette sSpritePal_FriendshipIcon =
{
    .data = sShinyStarObjPal,
    .tag = TAG_FRIENDSHIP_ICON
};

static const u32 sPokerusCured_Gfx[] = INCBIN_U32("graphics/summary_screen/bw/pokerus_cured_icon.4bpp");
static const struct SpriteSheet sSpriteSheet_PokerusCured =
{
    .data = sPokerusCured_Gfx,
    .size = sizeof(sPokerusCured_Gfx),
    .tag = TAG_POKERUS_CURED
};

static const struct SpriteTemplate sSpriteTemplate_PokerusCured =
{
    .tileTag = TAG_POKERUS_CURED,
    .paletteTag = TAG_FRIENDSHIP_ICON, // in the heart's colors
    .oam = &sOamData_FriendshipIcon,
};

// code
static u8 ShowCategoryIcon(enum DamageCategory category)
{
    if (sMonSummaryScreen->categoryIconSpriteId == 0xFF)
        sMonSummaryScreen->categoryIconSpriteId = CreateSprite(&gSpriteTemplate_CategoryIcons, 223, 96, 0);

    gSprites[sMonSummaryScreen->categoryIconSpriteId].invisible = FALSE;
    StartSpriteAnim(&gSprites[sMonSummaryScreen->categoryIconSpriteId], category);
    return sMonSummaryScreen->categoryIconSpriteId;
}

static void DestroyCategoryIcon(void)
{
    if (sMonSummaryScreen->categoryIconSpriteId != 0xFF)
        DestroySprite(&gSprites[sMonSummaryScreen->categoryIconSpriteId]);
    sMonSummaryScreen->categoryIconSpriteId = 0xFF;
}

u32 GetAdjustedIvData(struct Pokemon *mon, u32 stat)
{
    if (P_SUMMARY_SCREEN_IV_HYPERTRAIN && GetMonData(mon, MON_DATA_HYPER_TRAINED_HP + stat))
        return MAX_PER_STAT_IVS;
    return GetMonData(mon, MON_DATA_HP_IV + stat);
}

void ShowPokemonSummaryScreen(u8 mode, void *mons, u8 monIndex, u8 maxMonIndex, void (*callback)(void))
{
    sMonSummaryScreen = AllocZeroed(sizeof(*sMonSummaryScreen));
    sMonSummaryScreen->mode = mode;
    if (monIndex == PC_MON_CHOSEN)
    {
        sMonSummaryScreen->monList.boxMons = GetBoxedMonPtr(gSpecialVar_MonBoxId, 0);
        sMonSummaryScreen->curMonIndex = gSpecialVar_MonBoxPos;
        sMonSummaryScreen->maxMonIndex = IN_BOX_COUNT - 1;
    }
    else
    {
        sMonSummaryScreen->monList.mons = mons;
        sMonSummaryScreen->curMonIndex = monIndex;
        sMonSummaryScreen->maxMonIndex = maxMonIndex;
    }
    sMonSummaryScreen->callback = callback;
    if (gInitialSummaryScreenCallback == NULL)
        gInitialSummaryScreenCallback = callback;

    if (mode == SUMMARY_MODE_BOX || monIndex == PC_MON_CHOSEN)
        sMonSummaryScreen->isBoxMon = TRUE;
    else
        sMonSummaryScreen->isBoxMon = FALSE;

    switch (mode)
    {
    case SUMMARY_MODE_NORMAL:
    case SUMMARY_MODE_BOX:
    case SUMMARY_MODE_BOX_CURSOR:
    case SUMMARY_MODE_RELEARNER_BATTLE:
    case SUMMARY_MODE_RELEARNER_CONTEST:
        sMonSummaryScreen->minPageIndex = 0;
        sMonSummaryScreen->maxPageIndex = PSS_PAGE_COUNT - 1;
        break;
    case SUMMARY_MODE_LOCK_MOVES:
        sMonSummaryScreen->minPageIndex = 0;
        sMonSummaryScreen->maxPageIndex = PSS_PAGE_COUNT - 1;
        sMonSummaryScreen->lockMovesFlag = TRUE;
        break;
    case SUMMARY_MODE_SELECT_MOVE:
        sMonSummaryScreen->minPageIndex = PSS_PAGE_BATTLE_MOVES;
        sMonSummaryScreen->maxPageIndex = PSS_PAGE_COUNT - 1;
        sMonSummaryScreen->lockMonFlag = TRUE;
        break;
    }

    if (mode == SUMMARY_MODE_RELEARNER_BATTLE)
        sMonSummaryScreen->currPageIndex = PSS_PAGE_BATTLE_MOVES;
    else if (mode == SUMMARY_MODE_RELEARNER_CONTEST)
        sMonSummaryScreen->currPageIndex = PSS_PAGE_CONTEST_MOVES;
    else
        sMonSummaryScreen->currPageIndex = sMonSummaryScreen->minPageIndex;

    sMonSummaryScreen->categoryIconSpriteId = 0xFF;
    SummaryScreen_SetAnimDelayTaskId(TASK_NONE);

    if (gMonSpritesGfxPtr == NULL)
        CreateMonSpritesGfxManager(MON_SPR_GFX_MANAGER_A, MON_SPR_GFX_MODE_NORMAL);

    if (ShouldShowMoveRelearner())
        TryUpdateRelearnType(TRY_SET_UPDATE);

    SetMainCallback2(CB2_InitSummaryScreen);
}

void ShowSelectMovePokemonSummaryScreen(struct Pokemon *mons, u8 monIndex, void (*callback)(void), u16 newMove)
{
    ShowPokemonSummaryScreen(SUMMARY_MODE_SELECT_MOVE, mons, monIndex, gPlayerPartyCount - 1, callback);
    sMonSummaryScreen->newMove = newMove;
}

static void RunIdleAnim(void);

static void MainCB2(void)
{
    RunTasks();
    RunIdleAnim();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlank(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_InitSummaryScreen(void)
{
    while (MenuHelpers_ShouldWaitForLinkRecv() != TRUE && LoadGraphics() != TRUE && MenuHelpers_IsLinkActive() != TRUE);
}

static bool8 LoadGraphics(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ResetVramOamAndBgCntRegs();
        ClearScheduledBgCopiesToVram();
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 2:
        ResetPaletteFade();
        gPaletteFade.bufferTransferDisabled = 1;
        gMain.state++;
        break;
    case 3:
        ResetSpriteData();
        gMain.state++;
        break;
    case 4:
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 5:
        InitBGs();
        sMonSummaryScreen->switchCounter = 0;
        gMain.state++;
        break;
    case 6:
        if (DecompressGraphics() != FALSE)
            gMain.state++;
        break;
    case 7:
        ResetWindows();
        gMain.state++;
        break;
    case 8:
        gMain.state++;
        break;
    case 9:
        CopyMonToSummaryStruct(&sMonSummaryScreen->currentMon);
        sMonSummaryScreen->switchCounter = 0;
        gMain.state++;
        break;
    case 10:
        if (ExtractMonDataToSummaryStruct(&sMonSummaryScreen->currentMon) != 0)
            gMain.state++;
        break;
    case 11:
        UpdateRelearnAvailability();
        PrintMonInfo();
        gMain.state++;
        break;
    case 12:
        TryUpdateRelearnType(TRY_SET_UPDATE);
        PrintHeader();
        DrawPagination();
        gMain.state++;
        break;
    case 13:
        PrintPageSpecificText(sMonSummaryScreen->currPageIndex);
        gMain.state++;
        break;
    case 14:
        SetDefaultTilemaps();
        gMain.state++;
        break;
    case 15:
        PutPageWindowTilemaps(sMonSummaryScreen->currPageIndex);
        gMain.state++;
        break;
    case 16:
        ResetSpriteIds();
        CreateMoveTypeIcons();
        sMonSummaryScreen->switchCounter = 0;
        gMain.state++;
        break;
    case 17:
        sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MON] = LoadMonGfxAndSprite(&sMonSummaryScreen->currentMon, &sMonSummaryScreen->switchCounter);
        if (sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MON] != SPRITE_NONE)
        {
            sMonSummaryScreen->switchCounter = 0;
            gMain.state++;
        }
        break;
    case 18:
        CreateMonShadowSprite();
        CreateMonMarkingsSprite(&sMonSummaryScreen->currentMon);
        gMain.state++;
        break;
    case 19:
        CreateCaughtBallSprite(&sMonSummaryScreen->currentMon);
        CreateShinyStarObj(TAG_SHINY_STAR_TILE, TAG_SHINY_STAR_PAL);
        ShowShinyStarObjIfMonShiny();
        gMain.state++;
        break;
    case 20:
        CreateSetStatusSprite();
        gMain.state++;
        break;
    case 21:
        SetTypeIcons();
        SetFriendshipSprite();
        SetInfoPageIcons();
        gMain.state++;
        break;
    case 22:
        if (sMonSummaryScreen->mode != SUMMARY_MODE_SELECT_MOVE)
            CreateTask(Task_HandleInput, 0);
        else
            CreateTask(Task_SetHandleReplaceMoveInput, 0);
        gMain.state++;
        break;
    case 23:
        BlendPalettes(PALETTES_ALL, 16, 0);
        gMain.state++;
        break;
    case 24:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gPaletteFade.bufferTransferDisabled = 0;
        gMain.state++;
        break;
    default:
        SetVBlankCallback(VBlank);
        SetMainCallback2(MainCB2);
        return TRUE;
    }
    return FALSE;
}

static void InitBGs(void)
{
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    SetBgTilemapBuffer(1, sMonSummaryScreen->popupTilemaps[GetPopupOfPage()]);
    SetBgTilemapBuffer(2, sMonSummaryScreen->pageTilemaps[sMonSummaryScreen->currPageIndex]);
    SetBgTilemapBuffer(3, sMonSummaryScreen->backgroundTilemap);
    ResetAllBgsCoordinates();
    ScheduleBgCopyTilemapToVram(1);
    ScheduleBgCopyTilemapToVram(2);
    ScheduleBgCopyTilemapToVram(3);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    // Only the shadow of the picture is blended (ST_OAM_OBJ_BLEND).
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_EFFECT_NONE | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(7, 9));
    SetGpuReg(REG_OFFSET_MOSAIC, 0);
    ShowBg(0);
    HideBg(1);
    ShowBg(2);
    ShowBg(3);
}

// The colors come from the kit's palette, so COLOR and DARK UI need nothing
// here: the mixes are the ones of the approved mockups (bw_layer() in
// docs/plans/ui-restyle/mockup.py).
void SummaryScreen_GetPalettes(u16 *page, u16 *text)
{
    bool32 dark = IsDarkUiEnabled();

    UiKit_GetPalette(text);
    page[0] = text[UI_KIT_PAGE];
    page[PSS_COLOR_PAPER] = dark ? MixUiThemeColor(text[UI_KIT_PAGE], text[UI_KIT_TAB_LIGHT], 4) : text[UI_KIT_PAGE];
    page[PSS_COLOR_PAPER_LINE] = MixUiThemeColor(page[PSS_COLOR_PAPER], text[UI_KIT_SHADOW], 5);
    page[PSS_COLOR_PAPER_LINE_DARK] = text[UI_KIT_SHADOW];
    page[PSS_COLOR_PAPER_LINE_DARKER] = MixUiThemeColor(text[UI_KIT_SHADOW], text[UI_KIT_TAB], 3);
    page[PSS_COLOR_EDGE] = text[dark ? UI_KIT_GLOW : UI_KIT_BAND_LIT];
    page[PSS_COLOR_LABEL] = text[UI_KIT_WHITE];
    page[PSS_COLOR_PILL] = MixUiThemeColor(text[UI_KIT_TAB], text[UI_KIT_WHITE], 3);
    page[PSS_COLOR_PILL_DARK] = MixUiThemeColor(text[UI_KIT_TAB], text[UI_KIT_WHITE], 2);
    page[PSS_COLOR_EDGE_DIM] = text[UI_KIT_BAND_LOW];
    page[PSS_COLOR_BORDER] = MixUiThemeColor(text[UI_KIT_TAB], text[UI_KIT_WHITE], 1);
    page[PSS_COLOR_FILL] = text[UI_KIT_GLOW];
    page[PSS_COLOR_PANEL] = text[UI_KIT_TAB];
    page[PSS_COLOR_SQUARE] = dark ? text[UI_KIT_BASE] : MixUiThemeColor(text[UI_KIT_PAGE], text[UI_KIT_SHADOW], 4);
    page[PSS_COLOR_SQUARE_LINE] = text[dark ? UI_KIT_TAB : UI_KIT_SHADOW];
    page[PSS_COLOR_HEADER] = text[UI_KIT_BASE];

    // The same meaning in every theme, a shade for each paper.
    text[SUMMARY_TEXT_RED] = dark ? RGB(31, 15, 14) : RGB(26, 6, 6);
    text[SUMMARY_TEXT_BLUE] = dark ? RGB(14, 21, 31) : RGB(6, 13, 28);
    // On the plates, dark or in the color of the theme.
    text[SUMMARY_TEXT_PP_HALF] = RGB(31, 31, 12);
    text[SUMMARY_TEXT_PP_FEW] = RGB(31, 23, 9);
    text[SUMMARY_TEXT_PP_NONE] = RGB(31, 18, 18);
}

void SummaryScreen_LoadPalettes(void)
{
    u16 page[16], text[UI_KIT_COLOR_COUNT];

    SummaryScreen_GetPalettes(page, text);
    LoadPalette(page, BG_PLTT_ID(PSS_PAL_PAGE), sizeof(page));
    LoadPalette(page, BG_PLTT_ID(PSS_PAL_HP_BAR), sizeof(page));
    LoadPalette(text, BG_PLTT_ID(PSS_PAL_TEXT), sizeof(text));
    page[PSS_COLOR_FILL] = RGB(11, 21, 31);
    LoadPalette(page, BG_PLTT_ID(PSS_PAL_EXP_BAR), sizeof(page));
    // Appeal and jam, the red and the blue of the contest hearts.
    page[PSS_COLOR_FILL] = RGB(28, 8, 8);
    page[PSS_COLOR_EDGE_DIM] = RGB(7, 17, 28);
    LoadPalette(page, BG_PLTT_ID(PSS_PAL_HEARTS), sizeof(page));

    // The filled plate of the chosen move, and of the one it swaps with.
    page[1] = text[UI_KIT_BAND_LOW];
    UiKit_GetPalette(text);
    page[2] = page[1];
    page[1] = text[UI_KIT_BAND_LIT];
    page[3] = MixUiThemeColor(text[UI_KIT_TAB], text[UI_KIT_WHITE], 3);
    page[4] = MixUiThemeColor(text[UI_KIT_TAB], text[UI_KIT_WHITE], 2);
    LoadSpritePalette(&(struct SpritePalette){ page, TAG_MOVE_SELECTOR });

    CpuFill16(text[UI_KIT_BASE], page, sizeof(page));
    LoadSpritePalette(&(struct SpritePalette){ page, TAG_MON_SHADOW });
}

static bool8 DecompressGraphics(void)
{
    u32 i;

    switch (sMonSummaryScreen->switchCounter)
    {
    case 0:
        ResetTempTileDataBuffers();
        DecompressAndCopyTileDataToVram(2, sTiles_Gfx, 0, 0, 0);
        sMonSummaryScreen->switchCounter++;
        break;
    case 1:
        if (FreeTempTileDataBuffersIfPossible() != 1)
        {
            DecompressDataWithHeaderWram(sBackground_Tilemap, sMonSummaryScreen->backgroundTilemap);
            sMonSummaryScreen->switchCounter++;
        }
        break;
    case 2:
        for (i = 0; i < PSS_PAGE_COUNT; i++)
            DecompressDataWithHeaderWram(sPageTilemaps[i], sMonSummaryScreen->pageTilemaps[i]);
        sMonSummaryScreen->switchCounter++;
        break;
    case 3:
        for (i = 0; i < PSS_POPUP_COUNT; i++)
            DecompressDataWithHeaderWram(sPopupTilemaps[i], sMonSummaryScreen->popupTilemaps[i]);
        sMonSummaryScreen->switchCounter++;
        break;
    case 4:
        SummaryScreen_LoadPalettes();
        sMonSummaryScreen->switchCounter++;
        break;
    case 5:
        LoadCompressedSpriteSheet(&gSpriteSheet_MoveTypes);
        LoadPalette(gMoveTypes_Pal, OBJ_PLTT_ID(13), 3 * PLTT_SIZE_4BPP);
        sMonSummaryScreen->switchCounter++;
        break;
    case 6:
        LoadCompressedSpriteSheet(&sMoveSelectorSpriteSheet);
        LoadCompressedSpriteSheet(&sStatusIconsSpriteSheet);
        LoadSpritePalette(&sStatusIconsSpritePalette);
        sMonSummaryScreen->switchCounter++;
        break;
    case 7:
        LoadCompressedSpriteSheet(&gSpriteSheet_CategoryIcons);
        LoadSpritePalette(&gSpritePal_CategoryIcons);
        LoadCompressedSpriteSheet(&sSpriteSheet_FriendshipIcon);
        LoadSpritePalette(&sSpritePal_FriendshipIcon);
        LoadSpriteSheet(&sSpriteSheet_PokerusCured);
        sMonSummaryScreen->switchCounter = 0;
        return TRUE;
    }
    return FALSE;
}

static struct BoxPokemon *GetCurrentBoxmon(void)
{
    if (sMonSummaryScreen->isBoxMon)
        return &sMonSummaryScreen->monList.boxMons[sMonSummaryScreen->curMonIndex];
    return &sMonSummaryScreen->monList.mons[sMonSummaryScreen->curMonIndex].box;
}

static void CopyMonToSummaryStruct(struct Pokemon *mon)
{
    if (!sMonSummaryScreen->isBoxMon)
    {
        struct Pokemon *partyMon = sMonSummaryScreen->monList.mons;
        *mon = partyMon[sMonSummaryScreen->curMonIndex];
    }
    else
    {
        struct BoxPokemon *boxMon = sMonSummaryScreen->monList.boxMons;
        BoxMonToMon(&boxMon[sMonSummaryScreen->curMonIndex], mon);
    }
}

static bool8 ExtractMonDataToSummaryStruct(struct Pokemon *mon)
{
    u32 i;
    struct PokeSummary *sum = &sMonSummaryScreen->summary;
    // Spread the data extraction over multiple frames.
    switch (sMonSummaryScreen->switchCounter)
    {
    case 0:
        sum->species = GetMonData(mon, MON_DATA_SPECIES);
        sum->species2 = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
        sum->exp = GetMonData(mon, MON_DATA_EXP);
        sum->level = GetMonData(mon, MON_DATA_LEVEL);
        sum->abilityNum = GetMonData(mon, MON_DATA_ABILITY_NUM);
        sum->item = GetMonData(mon, MON_DATA_HELD_ITEM);
        sum->pid = GetMonData(mon, MON_DATA_PERSONALITY);
        sum->sanity = GetMonData(mon, MON_DATA_SANITY_IS_BAD_EGG);

        if (sum->sanity)
            sum->isEgg = TRUE;
        else
            sum->isEgg = GetMonData(mon, MON_DATA_IS_EGG);

        break;
    case 1:
        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            sum->moves[i] = GetMonData(mon, MON_DATA_MOVE1+i);
            sum->pp[i] = GetMonData(mon, MON_DATA_PP1+i);
        }
        sum->ppBonuses = GetMonData(mon, MON_DATA_PP_BONUSES);
        break;
    case 2:
        ExtractMonSkillStatsData(mon, sum);
        break;
    case 3:
        GetMonData(mon, MON_DATA_OT_NAME, sum->OTName);
        ConvertInternationalString(sum->OTName, GetMonData(mon, MON_DATA_LANGUAGE));
        sum->ailment = GetMonAilment(mon);
        sum->OTGender = GetMonData(mon, MON_DATA_OT_GENDER);
        sum->OTID = GetMonData(mon, MON_DATA_OT_ID);
        sum->metLocation = GetMonData(mon, MON_DATA_MET_LOCATION);
        sum->metLevel = GetMonData(mon, MON_DATA_MET_LEVEL);
        sum->metGame = GetMonData(mon, MON_DATA_MET_GAME);
        sum->friendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
        break;
    default:
        sum->ribbonCount = GetMonData(mon, MON_DATA_RIBBON_COUNT);
        sum->teraType = GetMonData(mon, MON_DATA_TERA_TYPE);
        sum->isShiny = GetMonData(mon, MON_DATA_IS_SHINY);
        return TRUE;
    }
    sMonSummaryScreen->switchCounter++;
    return FALSE;
}

static void SetDefaultTilemaps(void)
{
    DrawHPBar();
    DrawExperienceProgressBar();
    if (sMonSummaryScreen->mode == SUMMARY_MODE_SELECT_MOVE)
    {
        DrawContestMoveHearts(sMonSummaryScreen->summary.moves[sMonSummaryScreen->firstMoveIndex]);
        DrawFifthMovePlate(TRUE);
        ShowMovePopup();
        FinishMovePopup(); // it comes in with the screen
    }
}

static void FreeSummaryScreen(void)
{
    FreeAllWindowBuffers();
    // MainCB2 has a frame to finish after the task that comes here.
    FREE_AND_SET_NULL(sMonSummaryScreen);
}

static bool8 CanShowPokedexForCurrentMon(void)
{
    if (sMonSummaryScreen->mode == SUMMARY_MODE_LOCK_MOVES)
        return FALSE;
    return !sMonSummaryScreen->summary.isEgg && FlagGet(FLAG_SYS_POKEDEX_GET) == TRUE;
}

static void CB2_ReturnToSummaryFromPokedex(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    // Re-show the summary screen using saved parameters
    ShowPokemonSummaryScreen(sSavedSummaryMode, sSavedMonList, sSavedCurMonIndex, sSavedMaxMonIndex, sSavedCallback);
}

static void Task_OpenPokedexFromSummary(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u16 species = sMonSummaryScreen->summary.species;
        
        // Save summary screen state before cleaning up
        sSavedSummaryMode = sMonSummaryScreen->mode;
        sSavedMonList = sMonSummaryScreen->monList.mons;
        sSavedCurMonIndex = sMonSummaryScreen->curMonIndex;
        sSavedMaxMonIndex = sMonSummaryScreen->maxMonIndex;
        sSavedCallback = sMonSummaryScreen->callback;
        
        // Clean up summary screen resources
        gLastViewedMonIndex = sMonSummaryScreen->curMonIndex;
        SummaryScreen_DestroyAnimDelayTask();
        ResetSpriteData();
        DestroyShinyStarObj();
        FreeAllSpritePalettes();
        StopCryAndClearCrySongs();
        if (gMonSpritesGfxPtr == NULL)
            DestroyMonSpritesGfxManager(MON_SPR_GFX_MANAGER_A);
        FreeSummaryScreen();
        DestroyTask(taskId);
        
        // Open the Pokédex info screen for this specific Pokémon
        OpenPokedexInfoScreen(species, CB2_ReturnToSummaryFromPokedex);
    }
}

static void Task_ShowPokedexEntryFromSummary(u8 taskId)
{
    // Only open Pokedex if not an egg and player has Pokedex
    if (CanShowPokedexForCurrentMon())
    {
        PlaySE(SE_SELECT);
        StopPokemonAnimations();
        // Begin fade out and set task to open Pokedex after cleanup
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_OpenPokedexFromSummary;
    }
}

static void BeginCloseSummaryScreen(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = CloseSummaryScreen;
}

static void CreateShinyStarObj(u16 tileTag, u16 palTag)
{
    if (sShinyStarObjData != NULL)
        return;

    sShinyStarObjData = AllocZeroed(sizeof(*sShinyStarObjData));
    if (sShinyStarObjData == NULL)
        return;

    struct CompressedSpriteSheet sheet = {
        .data = sShinyStarObjTiles,
        .size = 0x20 * 2,
        .tag  = tileTag,
    };
    struct SpritePalette pal = { .data = sShinyStarObjPal, .tag = palTag };
    struct SpriteTemplate tmpl = {
        .tileTag = tileTag,
        .paletteTag = palTag,
        .oam = &sShinyStarObjOamData,
        .anims = sShinyStarObjAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy,
    };

    LoadCompressedSpriteSheet(&sheet);
    LoadSpritePalette(&pal);

    u8 spriteId = CreateSprite(&tmpl, SHINY_STAR_X, SHINY_STAR_Y, 0);
    sShinyStarObjData->sprite = &gSprites[spriteId];
    sShinyStarObjData->tileTag = tileTag;
    sShinyStarObjData->palTag  = palTag;
    sShinyStarObjData->sprite->invisible = TRUE;

    struct SpriteSheet alphaSheet = {
        .data = sAlphaMarkObjTiles,
        .size = sizeof(sAlphaMarkObjTiles),
        .tag  = TAG_ALPHA_MARK_TILE,
    };
    tmpl.tileTag = TAG_ALPHA_MARK_TILE;
    LoadSpriteSheet(&alphaSheet);
    spriteId = CreateSprite(&tmpl, ALPHA_MARK_X, ALPHA_MARK_Y, 0);
    if (spriteId != MAX_SPRITES)
    {
        sShinyStarObjData->alphaSprite = &gSprites[spriteId];
        sShinyStarObjData->alphaSprite->invisible = TRUE;
    }
}

static void DestroyShinyStarObj(void)
{
    if (sShinyStarObjData == NULL)
        return;

    // Before the star: DestroySpriteAndFreeResources frees the shared palette.
    if (sShinyStarObjData->alphaSprite != NULL)
    {
        DestroySprite(sShinyStarObjData->alphaSprite);
        FreeSpriteTilesByTag(TAG_ALPHA_MARK_TILE);
    }
    if (sShinyStarObjData->sprite != NULL)
        DestroySpriteAndFreeResources(sShinyStarObjData->sprite);

    Free(sShinyStarObjData);
    sShinyStarObjData = NULL;
}

static void ShowShinyStarObjIfMonShiny(void)
{
    if (sShinyStarObjData == NULL || sShinyStarObjData->sprite == NULL)
        return;

    if (IsMonShiny(&sMonSummaryScreen->currentMon))
    {
        sShinyStarObjData->sprite->invisible = FALSE;
    }
    else
    {
        sShinyStarObjData->sprite->invisible = TRUE;
    }

    if (sShinyStarObjData->alphaSprite != NULL)
        sShinyStarObjData->alphaSprite->invisible = !GetMonData(&sMonSummaryScreen->currentMon, MON_DATA_IS_ALPHA);
}

static void SetFriendshipSprite(void)
{
    u8 *spriteId = &sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_FRIENDSHIP];
    u16 friendship = GetMonData(&sMonSummaryScreen->currentMon, MON_DATA_FRIENDSHIP);
    u8 level = 0;

    while (level + 1 < FRIENDSHIP_LEVEL_COUNT
        && friendship >= sFriendshipLevelToThreshold[level + 1])
    {
        level++;
    }

    if (*spriteId == SPRITE_NONE)
        *spriteId = CreateSprite(&sSpriteTemplate_FriendshipIcon, 153, 25, 0);

    StartSpriteAnim(&gSprites[*spriteId], level);
    SetSpriteInvisibility(SPRITE_ARR_ID_FRIENDSHIP, FALSE);
}

static void CloseSummaryScreen(u8 taskId)
{
    if (MenuHelpers_ShouldWaitForLinkRecv() != TRUE && !gPaletteFade.active)
    {
        if (sMonSummaryScreen->callback == gInitialSummaryScreenCallback)
            gInitialSummaryScreenCallback = NULL;
        SetMainCallback2(sMonSummaryScreen->callback);
        gLastViewedMonIndex = sMonSummaryScreen->curMonIndex;
        SummaryScreen_DestroyAnimDelayTask();
        ResetSpriteData();
        DestroyShinyStarObj();
        FreeAllSpritePalettes();
        StopCryAndClearCrySongs();
        m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 0x100);
        if (gMonSpritesGfxPtr == NULL)
            DestroyMonSpritesGfxManager(MON_SPR_GFX_MANAGER_A);
        FreeSummaryScreen();
        DestroyTask(taskId);
    }
}

static void Task_HandleInput(u8 taskId)
{
    if (MenuHelpers_ShouldWaitForLinkRecv() != TRUE && !gPaletteFade.active)
    {
        if (JOY_NEW(DPAD_UP))
        {
            ChangeSummaryPokemon(taskId, -1);
        }
        else if (JOY_NEW(DPAD_DOWN))
        {
            ChangeSummaryPokemon(taskId, 1);
        }
        else if (JOY_NEW(DPAD_LEFT))
        {
            ChangePage(taskId, -1);
        }
        else if (JOY_NEW(DPAD_RIGHT))
        {
            ChangePage(taskId, 1);
        }
        else if (JOY_NEW(A_BUTTON))
        {
            if (sMonSummaryScreen->currPageIndex == PSS_PAGE_BATTLE_MOVES
                        || sMonSummaryScreen->currPageIndex == PSS_PAGE_CONTEST_MOVES)
            {
                PlaySE(SE_SELECT);
                SwitchToMoveSelection(taskId);
            }
            else if (sMonSummaryScreen->currPageIndex == PSS_PAGE_INFO
                  || (sMonSummaryScreen->currPageIndex == PSS_PAGE_SKILLS && gSaveBlock2Ptr->optionsButtonMode != OPTIONS_BUTTON_MODE_L_EQUALS_A))
            {
                Task_ShowPokedexEntryFromSummary(taskId);
            }
        }
        else if (JOY_NEW(B_BUTTON))
        {
            StopPokemonAnimations();
            PlaySE(SE_SELECT);
            BeginCloseSummaryScreen(taskId);
        }
        else if (JOY_NEW(START_BUTTON))
        {
            if (sMonSummaryScreen->currPageIndex == PSS_PAGE_SKILLS)
            {
                ShowMonSkillsInfo(taskId, SUMMARY_SKILLS_MODE_STATS);
                PlaySE(SE_SELECT);
            }
            else if (IsOnRelearnerMovesPage() && ShouldShowMoveRelearner())
            {
                OpenMoveRelearnerFromSummary(taskId);
            }
        }
        else if (JOY_NEW(R_BUTTON))
        {
            if (sMonSummaryScreen->currPageIndex == PSS_PAGE_SKILLS)
            {
                ShowMonSkillsInfo(taskId, SUMMARY_SKILLS_MODE_IVS);
                PlaySE(SE_SELECT);
            }
        }
        else if (JOY_NEW(L_BUTTON))
        {
            if (sMonSummaryScreen->currPageIndex == PSS_PAGE_SKILLS)
            {
                ShowMonSkillsInfo(taskId, SUMMARY_SKILLS_MODE_EVS);
                PlaySE(SE_SELECT);
            }
        }
    }
}

// Battle moves page only, as in Soulgold. Opening the relearner from the
// contest page puts it in RELEARN_MODE_PSS_PAGE_CONTEST_MOVES, which swaps the
// info panel for the contest one - Soulgold never reaches that state and
// hardcodes showContestInfo to FALSE. It also stays out of battle and out of
// the move-selection modes, where the screen is a chooser and leaving it would
// strand the caller.
static bool32 IsOnRelearnerMovesPage(void)
{
    return (P_SUMMARY_SCREEN_MOVE_RELEARNER
         && !gMain.inBattle
         && sMonSummaryScreen->mode != SUMMARY_MODE_SELECT_MOVE
         && sMonSummaryScreen->currPageIndex == PSS_PAGE_BATTLE_MOVES);
}

// RELEARN_MODE_PSS_PAGE_BATTLE_MOVES and _CONTEST_MOVES are deliberately 2 and
// 3 so they line up with the page indices; see constants/move_relearner.h. The
// box variants are separate values, so they are mapped rather than offset.
static void OpenMoveRelearnerFromSummary(u8 taskId)
{
    sMonSummaryScreen->callback = CB2_InitLearnMove;

    // Always open on the first category with moves, in cycle order.
    gMoveRelearnerState = MOVE_RELEARNER_LEVEL_UP_MOVES;
    TryUpdateRelearnType(TRY_SET_UPDATE);

    if (sMonSummaryScreen->isBoxMon)
    {
        gRelearnMode = RELEARN_MODE_BOX_PSS_PAGE_BATTLE_MOVES;
        gSpecialVar_0x8004 = PC_MON_CHOSEN;
        gSpecialVar_MonBoxPos = sMonSummaryScreen->curMonIndex;
        gSpecialVar_MonBoxId = StorageGetCurrentBox();
    }
    else
    {
        gRelearnMode = RELEARN_MODE_PSS_PAGE_BATTLE_MOVES;
        gSpecialVar_0x8004 = sMonSummaryScreen->curMonIndex;
        gSpecialVar_MonBoxPos = sMonSummaryScreen->curMonIndex;
    }

    StopPokemonAnimations();
    PlaySE(SE_SELECT);
    BeginCloseSummaryScreen(taskId);
}

static void ShowMonSkillsInfo(u8 taskId, s16 mode)
{
    struct PokeSummary *sum = &sMonSummaryScreen->summary;
    struct Pokemon *mon = &sMonSummaryScreen->currentMon;

    if (mode == SUMMARY_SKILLS_MODE_STATS)
        ExtractMonSkillStatsData(mon, sum);
    else if (mode == SUMMARY_SKILLS_MODE_IVS)
        ExtractMonSkillIvData(mon, sum);
    else if (mode == SUMMARY_SKILLS_MODE_EVS)
        ExtractMonSkillEvData(mon, sum);

    sMonSummaryScreen->skillsPageMode = mode;
    FillWindowPixelBuffer(sMonSummaryScreen->windowIds[PSS_DATA_WINDOW_SKILLS_STATS], PIXEL_FILL(0));
    PrintStats();
    PrintHeader();
    gTasks[taskId].func = Task_HandleInput;
}

void ExtractMonSkillStatsData(struct Pokemon *mon, struct PokeSummary *sum)
{
    sum->nature = GetNature(mon);
    sum->mintNature = GetMonData(mon, MON_DATA_HIDDEN_NATURE);
    sum->currentHP = GetMonData(mon, MON_DATA_HP);
    sum->maxHP = GetMonData(mon, MON_DATA_MAX_HP);
    sum->atk = GetMonData(mon, MON_DATA_ATK);
    sum->def = GetMonData(mon, MON_DATA_DEF);
    sum->spatk = GetMonData(mon, MON_DATA_SPATK);
    sum->spdef = GetMonData(mon, MON_DATA_SPDEF);
    sum->speed = GetMonData(mon, MON_DATA_SPEED);
}

void ExtractMonSkillIvData(struct Pokemon *mon, struct PokeSummary *sum)
{
    sum->currentHP = GetAdjustedIvData(mon, STAT_HP);
    sum->atk = GetAdjustedIvData(mon, STAT_ATK);
    sum->def =  GetAdjustedIvData(mon, STAT_DEF);
    sum->spatk = GetAdjustedIvData(mon, STAT_SPATK);
    sum->spdef = GetAdjustedIvData(mon, STAT_SPDEF);
    sum->speed = GetAdjustedIvData(mon, STAT_SPEED);
}

void ExtractMonSkillEvData(struct Pokemon *mon, struct PokeSummary *sum)
{
    sum->currentHP = GetMonData(mon, MON_DATA_HP_EV);
    sum->atk = GetMonData(mon, MON_DATA_ATK_EV);
    sum->def = GetMonData(mon, MON_DATA_DEF_EV);
    sum->spatk = GetMonData(mon, MON_DATA_SPATK_EV);
    sum->spdef = GetMonData(mon, MON_DATA_SPDEF_EV);
    sum->speed = GetMonData(mon, MON_DATA_SPEED_EV);
}

bool32 HasAnyRelearnableMoves(enum MoveRelearnerStates state)
{
    return CanBoxMonRelearnMoves(GetCurrentBoxmon(), state);
}

// Called once whenever a mon is loaded into the screen. Everything else reads
// the cache, because HasAnyRelearnableMoves() for the machine state walks every
// TM and asks the bag about each one. Ported from Soulgold.
static void UpdateRelearnAvailability(void)
{
    for (enum MoveRelearnerStates state = MOVE_RELEARNER_LEVEL_UP_MOVES; state < MOVE_RELEARNER_COUNT; state++)
        sMonSummaryScreen->hasRelearnableMovesByState[state] = FALSE;

    sMonSummaryScreen->hasRelearnableMoves = FALSE;

    if (!P_SUMMARY_SCREEN_MOVE_RELEARNER
        || sMonSummaryScreen->lockMovesFlag
        || sMonSummaryScreen->mode == SUMMARY_MODE_BOX_CURSOR
        || InBattleFactory()
        || InSlateportBattleTent())
        return;

    for (enum MoveRelearnerStates state = MOVE_RELEARNER_LEVEL_UP_MOVES; state < MOVE_RELEARNER_COUNT; state++)
    {
        if (!CheckRelearnerStateFlag(state))
            continue;

        sMonSummaryScreen->hasRelearnableMovesByState[state] = HasAnyRelearnableMoves(state);
        if (sMonSummaryScreen->hasRelearnableMovesByState[state])
            sMonSummaryScreen->hasRelearnableMoves = TRUE;
    }
}

static bool32 HasCachedRelearnableMoves(enum MoveRelearnerStates state)
{
    if (state >= MOVE_RELEARNER_COUNT)
        return FALSE;

    return sMonSummaryScreen->hasRelearnableMovesByState[state];
}

// The order START tries the categories in (first one with moves wins).
static const enum MoveRelearnerStates sRelearnerStateCycle[] =
{
    MOVE_RELEARNER_LEVEL_UP_MOVES,
    MOVE_RELEARNER_TUTOR_MOVES,
    MOVE_RELEARNER_EGG_MOVES,
    MOVE_RELEARNER_TM_MOVES,
};

static enum MoveRelearnerStates GetNextRelearnerState(enum MoveRelearnerStates state, enum IncrDecrUpdateValues delta)
{
    u32 currentIndex = 0;

    for (u32 i = 0; i < ARRAY_COUNT(sRelearnerStateCycle); i++)
    {
        if (sRelearnerStateCycle[i] == state)
        {
            currentIndex = i;
            break;
        }
    }

    if (delta == TRY_DECREMENT)
        return sRelearnerStateCycle[(currentIndex + ARRAY_COUNT(sRelearnerStateCycle) - 1) % ARRAY_COUNT(sRelearnerStateCycle)];

    return sRelearnerStateCycle[(currentIndex + 1) % ARRAY_COUNT(sRelearnerStateCycle)];
}

bool32 CheckRelearnerStateFlag(enum MoveRelearnerStates state)
{
    // Egg and tutor moves are paid for (flags set by the two Move Masters),
    // whatever P_ENABLE_MOVE_RELEARNERS says. Soulgold does the same.
    if (state == MOVE_RELEARNER_EGG_MOVES)
        return FlagGet(P_FLAG_EGG_MOVES);
    if (state == MOVE_RELEARNER_TUTOR_MOVES)
        return FlagGet(P_FLAG_TUTOR_MOVES);

    if (P_ENABLE_MOVE_RELEARNERS)
        return TRUE;

    switch (state)
    {
    case MOVE_RELEARNER_LEVEL_UP_MOVES:
        return TRUE;
    case MOVE_RELEARNER_EGG_MOVES:
        return FlagGet(P_FLAG_EGG_MOVES);
    case MOVE_RELEARNER_TM_MOVES:
        return P_TM_MOVES_RELEARNER;
    case MOVE_RELEARNER_TUTOR_MOVES:
        return FlagGet(P_FLAG_TUTOR_MOVES);
    default:
        return FALSE;
    }
}

static void TryUpdateRelearnType(enum IncrDecrUpdateValues delta)
{
    bool32 hasRelearnableMoves = FALSE;
    enum MoveRelearnerStates state = gMoveRelearnerState;
    u32 i;

    // just in case everything is off, default to level up moves
    if ((!P_ENABLE_MOVE_RELEARNERS
        && !P_TM_MOVES_RELEARNER
        && !FlagGet(P_FLAG_EGG_MOVES)
        && !FlagGet(P_FLAG_TUTOR_MOVES)))
    {
        gMoveRelearnerState = MOVE_RELEARNER_LEVEL_UP_MOVES;
        sMonSummaryScreen->hasRelearnableMoves = HasCachedRelearnableMoves(MOVE_RELEARNER_LEVEL_UP_MOVES);
        return;
    }

    if (delta == TRY_SET_UPDATE && HasCachedRelearnableMoves(gMoveRelearnerState))
    {
        sMonSummaryScreen->hasRelearnableMoves = TRUE;
        return;
    }

    if (delta == TRY_SET_UPDATE)
        delta = TRY_INCREMENT;

    for (i = 0; i < ARRAY_COUNT(sRelearnerStateCycle); i++)
    {
        state = GetNextRelearnerState(state, delta);
        if (!CheckRelearnerStateFlag(state))
            continue;

        hasRelearnableMoves = HasCachedRelearnableMoves(state);
        if (hasRelearnableMoves)
        {
            gMoveRelearnerState = state;
            sMonSummaryScreen->hasRelearnableMoves = hasRelearnableMoves;
            return;
        }
    }

    sMonSummaryScreen->hasRelearnableMoves = FALSE;
}

static void ChangeSummaryPokemon(u8 taskId, s8 delta)
{
    s8 monId;

    if (!sMonSummaryScreen->lockMonFlag)
    {
        if (sMonSummaryScreen->isBoxMon == TRUE)
        {
            if (sMonSummaryScreen->currPageIndex != PSS_PAGE_INFO)
            {
                if (delta == 1)
                    delta = 0;
                else
                    delta = 2;
            }
            else
            {
                if (delta == 1)
                    delta = 1;
                else
                    delta = 3;
            }
            monId = AdvanceStorageMonIndex(sMonSummaryScreen->monList.boxMons, sMonSummaryScreen->curMonIndex, sMonSummaryScreen->maxMonIndex, delta);
        }
        else if (IsMultiBattle() == TRUE)
        {
            monId = AdvanceMultiBattleMonIndex(delta);
        }
        else
        {
            monId = AdvanceMonIndex(delta);
        }

        if (monId != -1)
        {
            PlaySE(SE_SELECT);
            sMonSummaryScreen->curMonIndex = monId;
            gTasks[taskId].data[0] = 0;
            gTasks[taskId].func = Task_ChangeSummaryMon;
        }
    }
}

static void Task_ChangeSummaryMon(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (data[0])
    {
    case 0:
        StopCryAndClearCrySongs();
        break;
    case 1:
        SummaryScreen_DestroyAnimDelayTask();
        DestroySpriteAndFreeResources(&gSprites[sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MON]]);
        sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MON] = SPRITE_NONE; // the shadow looks at it
        break;
    case 2:
        DestroySpriteAndFreeResources(&gSprites[sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_BALL]]);
        break;
    case 3:
        CopyMonToSummaryStruct(&sMonSummaryScreen->currentMon);
        sMonSummaryScreen->switchCounter = 0;
        break;
    case 4:
        if (ExtractMonDataToSummaryStruct(&sMonSummaryScreen->currentMon) == FALSE)
            return;

        UpdateRelearnAvailability();

        if (sMonSummaryScreen->currPageIndex == PSS_PAGE_SKILLS)
            sMonSummaryScreen->skillsPageMode = SUMMARY_SKILLS_MODE_STATS;

        if (P_SUMMARY_SCREEN_MOVE_RELEARNER
             && (sMonSummaryScreen->currPageIndex == PSS_PAGE_BATTLE_MOVES
             || sMonSummaryScreen->currPageIndex == PSS_PAGE_CONTEST_MOVES))
        {
            gMoveRelearnerState = MOVE_RELEARNER_LEVEL_UP_MOVES;
            TryUpdateRelearnType(TRY_SET_UPDATE);
        }
        PrintHeader();
        break;
    case 5:
        RemoveAndCreateMonMarkingsSprite(&sMonSummaryScreen->currentMon);
        break;
    case 6:
        CreateCaughtBallSprite(&sMonSummaryScreen->currentMon);
        CreateShinyStarObj(TAG_SHINY_STAR_TILE, TAG_SHINY_STAR_PAL);
        ShowShinyStarObjIfMonShiny();
        break;
    case 7:
        CreateSetStatusSprite();
        SetInfoPageIcons();
        DrawHPBar();
        DrawExperienceProgressBar();
        data[1] = 0;
        break;
    case 8:
        sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MON] = LoadMonGfxAndSprite(&sMonSummaryScreen->currentMon, &data[1]);
        if (sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MON] == SPRITE_NONE)
            return;
        gSprites[sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MON]].data[2] = 1;
        ShowShinyStarObjIfMonShiny();
        data[1] = 0;
        break;
    case 9:
        SetTypeIcons();
        SetFriendshipSprite();
        break;
    case 10:
        PrintMonInfo();
        break;
    case 11:
        PrintPageSpecificText(sMonSummaryScreen->currPageIndex);
        DrawPagination();
        break;
    case 12:
        gSprites[sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MON]].data[2] = 0;
        break;
    default:
        if (!MenuHelpers_ShouldWaitForLinkRecv())
        {
            data[0] = 0;
            gTasks[taskId].func = Task_HandleInput;
        }
        return;
    }
    data[0]++;
}

static s8 AdvanceMonIndex(s8 delta)
{
    struct Pokemon *mon = sMonSummaryScreen->monList.mons;

    if (sMonSummaryScreen->currPageIndex == PSS_PAGE_INFO)
    {
        if (delta == -1 && sMonSummaryScreen->curMonIndex == 0)
            return -1;
        else if (delta == 1 && sMonSummaryScreen->curMonIndex >= sMonSummaryScreen->maxMonIndex)
            return -1;
        else
            return sMonSummaryScreen->curMonIndex + delta;
    }
    else
    {
        s8 index = sMonSummaryScreen->curMonIndex;

        do
        {
            index += delta;
            if (index < 0 || index > sMonSummaryScreen->maxMonIndex)
                return -1;
        } while (GetMonData(&mon[index], MON_DATA_IS_EGG));
        return index;
    }
}

static s8 AdvanceMultiBattleMonIndex(s8 delta)
{
    struct Pokemon *mons = sMonSummaryScreen->monList.mons;
    s8 index, arrId = 0;
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (sMultiBattleOrder[i] == sMonSummaryScreen->curMonIndex)
        {
            arrId = i;
            break;
        }
    }

    while (TRUE)
    {
        const s8 *order = sMultiBattleOrder;

        arrId += delta;
        if (arrId < 0 || arrId >= PARTY_SIZE)
            return -1;
        index = order[arrId];
        if (IsValidToViewInMulti(&mons[index]) == TRUE)
            return index;
    }
}

static bool8 IsValidToViewInMulti(struct Pokemon *mon)
{
    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
        return FALSE;
    else if (sMonSummaryScreen->curMonIndex != 0 || !GetMonData(mon, MON_DATA_IS_EGG))
        return TRUE;
    else
        return FALSE;
}

static void ChangePage(u8 taskId, s8 delta)
{
    struct PokeSummary *summary = &sMonSummaryScreen->summary;
    s16 *data = gTasks[taskId].data;
    u32 currPageIndex;

    if (summary->isEgg)
        return;
    else if (delta == -1 && sMonSummaryScreen->currPageIndex == sMonSummaryScreen->minPageIndex)
        return;
    else if (delta == 1 && sMonSummaryScreen->currPageIndex == sMonSummaryScreen->maxPageIndex)
        return;

    PlaySECursorMove(SE_SELECT);
    ClearPageWindowTilemaps(sMonSummaryScreen->currPageIndex);
    currPageIndex = sMonSummaryScreen->currPageIndex += delta;
    data[0] = 0;
    SetTaskFuncWithFollowupFunc(taskId, PssScroll, gTasks[taskId].func);
    CreateTextPrinterTask(currPageIndex);
    HidePageSpecificSprites();

    if (currPageIndex == PSS_PAGE_SKILLS
        || (currPageIndex + delta) == PSS_PAGE_SKILLS)
    {
        struct Pokemon *mon = &sMonSummaryScreen->currentMon;

        if (sMonSummaryScreen->skillsPageMode != SUMMARY_SKILLS_MODE_STATS)
            sMonSummaryScreen->skillsPageMode = SUMMARY_SKILLS_MODE_STATS;

        ExtractMonSkillStatsData(mon, summary);
    }

    // acts like a quick reset
    if (currPageIndex == PSS_PAGE_SKILLS)
    {
        gMoveRelearnerState = MOVE_RELEARNER_LEVEL_UP_MOVES;
        TryUpdateRelearnType(TRY_SET_UPDATE);
    }

    // to prevent nothing showing
    if (currPageIndex >= PSS_PAGE_BATTLE_MOVES && !sMonSummaryScreen->hasRelearnableMoves)
        TryUpdateRelearnType(TRY_SET_UPDATE);
    PrintHeader();
}

#define tScrollState data[0]
#define PAGE_MOSAIC_STEPS 4

// The page dissolves into the next one, and the popup with it.
static void PssScroll(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 strength;

    if (tScrollState == 0)
    {
        FinishMovePopup();
        SetGpuRegBits(REG_OFFSET_BG2CNT, BGCNT_MOSAIC);
        SetGpuRegBits(REG_OFFSET_BG1CNT, BGCNT_MOSAIC);
    }
    else if (tScrollState == PAGE_MOSAIC_STEPS)
    {
        SetBgTilemapBuffer(1, sMonSummaryScreen->popupTilemaps[GetPopupOfPage()]);
        SetBgTilemapBuffer(2, sMonSummaryScreen->pageTilemaps[sMonSummaryScreen->currPageIndex]);
        ScheduleBgCopyTilemapToVram(1);
        ScheduleBgCopyTilemapToVram(2);
    }

    if (tScrollState < PAGE_MOSAIC_STEPS)
        strength = tScrollState + 1;
    else
        strength = PAGE_MOSAIC_STEPS * 2 - 1 - tScrollState;
    SetGpuReg(REG_OFFSET_MOSAIC, strength | strength << 4);

    if (++tScrollState == PAGE_MOSAIC_STEPS * 2)
    {
        ClearGpuRegBits(REG_OFFSET_BG2CNT, BGCNT_MOSAIC);
        ClearGpuRegBits(REG_OFFSET_BG1CNT, BGCNT_MOSAIC);
        tScrollState = 0;
        PutPageWindowTilemaps(sMonSummaryScreen->currPageIndex);
        SetTypeIcons();
        SetInfoPageIcons();
        SwitchTaskToFollowupFunc(taskId);
    }
}

#undef tScrollState

static void SwitchToMoveSelection(u8 taskId)
{
    sMonSummaryScreen->firstMoveIndex = 0;
    sMonSummaryScreen->choosingMove = TRUE;
    PrintHeader();
    DrawFifthMovePlate(TRUE);
    PrintNewMoveDetailsOrCancelText();
    SetNewMoveTypeIcon();
    DrawContestMoveHearts(GetMoveUnderCursor());
    ShowMovePopup();
    PrintMoveDetails(GetMoveUnderCursor());
    CreateMoveSelectorSprites(SPRITE_ARR_ID_MOVE_SELECTOR1);
    gTasks[taskId].func = Task_HandleInput_MoveSelect;
}

static void Task_HandleInput_MoveSelect(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (MenuHelpers_ShouldWaitForLinkRecv() != TRUE)
    {
        if (JOY_NEW(DPAD_UP))
        {
            data[0] = 4;
            ChangeSelectedMove(data, -1, &sMonSummaryScreen->firstMoveIndex);
        }
        else if (JOY_NEW(DPAD_DOWN))
        {
            data[0] = 4;
            ChangeSelectedMove(data, 1, &sMonSummaryScreen->firstMoveIndex);
        }
        else if (JOY_NEW(A_BUTTON))
        {
            if (sMonSummaryScreen->lockMovesFlag == TRUE
                || (sMonSummaryScreen->newMove == MOVE_NONE && sMonSummaryScreen->firstMoveIndex == MAX_MON_MOVES))
            {
                PlaySE(SE_SELECT);
                CloseMoveSelectMode(taskId);
            }
            else if (HasMoreThanOneMove() == TRUE)
            {
                PlaySE(SE_SELECT);
                SwitchToMovePositionSwitchMode(taskId);
            }
            else
            {
                PlaySE(SE_FAILURE);
            }
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            CloseMoveSelectMode(taskId);
        }
    }
}

static bool8 HasMoreThanOneMove(void)
{
    u8 i;
    for (i = 1; i < MAX_MON_MOVES; i++)
    {
        if (sMonSummaryScreen->summary.moves[i] != 0)
            return TRUE;
    }
    return FALSE;
}

static void ChangeSelectedMove(s16 *taskData, s8 direction, u8 *moveIndexPtr)
{
    s8 i, newMoveIndex;
    enum Move move;

    PlaySE(SE_SELECT);
    newMoveIndex = *moveIndexPtr;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        newMoveIndex += direction;
        if (newMoveIndex > taskData[0])
            newMoveIndex = 0;
        else if (newMoveIndex < 0)
            newMoveIndex = taskData[0];

        if (newMoveIndex == MAX_MON_MOVES)
        {
            move = sMonSummaryScreen->newMove;
            break;
        }
        move = sMonSummaryScreen->summary.moves[newMoveIndex];
        if (move != 0)
            break;
    }
    DrawContestMoveHearts(move);
    // On CANCEL there is nothing to say about a move.
    if (newMoveIndex == MAX_MON_MOVES && sMonSummaryScreen->newMove == MOVE_NONE)
    {
        HideMovePopup();
    }
    else
    {
        ShowMovePopup();
        PrintMoveDetails(move);
    }

    *moveIndexPtr = newMoveIndex;
}

static void CloseMoveSelectMode(u8 taskId)
{
    sMonSummaryScreen->choosingMove = FALSE;
    DestroyMoveSelectorSprites(SPRITE_ARR_ID_MOVE_SELECTOR1);
    HideMovePopup();
    DrawFifthMovePlate(FALSE);
    PrintMovesPageHint();
    PrintHeader();
    gTasks[taskId].func = Task_HandleInput;
}

static void SwitchToMovePositionSwitchMode(u8 taskId)
{
    sMonSummaryScreen->secondMoveIndex = sMonSummaryScreen->firstMoveIndex;
    SetMainMoveSelectorColor(1);
    CreateMoveSelectorSprites(SPRITE_ARR_ID_MOVE_SELECTOR2);
    gTasks[taskId].func = Task_HandleInput_MovePositionSwitch;
}

static void Task_HandleInput_MovePositionSwitch(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (MenuHelpers_ShouldWaitForLinkRecv() != TRUE)
    {
        if (JOY_NEW(DPAD_UP))
        {
            data[0] = 3;
            ChangeSelectedMove(&data[0], -1, &sMonSummaryScreen->secondMoveIndex);
        }
        else if (JOY_NEW(DPAD_DOWN))
        {
            data[0] = 3;
            ChangeSelectedMove(&data[0], 1, &sMonSummaryScreen->secondMoveIndex);
        }
        else if (JOY_NEW(A_BUTTON))
        {
            if (sMonSummaryScreen->firstMoveIndex == sMonSummaryScreen->secondMoveIndex)
                ExitMovePositionSwitchMode(taskId, FALSE);
            else
                ExitMovePositionSwitchMode(taskId, TRUE);
        }
        else if (JOY_NEW(B_BUTTON))
        {
            ExitMovePositionSwitchMode(taskId, FALSE);
        }
    }
}

static void ExitMovePositionSwitchMode(u8 taskId, bool8 swapMoves)
{
    enum Move move;

    PlaySE(SE_SELECT);
    SetMainMoveSelectorColor(0);
    DestroyMoveSelectorSprites(SPRITE_ARR_ID_MOVE_SELECTOR2);

    if (swapMoves == TRUE)
    {
        if (!sMonSummaryScreen->isBoxMon)
        {
            struct Pokemon *mon = sMonSummaryScreen->monList.mons;
            SwapMonMoves(&mon[sMonSummaryScreen->curMonIndex], sMonSummaryScreen->firstMoveIndex, sMonSummaryScreen->secondMoveIndex);
        }
        else
        {
            struct BoxPokemon *boxMon = sMonSummaryScreen->monList.boxMons;
            SwapBoxMonMoves(&boxMon[sMonSummaryScreen->curMonIndex], sMonSummaryScreen->firstMoveIndex, sMonSummaryScreen->secondMoveIndex);
        }
        CopyMonToSummaryStruct(&sMonSummaryScreen->currentMon);
        SwapMovesNamesPP(sMonSummaryScreen->firstMoveIndex, sMonSummaryScreen->secondMoveIndex);
        SwapMovesTypeSprites(sMonSummaryScreen->firstMoveIndex, sMonSummaryScreen->secondMoveIndex);
        sMonSummaryScreen->firstMoveIndex = sMonSummaryScreen->secondMoveIndex;
    }

    move = sMonSummaryScreen->summary.moves[sMonSummaryScreen->firstMoveIndex];
    PrintMoveDetails(move);
    DrawContestMoveHearts(move);
    gTasks[taskId].func = Task_HandleInput_MoveSelect;
}

static void SwapMonMoves(struct Pokemon *mon, u8 moveIndex1, u8 moveIndex2)
{
    struct PokeSummary *summary = &sMonSummaryScreen->summary;

    enum Move move1 = summary->moves[moveIndex1];
    enum Move move2 = summary->moves[moveIndex2];
    u8 move1pp = summary->pp[moveIndex1];
    u8 move2pp = summary->pp[moveIndex2];
    u8 ppBonuses = summary->ppBonuses;

    // Calculate PP bonuses
    u8 ppUpMask1 = gPPUpGetMask[moveIndex1];
    u8 ppBonusMove1 = (ppBonuses & ppUpMask1) >> (moveIndex1 * 2);
    u8 ppUpMask2 = gPPUpGetMask[moveIndex2];
    u8 ppBonusMove2 = (ppBonuses & ppUpMask2) >> (moveIndex2 * 2);
    ppBonuses &= ~ppUpMask1;
    ppBonuses &= ~ppUpMask2;
    ppBonuses |= (ppBonusMove1 << (moveIndex2 * 2)) + (ppBonusMove2 << (moveIndex1 * 2));

    // Swap the moves
    SetMonData(mon, MON_DATA_MOVE1 + moveIndex1, &move2);
    SetMonData(mon, MON_DATA_MOVE1 + moveIndex2, &move1);
    SetMonData(mon, MON_DATA_PP1 + moveIndex1, &move2pp);
    SetMonData(mon, MON_DATA_PP1 + moveIndex2, &move1pp);
    SetMonData(mon, MON_DATA_PP_BONUSES, &ppBonuses);

    summary->moves[moveIndex1] = move2;
    summary->moves[moveIndex2] = move1;

    summary->pp[moveIndex1] = move2pp;
    summary->pp[moveIndex2] = move1pp;

    summary->ppBonuses = ppBonuses;
}

static void SwapBoxMonMoves(struct BoxPokemon *mon, u8 moveIndex1, u8 moveIndex2)
{
    struct PokeSummary *summary = &sMonSummaryScreen->summary;

    enum Move move1 = summary->moves[moveIndex1];
    enum Move move2 = summary->moves[moveIndex2];
    u8 move1pp = summary->pp[moveIndex1];
    u8 move2pp = summary->pp[moveIndex2];
    u8 ppBonuses = summary->ppBonuses;

    // Calculate PP bonuses
    u8 ppUpMask1 = gPPUpGetMask[moveIndex1];
    u8 ppBonusMove1 = (ppBonuses & ppUpMask1) >> (moveIndex1 * 2);
    u8 ppUpMask2 = gPPUpGetMask[moveIndex2];
    u8 ppBonusMove2 = (ppBonuses & ppUpMask2) >> (moveIndex2 * 2);
    ppBonuses &= ~ppUpMask1;
    ppBonuses &= ~ppUpMask2;
    ppBonuses |= (ppBonusMove1 << (moveIndex2 * 2)) + (ppBonusMove2 << (moveIndex1 * 2));

    // Swap the moves
    SetBoxMonData(mon, MON_DATA_MOVE1 + moveIndex1, &move2);
    SetBoxMonData(mon, MON_DATA_MOVE1 + moveIndex2, &move1);
    SetBoxMonData(mon, MON_DATA_PP1 + moveIndex1, &move2pp);
    SetBoxMonData(mon, MON_DATA_PP1 + moveIndex2, &move1pp);
    SetBoxMonData(mon, MON_DATA_PP_BONUSES, &ppBonuses);

    summary->moves[moveIndex1] = move2;
    summary->moves[moveIndex2] = move1;

    summary->pp[moveIndex1] = move2pp;
    summary->pp[moveIndex2] = move1pp;

    summary->ppBonuses = ppBonuses;
}

static void Task_SetHandleReplaceMoveInput(u8 taskId)
{
    SetNewMoveTypeIcon();
    CreateMoveSelectorSprites(SPRITE_ARR_ID_MOVE_SELECTOR1);
    gTasks[taskId].func = Task_HandleReplaceMoveInput;
}

static void Task_HandleReplaceMoveInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (MenuHelpers_ShouldWaitForLinkRecv() != TRUE)
    {
        if (gPaletteFade.active != TRUE)
        {
            if (JOY_NEW(DPAD_UP))
            {
                data[0] = 4;
                ChangeSelectedMove(data, -1, &sMonSummaryScreen->firstMoveIndex);
            }
            else if (JOY_NEW(DPAD_DOWN))
            {
                data[0] = 4;
                ChangeSelectedMove(data, 1, &sMonSummaryScreen->firstMoveIndex);
            }
            else if (JOY_NEW(DPAD_LEFT) || GetLRKeysPressed() == MENU_L_PRESSED)
            {
                ChangePage(taskId, -1);
            }
            else if (JOY_NEW(DPAD_RIGHT) || GetLRKeysPressed() == MENU_R_PRESSED)
            {
                ChangePage(taskId, 1);
            }
            else if (JOY_NEW(A_BUTTON))
            {
                if (CanReplaceMove() == TRUE)
                {
                    StopPokemonAnimations();
                    PlaySE(SE_SELECT);
                    sMoveSlotToReplace = sMonSummaryScreen->firstMoveIndex;
                    gSpecialVar_0x8005 = sMoveSlotToReplace;
                    gSpecialVar_Result = TRUE;
                    BeginCloseSummaryScreen(taskId);
                }
                else
                {
                    PlaySE(SE_FAILURE);
                    ShowCantForgetHMsWindow(taskId);
                }
            }
            else if (JOY_NEW(B_BUTTON))
            {
                StopPokemonAnimations();
                PlaySE(SE_SELECT);
                sMoveSlotToReplace = MAX_MON_MOVES;
                gSpecialVar_0x8005 = MAX_MON_MOVES;
                gSpecialVar_Result = FALSE;
                BeginCloseSummaryScreen(taskId);
            }
        }
    }
}

static bool8 CanReplaceMove(void)
{
    if (sMonSummaryScreen->firstMoveIndex == MAX_MON_MOVES
        || sMonSummaryScreen->newMove == MOVE_NONE
        || !CannotForgetMove(sMonSummaryScreen->summary.moves[sMonSummaryScreen->firstMoveIndex]))
        return TRUE;
    else
        return FALSE;
}

static void ShowCantForgetHMsWindow(u8 taskId)
{
    DestroyCategoryIcon();
    DrawContestMoveHearts(MOVE_NONE);
    PrintHMMovesCantBeForgotten();
    gTasks[taskId].func = Task_HandleInputCantForgetHMsMoves;
}

// Any key brings the move's details back over the "HM moves can't be forgotten" message.
static void Task_HandleInputCantForgetHMsMoves(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (JOY_NEW(DPAD_UP))
    {
        data[0] = 4;
        ChangeSelectedMove(&data[0], -1, &sMonSummaryScreen->firstMoveIndex);
        gTasks[taskId].func = Task_HandleReplaceMoveInput;
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        data[0] = 4;
        ChangeSelectedMove(&data[0], 1, &sMonSummaryScreen->firstMoveIndex);
        gTasks[taskId].func = Task_HandleReplaceMoveInput;
    }
    else if (JOY_NEW(DPAD_LEFT) || GetLRKeysPressed() == MENU_L_PRESSED)
    {
        if (sMonSummaryScreen->currPageIndex != PSS_PAGE_BATTLE_MOVES)
        {
            DrawContestMoveHearts(GetMoveUnderCursor());
            gTasks[taskId].func = Task_HandleReplaceMoveInput;
            ChangePage(taskId, -1);
        }
    }
    else if (JOY_NEW(DPAD_RIGHT) || GetLRKeysPressed() == MENU_R_PRESSED)
    {
        if (sMonSummaryScreen->currPageIndex != PSS_PAGE_CONTEST_MOVES)
        {
            DrawContestMoveHearts(GetMoveUnderCursor());
            gTasks[taskId].func = Task_HandleReplaceMoveInput;
            ChangePage(taskId, 1);
        }
    }
    else if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        DrawContestMoveHearts(GetMoveUnderCursor());
        PrintMoveDetails(GetMoveUnderCursor());
        gTasks[taskId].func = Task_HandleReplaceMoveInput;
    }
}

u8 GetMoveSlotToReplace(void)
{
    return sMoveSlotToReplace;
}

static u32 GetPopupOfPage(void)
{
    return sMonSummaryScreen->currPageIndex == PSS_PAGE_CONTEST_MOVES ? PSS_POPUP_CONTEST : PSS_POPUP_BATTLE;
}

#define tStrength   data[0]
#define POPUP_MOSAIC_MAX 6

// Runs towards sMonSummaryScreen->popupShown, so pressing A and B quickly just
// turns it around.
static void Task_AnimateMovePopup(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    tStrength += sMonSummaryScreen->popupShown ? -1 : 1;
    SetGpuReg(REG_OFFSET_MOSAIC, tStrength | tStrength << 4);
    if (tStrength <= 0 || tStrength >= POPUP_MOSAIC_MAX)
        FinishMovePopup();
}

static void FinishMovePopup(void)
{
    u8 taskId = FindTaskIdByFunc(Task_AnimateMovePopup);

    if (taskId == TASK_NONE)
        return;
    DestroyTask(taskId);
    ClearGpuRegBits(REG_OFFSET_BG1CNT, BGCNT_MOSAIC);
    SetGpuReg(REG_OFFSET_MOSAIC, 0);
    if (!sMonSummaryScreen->popupShown)
        HideBg(1);
}

static void StartMovePopupAnim(bool32 show)
{
    if (sMonSummaryScreen->popupShown == show)
        return;
    sMonSummaryScreen->popupShown = show;
    if (FuncIsActiveTask(Task_AnimateMovePopup))
        return;
    gTasks[CreateTask(Task_AnimateMovePopup, 8)].tStrength = show ? POPUP_MOSAIC_MAX : 0;
    SetGpuReg(REG_OFFSET_MOSAIC, show ? POPUP_MOSAIC_MAX | POPUP_MOSAIC_MAX << 4 : 0);
    SetGpuRegBits(REG_OFFSET_BG1CNT, BGCNT_MOSAIC);
}

#undef tStrength

// Power, accuracy and description of the move under the cursor, over the feet
// of the picture. What is written on it: PrintMoveDetails.
static void ShowMovePopup(void)
{
    SetBgTilemapBuffer(1, sMonSummaryScreen->popupTilemaps[GetPopupOfPage()]);
    ScheduleBgCopyTilemapToVram(1);
    ShowBg(1);
    StartMovePopupAnim(TRUE);
}

static void HideMovePopup(void)
{
    PrintMoveDetails(MOVE_NONE);
    StartMovePopupAnim(FALSE);
}

static void DrawFifthMovePlate(bool32 show)
{
    // The two moves pages are the same below the plates, so when it goes the
    // tiles under it come from the ROM again.
    u16 *original = show ? NULL : Alloc(BG_SCREEN_SIZE);
    u32 page, y;

    if (original != NULL)
        DecompressDataWithHeaderWram(sPageTilemaps[PSS_PAGE_BATTLE_MOVES], original);
    else if (!show)
        return;
    for (page = PSS_PAGE_BATTLE_MOVES; page <= PSS_PAGE_CONTEST_MOVES; page++)
    {
        for (y = 0; y < ARRAY_COUNT(sFifthMove_Tilemap) / FIFTH_MOVE_TILE_WIDTH; y++)
        {
            u32 to = (FIFTH_MOVE_TILE_TOP + y) * 32;

            CpuCopy16(show ? &sFifthMove_Tilemap[y * FIFTH_MOVE_TILE_WIDTH] : &original[to],
                      &sMonSummaryScreen->pageTilemaps[page][to], FIFTH_MOVE_TILE_WIDTH * 2);
        }
    }
    TRY_FREE_AND_SET_NULL(original);
    ScheduleBgCopyTilemapToVram(2);
}

#define DOTS_TILE_LEFT 13

static void DrawPagination(void) // Updates the pagination dots at the top of the summary screen
{
    u32 page, i;

    for (page = 0; page < PSS_PAGE_COUNT; page++)
    {
        u16 *tilemap = sMonSummaryScreen->pageTilemaps[page];

        for (i = 0; i < PSS_PAGE_COUNT; i++)
        {
            u32 left = DOTS_TILE_LEFT + i * 2;
            u16 tile = (i == page) ? TILE_DOT_ON : TILE_DOT_OFF;

            // An Egg has its first page only.
            if (i < sMonSummaryScreen->minPageIndex || i > sMonSummaryScreen->maxPageIndex
             || (sMonSummaryScreen->summary.isEgg && i != PSS_PAGE_INFO))
                tile = TILE_HEADER;
            tilemap[left] = tile;
            tilemap[left + 32] = tile | TILE_VFLIP;
        }
    }
    ScheduleBgCopyTilemapToVram(2);
}

#define BAR_TILES 8
#define HP_BAR_TILEMAP_START 0x69   // column 9, row 3
#define EXP_BAR_TILEMAP_START 0x1F4 // column 20, row 15

// Pixels to light in a bar of BAR_TILES tiles; at least one if there is any.
u32 SummaryScreen_GetBarPixels(u32 value, u32 total)
{
    u32 pixels;

    if (total == 0 || value == 0)
        return 0;
    pixels = (u64)value * BAR_TILES * 8 / total;
    return max(1, min(pixels, BAR_TILES * 8));
}

static void DrawBar(u16 *tilemap, u32 emptyTile, u32 pixels)
{
    u32 i;

    for (i = 0; i < BAR_TILES; i++)
    {
        u32 lit = min(pixels, 8);

        tilemap[i] = emptyTile + lit;
        pixels -= lit;
    }
}

// From the Pokémon, not from the summary struct: its currentHP is an IV or an
// EV while those are on screen.
static void DrawHPBar(void)
{
    struct Pokemon *mon = &sMonSummaryScreen->currentMon;
    u32 hp = GetMonData(mon, MON_DATA_HP), maxHP = GetMonData(mon, MON_DATA_MAX_HP);
    u32 pixels = SummaryScreen_GetBarPixels(hp, maxHP);
    u16 *tilemap = &sMonSummaryScreen->pageTilemaps[PSS_PAGE_SKILLS][HP_BAR_TILEMAP_START];
    u16 colors[2];

    // The limits and the colors of the bar in battle (healthbox palettes).
    if (hp * 2 > maxHP)
        colors[0] = RGB(14, 31, 21), colors[1] = RGB(11, 26, 16);
    else if (hp * 5 > maxHP)
        colors[0] = RGB(31, 28, 7), colors[1] = RGB(25, 21, 1);
    else
        colors[0] = RGB(31, 11, 7), colors[1] = RGB(21, 8, 9);
    LoadPalette(&colors[0], BG_PLTT_ID(PSS_PAL_HP_BAR) + PSS_COLOR_FILL, PLTT_SIZEOF(1));
    LoadPalette(&colors[1], BG_PLTT_ID(PSS_PAL_HP_BAR) + PSS_COLOR_BORDER, PLTT_SIZEOF(1));
    DrawBar(tilemap, TILE_HP_BAR_TOP, pixels);
    DrawBar(tilemap + 32, TILE_HP_BAR_BOTTOM, pixels);
    ScheduleBgCopyTilemapToVram(2);
}

static void DrawExperienceProgressBar(void)
{
    struct PokeSummary *summary = &sMonSummaryScreen->summary;
    u32 pixels = 0;

    if (summary->level < MAX_LEVEL)
    {
        const u32 *table = gExperienceTables[gSpeciesInfo[summary->species].growthRate];

        pixels = SummaryScreen_GetBarPixels(summary->exp - table[summary->level], table[summary->level + 1] - table[summary->level]);
    }
    DrawBar(&sMonSummaryScreen->pageTilemaps[PSS_PAGE_SKILLS][EXP_BAR_TILEMAP_START], TILE_EXP_BAR, pixels);
    ScheduleBgCopyTilemapToVram(2);
}

#define APPEAL_TILEMAP_START    0x176   // column 22, row 11
#define JAM_TILEMAP_START       0x196   // two rows below it

void SummaryScreen_DrawContestHearts(u16 *tilemap, enum Move move)
{
    u32 appeal = 0, jam = 0, i;

    if (move != MOVE_NONE)
    {
        appeal = gContestEffects[GetMoveContestEffect(move)].appeal;
        jam = gContestEffects[GetMoveContestEffect(move)].jam;
        appeal = (appeal == 0xFF) ? 0 : appeal / 10;
        jam = (jam == 0xFF) ? 0 : jam / 10;
    }
    for (i = 0; i < MAX_CONTEST_MOVE_HEARTS; i++)
    {
        tilemap[APPEAL_TILEMAP_START + i] = (i < appeal) ? TILE_HEARTS_FULL : TILE_HEARTS_EMPTY;
        tilemap[JAM_TILEMAP_START + i] = ((i < jam) ? TILE_HEARTS_FULL : TILE_HEARTS_EMPTY) + 1;
        tilemap[JAM_TILEMAP_START + 32 + i] = ((i < jam) ? TILE_HEARTS_FULL : TILE_HEARTS_EMPTY) + 2;
    }
}

static void DrawContestMoveHearts(enum Move move)
{
    SummaryScreen_DrawContestHearts(sMonSummaryScreen->popupTilemaps[PSS_POPUP_CONTEST], move);
    ScheduleBgCopyTilemapToVram(1);
}

static void ResetWindows(void)
{
    u8 i;

    InitWindows(sSummaryTemplate);
    DeactivateAllTextPrinters();
    for (i = 0; i < PSS_WINDOW_COUNT; i++)
        FillWindowPixelBuffer(i, PIXEL_FILL(0));
    for (i = 0; i < ARRAY_COUNT(sMonSummaryScreen->windowIds); i++)
        sMonSummaryScreen->windowIds[i] = WINDOW_NONE;
}

static void PrintTextOnWindowWithFont(u8 windowId, const u8 *string, u8 x, u8 y, u8 colorId, u32 fontId)
{
    AddTextPrinterParameterized4(windowId, fontId, x, y, 0, 0, sTextColors[colorId], 0, string);
}

static void PrintTextOnWindow(u8 windowId, const u8 *string, u8 x, u8 y, u8 colorId)
{
    PrintTextOnWindowWithFont(windowId, string, x, y, colorId, FONT_SMALL);
}

static void PrintTextOnWindowToFitPx(u8 windowId, const u8 *string, u8 x, u8 y, u8 colorId, u32 width)
{
    PrintTextOnWindowWithFont(windowId, string, x, y, colorId, GetFontIdToFit(string, FONT_SMALL, 0, width));
}

static void PrintTextOnWindowRightAligned(u8 windowId, const u8 *string, u8 right, u8 y, u8 colorId)
{
    PrintTextOnWindow(windowId, string, GetStringRightAlignXOffset(FONT_SMALL, string, right), y, colorId);
}

// The descriptions are broken for other windows: breaks them again. The text
// has to be in RAM.
void SummaryScreen_BreakText(u8 *text, u32 width)
{
    u32 from, to = 0;

    // "full-\nbody" is one word: no space where the line was broken.
    for (from = 0; text[from] != EOS; from++)
    {
        if (text[from] != CHAR_NEWLINE || from == 0 || text[from - 1] != CHAR_HYPHEN)
            text[to++] = text[from];
    }
    text[to] = EOS;
    StripLineBreaks(text);
    // From the second line on the function forgets a space, and a line could
    // go over by as much. The lines are never enough for a scroll prompt.
    BreakStringNaive(text, width - GetGlyphWidth(CHAR_SPACE, FALSE, FONT_SMALL), 10, FONT_SMALL, HIDE_SCROLL_PROMPT);
}

static void PrintDescription(u8 windowId, const u8 *text, u8 x, u8 y, u32 width)
{
    StringCopy(gStringVar4, text);
    SummaryScreen_BreakText(gStringVar4, width);
    PrintTextOnWindow(windowId, gStringVar4, x, y, TEXT_ON_PAPER);
}

static void PrintMonInfo(void)
{
    struct Pokemon *mon = &sMonSummaryScreen->currentMon;
    struct PokeSummary *summary = &sMonSummaryScreen->summary;

    FillWindowPixelBuffer(PSS_WINDOW_PORTRAIT, PIXEL_FILL(0));
    GetMonNickname(mon, gStringVar1);
    PrintTextOnWindowToFitPx(PSS_WINDOW_PORTRAIT, gStringVar1, 4, 0, TEXT_ON_PAPER, 60);
    if (!summary->isEgg)
    {
        StringCopy(gStringVar1, gText_LevelSymbol);
        ConvertIntToDecimalStringN(gStringVar2, summary->level, STR_CONV_MODE_LEFT_ALIGN, 3);
        StringAppend(gStringVar1, gStringVar2);
        PrintTextOnWindow(PSS_WINDOW_PORTRAIT, gStringVar1, 4, 12, TEXT_ON_PAPER);
        PrintGenderSymbol(mon, summary->species2);
    }
    PutWindowTilemap(PSS_WINDOW_PORTRAIT);
    ScheduleBgCopyTilemapToVram(0);
}

static void PrintGenderSymbol(struct Pokemon *mon, u16 species)
{
    if (species != SPECIES_NIDORAN_M && species != SPECIES_NIDORAN_F)
    {
        switch (GetMonGender(mon))
        {
        case MON_MALE:
            PrintTextOnWindow(PSS_WINDOW_PORTRAIT, gText_MaleSymbol, 67, 0, TEXT_MALE);
            break;
        case MON_FEMALE:
            PrintTextOnWindow(PSS_WINDOW_PORTRAIT, gText_FemaleSymbol, 67, 0, TEXT_FEMALE);
            break;
        }
    }
}

// The page's name and, on the right, a button that works here right now.
static void PrintHeader(void)
{
    static const u8 sText_Info[] = _("INFO");
    static const u8 sText_Skills[] = _("SKILLS");
    static const u8 sText_Ivs[] = _("SKILLS: IVs");
    static const u8 sText_Evs[] = _("SKILLS: EVs");
    static const u8 sText_BattleMoves[] = _("BATTLE MOVES");
    static const u8 sText_ContestMoves[] = _("CONTEST MOVES");
    static const u8 *const sTitles[PSS_PAGE_COUNT] =
    {
        [PSS_PAGE_INFO] = sText_Info,
        [PSS_PAGE_SKILLS] = sText_Skills,
        [PSS_PAGE_BATTLE_MOVES] = sText_BattleMoves,
        [PSS_PAGE_CONTEST_MOVES] = sText_ContestMoves,
    };
    const u8 *title = sTitles[sMonSummaryScreen->currPageIndex];
    const u8 *hint = GetHeaderHint();

    if (sMonSummaryScreen->currPageIndex == PSS_PAGE_SKILLS && sMonSummaryScreen->skillsPageMode == SUMMARY_SKILLS_MODE_IVS)
        title = sText_Ivs;
    else if (sMonSummaryScreen->currPageIndex == PSS_PAGE_SKILLS && sMonSummaryScreen->skillsPageMode == SUMMARY_SKILLS_MODE_EVS)
        title = sText_Evs;

    FillWindowPixelBuffer(PSS_WINDOW_TITLE, PIXEL_FILL(0));
    FillWindowPixelBuffer(PSS_WINDOW_HINT, PIXEL_FILL(0));
    PrintTextOnWindow(PSS_WINDOW_TITLE, title, 6, 1, TEXT_ON_PANEL);
    if (hint != NULL)
        PrintTextOnWindowRightAligned(PSS_WINDOW_HINT, hint, 74, 1, TEXT_ON_PANEL);
    PutWindowTilemap(PSS_WINDOW_TITLE);
    PutWindowTilemap(PSS_WINDOW_HINT);
    CopyWindowToVram(PSS_WINDOW_TITLE, COPYWIN_GFX);
    CopyWindowToVram(PSS_WINDOW_HINT, COPYWIN_GFX);
    ScheduleBgCopyTilemapToVram(0);
}

static const u8 *GetHeaderHint(void)
{
    static const u8 sText_Pokedex[] = _("{A_BUTTON} POKéDEX");
    static const u8 sText_Relearn[] = _("{START_BUTTON} RELEARN");
    static const u8 sText_Select[] = _("{A_BUTTON} SELECT");
    static const u8 sText_Switch[] = _("{A_BUTTON} SWITCH");
    static const u8 sText_Back[] = _("{B_BUTTON} BACK");

    switch (sMonSummaryScreen->currPageIndex)
    {
    case PSS_PAGE_SKILLS:
        if (gSaveBlock2Ptr->optionsButtonMode == OPTIONS_BUTTON_MODE_L_EQUALS_A)
            return NULL;
        // fallthrough
    case PSS_PAGE_INFO:
        return CanShowPokedexForCurrentMon() ? sText_Pokedex : NULL;
    default:
        if (sMonSummaryScreen->mode == SUMMARY_MODE_SELECT_MOVE)
            return sText_Select;
        if (sMonSummaryScreen->choosingMove)
            return sMonSummaryScreen->lockMovesFlag ? sText_Back : sText_Switch;
        // Only where START opens it: battle moves page, not in battle.
        if (ShouldShowMoveRelearner() && IsOnRelearnerMovesPage() && HasCachedRelearnableMoves(gMoveRelearnerState))
            return sText_Relearn;
        return NULL;
    }
}

static void PutPageWindowTilemaps(u8 page)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sMonSummaryScreen->windowIds); i++)
    {
        if (sMonSummaryScreen->windowIds[i] != WINDOW_NONE)
            PutWindowTilemap(sMonSummaryScreen->windowIds[i]);
    }
    ScheduleBgCopyTilemapToVram(0);
}

static void ClearPageWindowTilemaps(u8 page)
{
    u8 i;

    if (page == PSS_PAGE_BATTLE_MOVES)
        DestroyCategoryIcon();
    for (i = 0; i < ARRAY_COUNT(sMonSummaryScreen->windowIds); i++)
        RemoveWindowByIndex(i);

    ScheduleBgCopyTilemapToVram(0);
}

static u8 AddWindowFromTemplateList(const struct WindowTemplate *template, u8 templateId)
{
    u8 *windowIdPtr = &sMonSummaryScreen->windowIds[templateId];
    if (*windowIdPtr == WINDOW_NONE)
    {
        *windowIdPtr = AddWindow(&template[templateId]);
        FillWindowPixelBuffer(*windowIdPtr, PIXEL_FILL(0));
    }
    return *windowIdPtr;
}

static void RemoveWindowByIndex(u8 windowIndex)
{
    u8 *windowIdPtr = &sMonSummaryScreen->windowIds[windowIndex];
    if (*windowIdPtr != WINDOW_NONE)
    {
        ClearWindowTilemap(*windowIdPtr);
        RemoveWindow(*windowIdPtr);
        *windowIdPtr = WINDOW_NONE;
    }
}

static void PrintPageSpecificText(u8 pageIndex)
{
    u16 i;
    for (i = 0; i < ARRAY_COUNT(sMonSummaryScreen->windowIds); i++)
    {
        if (sMonSummaryScreen->windowIds[i] != WINDOW_NONE)
            FillWindowPixelBuffer(sMonSummaryScreen->windowIds[i], PIXEL_FILL(0));
    }
    sTextPrinterFunctions[pageIndex]();
}

static void CreateTextPrinterTask(u8 pageIndex)
{
    CreateTask(sTextPrinterTasks[pageIndex], 16);
}

static void PrintInfoPageText(void)
{
    if (sMonSummaryScreen->summary.isEgg)
    {
        PrintEggInfo();
        PrintEggMemo();
    }
    else
    {
        PrintMonDexNumberAndSpecies();
        PrintMonOTNameAndID();
        PrintHeldItemName();
        BufferMonTrainerMemo();
        PrintMonTrainerMemo();
    }
}

static void Task_PrintInfoPage(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    switch (data[0])
    {
    case 1:
        PrintMonDexNumberAndSpecies();
        break;
    case 2:
        PrintMonOTNameAndID();
        break;
    case 3:
        PrintHeldItemName();
        break;
    case 4:
        BufferMonTrainerMemo();
        break;
    case 5:
        PrintMonTrainerMemo();
        break;
    case 6:
        DestroyTask(taskId);
        return;
    }
    data[0]++;
}

static void PrintInfoValue(u32 row, const u8 *text, u32 color)
{
    PrintTextOnWindowToFitPx(AddWindowFromTemplateList(sPageInfoTemplate, PSS_DATA_WINDOW_INFO_VALUES), text, 6, INFO_ROW_Y(row), color, 86);
}

static void PrintMonDexNumberAndSpecies(void)
{
    struct PokeSummary *summary = &sMonSummaryScreen->summary;
    u32 dexNum = SpeciesToPokedexNum(summary->species);
    bool32 fourDigits = OBTAINABLE_DEX_COUNT > 999 && IsNationalPokedexEnabled();

    if (dexNum != 0xFFFF && dexNum != 0)
        ConvertIntToDecimalStringN(gStringVar1, dexNum, STR_CONV_MODE_LEADING_ZEROS, fourDigits ? 4 : 3);
    else
        StringCopy(gStringVar1, fourDigits ? gText_FourQuestionMarks : gText_ThreeQuestionMarks);
    PrintInfoValue(0, gStringVar1, summary->isShiny ? TEXT_ACCENT : TEXT_ON_PAPER);
    PrintInfoValue(1, GetSpeciesName(summary->species2), TEXT_ON_PAPER);
    // Row 2 is the types: SetMonTypeIcons.
}

static void PrintMonOTNameAndID(void)
{
    struct PokeSummary *summary = &sMonSummaryScreen->summary;

    if (InBattleFactory() == TRUE || InSlateportBattleTent() == TRUE)
    {
        PrintInfoValue(3, gText_RentalPkmn, TEXT_ON_PAPER);
        return;
    }
    PrintInfoValue(3, summary->OTName, summary->OTGender == MALE ? TEXT_MALE : TEXT_FEMALE);
    ConvertIntToDecimalStringN(gStringVar1, (u16)summary->OTID, STR_CONV_MODE_LEADING_ZEROS, 5);
    PrintInfoValue(4, gStringVar1, TEXT_ON_PAPER);
}

static void PrintMonAbility(void)
{
    enum Ability ability = GetAbilityBySpecies(sMonSummaryScreen->summary.species, sMonSummaryScreen->summary.abilityNum);
    u8 windowId = AddWindowFromTemplateList(sPageSkillsTemplate, PSS_DATA_WINDOW_SKILLS_ABILITY);

    PrintTextOnWindowToFitPx(windowId, gAbilitiesInfo[ability].name, 0, 1, TEXT_ON_PAPER, 84);
    PrintDescription(windowId, gAbilitiesInfo[ability].description, 0, 14, SUMMARY_ABILITY_TEXT_WIDTH);
}

static void BufferMonTrainerMemo(void)
{
    struct PokeSummary *sum = &sMonSummaryScreen->summary;
    const u8 *text;

    DynamicPlaceholderTextUtil_Reset();
    DynamicPlaceholderTextUtil_SetPlaceholderPtr(0, sMemoNatureTextColor);
    DynamicPlaceholderTextUtil_SetPlaceholderPtr(1, sMemoMiscTextColor);
    BufferNatureString();

    if (sum->mintNature != sum->nature)
    {
        DynamicPlaceholderTextUtil_SetPlaceholderPtr(5, sMemoHiddenNatureTextColor);
        DynamicPlaceholderTextUtil_SetPlaceholderPtr(6, gNaturesInfo[sum->mintNature].name);
        DynamicPlaceholderTextUtil_SetPlaceholderPtr(7, sText_EndParentheses);
    }

    if (InBattleFactory() == TRUE || InSlateportBattleTent() == TRUE || IsInGamePartnerMon() == TRUE)
    {
        DynamicPlaceholderTextUtil_ExpandPlaceholders(gStringVar4, gText_XNature);
    }
    else
    {
        u8 *metLevelString = Alloc(32);
        u8 *metLocationString = Alloc(32);
        GetMetLevelString(metLevelString);

        if (sum->metLocation < MAPSEC_NONE)
        {
            GetMapNameHandleAquaHideout(metLocationString, sum->metLocation);
            DynamicPlaceholderTextUtil_SetPlaceholderPtr(4, metLocationString);
        }

        if (DoesMonOTMatchOwner() == TRUE)
        {
            if (sum->metLevel == 0)
                text = (sum->metLocation >= MAPSEC_NONE) ? gText_XNatureHatchedSomewhereAt : gText_XNatureHatchedAtYZ;
            else
                text = (sum->metLocation >= MAPSEC_NONE) ? gText_XNatureMetSomewhereAt : gText_XNatureMetAtYZ;
        }
        else if (sum->metLocation == METLOC_FATEFUL_ENCOUNTER)
        {
            text = gText_XNatureFatefulEncounter;
        }
        else if (sum->metLocation != METLOC_IN_GAME_TRADE && DidMonComeFromGBAGames())
        {
            text = (sum->metLocation >= MAPSEC_NONE) ? gText_XNatureObtainedInTrade : gText_XNatureProbablyMetAt;
        }
        else
        {
            text = gText_XNatureObtainedInTrade;
        }

        DynamicPlaceholderTextUtil_ExpandPlaceholders(gStringVar4, text);
        Free(metLevelString);
        Free(metLocationString);
    }
}

static void PrintMonTrainerMemo(void)
{
    PrintTextOnWindow(AddWindowFromTemplateList(sPageInfoTemplate, PSS_DATA_WINDOW_INFO_MEMO), gStringVar4, 4, 2, TEXT_ON_PAPER);
}

static void BufferNatureString(void)
{
    struct PokemonSummaryScreenData *sumStruct = sMonSummaryScreen;
    DynamicPlaceholderTextUtil_SetPlaceholderPtr(2, gNaturesInfo[sumStruct->summary.nature].name);
    DynamicPlaceholderTextUtil_SetPlaceholderPtr(5, gText_EmptyString5);
    DynamicPlaceholderTextUtil_SetPlaceholderPtr(6, gText_EmptyString5);
    DynamicPlaceholderTextUtil_SetPlaceholderPtr(7, gText_EmptyString5);
}

static void GetMetLevelString(u8 *output)
{
    u8 level = sMonSummaryScreen->summary.metLevel;
    if (level == 0)
        level = EGG_HATCH_LEVEL;
    ConvertIntToDecimalStringN(output, level, STR_CONV_MODE_LEFT_ALIGN, 3);
    DynamicPlaceholderTextUtil_SetPlaceholderPtr(3, output);
}

static bool8 DoesMonOTMatchOwner(void)
{
    struct PokeSummary *sum = &sMonSummaryScreen->summary;
    u32 trainerId;
    u8 gender;

    if (sMonSummaryScreen->monList.mons == gEnemyParty)
    {
        u8 multiID = GetMultiplayerId() ^ 1;
        trainerId = gLinkPlayers[multiID].trainerId & 0xFFFF;
        gender = gLinkPlayers[multiID].gender;
        StringCopy(gStringVar1, gLinkPlayers[multiID].name);
    }
    else
    {
        trainerId = GetPlayerIDAsU32() & 0xFFFF;
        gender = gSaveBlock2Ptr->playerGender;
        StringCopy(gStringVar1, gSaveBlock2Ptr->playerName);
    }

    if (gender != sum->OTGender || trainerId != (sum->OTID & 0xFFFF) || StringCompareWithoutExtCtrlCodes(gStringVar1, sum->OTName))
        return FALSE;
    else
        return TRUE;
}

static bool8 DidMonComeFromGBAGames(void)
{
    struct PokeSummary *sum = &sMonSummaryScreen->summary;
    if (sum->metGame > 0 && sum->metGame <= VERSION_LEAF_GREEN)
        return TRUE;
    return FALSE;
}

bool8 DidMonComeFromRSE(void)
{
    struct PokeSummary *sum = &sMonSummaryScreen->summary;
    if (sum->metGame > 0 && sum->metGame <= VERSION_EMERALD)
        return TRUE;
    return FALSE;
}

static bool8 IsInGamePartnerMon(void)
{
    if ((gBattleTypeFlags & BATTLE_TYPE_INGAME_PARTNER) && gMain.inBattle)
    {
        if (sMonSummaryScreen->curMonIndex == 1 || sMonSummaryScreen->curMonIndex == 4 || sMonSummaryScreen->curMonIndex == 5)
            return TRUE;
    }
    return FALSE;
}

static void PrintEggInfo(void)
{
    PrintInfoValue(0, gText_ThreeQuestionMarks, TEXT_ON_PAPER);
    GetMonNickname(&sMonSummaryScreen->currentMon, gStringVar1);
    PrintInfoValue(1, gStringVar1, TEXT_ON_PAPER);
    PrintInfoValue(3, gText_FiveMarks, TEXT_ON_PAPER);
    PrintInfoValue(4, gText_FiveMarks, TEXT_ON_PAPER);
}

static const u8 *GetEggStateText(void)
{
    struct PokeSummary *sum = &sMonSummaryScreen->summary;

    if (sum->sanity == TRUE)
        return gText_EggWillTakeALongTime;
    else if (sum->friendship == 0 && IsNuzlockeActive() && NuzlockeFlagGet(NuzlockeGetCurrentRegionMapSectionId()))
        return gText_EggReadyToHatch_Nuzlocke;
    else if (sum->friendship <= 5)
        return gText_EggAboutToHatch;
    else if (sum->friendship <= 10)
        return gText_EggWillHatchSoon;
    else if (sum->friendship <= 40)
        return gText_EggWillTakeSomeTime;
    else
        return gText_EggWillTakeALongTime;
}

static void PrintEggMemo(void)
{
    const u8 *text;
    u8 windowId;
    struct PokeSummary *sum = &sMonSummaryScreen->summary;

    if (sMonSummaryScreen->summary.sanity != 1)
    {
        if (sum->metLocation == METLOC_FATEFUL_ENCOUNTER)
            text = gText_PeculiarEggNicePlace;
        else if (DidMonComeFromGBAGames() == FALSE || DoesMonOTMatchOwner() == FALSE)
            text = gText_PeculiarEggTrade;
        else if (sum->metLocation == METLOC_SPECIAL_EGG)
        #if IS_HNS
            text = gText_OddEggFromDaycare;
        #else
            text = (DidMonComeFromRSE() == TRUE) ? gText_EggFromHotSprings : gText_EggFromTraveler;
        #endif
        else
            text = gText_OddEggFoundByCouple;
    }
    else
    {
        text = gText_OddEggFoundByCouple;
    }

    // The two were in two boxes: now one below the other, two lines each.
    windowId = AddWindowFromTemplateList(sPageInfoTemplate, PSS_DATA_WINDOW_INFO_MEMO);
    PrintDescription(windowId, text, 4, 2, SUMMARY_EGG_TEXT_WIDTH);
    PrintDescription(windowId, GetEggStateText(), 4, 26, SUMMARY_EGG_TEXT_WIDTH);
}

static void PrintSkillsPageText(void)
{
    PrintStats();
    PrintSkillsKeysAndExp();
    PrintMonAbility();
}

static void Task_PrintSkillsPage(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (data[0])
    {
    case 1:
        PrintStats();
        break;
    case 2:
        PrintSkillsKeysAndExp();
        break;
    case 3:
        PrintMonAbility();
        break;
    case 4:
        DestroyTask(taskId);
        return;
    }
    data[0]++;
}

static void PrintHeldItemName(void)
{
    const u8 *text;

    if (sMonSummaryScreen->summary.item == ITEM_ENIGMA_BERRY_E_READER
        && IsMultiBattle() == TRUE
        && (sMonSummaryScreen->curMonIndex == 1 || sMonSummaryScreen->curMonIndex == 4 || sMonSummaryScreen->curMonIndex == 5))
    {
        text = GetItemName(ITEM_ENIGMA_BERRY_E_READER);
    }
    else if (sMonSummaryScreen->summary.item == ITEM_NONE)
    {
        text = gText_None;
    }
    else
    {
        CopyItemName(sMonSummaryScreen->summary.item, gStringVar1);
        text = gStringVar1;
    }
    PrintInfoValue(5, text, TEXT_ON_PAPER);
}

// The color of a stat's value: raised or lowered by the nature that counts,
// the mint's.
static u32 GetStatColor(enum Stat stat)
{
    const struct NatureInfo *nature = &gNaturesInfo[sMonSummaryScreen->summary.mintNature];

    if (stat == STAT_HP || !P_SUMMARY_SCREEN_NATURE_COLORS || nature->statUp == nature->statDown)
        return TEXT_ON_PAPER;
    if (stat == nature->statUp)
        return TEXT_FEMALE;
    if (stat == nature->statDown)
        return TEXT_MALE;
    return TEXT_ON_PAPER;
}

static void BufferStat(u8 *dst, u32 stat)
{
    if (!P_SUMMARY_SCREEN_IV_EV_VALUES && sMonSummaryScreen->skillsPageMode == SUMMARY_SKILLS_MODE_IVS)
        StringCopy(dst, GetLetterGrade(stat));
    else
        ConvertIntToDecimalStringN(dst, stat, STR_CONV_MODE_LEFT_ALIGN, 4); // some go over 999
}

static const u8 *GetLetterGrade(u32 stat)
{
    static const u8 gText_GradeF[] = _("F");
    static const u8 gText_GradeD[] = _("D");
    static const u8 gText_GradeC[] = _("C");
    static const u8 gText_GradeB[] = _("B");
    static const u8 gText_GradeA[] = _("A");
    static const u8 gText_GradeS[] = _("S");

    if (stat <= 0)
        return gText_GradeF;
    else if (stat <= 15)
        return gText_GradeD;
    else if (stat <= 25)
        return gText_GradeC;
    else if (stat <= 29)
        return gText_GradeB;
    else if (stat <= 30)
        return gText_GradeA;
    else
        return gText_GradeS;
}

// The six values, in whatever mode L, R and START left them, and the ribbons.
static void PrintStats(void)
{
    static const u8 sText_Slash[] = _("/");
    struct PokeSummary *summary = &sMonSummaryScreen->summary;
    u8 windowId = AddWindowFromTemplateList(sPageSkillsTemplate, PSS_DATA_WINDOW_SKILLS_STATS);
    const struct { u8 stat; u16 value; } rows[] =
    {
        { STAT_ATK, summary->atk },
        { STAT_DEF, summary->def },
        { STAT_SPATK, summary->spatk },
        { STAT_SPDEF, summary->spdef },
        { STAT_SPEED, summary->speed },
    };
    u32 i;

    BufferStat(gStringVar1, summary->currentHP);
    if (sMonSummaryScreen->skillsPageMode == SUMMARY_SKILLS_MODE_STATS)
    {
        StringAppend(gStringVar1, sText_Slash);
        BufferStat(gStringVar2, summary->maxHP);
        StringAppend(gStringVar1, gStringVar2);
    }
    PrintTextOnWindow(windowId, gStringVar1, 6, 0, TEXT_ON_PAPER);
    for (i = 0; i < ARRAY_COUNT(rows); i++)
    {
        BufferStat(gStringVar1, rows[i].value);
        PrintTextOnWindow(windowId, gStringVar1, 6, STAT_ROW_Y(i), GetStatColor(rows[i].stat));
    }

    if (summary->ribbonCount != 0)
    {
        ConvertIntToDecimalStringN(gStringVar1, summary->ribbonCount, STR_CONV_MODE_LEFT_ALIGN, 2);
        StringExpandPlaceholders(gStringVar4, gText_RibbonsVar1);
        PrintTextOnWindowRightAligned(windowId, gStringVar4, 94, STAT_ROW_Y(4), TEXT_ON_PAPER);
    }
}

static void PrintSkillsKeysAndExp(void)
{
    static const u8 sText_Keys[] = _("{START_BUTTON}STATS {R_BUTTON}IVs {L_BUTTON}EVs");
    struct PokeSummary *sum = &sMonSummaryScreen->summary;
    u8 windowId = AddWindowFromTemplateList(sPageSkillsTemplate, PSS_DATA_WINDOW_SKILLS_EXP);
    u32 expToNextLevel = 0;

    PrintTextOnWindow(windowId, sText_Keys, 54, 0, TEXT_ON_PANEL);
    ConvertIntToDecimalStringN(gStringVar1, sum->exp, STR_CONV_MODE_LEFT_ALIGN, 7);
    PrintTextOnWindow(windowId, gStringVar1, 8, 11, TEXT_ON_PAPER);

    if (sum->level < MAX_LEVEL && FlagGet(FLAG_LIMIT_TO_50) == FALSE)
        expToNextLevel = gExperienceTables[gSpeciesInfo[sum->species].growthRate][sum->level + 1] - sum->exp;
    StringCopy(gStringVar1, gText_NextLv);
    StringAppend(gStringVar1, gText_Space);
    ConvertIntToDecimalStringN(gStringVar2, expToNextLevel, STR_CONV_MODE_LEFT_ALIGN, 7);
    StringAppend(gStringVar1, gStringVar2);
    PrintTextOnWindow(windowId, gStringVar1, 96, 11, TEXT_ON_PAPER);
}

static void PrintMovesPageText(void)
{
    PrintMoveNameAndPP(0);
    PrintMoveNameAndPP(1);
    PrintMoveNameAndPP(2);
    PrintMoveNameAndPP(3);

    if (sMonSummaryScreen->mode == SUMMARY_MODE_SELECT_MOVE)
    {
        PrintNewMoveDetailsOrCancelText();
        PrintMoveDetails(GetMoveUnderCursor());
    }
    else
    {
        PrintMovesPageHint();
    }
}

static void Task_PrintMovesPage(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (data[0])
    {
    case 0:
        break;
    case 1 ... MAX_MON_MOVES:
        PrintMoveNameAndPP(data[0] - 1);
        break;
    case MAX_MON_MOVES + 1:
        if (sMonSummaryScreen->mode == SUMMARY_MODE_SELECT_MOVE)
            PrintNewMoveDetailsOrCancelText();
        else
            PrintMovesPageHint();
        break;
    case MAX_MON_MOVES + 2:
        if (sMonSummaryScreen->mode == SUMMARY_MODE_SELECT_MOVE)
            PrintMoveDetails(GetMoveUnderCursor());
        break;
    default:
        DestroyTask(taskId);
        return;
    }
    data[0]++;
}

static void PrintMoveNameAndPPAt(u32 row, enum Move move, u32 pp, u32 maxPP, u32 color)
{
    u8 windowId = AddWindowFromTemplateList(sPageMovesTemplate, PSS_DATA_WINDOW_MOVE_LIST);
    static const u8 sText_Slash[] = _("/");

    PrintTextOnWindowToFitPx(windowId, GetMoveName(move), 8, MOVE_ROW_Y(row) + 2, TEXT_ON_PANEL, 92);
    ConvertIntToDecimalStringN(gStringVar1, pp, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, maxPP, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringAppend(gStringVar1, sText_Slash);
    StringAppend(gStringVar1, gStringVar2);
    PrintTextOnWindowRightAligned(windowId, gStringVar1, 102, MOVE_ROW_Y(row) + 13, color);
}

static void PrintMoveNameAndPP(u8 moveIndex)
{
    struct PokeSummary *summary = &sMonSummaryScreen->summary;
    enum Move move = summary->moves[moveIndex];

    if (move != MOVE_NONE)
    {
        u32 maxPP = CalculatePPWithBonus(move, summary->ppBonuses, moveIndex);

        PrintMoveNameAndPPAt(moveIndex, move, summary->pp[moveIndex], maxPP, TEXT_PP + GetCurrentPpToMaxPpState(summary->pp[moveIndex], maxPP));
    }
    else
    {
        PrintTextOnWindow(AddWindowFromTemplateList(sPageMovesTemplate, PSS_DATA_WINDOW_MOVE_LIST), gText_OneDash, 8, MOVE_ROW_Y(moveIndex) + 2, TEXT_ON_PANEL);
    }
}

static void PrintMovePowerAndAccuracy(u8 windowId, enum Move move)
{
    u32 power = GetMovePower(move), accuracy = GetMoveAccuracy(move);

    ConvertIntToDecimalStringN(gStringVar1, power, STR_CONV_MODE_LEFT_ALIGN, 3);
    PrintTextOnWindow(windowId, power < 2 ? gText_ThreeDashes : gStringVar1, 70, 3, TEXT_ON_PAPER);
    ConvertIntToDecimalStringN(gStringVar1, accuracy, STR_CONV_MODE_LEFT_ALIGN, 3);
    PrintTextOnWindow(windowId, accuracy == 0 ? gText_ThreeDashes : gStringVar1, 70, 15, TEXT_ON_PAPER);
}

static enum Move GetMoveUnderCursor(void)
{
    if (sMonSummaryScreen->firstMoveIndex == MAX_MON_MOVES)
        return sMonSummaryScreen->newMove;
    return sMonSummaryScreen->summary.moves[sMonSummaryScreen->firstMoveIndex];
}

static void PrintMoveDetails(enum Move move)
{
    u8 windowId = AddWindowFromTemplateList(sPageMovesTemplate, PSS_DATA_WINDOW_MOVE_DETAILS);

    FillWindowPixelBuffer(windowId, PIXEL_FILL(0));
    if (move != MOVE_NONE)
    {
        const u8 *description;

        if (sMonSummaryScreen->currPageIndex == PSS_PAGE_BATTLE_MOVES)
        {
            if (B_SHOW_CATEGORY_ICON == TRUE)
                ShowCategoryIcon(GetBattleMoveCategory(move));
            PrintMovePowerAndAccuracy(windowId, move);
            description = GetMoveDescription(move);
        }
        else
        {
            description = gContestEffects[GetMoveContestEffect(move)].description;
        }
        PrintDescription(windowId, description, 4, 30, SUMMARY_MOVE_TEXT_WIDTH);
        // While the page changes, PssScroll puts it at the end.
        if (!FuncIsActiveTask(PssScroll))
            PutWindowTilemap(windowId);
    }
    else
    {
        DestroyCategoryIcon();
        ClearWindowTilemap(windowId);
        // PssScroll puts every open window back: this one must have nothing to show.
        CopyWindowToVram(windowId, COPYWIN_GFX);
    }

    ScheduleBgCopyTilemapToVram(0);
}

static void ClearFifthRow(void)
{
    u8 windowId = AddWindowFromTemplateList(sPageMovesTemplate, PSS_DATA_WINDOW_MOVE_LIST);

    FillWindowPixelRect(windowId, PIXEL_FILL(0), 0, MOVE_ROW_Y(MAX_MON_MOVES), WindowWidthPx(windowId), 32);
}

static void PrintNewMoveDetailsOrCancelText(void)
{
    enum Move move = sMonSummaryScreen->newMove;

    ClearFifthRow();
    if (move == MOVE_NONE)
        PrintTextOnWindow(AddWindowFromTemplateList(sPageMovesTemplate, PSS_DATA_WINDOW_MOVE_LIST), gText_Cancel, 8, MOVE_ROW_Y(MAX_MON_MOVES) + 7, TEXT_ON_PANEL);
    else
        PrintMoveNameAndPPAt(MAX_MON_MOVES, move, GetMovePP(move), GetMovePP(move), TEXT_ON_PANEL);
}

// Below the plates while no move is being chosen: what A does. The header has
// room for one button only, and START is less obvious.
static void PrintMovesPageHint(void)
{
    static const u8 sText_Info[] = _("{A_BUTTON} DETAILS");
    u8 windowId = AddWindowFromTemplateList(sPageMovesTemplate, PSS_DATA_WINDOW_MOVE_LIST);
    s32 top = MOVE_ROW_Y(MAX_MON_MOVES) + 5;

    ClearFifthRow();
    UiKit_FillLean(windowId, 14, top, 82, top + 13, UI_KIT_TAB, UI_KIT_LEAN_BOTH);
    PrintTextOnWindow(windowId, sText_Info, 16, top + 1, TEXT_ON_PANEL);
}

static void SwapMovesNamesPP(u8 moveIndex1, u8 moveIndex2)
{
    u8 windowId = AddWindowFromTemplateList(sPageMovesTemplate, PSS_DATA_WINDOW_MOVE_LIST);

    FillWindowPixelRect(windowId, PIXEL_FILL(0), 0, MOVE_ROW_Y(moveIndex1) + 2, WindowWidthPx(windowId), 26);
    FillWindowPixelRect(windowId, PIXEL_FILL(0), 0, MOVE_ROW_Y(moveIndex2) + 2, WindowWidthPx(windowId), 26);
    PrintMoveNameAndPP(moveIndex1);
    PrintMoveNameAndPP(moveIndex2);
}

static void PrintHMMovesCantBeForgotten(void)
{
    u8 windowId = AddWindowFromTemplateList(sPageMovesTemplate, PSS_DATA_WINDOW_MOVE_DETAILS);
    FillWindowPixelBuffer(windowId, PIXEL_FILL(0));
    PrintDescription(windowId, gText_HMMovesCantBeForgotten2, 4, 30, SUMMARY_MOVE_TEXT_WIDTH);
}

static void ResetSpriteIds(void)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sMonSummaryScreen->spriteIds); i++)
        sMonSummaryScreen->spriteIds[i] = SPRITE_NONE;
}

static void DestroySpriteInArray(u8 spriteArrayId)
{
    if (sMonSummaryScreen->spriteIds[spriteArrayId] != SPRITE_NONE)
    {
        DestroySprite(&gSprites[sMonSummaryScreen->spriteIds[spriteArrayId]]);
        sMonSummaryScreen->spriteIds[spriteArrayId] = SPRITE_NONE;
    }
}

static void SetSpriteInvisibility(u8 spriteArrayId, bool8 invisible)
{
    if (sMonSummaryScreen->spriteIds[spriteArrayId] != SPRITE_NONE)
        gSprites[sMonSummaryScreen->spriteIds[spriteArrayId]].invisible = invisible;
}

static void HidePageSpecificSprites(void)
{
    // Keeps Pokémon, caught ball and status sprites visible, and the cursor:
    // it is there only while going from one moves page to the other.
    u8 i;

    for (i = SPRITE_ARR_ID_TYPE; i < SPRITE_ARR_ID_MOVE_SELECTOR1; i++)
        SetSpriteInvisibility(i, TRUE);
    SetSpriteInvisibility(SPRITE_ARR_ID_POKERUS, TRUE);
    if (sMonSummaryScreen->markingsSprite != NULL)
        sMonSummaryScreen->markingsSprite->invisible = TRUE;
}

static void SetTypeIcons(void)
{
    switch (sMonSummaryScreen->currPageIndex)
    {
    case PSS_PAGE_INFO:
        SetMonTypeIcons();
        break;
    case PSS_PAGE_BATTLE_MOVES:
        SetMoveTypeIcons();
        SetNewMoveTypeIcon();
        break;
    case PSS_PAGE_CONTEST_MOVES:
        SetContestMoveTypeIcons();
        SetNewMoveTypeIcon();
        break;
    }
}

static void CreateMoveTypeIcons(void)
{
    u8 i;

    for (i = SPRITE_ARR_ID_TYPE; i < SPRITE_ARR_ID_TYPE + TYPE_ICON_SPRITE_COUNT; i++)
    {
        if (sMonSummaryScreen->spriteIds[i] == SPRITE_NONE)
            sMonSummaryScreen->spriteIds[i] = CreateSprite(&gSpriteTemplate_MoveTypes, 0, 0, 2);

        SetSpriteInvisibility(i, TRUE);
    }
}

void SetTypeSpritePosAndPal(enum Type typeId, u8 x, u8 y, u8 spriteArrayId)
{
    struct Sprite *sprite = &gSprites[sMonSummaryScreen->spriteIds[spriteArrayId]];
    StartSpriteAnim(sprite, typeId);
    if (typeId < NUMBER_OF_MON_TYPES)
        sprite->oam.paletteNum = gTypesInfo[typeId].palette;
    else
        sprite->oam.paletteNum = gContestCategoryInfo[typeId - NUMBER_OF_MON_TYPES].palette;
    sprite->x = x + 16;
    sprite->y = y + 8;
    SetSpriteInvisibility(spriteArrayId, FALSE);
}

static void SetMonTypeIcons(void)
{
    struct PokeSummary *summary = &sMonSummaryScreen->summary;
    if (summary->isEgg)
    {
        SetTypeSpritePosAndPal(TYPE_MYSTERY, 70, 45, SPRITE_ARR_ID_TYPE);
        SetSpriteInvisibility(SPRITE_ARR_ID_TYPE + 1, TRUE);
    }
    else
    {
        SetTypeSpritePosAndPal(GetSpeciesType(summary->species, 0), 70, 45, SPRITE_ARR_ID_TYPE);
        if (GetSpeciesType(summary->species, 0) != GetSpeciesType(summary->species, 1))
        {
            SetTypeSpritePosAndPal(GetSpeciesType(summary->species, 1), 104, 45, SPRITE_ARR_ID_TYPE + 1);
            SetSpriteInvisibility(SPRITE_ARR_ID_TYPE + 1, FALSE);
        }
        else
        {
            SetSpriteInvisibility(SPRITE_ARR_ID_TYPE + 1, TRUE);
        }
        if (P_SHOW_TERA_TYPE >= GEN_9)
        {
            SetTypeSpritePosAndPal(summary->teraType, 138, 45, SPRITE_ARR_ID_TYPE + 2);
        }
    }
}

static void SetMoveTypeIcons(void)
{
    u32 i;
    struct PokeSummary *summary = &sMonSummaryScreen->summary;
    struct Pokemon *mon = &sMonSummaryScreen->currentMon;
    enum Type type;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (summary->moves[i] != MOVE_NONE)
        {
            type = GetMoveType(summary->moves[i]);
            if (P_SHOW_DYNAMIC_TYPES)
            {
                enum MonState state = gMain.inBattle ? MON_IN_BATTLE : MON_OUTSIDE_BATTLE;
                type = CheckDynamicMoveType(mon, summary->moves[i], 0, state); // Bug: in battle, this only shows the dynamic type of battler in position 0
            }

            SetTypeSpritePosAndPal(type, 36, 30 + MOVE_ROW_Y(i), i + SPRITE_ARR_ID_TYPE);
        }
        else
        {
            SetSpriteInvisibility(i + SPRITE_ARR_ID_TYPE, TRUE);
        }
    }
}

static void SetContestMoveTypeIcons(void)
{
    u8 i;
    struct PokeSummary *summary = &sMonSummaryScreen->summary;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (summary->moves[i] != MOVE_NONE)
            SetTypeSpritePosAndPal(NUMBER_OF_MON_TYPES + GetMoveContestCategory(summary->moves[i]), 36, 30 + MOVE_ROW_Y(i), i + SPRITE_ARR_ID_TYPE);
        else
            SetSpriteInvisibility(i + SPRITE_ARR_ID_TYPE, TRUE);
    }
}

static void SetNewMoveTypeIcon(void)
{
    enum Type type = GetMoveType(sMonSummaryScreen->newMove);
    struct Pokemon *mon = &sMonSummaryScreen->currentMon;

    if (P_SHOW_DYNAMIC_TYPES)
    {
        enum MonState state = gMain.inBattle ? MON_IN_BATTLE : MON_OUTSIDE_BATTLE;
        type = CheckDynamicMoveType(mon, sMonSummaryScreen->newMove, 0, state);  // Bug: in battle, this only shows the dynamic type of battler in position 0
    }

    if (sMonSummaryScreen->newMove == MOVE_NONE)
    {
        SetSpriteInvisibility(SPRITE_ARR_ID_TYPE + 4, TRUE);
    }
    else
    {
        if (sMonSummaryScreen->currPageIndex == PSS_PAGE_BATTLE_MOVES)
        {
            SetTypeSpritePosAndPal(type, 36, 30 + MOVE_ROW_Y(MAX_MON_MOVES), SPRITE_ARR_ID_TYPE + 4);
        }
        else
        {
            SetTypeSpritePosAndPal(NUMBER_OF_MON_TYPES + GetMoveContestCategory(sMonSummaryScreen->newMove), 36, 30 + MOVE_ROW_Y(MAX_MON_MOVES), SPRITE_ARR_ID_TYPE + 4);
        }
    }
}

static void SwapMovesTypeSprites(u8 moveIndex1, u8 moveIndex2)
{
    struct Sprite *sprite1 = &gSprites[sMonSummaryScreen->spriteIds[moveIndex1 + SPRITE_ARR_ID_TYPE]];
    struct Sprite *sprite2 = &gSprites[sMonSummaryScreen->spriteIds[moveIndex2 + SPRITE_ARR_ID_TYPE]];

    u8 temp = sprite1->animNum;
    sprite1->animNum = sprite2->animNum;
    sprite2->animNum = temp;

    temp = sprite1->oam.paletteNum;
    sprite1->oam.paletteNum = sprite2->oam.paletteNum;
    sprite2->oam.paletteNum = temp;

    sprite1->animBeginning = TRUE;
    sprite1->animEnded = FALSE;
    sprite2->animBeginning = TRUE;
    sprite2->animEnded = FALSE;
}

static u8 LoadMonGfxAndSprite(struct Pokemon *mon, s16 *state)
{
    struct PokeSummary *summary = &sMonSummaryScreen->summary;

    switch (*state)
    {
    default:
        return CreateMonSprite(mon);
    case 0:
        if (gMain.inBattle)
        {
            HandleLoadSpecialPokePicIsEgg(TRUE,
                                     gMonSpritesGfxPtr->spritesGfx[B_POSITION_OPPONENT_LEFT],
                                     summary->species,
                                     summary->pid,
                                     summary->isEgg);
        }
        else
        {
            if (gMonSpritesGfxPtr != NULL)
            {
                HandleLoadSpecialPokePicIsEgg(TRUE,
                                         gMonSpritesGfxPtr->spritesGfx[B_POSITION_OPPONENT_LEFT],
                                         summary->species,
                                         summary->pid,
                                         summary->isEgg);
            }
            else
            {
                HandleLoadSpecialPokePicIsEgg(TRUE,
                                         MonSpritesGfxManager_GetSpritePtr(MON_SPR_GFX_MANAGER_A, B_POSITION_OPPONENT_LEFT),
                                         summary->species,
                                         summary->pid,
                                         summary->isEgg);
            }
        }
        (*state)++;
        return 0xFF;
    case 1:
        LoadSpritePaletteWithTag(GetMonSpritePalFromSpeciesAndPersonalityIsEgg(summary->species, summary->isShiny, summary->pid, summary->isEgg), summary->species2);
        SetMultiuseSpriteTemplateToPokemon(summary->species2, B_POSITION_OPPONENT_LEFT);
        (*state)++;
        return 0xFF;
    }
}

static void PlayMonCry(void)
{
    struct PokeSummary *summary = &sMonSummaryScreen->summary;
    if (!summary->isEgg)
    {
        if (ShouldPlayNormalMonCry(&sMonSummaryScreen->currentMon) == TRUE)
            PlayCry_ByMode(summary->species2, 0, CRY_MODE_NORMAL);
        else
            PlayCry_ByMode(summary->species2, 0, CRY_MODE_WEAK);
    }
}

#define PICTURE_X 204
#define PICTURE_Y 76

static u8 CreateMonSprite(struct Pokemon *unused)
{
    struct PokeSummary *summary = &sMonSummaryScreen->summary;
    u8 spriteId = CreateSprite(&gMultiuseSpriteTemplate, PICTURE_X, PICTURE_Y, 5);

    FreeSpriteOamMatrix(&gSprites[spriteId]);
    gSprites[spriteId].data[0] = summary->species2;
    gSprites[spriteId].data[2] = 0;
    gSprites[spriteId].callback = SpriteCB_Pokemon;
    gSprites[spriteId].oam.priority = 2; // the popup covers its feet
    sMonSummaryScreen->cryPlayed = FALSE;
    sMonSummaryScreen->idleTimer = 0;

    return spriteId;
}

static void SpriteCB_Pokemon(struct Sprite *sprite)
{
    struct PokeSummary *summary = &sMonSummaryScreen->summary;

    if (!gPaletteFade.active && sprite->data[2] != 1)
    {
        // Already looking at the page: on the right, the pictures are as drawn.
        sprite->data[1] = TRUE;
        if (!sMonSummaryScreen->cryPlayed)
            PlayMonCry();
        sMonSummaryScreen->cryPlayed = TRUE;
        PokemonSummaryDoMonAnimation(sprite, sprite->data[0], summary->isEgg);
    }
}

// The shadow is the picture's own tiles and matrix in one color, blended: no
// VRAM and no second animation.
static void SpriteCB_MonShadow(struct Sprite *sprite)
{
    u32 monSpriteId = sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MON];
    struct Sprite *mon = &gSprites[monSpriteId];

    sprite->invisible = (monSpriteId == SPRITE_NONE || mon->invisible);
    if (sprite->invisible)
        return;
    sprite->x = mon->x - 5;
    sprite->y = mon->y - 2;
    sprite->x2 = mon->x2;
    sprite->y2 = mon->y2;
    sprite->centerToCornerVecX = mon->centerToCornerVecX;
    sprite->centerToCornerVecY = mon->centerToCornerVecY;
    sprite->oam.tileNum = mon->oam.tileNum;
    sprite->oam.affineMode = mon->oam.affineMode;
    sprite->oam.matrixNum = mon->oam.matrixNum;
}

static void CreateMonShadowSprite(void)
{
    static const struct OamData sOamData_MonShadow =
    {
        .objMode = ST_OAM_OBJ_BLEND,
        .shape = SPRITE_SHAPE(64x64),
        .size = SPRITE_SIZE(64x64),
        .priority = 2,
    };
    static const struct SpriteTemplate sSpriteTemplate_MonShadow =
    {
        .tileTag = TAG_MOVE_SELECTOR, // any sheet: the tiles are the picture's
        .paletteTag = TAG_MON_SHADOW,
        .oam = &sOamData_MonShadow,
        .callback = SpriteCB_MonShadow,
    };
    u8 spriteId = CreateSprite(&sSpriteTemplate_MonShadow, PICTURE_X, PICTURE_Y, 6);

    if (spriteId != MAX_SPRITES)
        sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_SHADOW] = spriteId;
}

#define IDLE_ANIM_FRAMES 300

// The picture moves again every five seconds, without the cry.
static void RunIdleAnim(void)
{
    u32 spriteId, i;

    if (sMonSummaryScreen == NULL) // closed by the task that has just run
        return;
    spriteId = sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MON];
    if (spriteId == SPRITE_NONE || sMonSummaryScreen->summary.isEgg || gPaletteFade.active
     || gSprites[spriteId].callback != SpriteCallbackDummy)
        return;
    if (++sMonSummaryScreen->idleTimer < IDLE_ANIM_FRAMES)
        return;
    sMonSummaryScreen->idleTimer = 0;
    // An animation leaves its own values behind.
    for (i = 1; i < ARRAY_COUNT(gSprites[spriteId].data); i++)
        gSprites[spriteId].data[i] = 0;
    gSprites[spriteId].data[0] = sMonSummaryScreen->summary.species2;
    gSprites[spriteId].callback = SpriteCB_Pokemon;
}

// Track and then destroy Task_PokemonSummaryAnimateAfterDelay
// Normally destroys itself but it can be interrupted before the animation starts
void SummaryScreen_SetAnimDelayTaskId(u8 taskId)
{
    sAnimDelayTaskId = taskId;
}

static void SummaryScreen_DestroyAnimDelayTask(void)
{
    if (sAnimDelayTaskId != TASK_NONE)
    {
        DestroyTask(sAnimDelayTaskId);
        sAnimDelayTaskId = TASK_NONE;
    }
}

static bool32 UNUSED IsMonAnimationFinished(void)
{
    if (gSprites[sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MON]].callback == SpriteCallbackDummy)
        return FALSE;
    else
        return TRUE;
}

static void StopPokemonAnimations(void)  // A subtle effect, this function stops Pokémon animations when leaving the PSS
{
    u16 i;
    u16 paletteIndex;

    gSprites[sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MON]].animPaused = TRUE;
    gSprites[sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MON]].callback = SpriteCallbackDummy;
    StopPokemonAnimationDelayTask();

    paletteIndex = OBJ_PLTT_ID(gSprites[sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MON]].oam.paletteNum);

    for (i = 0; i < 16; i++)
    {
        u16 id = i + paletteIndex;
        gPlttBufferUnfaded[id] = gPlttBufferFaded[id];
    }
}

static void CreateMonMarkingsSprite(struct Pokemon *mon)
{
    struct Sprite *sprite = CreateMonMarkingAllCombosSprite(TAG_MON_MARKINGS, TAG_MON_MARKINGS, sMarkings_Pal);

    sMonSummaryScreen->markingsSprite = sprite;
    if (sprite != NULL)
    {
        StartSpriteAnim(sprite, GetMonData(mon, MON_DATA_MARKINGS));
        sMonSummaryScreen->markingsSprite->x = 24;
        sMonSummaryScreen->markingsSprite->y = 103;
        sMonSummaryScreen->markingsSprite->oam.priority = 1;
        // Made again with each Pokémon, and SetInfoPageIcons only comes some
        // frames later: on the other pages it flashed (#331).
        sMonSummaryScreen->markingsSprite->invisible = (sMonSummaryScreen->currPageIndex != PSS_PAGE_INFO);
    }
}

// The dark bar of the info page: markings, and the smile of a cured Pokérus.
static void SetInfoPageIcons(void)
{
    bool32 onPage = (sMonSummaryScreen->currPageIndex == PSS_PAGE_INFO);
    u8 *spriteId = &sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_POKERUS];

    if (sMonSummaryScreen->markingsSprite != NULL)
        sMonSummaryScreen->markingsSprite->invisible = !onPage;
    if (*spriteId == SPRITE_NONE)
        *spriteId = CreateSprite(&sSpriteTemplate_PokerusCured, 50, 103, 0);
    if (*spriteId == MAX_SPRITES)
        *spriteId = SPRITE_NONE;
    else
        SetSpriteInvisibility(SPRITE_ARR_ID_POKERUS, !onPage || !ShouldPokemonShowCuredPokerus(&sMonSummaryScreen->currentMon));
}

static void RemoveAndCreateMonMarkingsSprite(struct Pokemon *mon)
{
    DestroySprite(sMonSummaryScreen->markingsSprite);
    FreeSpriteTilesByTag(TAG_MON_MARKINGS);
    CreateMonMarkingsSprite(mon);
}

static void CreateCaughtBallSprite(struct Pokemon *mon)
{
    enum PokeBall ball = GetMonData(mon, MON_DATA_POKEBALL);

    LoadBallGfx(ball);
    sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_BALL] = CreateSprite(&gPokeBalls[ball].spriteTemplate, 231, 37, 0);
    gSprites[sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_BALL]].callback = SpriteCallbackDummy;
    gSprites[sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_BALL]].oam.priority = 1;
}

static void CreateSetStatusSprite(void)
{
    u8 *spriteId = &sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_STATUS];
    u8 statusAnim;

    if (*spriteId == SPRITE_NONE)
        *spriteId = CreateSprite(&sSpriteTemplate_StatusCondition, 207, 38, 0);

    statusAnim = GetMonAilment(&sMonSummaryScreen->currentMon);
    if (statusAnim != 0)
    {
        StartSpriteAnim(&gSprites[*spriteId], statusAnim - 1);
        SetSpriteInvisibility(SPRITE_ARR_ID_STATUS, FALSE);
    }
    else
    {
        SetSpriteInvisibility(SPRITE_ARR_ID_STATUS, TRUE);
    }
}

static void CreateMoveSelectorSprites(u8 idArrayStart)
{
    u8 i;
    u8 *spriteIds = &sMonSummaryScreen->spriteIds[idArrayStart];

    if (sMonSummaryScreen->currPageIndex >= PSS_PAGE_BATTLE_MOVES)
    {
        // Above the plate of the page and below the text and the type icons.
        u8 subpriority = (idArrayStart == SPRITE_ARR_ID_MOVE_SELECTOR1) ? 5 : 4;

        for (i = 0; i < MOVE_SELECTOR_SPRITES_COUNT; i++)
        {
            spriteIds[i] = CreateSprite(&sMoveSelectorSpriteTemplate, 32 + i * 56, 32, subpriority);
            gSprites[spriteIds[i]].hFlip = i;
            StartSpriteAnim(&gSprites[spriteIds[i]], 0);
            gSprites[spriteIds[i]].callback = SpriteCB_MoveSelector;
            gSprites[spriteIds[i]].data[0] = idArrayStart;
            SpriteCB_MoveSelector(&gSprites[spriteIds[i]]);
        }
    }
}

static void SpriteCB_MoveSelector(struct Sprite *sprite)
{
    if (sprite->data[0] == SPRITE_ARR_ID_MOVE_SELECTOR1)
        sprite->y2 = MOVE_ROW_Y(sMonSummaryScreen->firstMoveIndex);
    else
        sprite->y2 = MOVE_ROW_Y(sMonSummaryScreen->secondMoveIndex);
}

static void DestroyMoveSelectorSprites(u8 firstArrayId)
{
    u8 i;
    for (i = 0; i < MOVE_SELECTOR_SPRITES_COUNT; i++)
        DestroySpriteInArray(firstArrayId + i);
}

// 1: grey, the move that is being moved. 0: the cursor.
static void SetMainMoveSelectorColor(u8 which)
{
    u8 i;

    for (i = 0; i < MOVE_SELECTOR_SPRITES_COUNT; i++)
        StartSpriteAnim(&gSprites[sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MOVE_SELECTOR1 + i]], which);
}

static inline bool32 ShouldShowMoveRelearner(void)
{
    return (P_SUMMARY_SCREEN_MOVE_RELEARNER
         && !sMonSummaryScreen->lockMovesFlag
         && sMonSummaryScreen->mode != SUMMARY_MODE_BOX_CURSOR
         && sMonSummaryScreen->hasRelearnableMoves
         && !InBattleFactory()
         && !InSlateportBattleTent());
}

static inline bool32 ShouldShowRename(void)
{
    return (P_SUMMARY_SCREEN_RENAME
         && !sMonSummaryScreen->lockMovesFlag
         && !sMonSummaryScreen->summary.isEgg
         && sMonSummaryScreen->mode != SUMMARY_MODE_BOX_CURSOR
         && !InBattleFactory()
         && !InSlateportBattleTent()
         && GetPlayerIDAsU32() == sMonSummaryScreen->summary.OTID);
}

static void CB2_ReturnToSummaryScreenFromNamingScreen(void)
{
    SetBoxMonData(GetSelectedBoxMonFromPcOrParty(), MON_DATA_NICKNAME, gStringVar2);
    ShowPokemonSummaryScreen(SUMMARY_MODE_NORMAL, gPlayerParty, gSpecialVar_0x8004, gPlayerPartyCount - 1, gInitialSummaryScreenCallback);
}

static void CB2_PssChangePokemonNickname(void)
{
    ChangePokemonNicknameWithCallback(CB2_ReturnToSummaryScreenFromNamingScreen);
}

#if TESTING
bool32 SummaryScreen_TestIsFreed(void)
{
    return sMonSummaryScreen == NULL;
}

// FALSE while the screen is not open.
bool32 SummaryScreen_TestGetState(struct SummaryScreenTestState *state)
{
    const struct WindowTemplate *template;
    struct PokeSummary *summary;
    const u32 *tiles;
    u16 *bar;

    if (sMonSummaryScreen == NULL || gMain.callback2 != MainCB2)
        return FALSE;
    summary = &sMonSummaryScreen->summary;
    state->skills[STAT_HP] = summary->currentHP;
    state->skills[STAT_ATK] = summary->atk;
    state->skills[STAT_DEF] = summary->def;
    state->skills[STAT_SPATK] = summary->spatk;
    state->skills[STAT_SPDEF] = summary->spdef;
    state->skills[STAT_SPEED] = summary->speed;
    state->page = sMonSummaryScreen->currPageIndex;
    state->hint = GetHeaderHint();
    state->cursorRow = 0xFF;
    if (sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MOVE_SELECTOR1] != SPRITE_NONE
     && !gSprites[sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MOVE_SELECTOR1]].invisible)
        state->cursorRow = gSprites[sMonSummaryScreen->spriteIds[SPRITE_ARR_ID_MOVE_SELECTOR1]].y2 / MOVE_ROW_Y(1);
    state->hpBarPixels = 0;
    bar = &sMonSummaryScreen->pageTilemaps[PSS_PAGE_SKILLS][HP_BAR_TILEMAP_START];
    for (u32 i = 0; i < BAR_TILES; i++)
        state->hpBarPixels += bar[i] - TILE_HP_BAR_TOP;
    state->markingsShown = sMonSummaryScreen->markingsSprite != NULL && !sMonSummaryScreen->markingsSprite->invisible;
    state->detailsInVram = FALSE;
    template = &sPageMovesTemplate[PSS_DATA_WINDOW_MOVE_DETAILS];
    tiles = (const u32 *)(BG_CHAR_ADDR(GetBgAttribute(template->bg, BG_ATTR_CHARBASEINDEX)) + template->baseBlock * TILE_SIZE_4BPP);
    for (u32 i = 0; i < template->width * template->height * TILE_SIZE_4BPP / sizeof(u32); i++)
        state->detailsInVram |= tiles[i] != 0;
    return TRUE;
}
#endif // TESTING

// The companion app lists the moves and the new one while the player picks
// which to forget (include/hasep_symbols.h). MainCB2 is a name many files have.
HASEP_EXPORT(sMonSummaryScreen);
HASEP_EXPORT_VALUE(SummaryScreen_MainCB2, "SummaryScreen_MainCB2", MainCB2);
// Offsets into it, exported and not pinned: Heart and Soul's are others, and
// this struct is Hasep's to change.
HASEP_EXPORT_VALUE(SUMMARY_MODE_OFFSET, "SUMMARY_MODE_OFFSET", offsetof(struct PokemonSummaryScreenData, mode));
HASEP_EXPORT_VALUE(SUMMARY_MON_INDEX_OFFSET, "SUMMARY_MON_INDEX_OFFSET", offsetof(struct PokemonSummaryScreenData, curMonIndex));
HASEP_EXPORT_VALUE(SUMMARY_NEW_MOVE_OFFSET, "SUMMARY_NEW_MOVE_OFFSET", offsetof(struct PokemonSummaryScreenData, newMove));
STATIC_ASSERT(SUMMARY_MODE_SELECT_MOVE == 4, HasepSummaryModeSelectMove);
