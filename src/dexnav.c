#include "global.h"
#include "catch_panel.h"
#include "overworld_catch.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "bg.h"
#include "data.h"
#include "daycare.h"
#include "decompress.h"
#include "dexnav.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "field_effect.h"
#include "field_effect_helpers.h"
#include "field_message_box.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "fieldmap.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "item.h"
#include "level_scaling.h"
#include "international_string_util.h"
#include "m4a.h"
#include "map_name_popup.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "metatile_behavior.h"
#include "move.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_summary_screen.h"
#include "random.h"
#include "randomizer.h"
#include "safari_zone.h"
#include "region_map.h"
#include "rtc.h"
#include "scanline_effect.h"
#include "script.h"
#include "script_pokemon_util.h"
#include "sound.h"
#include "sprite.h"
#include "start_menu.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "option_menu.h"
#include "ui_kit.h"
#include "wild_encounter.h"
#include "window.h"
#include "constants/species.h"
#include "constants/maps.h"
#include "constants/field_effects.h"
#include "constants/items.h"
#include "constants/songs.h"
#include "constants/abilities.h"
#include "constants/rgb.h"
#include "constants/region_map_sections.h"
#include "gba/m4a_internal.h"

#if DEXNAV_ENABLED
STATIC_ASSERT(DN_FLAG_SEARCHING != 0, DNFlagSearching_Must_Not_Be_Zero);
STATIC_ASSERT(DN_FLAG_DETECTOR_MODE != 0, DNFlagDetectorMode_Must_Not_Be_Zero);
STATIC_ASSERT(DN_VAR_SPECIES != 0, DNVarSpecies_Must_Not_Be_Zero);
STATIC_ASSERT(DN_VAR_STEP_COUNTER != 0, DNVarStepCounter_Must_Not_Be_Zero);
#endif
STATIC_ASSERT(USE_DEXNAV_SEARCH_LEVELS == DEXNAV_SEARCH_LEVELS_DISABLED
           || USE_DEXNAV_SEARCH_LEVELS == DEXNAV_SEARCH_LEVELS_PER_SPECIES
           || USE_DEXNAV_SEARCH_LEVELS == DEXNAV_SEARCH_LEVELS_REGISTERED_SPECIES,
           InvalidDexNavSearchLevelMode);
#if USE_DEXNAV_SEARCH_LEVELS == DEXNAV_SEARCH_LEVELS_REGISTERED_SPECIES
STATIC_ASSERT(DN_VAR_SEARCH_LEVEL != 0, DNVarSearchLevel_Must_Not_Be_Zero);
#endif

// Defines
enum WindowIds
{
    WINDOW_HEADER,
    WINDOW_GRID,
    WINDOW_PANEL,
    WINDOW_HINTS,
    WINDOW_COUNT,
};

enum Statuses
{
    STATUS_INVALID_SEARCH,
    STATUS_CHOOSE_MON,
    STATUS_LOCKED,
    STATUS_NO_DATA,
    STATUS_INCORRECT_AREA,
};

struct DexNavSearch
{
    u16 species;
    u16 moves[MAX_MON_MOVES];
    u16 heldItem;
    u8 abilityNum;
    u8 potential;
    u8 searchLevel;
    u8 monLevel;
    u8 proximity;
    u8 environment;
    s16 tileX;
    s16 tileY;
    u8 fldEffSpriteId;
    u8 fldEffId;
    u8 movementCount;
    u8 windowId;
    u8 iconSpriteId;
    u8 eyeSpriteId;
    u8 itemSpriteId;
    u8 starSpriteIds[3];
    u8 ownedIconSpriteId;
    u8 exclamationSpriteId;
    u32 startingTime;
    u8 hiddenSearch:1;
    u8 isHiddenMon:1;
    u8 unk:6;
    u16 palBuffer[16];
};

struct DexNavGUI
{
    MainCallback savedCallback;
    u8 state;
    u8 drawnRow; // the cell the band is on
    u8 drawnCol;
    u16 landSpecies[LAND_WILD_COUNT];
    u16 waterSpecies[WATER_WILD_COUNT];
    u16 hiddenSpecies[HIDDEN_WILD_COUNT];
    u8 cursorRow;
    u8 cursorCol;
    u8 environment;
    u8 potential;
    u8 typeIconSpriteIds[2];
    u8 starSpriteIds[3];
};

// RAM

EWRAM_DATA static struct DexNavSearch *sDexNavSearchDataPtr = NULL;
EWRAM_DATA static struct DexNavGUI *sDexNavUiDataPtr = NULL;
EWRAM_DATA static u8 *sBg1TilemapBuffer = NULL;
EWRAM_DATA u16 gDexNavSpecies = SPECIES_NONE;

//// Function Declarations
//GUI
static void Task_DexNavWaitFadeIn(u8 taskId);
static void Task_DexNavMain(u8 taskId);
static void PrintCurrentSpeciesInfo(void);
static void DrawCell(u32 row, u32 col);
// SEARCH
static bool8 TryStartHiddenMonFieldEffect(enum EncounterType environment, u8 xSize, u8 ySize, bool8 smallScan);
static void DexNavGenerateMoveset(u16 species, u8 searchLevel, u8 encounterLevel, u16 *moveDst);
static u16 DexNavGenerateHeldItem(u16 species, u8 searchLevel);
static u8 DexNavGetAbilityNum(u16 species, u8 searchLevel);
static u8 DexNavGeneratePotential(u8 searchLevel);
static u8 DexNavTryGenerateMonLevel(u16 species, enum EncounterType environment);
static u8 GetEncounterLevelFromMapData(u16 species, enum EncounterType environment);
static void CreateDexNavWildMon(u16 species, u8 potential, u8 level, u8 abilityNum, enum Item item, enum Move *moves);
static u8 GetPlayerDistance(s16 x, s16 y);
static u8 DexNavPickTile(enum EncounterType environment, u8 xSize, u8 ySize, bool8 smallScan);
static void DexNavProximityUpdate(void);
static void DexNavDrawIcons(void);
static void DexNavUpdateSearchWindow(u8 proximity, u8 searchLevel);
// HIDDEN MONS
static void DexNavDrawHiddenIcons(void);
static void DrawHiddenSearchWindow(u8 width);
static void RevealHiddenMon(void);

//// Const Data
// gui image data
static const u32 sPotentialStarGfx[] = INCBIN_U32("graphics/dexnav/star.4bpp.smol");
static const u32 sHiddenSearchIconGfx[] = INCBIN_U32("graphics/dexnav/hidden_search.4bpp.smol");
static const u32 sOwnedIconGfx[] = INCBIN_U32("graphics/dexnav/owned_icon.4bpp.smol");
static const u32 sHiddenMonIconGfx[] = INCBIN_U32("graphics/dexnav/hidden.4bpp.smol");

// strings
static const u8 sText_DexNav_NoInfo[] = _("--------");
static const u8 sText_DexNav_CaptureToSee[] = _("Capture first!");
static const u8 sText_DexNav_Title[] = _("DexNav");
static const u8 sText_DexNav_Water[] = _("Water");
static const u8 sText_DexNav_Grass[] = _("Grass");
static const u8 sText_DexNav_Hidden[] = _("Hidden");
static const u8 sText_DexNav_Species[] = _("Species");
static const u8 sText_DexNav_Type[] = _("Type");
static const u8 sText_DexNav_Search[] = _("Search");
static const u8 sText_DexNav_Chain[] = _("Chain");
static const u8 sText_DexNav_HiddenAbility[] = _("Hidden Ability");
static const u8 sText_DexNav_Unseen[] = _("?");
static const u8 sText_DexNav_Empty[] = _("-");
static const u8 sText_DexNav_Hints[] = _("{A_BUTTON}Search {R_BUTTON}Register {B_BUTTON}Back");
static const u8 sText_DexNav_HintsUnbind[] = _("{A_BUTTON}Search {R_BUTTON}Register {SELECT_BUTTON}Unbind {STR_VAR_1} {B_BUTTON}Back");
static const u8 sText_DexNav_NotFoundHere[] = _("This Pokémon cannot be found here!");
static const u8 sText_ThreeQmarks[] = _("???");
static const u8 sText_SearchLevel[] = _("SEARCH {LV}. {STR_VAR_1}");
static const u8 sText_MonLevel[] = _("{LV}. {STR_VAR_1}");
static const u8 sText_EggMove[] = _("MOVE: {STR_VAR_1}");
static const u8 sText_HeldItem[] = _("{STR_VAR_1}");
static const u8 sText_StartExit[] = _("{START_BUTTON} EXIT");
static const u8 sText_DexNavChain[] = _("{NO} {STR_VAR_1}");
static const u8 sText_DexNavChainLong[] = _("{NO}{STR_VAR_1}");

static const u8 sText_ArrowLeft[] = _("{LEFT_ARROW}");
static const u8 sText_ArrowRight[] = _("{RIGHT_ARROW}");
static const u8 sText_ArrowUp[] = _("{UP_ARROW}");
static const u8 sText_ArrowDown[] = _("{DOWN_ARROW}");

#define TILE_HEADER     1   // to 60
#define TILE_GRID       61  // to 380
#define TILE_PANEL      381 // to 540
#define TILE_HINTS      541 // to 600
#define TILE_PAGE       601 // to 612

#define GRID_TOP        16  // screen y of the grid and the panel

static const struct WindowTemplate sDexNavGuiWindowTemplates[] =
{
    [WINDOW_HEADER] = { .bg = 0, .tilemapLeft = 0,  .tilemapTop = 0,  .width = 30, .height = 2,  .paletteNum = 0, .baseBlock = TILE_HEADER },
    [WINDOW_GRID]   = { .bg = 0, .tilemapLeft = 0,  .tilemapTop = 2,  .width = 20, .height = 16, .paletteNum = 0, .baseBlock = TILE_GRID },
    [WINDOW_PANEL]  = { .bg = 0, .tilemapLeft = 20, .tilemapTop = 2,  .width = 10, .height = 16, .paletteNum = 0, .baseBlock = TILE_PANEL },
    [WINDOW_HINTS]  = { .bg = 0, .tilemapLeft = 0,  .tilemapTop = 18, .width = 30, .height = 2,  .paletteNum = 0, .baseBlock = TILE_HINTS },
    DUMMY_WIN_TEMPLATE
};

//search window font
static const u8 sSearchFontColor[3] = {TEXT_COLOR_TRANSPARENT, UI_KIT_TEXT, UI_KIT_SHADOW};
static const u8 sSearchArrowColor[3] = {TEXT_COLOR_TRANSPARENT, UI_KIT_ACCENT, UI_KIT_SHADOW};
static const u8 sSearchChainColor[3] = {TEXT_COLOR_TRANSPARENT, UI_KIT_WHITE, UI_KIT_GREY};

static const struct OamData sHeldItemOam =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 0,
    .paletteNum = 13,
};

static const struct OamData sSearchIconOam =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 0, // above BG layers
    .paletteNum = 13,
    .affineParam = 0
};

static const struct OamData sSightOam =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(16x8),
    .size = SPRITE_SIZE(16x8),
    .priority = 0,
};
static const union AnimCmd sAnimCmdSight0[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END
};
static const union AnimCmd sAnimCmdSight1[] =
{
    ANIMCMD_FRAME(2, 1),
    ANIMCMD_END
};
static const union AnimCmd sAnimCmdSight2[] =
{
    ANIMCMD_FRAME(4, 1),
    ANIMCMD_END
};
static const union AnimCmd *const sAnimCmdTable_Sight[] =
{
    sAnimCmdSight0,
    sAnimCmdSight1,
    sAnimCmdSight2,
};

// gui sprite templates
// search window sprite templates
static const struct SpriteTemplate sHeldItemTemplate =
{
    .tileTag = HELD_ITEM_TAG,
    .paletteTag = 0xFFFF,
    .oam = &sHeldItemOam,
};

static const struct SpriteTemplate sPotentialStarTemplate =
{
    .tileTag = LIT_STAR_TILE_TAG,
    .paletteTag = 0xFFFF,   //held item pal
    .oam = &sHeldItemOam,
};

static const struct SpriteTemplate sSearchIconSpriteTemplate =
{
    .tileTag = HIDDEN_SEARCH_TAG,
    .paletteTag = 0xFFFF,   //held item pal
    .oam = &sSearchIconOam,
    .anims =  gDummySpriteAnimTable,
};

static const struct SpriteTemplate sOwnedIconTemplate =
{
    .tileTag = OWNED_ICON_TAG,
    .paletteTag = 0xFFFF,   //held item pal
    .oam = &sHeldItemOam,
    .anims =  gDummySpriteAnimTable,
};

static const struct SpriteTemplate sHiddenMonIconTemplate =
{
    .tileTag = HIDDEN_MON_ICON_TAG,
    .paletteTag = 0xFFFF,   //held item pal
    .oam = &sHeldItemOam,
    .anims =  gDummySpriteAnimTable,
};

// gui sprite sheets
// search sprite sheets
static const struct CompressedSpriteSheet sPotentialStarSpriteSheet = {sPotentialStarGfx, (8 * 8) / 2, LIT_STAR_TILE_TAG};
static const struct CompressedSpriteSheet sOwnedIconSpriteSheet = {sOwnedIconGfx, (8 * 8) / 2, OWNED_ICON_TAG};
static const struct CompressedSpriteSheet sHiddenMonIconSpriteSheet = {sHiddenMonIconGfx, (8 * 8) / 2, HIDDEN_MON_ICON_TAG};

//// functions
///////////////////////
//// DEXNAV SEARCH ////
///////////////////////
// ENHANCED DEXNAV: take Soulgold's decisions instead of the ones HnS ships.
// One option, on by default, covering everything the two separate toggles used
// to do - the user asked for them merged because they are never wanted apart.
//
// 1. Tile picking. HnS weights each candidate with a random roll whose scale is
//    440 - distance/2 - 2 * (tileX + tileY) in a cave. That scale is stored in a
//    u8, so everything past 255 wraps, and the (tileX + tileY) term makes the
//    odds depend on where you happen to be on the map rather than on anything
//    about the search. Measured in Burned Tower it works out around 1% per tile
//    against roughly 7% for grass, which is why a cave search usually answers
//    "It couldn't be found nearby". Soulgold has no roll at all: every walkable
//    tile of the right kind is a candidate, so the search always finds a spot if
//    the area has one.
// 2. The target does not move. HnS relocates it up to twice as you close in, and
//    a relocation that finds no tile ends the search with "The Pokemon got
//    away!" - with the odds above, that is most of them. Soulgold has no such
//    block.
// 3. No stealth bail-outs on a search you started: no fleeing when you come
//    close without creeping, no timer. Creeping stops mattering, exactly as in
//    Soulgold, where the flag has no readers at all.
// 4. The area list shows every species, not only the ones the Pokedex has seen.
//    This one is NOT Soulgold's: Soulgold gates the list on FLAG_GET_SEEN just
//    like HnS does. It is bundled in here because the user wanted a single
//    switch, not because it came from there.
//
// Stored inverted (see struct ChallengeSettings): zero, which is what an older
// save reads back, is the ON side.
static bool32 EnhancedDexNav(void)
{
    return gSaveBlock3Ptr->challengeSettings.basicDexNav == 0;
}

static s16 GetSearchWindowY(void)
{
    return (GetWindowAttribute(sDexNavSearchDataPtr->windowId, WINDOW_TILEMAP_TOP) * 8);
}

// The search UI asks for up to eight sprites on top of whatever the overworld
// is already showing, and CreateSprite returns MAX_SPRITES when the table is
// full. Every caller here used to write through that value, which is one past
// the end of gSprites. Ported from Soulgold.
static bool32 HasFreeSpriteSlot(void)
{
    u32 i;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (!gSprites[i].inUse)
            return TRUE;
    }

    return FALSE;
}

// Destroying by a stored id is only safe while that id is still this sprite:
// the slot may have been recycled after the search ended. Checking inUse and
// clearing the id stops a stale id taking an unrelated sprite with it.
static void TryDestroyDexNavSprite(u8 *spriteId)
{
    if (*spriteId < MAX_SPRITES && gSprites[*spriteId].inUse)
        DestroySprite(&gSprites[*spriteId]);

    *spriteId = MAX_SPRITES;
}

static void TryDestroyDexNavMonIcon(u8 *spriteId)
{
    if (*spriteId < MAX_SPRITES && gSprites[*spriteId].inUse)
        FreeAndDestroyMonIconSprite(&gSprites[*spriteId]);

    *spriteId = MAX_SPRITES;
}

// FieldEffectStop reads the sprite it is handed, so it must still be the field
// effect's own sprite. If the slot was recycled, only the active-list entry is
// left to clear. Ported from Soulgold.
static const struct SpriteTemplate *GetDexNavFieldEffectTemplate(u8 fieldEffectId)
{
    switch (fieldEffectId)
    {
    case FLDEFF_SHAKING_GRASS:
        return gFieldEffectObjectTemplatePointers[FLDEFFOBJ_UNUSED_GRASS];
    case FLDEFF_SHAKING_LONG_GRASS:
        return gFieldEffectObjectTemplatePointers[FLDEFFOBJ_UNUSED_GRASS_2];
    case FLDEFF_SAND_HOLE:
        return gFieldEffectObjectTemplatePointers[FLDEFFOBJ_UNUSED_SAND];
    case FLDEFF_WATER_SURFACING:
        return gFieldEffectObjectTemplatePointers[FLDEFFOBJ_WATER_SURFACING];
    case FLDEFF_BERRY_TREE_GROWTH_SPARKLE:
        return gFieldEffectObjectTemplatePointers[FLDEFFOBJ_SPARKLE];
    case FLDEFF_CAVE_DUST:
        return gFieldEffectObjectTemplatePointers[FLDEFFOBJ_CAVE_DUST];
    default:
        return NULL;
    }
}

#define SPECIES_ICON_X 28
static void DrawDexNavSearchMonIcon(u16 species, u8 *dst, bool8 owned)
{
    u8 spriteId;

    *dst = MAX_SPRITES;
    if (!HasFreeSpriteSlot())
        return;

    LoadMonIconPalette(species);
    spriteId = CreateMonIcon(species, SpriteCB_MonIcon, SPECIES_ICON_X - 6, GetSearchWindowY() + 8, 0, 0xFFFFFFFF);
    if (spriteId == MAX_SPRITES)
        return;

    gSprites[spriteId].oam.priority = 0;
    *dst = spriteId;

    if (owned)
        sDexNavSearchDataPtr->ownedIconSpriteId = CreateSpriteUnchecked(&sOwnedIconTemplate, SPECIES_ICON_X + 6, GetSearchWindowY() + 4, 0);
}

// The box on the field: the strip's look on three rows of tiles. A lit band
// holds the icon, the rest is the light tab with dark lines above and below.
static void DrawSearchPanel(u32 windowId)
{
    s32 end = WindowWidthPx(windowId) - 1;

    FillWindowPixelBuffer(windowId, PIXEL_FILL(UI_KIT_TAB_LIGHT));
    UiKit_FillLean(windowId, 0, 0, 30, 23, UI_KIT_BAND_LIT, UI_KIT_LEAN_RIGHT);
    UiKit_FillRect(windowId, 0, 0, end, 0, UI_KIT_BASE);
    UiKit_FillRect(windowId, 0, 23, end, 23, UI_KIT_BASE);
}

static void AddSearchWindow(u8 width)
{
    struct WindowTemplate template;
    u16 y = 16;

    if (sDexNavSearchDataPtr->tileY > (gSaveBlock1Ptr->pos.y + 7))
        y = 1;  //draw at top if chosen tile is below

    // Palette 14, as before: the catch notes leave it alone during a search.
    UiKit_LoadPalette(14);

    SetWindowTemplateFields(&template, 0, 1, y, width, 3, 14, 8);

    sDexNavSearchDataPtr->windowId = AddWindow(&template);
    DrawSearchPanel(sDexNavSearchDataPtr->windowId);
    PutWindowTilemap(sDexNavSearchDataPtr->windowId);
    CopyWindowToVram(sDexNavSearchDataPtr->windowId, 3);
}

#define WINDOW_COL_0        (SPECIES_ICON_X + 4)
#define WINDOW_COL_1        (WINDOW_COL_0 + (GetFontAttribute(FONT_SMALL, FONTATTR_MAX_LETTER_WIDTH) * (POKEMON_NAME_LENGTH)))
#define WINDOW_MOVE_NAME_X  (WINDOW_COL_1 + (GetFontAttribute(FONT_SMALL, FONTATTR_MAX_LETTER_WIDTH) * 6))
#define SEARCH_ARROW_X      (WINDOW_MOVE_NAME_X + 90)
#define SEARCH_ARROW_Y      0

static void AddSearchWindowText(u16 species, u8 proximity, u8 searchLevel, bool8 hidden)
{
    u8 windowId = sDexNavSearchDataPtr->windowId;

    //species name - always present
    if (hidden)
    {
        StringCopy(gStringVar4, sText_ThreeQmarks);
        AddTextPrinterParameterized3(sDexNavSearchDataPtr->windowId, FONT_SMALL, WINDOW_COL_0, 0, sSearchFontColor, TEXT_SKIP_DRAW, gStringVar4);
        return;
    }
    else
    {
        StringCopy(gStringVar1, GetSpeciesName(species));
        AddTextPrinterParameterized3(sDexNavSearchDataPtr->windowId, FONT_SMALL, WINDOW_COL_0, 0, sSearchFontColor, TEXT_SKIP_DRAW, gStringVar1);
    }

    //level - always present
    ConvertIntToDecimalStringN(gStringVar1, sDexNavSearchDataPtr->monLevel, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(gStringVar4, sText_MonLevel);
    AddTextPrinterParameterized3(sDexNavSearchDataPtr->windowId, FONT_SMALL, WINDOW_COL_1, 0, sSearchFontColor, TEXT_SKIP_DRAW, gStringVar4);

    if (proximity <= SNEAKING_PROXIMITY)
    {
        PlaySE(SE_POKENAV_ON);
        // move
        if (searchLevel > 1 && sDexNavSearchDataPtr->moves[0])
        {
            StringCopy(gStringVar1, GetMoveName(sDexNavSearchDataPtr->moves[0]));
            StringExpandPlaceholders(gStringVar4, sText_EggMove);
            AddTextPrinterParameterized3(windowId, FONT_SMALL, WINDOW_MOVE_NAME_X, 0, sSearchFontColor, TEXT_SKIP_DRAW, gStringVar4);
        }

        if (searchLevel > 2)
        {
            // ability name
            StringCopy(gStringVar1, gAbilitiesInfo[GetAbilityBySpecies(species, sDexNavSearchDataPtr->abilityNum)].name);
            AddTextPrinterParameterized3(windowId, FONT_SMALL, WINDOW_COL_1 + 16, 12, sSearchFontColor, TEXT_SKIP_DRAW, gStringVar1);

            // item name
            if (sDexNavSearchDataPtr->heldItem)
            {
                CopyItemName(sDexNavSearchDataPtr->heldItem, gStringVar1);
                StringExpandPlaceholders(gStringVar4, sText_HeldItem);
                AddTextPrinterParameterized3(windowId, FONT_SMALL, WINDOW_COL_0, 12, sSearchFontColor, TEXT_SKIP_DRAW, gStringVar4);
            }
        }
    }

    //chain level - always present
    ConvertIntToDecimalStringN(gStringVar1, gSaveBlock3Ptr->dexNavChain, STR_CONV_MODE_LEFT_ALIGN, 3);
    if (gSaveBlock3Ptr->dexNavChain > 99)
        StringExpandPlaceholders(gStringVar4, sText_DexNavChainLong);
    else
        StringExpandPlaceholders(gStringVar4, sText_DexNavChain);
    UiKit_FillLean(windowId, SEARCH_ARROW_X - 18, 13, WindowWidthPx(windowId) - 1, 22, UI_KIT_BASE, UI_KIT_LEAN_LEFT);
    AddTextPrinterParameterized3(windowId, FONT_SMALL, SEARCH_ARROW_X - 16, 12, sSearchChainColor, TEXT_SKIP_DRAW, gStringVar4);

    CopyWindowToVram(sDexNavSearchDataPtr->windowId, 2);
}

#define SEARCH_WINDOW_WIDTH     28

static void DrawSearchWindow(u16 species, u8 potential, bool8 hidden)
{
    u8 searchLevel = sDexNavSearchDataPtr->searchLevel;

    AddSearchWindow(SEARCH_WINDOW_WIDTH);
    AddSearchWindowText(species, sDexNavSearchDataPtr->proximity, searchLevel, hidden);
}

#undef SEARCH_WINDOW_WIDTH

static void RemoveDexNavWindowAndGfx(void)
{
    u32 i;

    // The hidden-search icon is a plain sprite; once revealed the same field
    // holds a mon icon, which owns a palette too.
    if (sDexNavSearchDataPtr->hiddenSearch)
        TryDestroyDexNavSprite(&sDexNavSearchDataPtr->iconSpriteId);
    else
        TryDestroyDexNavMonIcon(&sDexNavSearchDataPtr->iconSpriteId);
    TryDestroyDexNavSprite(&sDexNavSearchDataPtr->itemSpriteId);
    TryDestroyDexNavSprite(&sDexNavSearchDataPtr->eyeSpriteId);
    TryDestroyDexNavSprite(&sDexNavSearchDataPtr->ownedIconSpriteId);
    TryDestroyDexNavSprite(&sDexNavSearchDataPtr->exclamationSpriteId);

    for (i = 0; i < NELEMS(sDexNavSearchDataPtr->starSpriteIds); i++)
        TryDestroyDexNavSprite(&sDexNavSearchDataPtr->starSpriteIds[i]);

    FreeSpriteTilesByTag(HELD_ITEM_TAG);
    FreeSpriteTilesByTag(OWNED_ICON_TAG);
    FreeSpriteTilesByTag(HIDDEN_SEARCH_TAG);
    FreeSpriteTilesByTag(HIDDEN_MON_ICON_TAG);
    FreeSpriteTilesByTag(LIT_STAR_TILE_TAG);
    FreeSpritePaletteByTag(HELD_ITEM_TAG);
    SafeFreeMonIconPalette(sDexNavSearchDataPtr->species);

    // remove window
    FillWindowPixelBuffer(sDexNavSearchDataPtr->windowId, PIXEL_FILL(0));
    ClearWindowTilemap(sDexNavSearchDataPtr->windowId);
    CopyWindowToVram(sDexNavSearchDataPtr->windowId, 3);
    RemoveWindow(sDexNavSearchDataPtr->windowId);
}


//////////////////////
////DEXNAV SEARCH/////
//////////////////////
static u8 GetPlayerDistance(s16 x, s16 y)
{
    u16 deltaX = abs(x - (gSaveBlock1Ptr->pos.x + 7));
    u16 deltaY = abs(y - (gSaveBlock1Ptr->pos.y + 7));
    return deltaX + deltaY;
}

static void DexNavProximityUpdate(void)
{
    sDexNavSearchDataPtr->proximity = GetPlayerDistance(sDexNavSearchDataPtr->tileX, sDexNavSearchDataPtr->tileY);
}

//Pick a specific tile based on environment
static bool8 DexNavPickTile(enum EncounterType environment, u8 areaX, u8 areaY, bool8 smallScan)
{
    // area of map to cover starting from camera position {-7, -7}
    s16 topX = gSaveBlock1Ptr->pos.x - SCANSTART_X + (smallScan * 5);
    s16 topY = gSaveBlock1Ptr->pos.y - SCANSTART_Y + (smallScan * 5);
    s16 botX = topX + areaX;
    s16 botY = topY + areaY;
    u8 i;
    bool8 nextIter;
    u8 scale = 0;
    u8 weight = 0;
    enum MapType currMapType = GetCurrentMapType();
    u8 tileBehaviour;
    u8 tileBuffer = 2;
    u8 *xPos = AllocZeroed((botX - topX) * (botY - topY) * sizeof(u8));
    u8 *yPos = AllocZeroed((botX - topX) * (botY - topY) * sizeof(u8));
    u32 iter = 0;
    bool32 ret = FALSE;

    // loop through every tile in area and evaluate
    while (topY < botY)
    {
        while (topX < botX)
        {
            tileBehaviour = MapGridGetMetatileBehaviorAt(topX, topY);
            //Check for objects
            nextIter = FALSE;
            if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_BIKE))
                tileBuffer = SNEAKING_PROXIMITY + 3;
            else if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_DASH))
                tileBuffer = SNEAKING_PROXIMITY + 1;

            if (GetPlayerDistance(topX, topY) <= tileBuffer)
            {
                // tile too close to player
                topX++;
                continue;
            }

            for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
            {
                if (gObjectEvents[i].currentCoords.x == topX && gObjectEvents[i].currentCoords.y == topY)
                {
                    // cannot be on a tile where an object exists
                    nextIter = TRUE;
                    break;
                }
            }

            if (nextIter)
            {
                topX++;
                continue;
            }

            weight = 0; // initiliaze weight
            switch (environment)
            {
            case ENCOUNTER_TYPE_LAND:
                if (MetatileBehavior_IsLandWildEncounter(tileBehaviour))
                {
                    // Soulgold also counts plain indoor maps as caves here, so
                    // places like Sprout Tower behave the same way.
                    if (EnhancedDexNav())
                    {
                        if ((currMapType == MAP_TYPE_UNDERGROUND || currMapType == MAP_TYPE_INDOOR)
                         && IsElevationMismatchAt(gObjectEvents[gPlayerAvatar.objectEventId].currentElevation, topX, topY))
                            break;

                        weight = !MapGridGetCollisionAt(topX, topY);
                    }
                    else if (currMapType == MAP_TYPE_UNDERGROUND)
                    {
                        // inside (cave)
                        if (IsElevationMismatchAt(gObjectEvents[gPlayerAvatar.objectEventId].currentElevation, topX, topY))
                            break; //occurs at same z coord

                        // scale is u8 and the terms are not: 440 already wraps
                        // to 184, and 2 * (topX + topY) uses absolute map
                        // coordinates, so deep enough into a cave this reaches
                        // zero and Random() % 0 divides by zero. Clamped.
                        scale = max(1, 440 - (smallScan * 200) - (GetPlayerDistance(topX, topY) / 2)  - (2 * (topX + topY)));
                        weight = ((Random() % scale) < 1) && !MapGridGetCollisionAt(topX, topY);
                    }
                    else
                    {
                        // outdoors: grass
                        scale = max(1, 100 - (GetPlayerDistance(topX, topY) * 2));
                        weight = (Random() % scale <= 5) && !MapGridGetCollisionAt(topX, topY);
                    }
                }
                break;
            case ENCOUNTER_TYPE_WATER:
                if (MetatileBehavior_IsSurfableWaterOrUnderwater(tileBehaviour))
                {
                    // Same u8 truncation as the cave branch: 320 wraps to 64.
                    u8 scale = max(1, 320 - (smallScan * 200) - (GetPlayerDistance(topX, topY) / 2));
                    if (IsElevationMismatchAt(gObjectEvents[gPlayerAvatar.objectEventId].currentElevation, topX, topY))
                        break;

                    if (EnhancedDexNav())
                        weight = !MapGridGetCollisionAt(topX, topY);
                    else
                        weight = (Random() % scale <= 1) && !MapGridGetCollisionAt(topX, topY);
                }
                break;
            default:
                break;
            }

            if (weight > 0)
            {
                xPos[iter] = topX;
                yPos[iter] = topY;
                iter++;
            }

            topX++;
        }

        topY++;
        topX = gSaveBlock1Ptr->pos.x - SCANSTART_X + (smallScan * 5);
    }

    if (iter > 0)
    {
        i = Random() % iter;
        sDexNavSearchDataPtr->tileX = xPos[i];
        sDexNavSearchDataPtr->tileY = yPos[i];
        ret = TRUE;
    }

    Free(xPos);
    Free(yPos);

    return ret;
}


static bool8 TryStartHiddenMonFieldEffect(enum EncounterType environment, u8 xSize, u8 ySize, bool8 smallScan)
{
    enum MapType currMapType = GetCurrentMapType();
    u8 fldEffId = 0;

    if (DexNavPickTile(environment, xSize, ySize, smallScan))
    {
        u8 metatileBehaviour = MapGridGetMetatileBehaviorAt(sDexNavSearchDataPtr->tileX, sDexNavSearchDataPtr->tileY);

        switch (environment)
        {
        case ENCOUNTER_TYPE_LAND:
            if (currMapType == MAP_TYPE_UNDERGROUND)
            {
                fldEffId = FLDEFF_CAVE_DUST;
            }
            else if (IsMapTypeIndoors(currMapType))
            {
                if (MetatileBehavior_IsTallGrass(metatileBehaviour)) //Grass in cave
                    fldEffId = FLDEFF_SHAKING_GRASS;
                else if (MetatileBehavior_IsLongGrass(metatileBehaviour)) //Really tall grass
                    fldEffId = FLDEFF_SHAKING_LONG_GRASS;
                else if (MetatileBehavior_IsSandOrDeepSand(metatileBehaviour))
                    fldEffId = FLDEFF_SAND_HOLE;
                else
                    fldEffId = FLDEFF_CAVE_DUST;
            }
            else //outdoor, underwater
            {
                if (MetatileBehavior_IsTallGrass(metatileBehaviour)) //Regular grass
                    fldEffId = FLDEFF_SHAKING_GRASS;
                else if (MetatileBehavior_IsLongGrass(metatileBehaviour)) //Really tall grass
                    fldEffId = FLDEFF_SHAKING_LONG_GRASS;
                else if (MetatileBehavior_IsSandOrDeepSand(metatileBehaviour)) //Desert Sand
                    fldEffId = FLDEFF_SAND_HOLE;
                else if (MetatileBehavior_IsMountain(metatileBehaviour)) //Rough Terrain
                    fldEffId = FLDEFF_CAVE_DUST;
                else
                    fldEffId = FLDEFF_BERRY_TREE_GROWTH_SPARKLE; //default
            }
            break;
        case ENCOUNTER_TYPE_WATER:
            fldEffId = FLDEFF_WATER_SURFACING;
            break;
        default:
            return FALSE;
        }

        if (fldEffId != 0)
        {
            if (!HasFreeSpriteSlot())
                return FALSE;

            gFieldEffectArguments[0] = sDexNavSearchDataPtr->tileX;
            gFieldEffectArguments[1] = sDexNavSearchDataPtr->tileY;
            gFieldEffectArguments[2] = 0xFF; // subpriority
            gFieldEffectArguments[3] = 2;   //priority
            sDexNavSearchDataPtr->fldEffSpriteId = FieldEffectStart(fldEffId);
            if (sDexNavSearchDataPtr->fldEffSpriteId == MAX_SPRITES)
                return FALSE;

            sDexNavSearchDataPtr->fldEffId = fldEffId;
            return TRUE;
        }
    }

    return FALSE;
}

static void DrawDexNavSearchHeldItem(u8 *dst)
{
    *dst = CreateSpriteUnchecked(&sHeldItemTemplate, SPECIES_ICON_X + 6, GetSearchWindowY() + 18, 0);
    if (*dst != MAX_SPRITES)
        gSprites[*dst].invisible = TRUE;
}

static void LoadSearchIconData(void)
{
    // palettes clash with mon icon, so must load manually
    LoadSpriteSheet(&gSpriteSheet_HeldItem);
    LoadPalette(gHeldItemPalette, OBJ_PLTT_ID(sHeldItemOam.paletteNum), PLTT_SIZE_4BPP);
    LoadCompressedSpriteSheetUsingHeap(&sPotentialStarSpriteSheet);
    //LoadCompressedSpriteSheetUsingHeap(&sSightSpriteSheet);   //eye replaced with arrow
    LoadCompressedSpriteSheetUsingHeap(&sOwnedIconSpriteSheet);
    LoadCompressedSpriteSheetUsingHeap(&sHiddenMonIconSpriteSheet);
}

#if USE_DEXNAV_SEARCH_LEVELS == DEXNAV_SEARCH_LEVELS_REGISTERED_SPECIES
static bool8 IsRegisteredDexNavSpecies(u16 species)
{
    return (VarGet(DN_VAR_SPECIES) & DEXNAV_MASK_SPECIES) == species;
}

// One var holds the level, so it only means anything for the species it was
// earned on. Switching target starts over, chain included.
static void ResetRegisteredDexNavProgress(void)
{
    VarSet(DN_VAR_SEARCH_LEVEL, 0);
    gSaveBlock3Ptr->dexNavChain = 0;
}
#endif

static u8 GetSearchLevel(u16 species)
{
#if USE_DEXNAV_SEARCH_LEVELS == DEXNAV_SEARCH_LEVELS_PER_SPECIES
    return gSaveBlock3Ptr->dexNavSearchLevels[species];
#elif USE_DEXNAV_SEARCH_LEVELS == DEXNAV_SEARCH_LEVELS_REGISTERED_SPECIES
    if (IsRegisteredDexNavSpecies(species))
        return min(VarGet(DN_VAR_SEARCH_LEVEL), 255);
#endif
    return 0;
}

static void SetUpDexNavSearch(void)
{
    u16 species = sDexNavSearchDataPtr->species;
    u8 searchLevel = GetSearchLevel(species);

    // init sprites
    sDexNavSearchDataPtr->iconSpriteId = MAX_SPRITES;
    sDexNavSearchDataPtr->itemSpriteId = MAX_SPRITES;
    sDexNavSearchDataPtr->eyeSpriteId = MAX_SPRITES;
    sDexNavSearchDataPtr->starSpriteIds[0] = MAX_SPRITES;
    sDexNavSearchDataPtr->starSpriteIds[1] = MAX_SPRITES;
    sDexNavSearchDataPtr->starSpriteIds[2] = MAX_SPRITES;
    sDexNavSearchDataPtr->ownedIconSpriteId = MAX_SPRITES;
    sDexNavSearchDataPtr->exclamationSpriteId = MAX_SPRITES;
    sDexNavSearchDataPtr->searchLevel = searchLevel;

    DexNavGenerateMoveset(species, searchLevel, sDexNavSearchDataPtr->monLevel, &sDexNavSearchDataPtr->moves[0]);
    sDexNavSearchDataPtr->heldItem = DexNavGenerateHeldItem(species, searchLevel);
    sDexNavSearchDataPtr->abilityNum = DexNavGetAbilityNum(species, searchLevel);
    sDexNavSearchDataPtr->potential = DexNavGeneratePotential(searchLevel);
    DexNavProximityUpdate();

    LoadSearchIconData();
    if (sDexNavSearchDataPtr->hiddenSearch)
    {
        DexNavDrawHiddenIcons();
    }
    else
    {
        DexNavDrawIcons();
        DexNavUpdateSearchWindow(sDexNavSearchDataPtr->proximity, searchLevel);
    }

    gPlayerAvatar.creeping = TRUE;  //initialize as true in case mon appears beside you
    sDexNavSearchDataPtr->proximity = gSprites[gPlayerAvatar.spriteId].x;
    sDexNavSearchDataPtr->startingTime = gMain.vblankCounter1;
    IncrementGameStat(GAME_STAT_DEXNAV_SCANNED);
}

static void DexNavSearchBail(const u8 *script)
{
    TRY_FREE_AND_SET_NULL(sDexNavSearchDataPtr);
    FlagClear(DN_FLAG_SEARCHING);
    FreeMonIconPalettes();
    ScriptContext_SetupScript(script);
}

// Flash does not light a cave fully: EventScript_UseFlash and SetDefaultFlashLevel
// both leave the level at 1 (the widest radius), never 0. Checking "> 0" therefore
// kept the DexNav dark in Dark Cave even after Flash.
static bool32 IsTooDarkToSearch(void)
{
    return GetFlashLevel() > 1;
}

static bool8 InitDexNavSearch(u32 species, u32 environment)
{
#if USE_DEXNAV_SEARCH_LEVELS == DEXNAV_SEARCH_LEVELS_REGISTERED_SPECIES
    if (!IsRegisteredDexNavSpecies(species))
        ResetRegisteredDexNavProgress();
#endif

    sDexNavSearchDataPtr = AllocZeroed(sizeof(struct DexNavSearch));
    if (sDexNavSearchDataPtr == NULL)
    {
        DexNavSearchBail(EventScript_NotFoundNearby);
        return TRUE;
    }
    FlagSet(DN_FLAG_SEARCHING);
    // Hasep: upstream clears generated OWEs only in Task_DexNavExitAndSearch,
    // i.e. for searches started from the DexNav screen. Ours also start from R
    // (TryStartDexNavSearch), which reaches here without passing through it.
    // The alpha stays (user, 07/12): it would not come back this visit (P24).
    DespawnAllOverworldWildEncounters(OWE_GENERATED, WILD_KEEP_ALPHA);

    // assign non-objects to struct
    sDexNavSearchDataPtr->species = species;
    sDexNavSearchDataPtr->environment = environment;  //updated in DexNavTryGenerateMonLevel if hidden mon
    sDexNavSearchDataPtr->isHiddenMon = (environment == ENCOUNTER_TYPE_HIDDEN) ? TRUE : FALSE;
    sDexNavSearchDataPtr->monLevel = DexNavTryGenerateMonLevel(species, environment);

    if (IsTooDarkToSearch())
    {
        DexNavSearchBail(EventScript_TooDark);
        return TRUE;
    }

    if (sDexNavSearchDataPtr->monLevel == MON_LEVEL_NONEXISTENT || !TryStartHiddenMonFieldEffect(sDexNavSearchDataPtr->environment, 12, 12, FALSE))
    {
        DexNavSearchBail(EventScript_NotFoundNearby);
        return TRUE;
    }

    sDexNavSearchDataPtr->hiddenSearch = FALSE;
    SetUpDexNavSearch();
    return FALSE;
}

static void DexNavDrawPotentialStars(u8 potential, u8 *dst)
{
    u8 spriteId;
    u32 i;

    for (i = 0; i < NELEMS(sDexNavSearchDataPtr->starSpriteIds); i++)
    {
        spriteId = MAX_SPRITES;
        if (potential > i)
            spriteId = CreateSpriteUnchecked(&sPotentialStarTemplate, SPECIES_ICON_X - 20, GetSearchWindowY() + 4 + (i * 8), 0);

        dst[i] = spriteId;
        if (spriteId != MAX_SPRITES)
            gSprites[spriteId].invisible = TRUE;
    }
}

static void DexNavUpdateDirectionArrow(void)
{
    u16 tileX = sDexNavSearchDataPtr->tileX;
    u16 tileY = sDexNavSearchDataPtr->tileY;
    u16 playerX = gSaveBlock1Ptr->pos.x + MAP_OFFSET;
    u16 playerY = gSaveBlock1Ptr->pos.y + MAP_OFFSET;
    u16 deltaX = abs(tileX - playerX);
    u16 deltaY = abs(tileY - playerY);
    const u8 *str;
    u8 windowId = sDexNavSearchDataPtr->windowId;

    FillWindowPixelRect(windowId, PIXEL_FILL(UI_KIT_TAB_LIGHT), SEARCH_ARROW_X, SEARCH_ARROW_Y + 1, 12, 11);
    if (deltaX <= 1 && deltaY <= 1)
    {
        str = gText_EmptyString2;
    }
    else if (deltaX > deltaY)
    {
        if (playerX > tileX)
            str = sText_ArrowLeft;  //player to right
        else
            str = sText_ArrowRight; //player to left
    }
    else //greater Y diff
    {
        if (playerY > tileY)
            str = sText_ArrowUp;    //player below
        else
            str = sText_ArrowDown;  //player above
    }

    AddTextPrinterParameterized3(windowId, FONT_NORMAL, SEARCH_ARROW_X, SEARCH_ARROW_Y, sSearchArrowColor, TEXT_SKIP_DRAW, str);
    CopyWindowToVram(windowId, 2);
}

static void DexNavDrawIcons(void)
{
    u16 species = sDexNavSearchDataPtr->species;

    DrawSearchWindow(species, sDexNavSearchDataPtr->potential, FALSE);
    DrawDexNavSearchMonIcon(species, &sDexNavSearchDataPtr->iconSpriteId, GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT));
    DrawDexNavSearchHeldItem(&sDexNavSearchDataPtr->itemSpriteId);
    DexNavDrawPotentialStars(sDexNavSearchDataPtr->potential, &sDexNavSearchDataPtr->starSpriteIds[0]);
    DexNavUpdateDirectionArrow();
}

/////////////////////
//// SEARCH TASK ////
/////////////////////
static void RevealHiddenSearch(void)
{
    PlaySE(SE_DEX_SEARCH);
    ClearStdWindowAndFrameToTransparent(sDexNavSearchDataPtr->windowId, FALSE);
    CopyWindowToVram(sDexNavSearchDataPtr->windowId, 3);
    RemoveWindow(sDexNavSearchDataPtr->windowId);
    TryDestroyDexNavSprite(&sDexNavSearchDataPtr->iconSpriteId);
    sDexNavSearchDataPtr->hiddenSearch = FALSE; //now its a regular dexnav search
    RevealHiddenMon();
}

bool32 TryStartDexNavSearch(void)
{
    u16 val = VarGet(DN_VAR_SPECIES);

    if (FlagGet(DN_FLAG_SEARCHING) && sDexNavSearchDataPtr == NULL)
        FlagClear(DN_FLAG_SEARCHING);
    else if (!FlagGet(DN_FLAG_SEARCHING) && sDexNavSearchDataPtr != NULL)
        EndDexNavSearch();

    if (FlagGet(DN_FLAG_SEARCHING) && sDexNavSearchDataPtr->hiddenSearch)
    {
        RevealHiddenSearch();
        return FALSE;
    }

    if (FlagGet(DN_FLAG_SEARCHING) || (val & DEXNAV_MASK_SPECIES) == SPECIES_NONE)
        return FALSE;

    HideMapNamePopUpWindow();
    // Hasep: the overworld catch notes share BG0's top rows with the search
    // window, which may be drawn there.
    OverworldCatch_DismissBanners();
    // The selection panel is up, L being held, on the same tiles and rows:
    // hidden later, by UpdatePanel, it wiped the window drawn here.
    CatchPanel_Hide();
    ChangeBgY_ScreenOff(0, 0, 0);
    PlaySE(SE_DEX_SEARCH);
    return InitDexNavSearch(val & DEXNAV_MASK_SPECIES, val >> 14);
}

void EndDexNavSearch(void)
{
    const struct SpriteTemplate *fieldEffectTemplate;

    // The flag and the pointer can disagree - a screen transition frees the
    // search data without clearing the flag - so neither one alone is a safe
    // test. Ported from Soulgold.
    if (sDexNavSearchDataPtr == NULL)
    {
        FlagClear(DN_FLAG_SEARCHING);
        return;
    }

    RemoveDexNavWindowAndGfx();
    fieldEffectTemplate = GetDexNavFieldEffectTemplate(sDexNavSearchDataPtr->fldEffId);
    if (sDexNavSearchDataPtr->fldEffSpriteId < MAX_SPRITES
     && gSprites[sDexNavSearchDataPtr->fldEffSpriteId].inUse
     && gSprites[sDexNavSearchDataPtr->fldEffSpriteId].template == fieldEffectTemplate)
        FieldEffectStop(&gSprites[sDexNavSearchDataPtr->fldEffSpriteId], sDexNavSearchDataPtr->fldEffId);
    else
        FieldEffectActiveListRemove(sDexNavSearchDataPtr->fldEffId);

    FREE_AND_SET_NULL(sDexNavSearchDataPtr);
    FlagClear(DN_FLAG_SEARCHING);
}

static void EndDexNavSearchSetupScript(const u8 *script)
{
    gSaveBlock3Ptr->dexNavChain = 0;   //reset chain
    EndDexNavSearch();
    ScriptContext_SetupScript(script);
}

static u8 GetMovementProximityBySearchLevel(void)
{
    if (sDexNavSearchDataPtr->searchLevel < 20)
        return 2;
    else if (sDexNavSearchDataPtr->searchLevel < 50)
        return 3;
    else
        return 4;
}

static void RevealHiddenMon(void)
{
    u16 species = sDexNavSearchDataPtr->species;

    // remove owned icon if it exists
    TryDestroyDexNavSprite(&sDexNavSearchDataPtr->ownedIconSpriteId);

    // remove exclamation if it exists
    TryDestroyDexNavSprite(&sDexNavSearchDataPtr->exclamationSpriteId);


    if (!GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_SEEN))
    {
        u8 index;

        //if not seen, hide name and whiteout mon
        DrawSearchWindow(species, sDexNavSearchDataPtr->potential, TRUE);
        DrawDexNavSearchMonIcon(species, &sDexNavSearchDataPtr->iconSpriteId, FALSE);
        if (sDexNavSearchDataPtr->iconSpriteId < MAX_SPRITES)
        {
            // whiteout icon
            index = IndexOfSpritePaletteTag(gSprites[sDexNavSearchDataPtr->iconSpriteId].template->paletteTag);
            CpuCopy16(&gPlttBufferUnfaded[OBJ_PLTT_ID(index)], sDexNavSearchDataPtr->palBuffer, 32);
            TintPalette_CustomTone(sDexNavSearchDataPtr->palBuffer, 16, 510, 510, 510);
            LoadPalette(sDexNavSearchDataPtr->palBuffer, OBJ_PLTT_ID(index), PLTT_SIZE_4BPP);
        }
    }
    else
    {
        DrawSearchWindow(species, sDexNavSearchDataPtr->potential, FALSE);
        DrawDexNavSearchMonIcon(species, &sDexNavSearchDataPtr->iconSpriteId, GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT));
    }

    sDexNavSearchDataPtr->startingTime = gMain.vblankCounter1;
    DexNavUpdateDirectionArrow();
}

bool32 OnStep_DexNavSearch(void)
{
    if (sDexNavSearchDataPtr == NULL)
        return FALSE;
    if (!FlagGet(DN_FLAG_SEARCHING))
    {
        EndDexNavSearch();
        return FALSE;
    }

    u32 frameCount = gMain.vblankCounter1 - sDexNavSearchDataPtr->startingTime;
    // Soulgold puts every bail-out below behind hiddenSearch, with the comment
    // that a search the player started "stays active until completed, canceled,
    // or left behind". HnS applies all four to player searches too: out of
    // range, not creeping within two tiles, running within four, and a fifteen
    // second clock. In a cave, where the target starts far away and creeping is
    // half speed, they are what makes it flee before you arrive.
    bool32 lenient = EnhancedDexNav() && !sDexNavSearchDataPtr->hiddenSearch;

    DexNavProximityUpdate();
    if (!sDexNavSearchDataPtr->hiddenSearch)    //update search window info only if revealed mon
        DexNavUpdateSearchWindow(sDexNavSearchDataPtr->proximity, sDexNavSearchDataPtr->searchLevel);

    if (!lenient && sDexNavSearchDataPtr->proximity > MAX_PROXIMITY)
    { // out of range
        if (sDexNavSearchDataPtr->hiddenSearch)
        {
            EndDexNavSearch();
            return FALSE;
        }
        else
        {
            EndDexNavSearchSetupScript(EventScript_LostSignal);
            return TRUE;
        }
    }

    if (!lenient && sDexNavSearchDataPtr->proximity <= CREEPING_PROXIMITY && !gPlayerAvatar.creeping && frameCount > 60)
    { //should be creeping but player walks normally
        if (sDexNavSearchDataPtr->hiddenSearch)
        {
            EndDexNavSearch();
            return FALSE;
        }
        else
        {
            EndDexNavSearchSetupScript(EventScript_MovedTooFast);
            return TRUE;
        }
    }

    if (!lenient && sDexNavSearchDataPtr->proximity <= SNEAKING_PROXIMITY && TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_DASH | PLAYER_AVATAR_FLAG_BIKE))
    { // running/biking too close
        //always do event script, even if player hasn't revealed a hidden mon. It's assumed they would be creeping towards it
        EndDexNavSearchSetupScript(EventScript_MovedTooFast);
        return TRUE;
    }

    if (!lenient && frameCount > DEXNAV_TIMEOUT * 60)
    { // player took too long
        if (sDexNavSearchDataPtr->hiddenSearch)
        {
            EndDexNavSearch();
            return FALSE;
        }
        else
        {
            EndDexNavSearchSetupScript(EventScript_PokemonGotAway);
            return TRUE;
        }
        return FALSE;
    }

    if (sDexNavSearchDataPtr->proximity < 1)
    {
        gDexNavSpecies = sDexNavSearchDataPtr->species;
        CreateDexNavWildMon(sDexNavSearchDataPtr->species, sDexNavSearchDataPtr->potential, sDexNavSearchDataPtr->monLevel,
                            sDexNavSearchDataPtr->abilityNum, sDexNavSearchDataPtr->heldItem, sDexNavSearchDataPtr->moves);

        // Remove the search UI and the shaking-spot field effect before the
        // battle-start exclamation mark asks for another sprite slot.
        EndDexNavSearch();
        ScriptContext_SetupScript(EventScript_StartDexNavBattle);
        return TRUE;
    }

    if (sDexNavSearchDataPtr->hiddenSearch && sDexNavSearchDataPtr->proximity < CREEPING_PROXIMITY)
    {
        RevealHiddenSearch();
        return FALSE;
    }

    //Caves and water the pokemon moves around
    if (!EnhancedDexNav()
        && (sDexNavSearchDataPtr->environment == ENCOUNTER_TYPE_WATER || GetCurrentMapType() == MAP_TYPE_UNDERGROUND)
        && sDexNavSearchDataPtr->proximity < GetMovementProximityBySearchLevel() && sDexNavSearchDataPtr->movementCount < 2
        && !sDexNavSearchDataPtr->hiddenSearch)
    {
        FieldEffectStop(&gSprites[sDexNavSearchDataPtr->fldEffSpriteId], sDexNavSearchDataPtr->fldEffId);

        if (!TryStartHiddenMonFieldEffect(sDexNavSearchDataPtr->environment, 10, 10, TRUE))
        {
            EndDexNavSearchSetupScript(EventScript_PokemonGotAway);
            return TRUE;
        }

        sDexNavSearchDataPtr->movementCount++;
    }
    return FALSE;
}

static void DexNavUpdateSearchWindow(u8 proximity, u8 searchLevel)
{
    bool8 hideName = FALSE;

    if (sDexNavSearchDataPtr->hiddenSearch && !GetSetPokedexFlag(SpeciesToNationalPokedexNum(sDexNavSearchDataPtr->species), FLAG_GET_SEEN))
        hideName = TRUE;    //if a detector mode hidden search and player hasn't seen the mon, hide info

    DrawSearchPanel(sDexNavSearchDataPtr->windowId);   //clear window
    AddSearchWindowText(sDexNavSearchDataPtr->species, proximity, searchLevel, hideName);

    DexNavUpdateDirectionArrow();

    //init hidden sprites
    if (sDexNavSearchDataPtr->itemSpriteId != MAX_SPRITES)
        gSprites[sDexNavSearchDataPtr->itemSpriteId].invisible = TRUE;
    if (sDexNavSearchDataPtr->starSpriteIds[0] != MAX_SPRITES)
        gSprites[sDexNavSearchDataPtr->starSpriteIds[0]].invisible = TRUE;
    if (sDexNavSearchDataPtr->starSpriteIds[1] != MAX_SPRITES)
        gSprites[sDexNavSearchDataPtr->starSpriteIds[1]].invisible = TRUE;
    if (sDexNavSearchDataPtr->starSpriteIds[2] != MAX_SPRITES)
        gSprites[sDexNavSearchDataPtr->starSpriteIds[2]].invisible = TRUE;

    if (proximity <= SNEAKING_PROXIMITY)
    {
        if (searchLevel > 2 && sDexNavSearchDataPtr->heldItem)
        {
            // toggle item view
            if (sDexNavSearchDataPtr->itemSpriteId != MAX_SPRITES)
                gSprites[sDexNavSearchDataPtr->itemSpriteId].invisible = FALSE;
        }

        if (searchLevel > 4)
        {
            if (sDexNavSearchDataPtr->starSpriteIds[0] != MAX_SPRITES)
                gSprites[sDexNavSearchDataPtr->starSpriteIds[0]].invisible = FALSE;

            if (sDexNavSearchDataPtr->starSpriteIds[1] != MAX_SPRITES)
                gSprites[sDexNavSearchDataPtr->starSpriteIds[1]].invisible = FALSE;

            if (sDexNavSearchDataPtr->starSpriteIds[2] != MAX_SPRITES)
                gSprites[sDexNavSearchDataPtr->starSpriteIds[2]].invisible = FALSE;
        }
    }
}

//////////////////////////////
//// DEXNAV MON GENERATOR ////
//////////////////////////////
static void CreateDexNavWildMon(u16 species, u8 potential, u8 level, u8 abilityNum, enum Item item, enum Move *moves)
{
    struct Pokemon *mon = &gEnemyParty[0];
    u8 iv[3] = {NUM_STATS};
    u8 i;
    u8 perfectIv = 31;

    CreateWildMon(species, level);  // shiny rate bonus handled in CreateBoxMon

    // Pick random, unique IVs to set to 31. The number of perfect IVs that are assigned is equal to the potential
    iv[0] = Random() % NUM_STATS;               // choose 1st perfect stat
    do {
        iv[1] = Random() % NUM_STATS;
        iv[2] = Random() % NUM_STATS;
    } while ((iv[1] == iv[0])                   // unique 2nd perfect stat
      || (iv[2] == iv[0] || iv[2] == iv[1]));   // unique 3rd perfect stat

    if (potential > 2 && iv[2] != NUM_STATS)
        SetMonData(mon, MON_DATA_HP_IV + iv[2], &perfectIv);
    if (potential > 1 && iv[1] != NUM_STATS)
        SetMonData(mon, MON_DATA_HP_IV + iv[1], &perfectIv);
    if (potential > 0 && iv[0] != NUM_STATS)
        SetMonData(mon, MON_DATA_HP_IV + iv[0], &perfectIv);

    //Set ability. A Pokeblock feeder has already guaranteed this encounter its
    //Hidden Ability, so don't roll that back over the top of it.
    if (!(GetSafariZoneFlag() == TRUE && SafariZoneGetActivePokeblock() != NULL))
        SetMonData(mon, MON_DATA_ABILITY_NUM, &abilityNum);

    // Set Held Item
    if (item)
        SetMonData(mon, MON_DATA_HELD_ITEM, &item);

    //Set moves
    for (i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(mon, moves[i], i);

    CalculateMonStats(mon);
}

// gets a random level of the species based on map data.
//if it was a hidden encounter, updates the environment it is to be found from the wildheader encounterRate
static u8 DexNavTryGenerateMonLevel(u16 species, enum EncounterType environment)
{
    u8 levelBase = GetEncounterLevelFromMapData(species, environment);
    u8 levelBonus = gSaveBlock3Ptr->dexNavChain / 5;

    if (levelBase == MON_LEVEL_NONEXISTENT)
        return MON_LEVEL_NONEXISTENT;   //species not found in the area

    // Scaled here, not in CreateWildMon: the search window shows this level
    // before the battle, and the battle must match it.
    levelBase = GetWildScaledLevel(levelBase);

    if (Random() % 100 < 4)
        levelBonus += 10; //4% chance of having a +10 level

    if (levelBase + levelBonus > MAX_LEVEL)
        return MAX_LEVEL;
    else
        return levelBase + levelBonus;
}

// Put the special move in slot 0 without losing what was there: if the mon
// already knows it, swap; otherwise the displaced move moves down. Writing
// straight to slot 0 threw away one of its level-up moves. Ported from Soulgold.
static void SetDexNavSpecialMove(u16 *moves, u16 specialMove)
{
    u32 i;
    for (i = 1; i < MAX_MON_MOVES; i++)
    {
        if (moves[i] == specialMove)
        {
            moves[i] = moves[0];
            break;
        }
    }

    moves[0] = specialMove;
}

static void DexNavGenerateMoveset(u16 species, u8 searchLevel, u8 encounterLevel, u16 *moveDst)
{
    bool8 genMove = FALSE;
    u16 randVal = Random() % 100;
    u16 i;
    u16 eggMoveBuffer[EGG_MOVES_ARRAY_COUNT];

    // see if first move slot should be an egg move
    if (searchLevel < 5)
    {
        if (SEARCHLEVEL0_MOVECHANCE != 0 && randVal < SEARCHLEVEL0_MOVECHANCE)
            genMove = TRUE;
    }
    else if (searchLevel < 10)
    {
        if (SEARCHLEVEL5_MOVECHANCE != 0 && randVal < SEARCHLEVEL5_MOVECHANCE)
            genMove = TRUE;
    }
    else if (searchLevel < 25)
    {
        if (SEARCHLEVEL10_MOVECHANCE != 0 && randVal < SEARCHLEVEL10_MOVECHANCE)
            genMove = TRUE;
    }
    else if (searchLevel < 50)
    {
        if (SEARCHLEVEL25_MOVECHANCE != 0 && randVal < SEARCHLEVEL25_MOVECHANCE)
            genMove = TRUE;
    }
    else if (searchLevel < 100)
    {
        if (SEARCHLEVEL50_MOVECHANCE != 0 && randVal < SEARCHLEVEL50_MOVECHANCE)
            genMove = TRUE;
    }
    else
    {
        if (SEARCHLEVEL100_MOVECHANCE != 0 && randVal < SEARCHLEVEL100_MOVECHANCE)
            genMove = TRUE;
    }

    // Generate a wild mon just to get the initial moveset (later overwritten by CreateDexNavWildMon)
    CreateWildMon(species, encounterLevel);

    // Store generated mon moves into Dex Nav Struct
    for (i = 0; i < MAX_MON_MOVES; i++)
        moveDst[i] = GetMonData(&gEnemyParty[0], MON_DATA_MOVE1 + i);

    // set first move slot to a random egg move if search level is good enough
    if (genMove)
    {
        u8 numEggMoves = GetEggMoves(&gEnemyParty[0], eggMoveBuffer);
        if (numEggMoves != 0)
            SetDexNavSpecialMove(moveDst, eggMoveBuffer[Random() % numEggMoves]);
    }
}

static u16 DexNavGenerateHeldItem(u16 species, u8 searchLevel)
{
    u16 randVal = Random() % 100;
    u8 searchLevelInfluence = searchLevel >> 1;
    enum Item item1 = gSpeciesInfo[species].itemCommon;
    enum Item item2 = gSpeciesInfo[species].itemRare;

    // if both are the same, 100% to hold
    if (item1 == item2)
        return item1;

    // if no items can be held, then yeah...no items
    if (item2 == ITEM_NONE && item1 == ITEM_NONE)
        return ITEM_NONE;

    // if only one entry, 50% chance
    if (item2 == ITEM_NONE && item1 != ITEM_NONE)
        return (randVal < 50) ? item1 : ITEM_NONE;

    // if both are distinct item1 = 50% + srclvl/2; item2 = 5% + srchlvl/2
    if (randVal < (50 + searchLevelInfluence + 5 + searchLevel))
        return (randVal > 5 + searchLevelInfluence) ? item1 : item2;
    else
        return ITEM_NONE;

    return ITEM_NONE;
}

static u8 DexNavGetAbilityNum(u16 species, u8 searchLevel)
{
    bool8 genAbility = FALSE;
    u16 randVal = Random() % 100;
    u8 abilityNum = 0;

    if (searchLevel < 5)
    {
        #if (SEARCHLEVEL0_ABILITYCHANCE != 0)
        if (randVal < SEARCHLEVEL0_ABILITYCHANCE)
            genAbility = TRUE;
        #endif
    }
    else if (searchLevel < 10)
    {
        #if (SEARCHLEVEL5_ABILITYCHANCE != 0)
        if (randVal < SEARCHLEVEL5_ABILITYCHANCE)
            genAbility = TRUE;
        #endif
    }
    else if (searchLevel < 25)
    {
        #if (SEARCHLEVEL10_ABILITYCHANCE != 0)
        if (randVal < SEARCHLEVEL10_ABILITYCHANCE)
            genAbility = TRUE;
        #endif
    }
    else if (searchLevel < 50)
    {
        #if (SEARCHLEVEL25_ABILITYCHANCE != 0)
        if (randVal < SEARCHLEVEL25_ABILITYCHANCE)
            genAbility = TRUE;
        #endif
    }
    else if (searchLevel < 100)
    {
        #if (SEARCHLEVEL50_ABILITYCHANCE != 0)
        if (randVal < SEARCHLEVEL50_ABILITYCHANCE)
            genAbility = TRUE;
        #endif
    }
    else
    {
        #if (SEARCHLEVEL100_ABILITYCHANCE != 0)
        if (randVal < SEARCHLEVEL100_ABILITYCHANCE)
            genAbility = TRUE;
        #endif
    }

    if (genAbility
            && GetSpeciesAbility(species, 2) != ABILITY_NONE
            && GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT))
    {
        //Only give hidden ability if Pokemon has been caught before
        abilityNum = 2;
    }
    else
    {
        //Pick a normal ability of that Pokemon
        if (GetSpeciesAbility(species, 1) != ABILITY_NONE)
            abilityNum = Random() & 1;
        else
            abilityNum = 0;
    }

    return abilityNum;
}

static u8 DexNavGeneratePotential(u8 searchLevel)
{
    u8 genChance = 0;
    int randVal = Random() % 100;

    if (searchLevel < 5)
    {
        genChance = SEARCHLEVEL0_ONESTAR + SEARCHLEVEL0_TWOSTAR + SEARCHLEVEL0_THREESTAR;
        if (randVal < genChance)
        {
            // figure out which star it is
            if (randVal < SEARCHLEVEL0_ONESTAR)
                return 1;
            else if (randVal < (SEARCHLEVEL0_ONESTAR + SEARCHLEVEL0_TWOSTAR))
                return 2;
            else
                return 3;
        }
    }
    else if (searchLevel < 10)
    {
        genChance = SEARCHLEVEL5_ONESTAR + SEARCHLEVEL5_TWOSTAR + SEARCHLEVEL5_THREESTAR;
        if (randVal < genChance)
        {
            // figure out which star it is
            if (randVal < SEARCHLEVEL5_ONESTAR)
                return 1;
            else if (randVal < (SEARCHLEVEL5_ONESTAR + SEARCHLEVEL5_TWOSTAR))
                return 2;
            else
                return 3;
        }
    }
    else if (searchLevel < 25)
    {
        genChance = SEARCHLEVEL10_ONESTAR + SEARCHLEVEL10_TWOSTAR + SEARCHLEVEL10_THREESTAR;
        if (randVal < genChance)
        {
            // figure out which star it is
            if (randVal < SEARCHLEVEL10_ONESTAR)
                return 1;
            else if (randVal < (SEARCHLEVEL10_ONESTAR + SEARCHLEVEL10_TWOSTAR))
                return 2;
            else
                return 3;
        }
    }
    else if (searchLevel < 50)
    {
        genChance = SEARCHLEVEL25_ONESTAR + SEARCHLEVEL25_TWOSTAR + SEARCHLEVEL25_THREESTAR;
        if (randVal < genChance)
        {
            // figure out which star it is
            if (randVal < SEARCHLEVEL25_ONESTAR)
                return 1;
            else if (randVal < (SEARCHLEVEL25_ONESTAR + SEARCHLEVEL25_TWOSTAR))
                return 2;
            else
                return 3;
        }
    }
    else if (searchLevel < 100)
    {
        genChance = SEARCHLEVEL50_ONESTAR + SEARCHLEVEL50_TWOSTAR + SEARCHLEVEL50_THREESTAR;
        if (randVal < genChance)
        {
            // figure out which star it is
            if (randVal < SEARCHLEVEL50_ONESTAR)
                return 1;
            else if (randVal < (SEARCHLEVEL50_ONESTAR + SEARCHLEVEL50_TWOSTAR))
                return 2;
            else
                return 3;
        }
    }
    else
    {
        genChance = SEARCHLEVEL100_ONESTAR + SEARCHLEVEL100_TWOSTAR + SEARCHLEVEL100_THREESTAR;
        if (randVal < genChance)
        {
            // figure out which star it is
            if (randVal < SEARCHLEVEL100_ONESTAR)
                return 1;
            else if (randVal < (SEARCHLEVEL100_ONESTAR + SEARCHLEVEL100_TWOSTAR))
                return 2;
            else
                return 3;
        }
    }

    return 0;   // No potential
}

// What a slot of the current map's tables really gives. The wild randomizer
// (TryGenerateWildMon) changes it, by map, area and slot: the DexNav has to
// show and find the same Pokemon. With no fixed list there is nothing to show.
static u16 GetDexNavSlotSpecies(const struct WildPokemonInfo *info, enum WildPokemonArea area, u32 slot)
{
    u16 species;

    if (info == NULL)
        return SPECIES_NONE;
    species = info->wildPokemon[slot].species;
#if RANDOMIZER_AVAILABLE
    if (IsWildRandomizerUnseeded())
        return SPECIES_NONE;
    if (species != SPECIES_NONE)
        species = RandomizeWildEncounter(species, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, area, slot);
#endif
    return species;
}

static u8 GetEncounterLevelFromMapData(u16 species, enum EncounterType environment)
{
    u32 headerId = GetCurrentMapWildMonHeaderId();
    enum TimeOfDay timeOfDay;
    u8 min = MAX_LEVEL;
    u8 max = 0;
    u8 i;

    if (headerId == HEADER_NONE)
        return MON_LEVEL_NONEXISTENT;

    switch (environment)
    {
    case ENCOUNTER_TYPE_LAND:    // grass
        timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_LAND);
        const struct WildPokemonInfo *landMonsInfo = gWildMonHeaders[headerId].encounterTypes[timeOfDay].landMonsInfo;

        if (landMonsInfo == NULL)
            return MON_LEVEL_NONEXISTENT; //Hidden pokemon should only appear on walkable tiles or surf tiles

        for (i = 0; i < LAND_WILD_COUNT; i++)
        {
            if (GetDexNavSlotSpecies(landMonsInfo, WILD_AREA_LAND, i) == species)
            {
                min = (min < landMonsInfo->wildPokemon[i].minLevel) ? min : landMonsInfo->wildPokemon[i].minLevel;
                max = (max > landMonsInfo->wildPokemon[i].maxLevel) ? max : landMonsInfo->wildPokemon[i].maxLevel;
            }
        }
        break;
    case ENCOUNTER_TYPE_WATER:    //water
        timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_WATER);
        const struct WildPokemonInfo *waterMonsInfo = gWildMonHeaders[headerId].encounterTypes[timeOfDay].waterMonsInfo;

        if (waterMonsInfo == NULL)
            return MON_LEVEL_NONEXISTENT; //Hidden pokemon should only appear on walkable tiles or surf tiles

        for (i = 0; i < WATER_WILD_COUNT; i++)
        {
            if (GetDexNavSlotSpecies(waterMonsInfo, WILD_AREA_WATER, i) == species)
            {
                min = (min < waterMonsInfo->wildPokemon[i].minLevel) ? min : waterMonsInfo->wildPokemon[i].minLevel;
                max = (max > waterMonsInfo->wildPokemon[i].maxLevel) ? max : waterMonsInfo->wildPokemon[i].maxLevel;
            }
        }
        break;
    case ENCOUNTER_TYPE_HIDDEN:
        timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_HIDDEN);
        const struct WildPokemonInfo *hiddenMonsInfo = gWildMonHeaders[headerId].encounterTypes[timeOfDay].hiddenMonsInfo;

        if (hiddenMonsInfo == NULL)
            return MON_LEVEL_NONEXISTENT;

        for (i = 0; i < HIDDEN_WILD_COUNT; i++)
        {
            if (GetDexNavSlotSpecies(hiddenMonsInfo, WILD_AREA_HIDDEN, i) == species)
            {
                min = (min < hiddenMonsInfo->wildPokemon[i].minLevel) ? min : hiddenMonsInfo->wildPokemon[i].minLevel;
                max = (max > hiddenMonsInfo->wildPokemon[i].maxLevel) ? max : hiddenMonsInfo->wildPokemon[i].maxLevel;
            }
        }

        // use encounter rate to signify is hidden pokemon are on land or in water
        if (hiddenMonsInfo->encounterRate == 1)
            sDexNavSearchDataPtr->environment = ENCOUNTER_TYPE_WATER;
        else
            sDexNavSearchDataPtr->environment = ENCOUNTER_TYPE_LAND;
        break;
    default:
        return MON_LEVEL_NONEXISTENT;
    }

    if (max == 0)
        return MON_LEVEL_NONEXISTENT;

    return RandomUniform(RNG_DEXNAV_ENCOUNTER_LEVEL, min, max);
}


///////////
/// GUI ///
///////////
static const struct BgTemplate sDexNavMenuBgTemplates[2] =
{
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .priority = 1 }, // the windows
    { .bg = 1, .charBaseIndex = 0, .mapBaseIndex = 30, .priority = 3 }, // the page
};

static void DexNav_VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void DexNav_MainCB(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static bool8 DexNav_InitBgs(void)
{
    ResetVramOamAndBgCntRegs();
    ResetAllBgsCoordinates();
    sBg1TilemapBuffer = Alloc(0x800);
    if (sBg1TilemapBuffer == NULL)
        return FALSE;

    memset(sBg1TilemapBuffer, 0, 0x800);
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sDexNavMenuBgTemplates, NELEMS(sDexNavMenuBgTemplates));
    SetBgTilemapBuffer(1, sBg1TilemapBuffer);
    ScheduleBgCopyTilemapToVram(1);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
    SetGpuReg(REG_OFFSET_BLDCNT , 0);
    ShowBg(0);
    ShowBg(1);
    return TRUE;
}

static void DexNav_LoadGraphics(void)
{
    UiKit_LoadPalette(0);
    UiKit_LoadPage(1, TILE_PAGE, 0);
}

u32 DexNav_FitFont(const u8 *text, u32 width)
{
    static const u8 sFonts[] = { FONT_SMALL, FONT_SMALL_NARROW, FONT_SMALL_NARROWER };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sFonts) - 1; i++)
    {
        if (GetStringWidth(sFonts[i], text, 0) <= width)
            break;
    }
    return sFonts[i];
}

void DexNav_BuildHints(u8 *dst, u32 species)
{
    if (species == SPECIES_NONE)
    {
        StringCopy(dst, sText_DexNav_Hints);
    }
    else
    {
        StringCopy(gStringVar1, GetSpeciesName(species));
        StringExpandPlaceholders(dst, sText_DexNav_HintsUnbind);
    }
}

static u32 GetRowCells(u32 row)
{
    switch (row)
    {
    case ROW_WATER:
        return COL_WATER_COUNT;
    case ROW_HIDDEN:
        return COL_HIDDEN_COUNT;
    default:
        return COL_LAND_COUNT;
    }
}

static u32 GetCellSpecies(u32 row, u32 col)
{
    switch (row)
    {
    case ROW_WATER:
        return sDexNavUiDataPtr->waterSpecies[col];
    case ROW_LAND_TOP:
        return sDexNavUiDataPtr->landSpecies[col];
    case ROW_LAND_BOT:
        return sDexNavUiDataPtr->landSpecies[col + COL_LAND_COUNT];
    default:
        return sDexNavUiDataPtr->hiddenSpecies[col];
    }
}

static const u8 sCellRowY[ROWS_COUNT] = { ROW_WATER_Y, ROW_LAND_TOP_Y, ROW_LAND_BOT_Y, ROW_HIDDEN_Y };

static u32 GetCellX(u32 col)
{
    return DEXNAV_CELL_X + DEXNAV_CELL_STEP * col;
}

// Whether a slot's icon is drawn: a species the list may show. A hidden row
// without the detector, and an unseen species, are a "?".
static bool32 CellShowsIcon(u32 row, u32 species)
{
    if (species == SPECIES_NONE || species > NUM_SPECIES)
        return FALSE;
    if (row == ROW_HIDDEN && !FlagGet(DN_FLAG_DETECTOR_MODE))
        return FALSE;
    return EnhancedDexNav() || GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_SEEN);
}

// The band under the chosen slot and what stands in an empty one. The icons are
// sprites over it.
static void DrawCell(u32 row, u32 col)
{
    u32 species = GetCellSpecies(row, col);
    s32 x = GetCellX(col), y = sCellRowY[row] - GRID_TOP;
    bool32 selected = row == sDexNavUiDataPtr->cursorRow && col == sDexNavUiDataPtr->cursorCol;

    UiKit_FillLean(WINDOW_GRID, x - 7, y - 10, x + 17, y + 11, selected ? UI_KIT_BAND_LIT : 0, UI_KIT_LEAN_BOTH);
    if (!CellShowsIcon(row, species))
    {
        const u8 *text = (species == SPECIES_NONE || species > NUM_SPECIES) ? sText_DexNav_Empty : sText_DexNav_Unseen;

        UiKit_Print(WINDOW_GRID, FONT_SMALL, x - GetStringWidth(FONT_SMALL, text, 0) / 2, y - 8,
                    selected ? UI_KIT_WHITE : UI_KIT_DIM, selected ? UI_KIT_BAND_LOW : UI_KIT_SHADOW, text);
    }
}

static void UpdateCursorPosition(void)
{
    u32 row = sDexNavUiDataPtr->cursorRow;

    if (row >= ROWS_COUNT)
        return;
    sDexNavUiDataPtr->environment = row == ROW_WATER ? ENCOUNTER_TYPE_WATER
                                  : row == ROW_HIDDEN ? ENCOUNTER_TYPE_HIDDEN
                                  : ENCOUNTER_TYPE_LAND;
    if (sDexNavUiDataPtr->drawnRow < ROWS_COUNT)
        DrawCell(sDexNavUiDataPtr->drawnRow, sDexNavUiDataPtr->drawnCol);
    DrawCell(row, sDexNavUiDataPtr->cursorCol);
    sDexNavUiDataPtr->drawnRow = row;
    sDexNavUiDataPtr->drawnCol = sDexNavUiDataPtr->cursorCol;
    CopyWindowToVram(WINDOW_GRID, COPYWIN_GFX);

    PrintCurrentSpeciesInfo();
}

static bool8 CapturedAllLandMons(u32 headerId)
{
    u16 i, species;
    int count = 0;
    enum TimeOfDay timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_LAND);

    const struct WildPokemonInfo *landMonsInfo = gWildMonHeaders[headerId].encounterTypes[timeOfDay].landMonsInfo;

    if (landMonsInfo != NULL)
    {
        for (i = 0; i < LAND_WILD_COUNT; ++i)
        {
            species = GetDexNavSlotSpecies(landMonsInfo, WILD_AREA_LAND, i);
            if (species != SPECIES_NONE)
            {
                if (!GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT))
                    break;

                count++;
            }
        }

        if (i >= LAND_WILD_COUNT && count > 0) //All land mons caught
            return TRUE;
    }
    else
    {
        return TRUE;    //technically, no mon data means you caught them all
    }

    return FALSE;
}

//Checks if all Pokemon that can be encountered while surfing have been capture
static bool8 CapturedAllWaterMons(u32 headerId)
{
    u32 i;
    u16 species;
    u8 count = 0;
    enum TimeOfDay timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_WATER);

    const struct WildPokemonInfo *waterMonsInfo = gWildMonHeaders[headerId].encounterTypes[timeOfDay].waterMonsInfo;

    if (waterMonsInfo != NULL)
    {
        for (i = 0; i < WATER_WILD_COUNT; ++i)
        {
            species = GetDexNavSlotSpecies(waterMonsInfo, WILD_AREA_WATER, i);
            if (species != SPECIES_NONE)
            {
                count++;
                if (!GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT))
                    break;
            }
        }

        if (i >= WATER_WILD_COUNT && count > 0)
            return TRUE;
    }
    else
    {
        return TRUE;    //technically, no mon data means you caught them all
    }

    return FALSE;
}

static bool8 CapturedAllHiddenMons(u32 headerId)
{
    u32 i;
    u16 species;
    u8 count = 0;
    enum TimeOfDay timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_HIDDEN);

        const struct WildPokemonInfo *hiddenMonsInfo = gWildMonHeaders[headerId].encounterTypes[timeOfDay].hiddenMonsInfo;

    if (hiddenMonsInfo != NULL)
    {
        for (i = 0; i < HIDDEN_WILD_COUNT; ++i)
        {
            species = GetDexNavSlotSpecies(hiddenMonsInfo, WILD_AREA_HIDDEN, i);
            if (species != SPECIES_NONE)
            {
                count++;
                if (!GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT))
                    break;
            }
        }

        if (i >= HIDDEN_WILD_COUNT && count > 0)
            return TRUE;
    }
    else
    {
        return TRUE;    //technically, no mon data means you caught them all
    }

    return FALSE;
}

static void DexNav_InitWindows(void)
{
    u32 i;

    InitWindows(sDexNavGuiWindowTemplates);
    DeactivateAllTextPrinters();
    for (i = 0; i < WINDOW_COUNT; i++)
    {
        FillWindowPixelBuffer(i, PIXEL_FILL(0));
        PutWindowTilemap(i);
    }
    ScheduleBgCopyTilemapToVram(0);
}

static void DexNavGuiFreeResources(void)
{
    Free(sDexNavUiDataPtr);
    Free(sBg1TilemapBuffer);
    FreeAllWindowBuffers();
}

static void CB1_InitDexNavSearch(void)
{
    if (!gPaletteFade.active && !ArePlayerFieldControlsLocked() && gMain.callback2 == CB2_Overworld)
    {
        SetMainCallback1(CB1_Overworld);
        InitDexNavSearch(gSpecialVar_0x8000, gSpecialVar_0x8001);
    }
}

static void CB1_DexNavSearchCallback(void)
{
    CB1_InitDexNavSearch();
}

static void Task_DexNavExitAndSearch(u8 taskId)
{
    DespawnAllOverworldWildEncounters(OWE_GENERATED, WILD_KEEP_ALPHA);
    DexNavGuiFreeResources();
    DestroyTask(taskId);
    SetMainCallback1(CB1_DexNavSearchCallback);
    SetMainCallback2(CB2_ReturnToField);
}

static void Task_DexNavFadeAndExit(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(sDexNavUiDataPtr->savedCallback);
        DexNavGuiFreeResources();
        DestroyTask(taskId);
    }
}

static void DexNavFadeAndExit(void)
{
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB_BLACK);
    CreateTask(Task_DexNavFadeAndExit, 0);
    SetVBlankCallback(DexNav_VBlankCB);
    SetMainCallback2(DexNav_MainCB);
}

static bool8 SpeciesInArray(u16 species, u8 section)
{
    u32 i;
    enum NationalDexOrder dexNum = SpeciesToNationalPokedexNum(species);

    switch (section)
    {
    case 0: //land
        for (i = 0; i < LAND_WILD_COUNT; i++)
        {
            if (SpeciesToNationalPokedexNum(sDexNavUiDataPtr->landSpecies[i]) == dexNum)
                return TRUE;
        }
        break;
    case 1: //water
        for (i = 0; i < WATER_WILD_COUNT; i++)
        {
            if (SpeciesToNationalPokedexNum(sDexNavUiDataPtr->waterSpecies[i]) == dexNum)
                return TRUE;
        }
        break;
    case 2: //hidden
        for (i = 0; i < HIDDEN_WILD_COUNT; i++)
        {
            if (SpeciesToNationalPokedexNum(sDexNavUiDataPtr->hiddenSpecies[i]) == dexNum)
                return TRUE;
        }
        break;
    default:
        break;
    }

    return FALSE;
}

// get unique wild encounters on current map
static void DexNavLoadEncounterData(void)
{
    u8 grassIndex = 0;
    u8 waterIndex = 0;
    u8 hiddenIndex = 0;
    u16 species;
    u32 i;
    u32 headerId = GetCurrentMapWildMonHeaderId();
    enum TimeOfDay timeOfDay;

    if (headerId == HEADER_NONE)
        return;

    timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_LAND);
    const struct WildPokemonInfo *landMonsInfo = gWildMonHeaders[headerId].encounterTypes[timeOfDay].landMonsInfo;
    timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_WATER);
    const struct WildPokemonInfo *waterMonsInfo = gWildMonHeaders[headerId].encounterTypes[timeOfDay].waterMonsInfo;
    timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_HIDDEN);
    const struct WildPokemonInfo *hiddenMonsInfo = gWildMonHeaders[headerId].encounterTypes[timeOfDay].hiddenMonsInfo;

    // nop struct data
    memset(sDexNavUiDataPtr->landSpecies, 0, sizeof(sDexNavUiDataPtr->landSpecies));
    memset(sDexNavUiDataPtr->waterSpecies, 0, sizeof(sDexNavUiDataPtr->waterSpecies));
    memset(sDexNavUiDataPtr->hiddenSpecies, 0, sizeof(sDexNavUiDataPtr->hiddenSpecies));

    // land mons
    if (landMonsInfo != NULL && landMonsInfo->encounterRate != 0)
    {
        for (i = 0; i < LAND_WILD_COUNT; i++)
        {
            species = GetDexNavSlotSpecies(landMonsInfo, WILD_AREA_LAND, i);
            if (species != SPECIES_NONE && !SpeciesInArray(species, 0))
                sDexNavUiDataPtr->landSpecies[grassIndex++] = species;
        }
    }

    // water mons
    if (waterMonsInfo != NULL && waterMonsInfo->encounterRate != 0)
    {
        for (i = 0; i < WATER_WILD_COUNT; i++)
        {
            species = GetDexNavSlotSpecies(waterMonsInfo, WILD_AREA_WATER, i);
            if (species != SPECIES_NONE && !SpeciesInArray(species, 1))
                sDexNavUiDataPtr->waterSpecies[waterIndex++] = species;
        }
    }

    // hidden mons
    if (hiddenMonsInfo != NULL) // no encounter rate check since 0 means land, 1 means water encounters
    {
        for (i = 0; i < HIDDEN_WILD_COUNT; i++)
        {
            species = GetDexNavSlotSpecies(hiddenMonsInfo, WILD_AREA_HIDDEN, i);
            if (species != SPECIES_NONE && !SpeciesInArray(species, 2))
                sDexNavUiDataPtr->hiddenSpecies[hiddenIndex++] = species;
        }
    }
}

static void CountCaughtSpecies(const u16 *species, u32 count, u8 *caught, u8 *total)
{
    u32 i;

    *caught = 0;
    *total = 0;
    for (i = 0; i < count; i++)
    {
        if (species[i] == SPECIES_NONE)
            continue;

        (*total)++;
        if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species[i]), FLAG_GET_CAUGHT))
            (*caught)++;
    }
}

// A row's name on a tab, how much of it is caught and, when all of it is (or it
// has no one), a ball.
static void DrawRowTitle(u32 y, const u8 *name, const u16 *species, u32 count, bool32 showCount, bool32 all)
{
    u8 text[8];
    u8 caught, total;
    u8 *end;

    UiKit_FillRect(WINDOW_GRID, 8, y, 156, y + 1, UI_KIT_BASE);
    UiKit_FillLean(WINDOW_GRID, 0, y, GetStringWidth(FONT_SMALL, name, 0) + 14, y + 11, UI_KIT_BASE, UI_KIT_LEAN_RIGHT);
    UiKit_Print(WINDOW_GRID, FONT_SMALL, 7, (s32)y - 2, UI_KIT_WHITE, UI_KIT_GREY, name);
    if (all)
        UiKit_DrawBall(WINDOW_GRID, 152, y + 7, 4, TRUE, UI_KIT_WHITE);

    CountCaughtSpecies(species, count, &caught, &total);
    if (!showCount || total == 0)
        return;
    end = ConvertIntToDecimalStringN(text, caught, STR_CONV_MODE_LEFT_ALIGN, 2);
    *end++ = CHAR_SLASH;
    ConvertIntToDecimalStringN(end, total, STR_CONV_MODE_LEFT_ALIGN, 2);
    UiKit_Print(WINDOW_GRID, FONT_SMALL, 145 - GetStringWidth(FONT_SMALL, text, 0), y,
                UI_KIT_TEXT, UI_KIT_SHADOW, text);
}

// The grid: the three rows of the area. The hidden row only says how much is
// caught once the detector is on, since without it the row is question marks.
static void DrawGrid(void)
{
    u32 headerId = GetCurrentMapWildMonHeaderId();
    bool32 header = headerId != HEADER_NONE;
    u32 row, col;

    DrawRowTitle(ROW_WATER_Y - GRID_TOP - 21, sText_DexNav_Water, sDexNavUiDataPtr->waterSpecies, WATER_WILD_COUNT,
                 TRUE, header && CapturedAllWaterMons(headerId));
    DrawRowTitle(ROW_LAND_TOP_Y - GRID_TOP - 21, sText_DexNav_Grass, sDexNavUiDataPtr->landSpecies, LAND_WILD_COUNT,
                 TRUE, header && CapturedAllLandMons(headerId));
    DrawRowTitle(ROW_HIDDEN_Y - GRID_TOP - 21, sText_DexNav_Hidden, sDexNavUiDataPtr->hiddenSpecies, HIDDEN_WILD_COUNT,
                 FlagGet(DN_FLAG_DETECTOR_MODE), header && CapturedAllHiddenMons(headerId));
    for (row = 0; row < ROWS_COUNT; row++)
    {
        for (col = 0; col < GetRowCells(row); col++)
            DrawCell(row, col);
    }
    CopyWindowToVram(WINDOW_GRID, COPYWIN_GFX);
}

static void DrawSpeciesIcons(void)
{
    u32 row, col;

    for (row = 0; row < ROWS_COUNT; row++)
    {
        for (col = 0; col < GetRowCells(row); col++)
        {
            u32 species = GetCellSpecies(row, col);

            if (CellShowsIcon(row, species))
                CreateMonIcon(species, SpriteCB_MonIcon, GetCellX(col), sCellRowY[row] - 4, 0, 0xFFFFFFFF);
        }
    }
}

static u16 DexNavGetSpecies(void)
{
    u16 species;

    switch (sDexNavUiDataPtr->cursorRow)
    {
    case ROW_WATER:
        species = sDexNavUiDataPtr->waterSpecies[sDexNavUiDataPtr->cursorCol];
        break;
    case ROW_LAND_TOP:
        species = sDexNavUiDataPtr->landSpecies[sDexNavUiDataPtr->cursorCol];
        break;
    case ROW_LAND_BOT:
        species = sDexNavUiDataPtr->landSpecies[sDexNavUiDataPtr->cursorCol + COL_LAND_COUNT];
        break;
    case ROW_HIDDEN:
        if (!FlagGet(DN_FLAG_DETECTOR_MODE))
            species = SPECIES_NONE;
        else
            species = sDexNavUiDataPtr->hiddenSpecies[sDexNavUiDataPtr->cursorCol];
        break;
    default:
        return SPECIES_NONE;
    }

    // This is the single gate the whole screen goes through: R, A and the info
    // panel all ask here. Answering SPECIES_NONE for an unseen species is what
    // made the ENHANCED DEXNAV listing draw an icon you could not register.
    if (!EnhancedDexNav() && !GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_SEEN))
        return SPECIES_NONE;

    return species;
}

static void SetSpriteInvisibility(u8 spriteArrayId, bool8 invisible)
{
    gSprites[sDexNavUiDataPtr->typeIconSpriteIds[spriteArrayId]].invisible = invisible;
}

// different from pokemon_summary_screen
#define TYPE_ICON_PAL_NUM_0     13
#define TYPE_ICON_PAL_NUM_1     14
#define TYPE_ICON_PAL_NUM_2     15
static const u8 sMoveTypeToOamPaletteNum[NUMBER_OF_MON_TYPES] =
{
    [TYPE_NORMAL] = TYPE_ICON_PAL_NUM_0,
    [TYPE_FIGHTING] = TYPE_ICON_PAL_NUM_0,
    [TYPE_FLYING] = TYPE_ICON_PAL_NUM_1,
    [TYPE_POISON] = TYPE_ICON_PAL_NUM_1,
    [TYPE_GROUND] = TYPE_ICON_PAL_NUM_0,
    [TYPE_ROCK] = TYPE_ICON_PAL_NUM_0,
    [TYPE_BUG] = TYPE_ICON_PAL_NUM_2,
    [TYPE_GHOST] = TYPE_ICON_PAL_NUM_1,
    [TYPE_STEEL] = TYPE_ICON_PAL_NUM_0,
    [TYPE_MYSTERY] = TYPE_ICON_PAL_NUM_2,
    [TYPE_FIRE] = TYPE_ICON_PAL_NUM_0,
    [TYPE_WATER] = TYPE_ICON_PAL_NUM_1,
    [TYPE_GRASS] = TYPE_ICON_PAL_NUM_2,
    [TYPE_ELECTRIC] = TYPE_ICON_PAL_NUM_0,
    [TYPE_PSYCHIC] = TYPE_ICON_PAL_NUM_1,
    [TYPE_ICE] = TYPE_ICON_PAL_NUM_1,
    [TYPE_DRAGON] = TYPE_ICON_PAL_NUM_2,
    [TYPE_DARK] = TYPE_ICON_PAL_NUM_0,
    [TYPE_FAIRY] = TYPE_ICON_PAL_NUM_1,
};
static void SetTypeIconPosAndPal(u8 typeId, u8 x, u8 y, u8 spriteArrayId)
{
    struct Sprite *sprite;

    sprite = &gSprites[sDexNavUiDataPtr->typeIconSpriteIds[spriteArrayId]];
    StartSpriteAnim(sprite, typeId);
    sprite->oam.paletteNum = sMoveTypeToOamPaletteNum[typeId];
    sprite->x = x + 16;
    sprite->y = y + 8;
    SetSpriteInvisibility(spriteArrayId, FALSE);
}

// The panel's labels, at the y each block starts (window pixels).
#define PANEL_SPECIES_Y     2
#define PANEL_TYPE_Y        26
#define PANEL_SEARCH_Y      54
#define PANEL_CHAIN_Y       78
#define PANEL_ABILITY_Y     102
#define PANEL_VALUE_DY      11

static void DrawPanelLabel(s32 y, const u8 *label, bool32 lit)
{
    s32 width = GetStringWidth(FONT_SMALL, label, 0);

    UiKit_FillLean(WINDOW_PANEL, 7, y, 13 + width, y + 11, lit ? UI_KIT_BAND_LIT : UI_KIT_BASE, UI_KIT_LEAN_BOTH);
    UiKit_Print(WINDOW_PANEL, FONT_SMALL, 8, y - 2, UI_KIT_WHITE, lit ? UI_KIT_BAND_LOW : UI_KIT_GREY, label);
}

static void DrawPanelValue(s32 y, const u8 *value)
{
    u32 font = DexNav_FitFont(value, DEXNAV_VALUE_RIGHT - DEXNAV_VALUE_LEFT);
    s32 x = DEXNAV_VALUE_RIGHT - DEXNAV_PANEL_X - GetStringWidth(font, value, 0);

    UiKit_Print(WINDOW_PANEL, font, x, y + PANEL_VALUE_DY, UI_KIT_WHITE, UI_KIT_GREY, value);
}

static void PrintCurrentSpeciesInfo(void)
{
    u16 species = DexNavGetSpecies();
    enum NationalDexOrder dexNum = SpeciesToNationalPokedexNum(species);
    enum Type type1, type2;
    u32 i;
    // Capturing is what unlocks the details, not seeing. The grid draws the
    // same icon either way, so without this the panel was the only place the
    // two states could differ and it did not - worst with ENHANCED DEXNAV on,
    // where a species you have never met read like one you owned.
    bool32 caught = (species != SPECIES_NONE)
                 && GetSetPokedexFlag(dexNum, FLAG_GET_CAUGHT);

    // The panel leans a little: a pixel every sixteen rows.
    FillWindowPixelBuffer(WINDOW_PANEL, PIXEL_FILL(0));
    for (i = 0; i < 8; i++)
        UiKit_FillRect(WINDOW_PANEL, 7 - i, i * 16, 79, i * 16 + 15, UI_KIT_TAB);

    DrawPanelLabel(PANEL_SPECIES_Y, sText_DexNav_Species, TRUE);
    DrawPanelValue(PANEL_SPECIES_Y, species == SPECIES_NONE ? sText_DexNav_NoInfo : GetSpeciesName(species));

    //type icon(s), sprites under their label
    DrawPanelLabel(PANEL_TYPE_Y, sText_DexNav_Type, FALSE);
    type1 = GetSpeciesType(species, 0);
    type2 = GetSpeciesType(species, 1);
    if (!caught)
        type1 = type2 = TYPE_MYSTERY;

    if (type1 == type2)
    {
        SetTypeIconPosAndPal(type1, 188, GRID_TOP + PANEL_TYPE_Y + 12, 0);
        SetSpriteInvisibility(1, TRUE);
    }
    else
    {
        SetTypeIconPosAndPal(type1, 172, GRID_TOP + PANEL_TYPE_Y + 12, 0);
        SetTypeIconPosAndPal(type2, 172 + 33, GRID_TOP + PANEL_TYPE_Y + 12, 1);
    }

    DrawPanelLabel(PANEL_SEARCH_Y, sText_DexNav_Search, FALSE);
    if (species == SPECIES_NONE)
    {
        DrawPanelValue(PANEL_SEARCH_Y, sText_DexNav_NoInfo);
    }
    else
    {
        ConvertIntToDecimalStringN(gStringVar4, GetSearchLevel(species), 0, 4);
        DrawPanelValue(PANEL_SEARCH_Y, gStringVar4);
    }

    DrawPanelLabel(PANEL_CHAIN_Y, sText_DexNav_Chain, FALSE);
    ConvertIntToDecimalStringN(gStringVar1, gSaveBlock3Ptr->dexNavChain, STR_CONV_MODE_LEFT_ALIGN, 3);
    DrawPanelValue(PANEL_CHAIN_Y, gStringVar1);

    DrawPanelLabel(PANEL_ABILITY_Y, sText_DexNav_HiddenAbility, FALSE);
    if (species == SPECIES_NONE)
        DrawPanelValue(PANEL_ABILITY_Y, sText_DexNav_NoInfo);
    else if (!caught)
        DrawPanelValue(PANEL_ABILITY_Y, sText_DexNav_CaptureToSee);
    else if (GetSpeciesAbility(species, 2) != ABILITY_NONE)
        DrawPanelValue(PANEL_ABILITY_Y, gAbilitiesInfo[GetAbilityBySpecies(species, 2)].name);
    else
        DrawPanelValue(PANEL_ABILITY_Y, gText_None);

    CopyWindowToVram(WINDOW_PANEL, COPYWIN_GFX);
}

// The header names the area, the bar at the bottom the buttons, with the
// registered species when there is one.
static void DrawScreenHeader(void)
{
    GetMapName(gStringVar3, GetCurrentRegionMapSectionId(), 0);
    UiKit_DrawHeader(WINDOW_HEADER, sText_DexNav_Title, 0, 1, gStringVar3);
    CopyWindowToVram(WINDOW_HEADER, COPYWIN_GFX);
}

static void PrintSearchableSpecies(u16 species)
{
    u8 hints[DEXNAV_HINTS_LENGTH];

    DexNav_BuildHints(hints, species);
    FillWindowPixelBuffer(WINDOW_HINTS, PIXEL_FILL(0));
    UiKit_DrawHints(WINDOW_HINTS, 4, hints);
    CopyWindowToVram(WINDOW_HINTS, COPYWIN_GFX);
}

static void CreateTypeIconSprites(void)
{
    u8 i;

    LoadCompressedSpriteSheet(&gSpriteSheet_MoveTypes);
    LoadPalette(gMoveTypes_Pal, OBJ_PLTT_ID(13), 3 * PLTT_SIZE_4BPP);
    for (i = 0; i < 2; i++)
    {
        if (sDexNavUiDataPtr->typeIconSpriteIds[i] == 0xFF)
            sDexNavUiDataPtr->typeIconSpriteIds[i] = CreateSprite(&gSpriteTemplate_MoveTypes, 10, 10, 2);

        SetSpriteInvisibility(i, TRUE);
    }
}

#define tSpecies            data[2]
#define tEnvironment        data[3]

static bool8 DexNav_DoGfxSetup(void)
{
    u8 taskId;

    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ClearScheduledBgCopiesToVram();
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 2:
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 3:
        ResetPaletteFade();
        ResetSpriteData();
        ResetTasks();
        gMain.state++;
        break;
    case 4:
        if (DexNav_InitBgs())
        {
            sDexNavUiDataPtr->state = 0;
            gMain.state++;
        }
        else
        {
            DexNavFadeAndExit();
            return TRUE;
        }
        break;
    case 5:
        DexNav_LoadGraphics();
        gMain.state++;
        break;
    case 6:
        DexNav_InitWindows();
        sDexNavUiDataPtr->cursorRow = ROW_LAND_TOP;
        sDexNavUiDataPtr->cursorCol = 0;
        sDexNavUiDataPtr->drawnRow = ROWS_COUNT;
        sDexNavUiDataPtr->environment = ENCOUNTER_TYPE_LAND;
        gMain.state++;
        break;
    case 7:
        DrawScreenHeader();
        PrintSearchableSpecies(VarGet(DN_VAR_SPECIES) & DEXNAV_MASK_SPECIES);
        DexNavLoadEncounterData();
        DrawGrid();
        gMain.state++;
        break;
    case 8:
        taskId = CreateTask(Task_DexNavWaitFadeIn, 0);
        gTasks[taskId].tSpecies = 0;
        gTasks[taskId].tEnvironment = sDexNavUiDataPtr->environment;
        gMain.state++;
        break;
    case 9:
        sDexNavUiDataPtr->typeIconSpriteIds[0] = 0xFF;
        sDexNavUiDataPtr->typeIconSpriteIds[1] = 0xFF;
        CreateTypeIconSprites();
        gMain.state++;
        break;
    case 10:
        LoadMonIconPalettes();
        DrawSpeciesIcons();
        UpdateCursorPosition();
        gMain.state++;
        break;
    case 11:
        BlendPalettes(0xFFFFFFFF, 16, RGB_BLACK);
        gMain.state++;
        break;
    case 12:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB_BLACK);
        gMain.state++;
        break;
    default:
        SetVBlankCallback(DexNav_VBlankCB);
        SetMainCallback2(DexNav_MainCB);
        return TRUE;
    }

    return FALSE;
}

static void DexNav_RunSetup(void)
{
    while (!DexNav_DoGfxSetup()) {}
}

// Entry point for the dexnav GUI
static void DexNavGuiInit(MainCallback callback)
{
    assertf(DEXNAV_ENABLED, "DexNav was opened when DEXNAV_ENABLED config was disabled.\nCheck include/config/dexnav.h")
    {
        SetMainCallback2(callback);
        return;
    }

    if ((sDexNavUiDataPtr = AllocZeroed(sizeof(struct DexNavGUI))) == NULL)
    {
        SetMainCallback2(callback);
        return;
    }

    sDexNavUiDataPtr->state = 0;
    sDexNavUiDataPtr->savedCallback = callback;
    SetMainCallback2(DexNav_RunSetup);
}

void Task_OpenDexNavFromStartMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        CleanupOverworldWindowsAndTilemaps();
        DexNavGuiInit(CB2_ReturnToFieldWithOpenMenu);
        DestroyTask(taskId);
    }
}

static void Task_DexNavWaitFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_DexNavMain;
}

static void Task_DexNavMain(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    u16 species;

    if (IsSEPlaying())
        return;

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_POKENAV_OFF);
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB_BLACK);
        task->func = Task_DexNavFadeAndExit;
    }
    else if (JOY_NEW(DPAD_UP))
    {
        if (sDexNavUiDataPtr->cursorRow == ROW_WATER)
        {
            sDexNavUiDataPtr->cursorRow = ROW_HIDDEN;
            if (sDexNavUiDataPtr->cursorCol >= COL_HIDDEN_COUNT)
                sDexNavUiDataPtr->cursorCol = COL_HIDDEN_MAX;
        }
        else
        {
            if (sDexNavUiDataPtr->cursorRow == ROW_LAND_TOP && sDexNavUiDataPtr->cursorCol == COL_LAND_MAX)
                sDexNavUiDataPtr->cursorCol = COL_WATER_MAX;

            sDexNavUiDataPtr->cursorRow--;
        }

        PlaySE(SE_RG_BAG_CURSOR);
        UpdateCursorPosition();
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        if (sDexNavUiDataPtr->cursorRow == ROW_HIDDEN)
        {
            sDexNavUiDataPtr->cursorRow = ROW_WATER;
        }
        else if (sDexNavUiDataPtr->cursorRow == ROW_LAND_BOT)
        {
            if (sDexNavUiDataPtr->cursorCol >= COL_HIDDEN_COUNT)
                sDexNavUiDataPtr->cursorCol = COL_HIDDEN_MAX;

            sDexNavUiDataPtr->cursorRow++;
        }
        else
        {
            sDexNavUiDataPtr->cursorRow++;
        }

        PlaySE(SE_RG_BAG_CURSOR);
        UpdateCursorPosition();
    }
    else if (JOY_NEW(DPAD_LEFT))
    {
        if (sDexNavUiDataPtr->cursorCol == 0)
        {
            switch (sDexNavUiDataPtr->cursorRow)
            {
            case ROW_WATER:
                sDexNavUiDataPtr->cursorCol = COL_WATER_MAX;
                break;
            case ROW_HIDDEN:
                sDexNavUiDataPtr->cursorCol = COL_HIDDEN_MAX;
                break;
            default:
                sDexNavUiDataPtr->cursorCol = COL_LAND_MAX;
                break;
            }
        }
        else
        {
            sDexNavUiDataPtr->cursorCol--;
        }

        PlaySE(SE_RG_BAG_CURSOR);
        UpdateCursorPosition();
    }
    else if (JOY_NEW(DPAD_RIGHT))
    {
        switch (sDexNavUiDataPtr->cursorRow)
        {
        case ROW_WATER:
            if (sDexNavUiDataPtr->cursorCol == COL_WATER_MAX)
                sDexNavUiDataPtr->cursorCol = 0;
            else
                sDexNavUiDataPtr->cursorCol++;
            break;
        case ROW_HIDDEN:
            if (sDexNavUiDataPtr->cursorCol == COL_HIDDEN_MAX)
                sDexNavUiDataPtr->cursorCol = 0;
            else
                sDexNavUiDataPtr->cursorCol++;
            break;
        default:
            if (sDexNavUiDataPtr->cursorCol == COL_LAND_MAX)
                sDexNavUiDataPtr->cursorCol = 0;
            else
                sDexNavUiDataPtr->cursorCol++;
            break;
        }

        PlaySE(SE_RG_BAG_CURSOR);
        UpdateCursorPosition();
    }
    else if (JOY_NEW(R_BUTTON))
    {
        // check selection is valid. Play sound if invalid
        species = DexNavGetSpecies();

        if (species != SPECIES_NONE)
        {
#if USE_DEXNAV_SEARCH_LEVELS == DEXNAV_SEARCH_LEVELS_REGISTERED_SPECIES
            if (!IsRegisteredDexNavSpecies(species))
                ResetRegisteredDexNavProgress();
#endif
            // create value to store in a var
            VarSet(DN_VAR_SPECIES, ((sDexNavUiDataPtr->environment << 14) | species));
            PrintSearchableSpecies(species);
            // Redraw the panel: the search level belongs to the registered
            // species, so registering a new one has just changed it.
            PrintCurrentSpeciesInfo();
            //PlaySE(SE_DEX_SEARCH);
            PlayCry_Script(species, 0);
        }
        else
        {
            PlaySE(SE_FAILURE);
        }
    }
    else if (JOY_NEW(SELECT_BUTTON))
    {
        // Unbind the registered species. Without this there is no way to stop
        // R starting a search, or to clear a chain you no longer want.
        if ((VarGet(DN_VAR_SPECIES) & DEXNAV_MASK_SPECIES) != SPECIES_NONE)
        {
#if USE_DEXNAV_SEARCH_LEVELS == DEXNAV_SEARCH_LEVELS_REGISTERED_SPECIES
            ResetRegisteredDexNavProgress();
#endif
            VarSet(DN_VAR_SPECIES, SPECIES_NONE);
            PrintSearchableSpecies(SPECIES_NONE);
            PrintCurrentSpeciesInfo();
            PlaySE(SE_PC_OFF);
        }
        else
        {
            PlaySE(SE_FAILURE);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        species = DexNavGetSpecies();
        if (species == SPECIES_NONE)
        {
            PlaySE(SE_FAILURE);
        }
        else
        {
            gSpecialVar_0x8000 = species;
            gSpecialVar_0x8001 = sDexNavUiDataPtr->environment;
            gSpecialVar_0x8002 = (sDexNavUiDataPtr->cursorRow == ROW_HIDDEN) ? TRUE : FALSE;
            PlaySE(SE_DEX_SEARCH);
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB_BLACK);
            task->func = Task_DexNavExitAndSearch;
        }
    }
}

/////////////////////////
//// HIDDEN POKEMON /////
/////////////////////////
bool32 TryFindHiddenPokemon(void)
{
    u16 *stepPtr = GetVarPointer(DN_VAR_STEP_COUNTER);

    if (DEXNAV_ENABLED == 0
            || !FlagGet(DN_FLAG_DETECTOR_MODE)
            || FlagGet(DN_FLAG_SEARCHING)
            || IsTooDarkToSearch())
    {
        if (stepPtr != NULL)
            (*stepPtr) = 0;
        return FALSE;
    }

    (*stepPtr)++;
    (*stepPtr) %= HIDDEN_MON_STEP_COUNT;
    if ((*stepPtr) == 0 && (Random() % 100 < HIDDEN_MON_SEARCH_RATE))
    {
        // hidden pokemon
        u32 headerId = GetCurrentMapWildMonHeaderId();
        u8 index;
        u16 species;
        enum EncounterType environment;

        if (headerId == HEADER_NONE)
            return FALSE;

        enum TimeOfDay timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_HIDDEN);
        const struct WildPokemonInfo *hiddenMonsInfo = gWildMonHeaders[headerId].encounterTypes[timeOfDay].hiddenMonsInfo;
        bool8 isHiddenMon = FALSE;

        // while you can still technically find hidden pokemon if there are not hidden-only pokemon on a map,
        // this prevents any potential lagging on maps you dont want hidden pokemon to appear on
        if (hiddenMonsInfo == NULL)
            return FALSE;

        // encounter rate signifies surfing (1) or land mons (0)!
        // again, for simplicity
        switch (hiddenMonsInfo->encounterRate)
        {
        case 0: // land
            // there are surely better ways to do this, but this allows greatest flexibility
            if (Random() % 100 < HIDDEN_MON_PROBABILTY)
            {
                index = ChooseHiddenMonIndex();
                if (index == 0xFF)
                    return FALSE;//no hidden info
                species = GetDexNavSlotSpecies(hiddenMonsInfo, WILD_AREA_HIDDEN, index);
                isHiddenMon = TRUE;
                environment = ENCOUNTER_TYPE_HIDDEN;
            }
            else
            {
                species = GetDexNavSlotSpecies(gWildMonHeaders[headerId].encounterTypes[timeOfDay].landMonsInfo, WILD_AREA_LAND, ChooseWildMonIndex_Land());
                environment = ENCOUNTER_TYPE_LAND;
            }
            break;
        case 1: // water
            if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
            {
                if (Random() % 100 < HIDDEN_MON_PROBABILTY)
                {
                    index = ChooseHiddenMonIndex();
                    if (index == 0xFF)
                        return FALSE;//no hidden info
                    species = GetDexNavSlotSpecies(hiddenMonsInfo, WILD_AREA_HIDDEN, index);
                    isHiddenMon = TRUE;
                    environment = ENCOUNTER_TYPE_HIDDEN;
                }
                else
                {
                    species = GetDexNavSlotSpecies(gWildMonHeaders[headerId].encounterTypes[timeOfDay].waterMonsInfo, WILD_AREA_WATER, ChooseWildMonIndex_Water());
                    environment = ENCOUNTER_TYPE_WATER;

                }
            }
            else
            {
                // not surfing -> cant find hidden water mons
                return FALSE;
            }
            break;
        default:
            return FALSE;
        }

        if (species == SPECIES_NONE)
            return FALSE;

        sDexNavSearchDataPtr = AllocZeroed(sizeof(struct DexNavSearch));
        if (sDexNavSearchDataPtr == NULL)
            return FALSE;

        FlagSet(DN_FLAG_SEARCHING);
        // init search data
        sDexNavSearchDataPtr->isHiddenMon = isHiddenMon;
        sDexNavSearchDataPtr->species = species;
        sDexNavSearchDataPtr->hiddenSearch = TRUE;
        sDexNavSearchDataPtr->environment = environment;    // updated in DexNavTryGenerateMonLevel if hidden mon
        sDexNavSearchDataPtr->monLevel = DexNavTryGenerateMonLevel(species, environment);
        if (sDexNavSearchDataPtr->monLevel == MON_LEVEL_NONEXISTENT)
        {
            FREE_AND_SET_NULL(sDexNavSearchDataPtr);
            FlagClear(DN_FLAG_SEARCHING);
            return FALSE;
        }

        // find tile for hidden mon and start effect if possible
        if (!TryStartHiddenMonFieldEffect(sDexNavSearchDataPtr->environment, 8, 8, TRUE))
        {
            FREE_AND_SET_NULL(sDexNavSearchDataPtr);
            FlagClear(DN_FLAG_SEARCHING);
            return FALSE;
        }

        // exclamation mark over player
        gFieldEffectArguments[0] = gSaveBlock1Ptr->pos.x;
        gFieldEffectArguments[1] = gSaveBlock1Ptr->pos.y;
        gFieldEffectArguments[2] = gSprites[gPlayerAvatar.spriteId].subpriority - 1;
        gFieldEffectArguments[3] = 2;
        ObjectEventGetLocalIdAndMap(&gObjectEvents[gPlayerAvatar.objectEventId], &gFieldEffectArguments[0], &gFieldEffectArguments[1], &gFieldEffectArguments[2]);
        if (HasFreeSpriteSlot())
            FieldEffectStart(FLDEFF_EXCLAMATION_MARK_ICON);

        PlayCry_Script(species, 0);
        SetUpDexNavSearch();
        HideMapNamePopUpWindow();
        ChangeBgY_ScreenOff(0, 0, 0);
        return FALSE;   // we dont actually want to enable the script context or the game will freeze
    }

    return FALSE;
}

static void DrawSearchIcon(void)
{
    struct CompressedSpriteSheet spriteSheet;

    spriteSheet.data = sHiddenSearchIconGfx;
    spriteSheet.size = 0x200;
    spriteSheet.tag = SELECTION_CURSOR_TAG;
    LoadCompressedSpriteSheet(&spriteSheet);
    sDexNavSearchDataPtr->iconSpriteId = CreateSpriteUnchecked(&sSearchIconSpriteTemplate, 18, GetSearchWindowY() + 12, 0);
}

// the initial hidden icon window ONLY shows search icon, ??? instead of name, and the search level (and pokeball icon if owned)
// if the player presses R or moves close enough, the full search window will be created
// this way, if the player is not interested in hidden pokemon it will not be too intrusive
static void DrawHiddenSearchWindow(u8 width)
{
    AddSearchWindow(width);
    AddTextPrinterParameterized3(sDexNavSearchDataPtr->windowId, FONT_SMALL, SPECIES_ICON_X + 4, 0, sSearchFontColor, TEXT_SKIP_DRAW, sText_ThreeQmarks);

    ConvertIntToDecimalStringN(gStringVar1, sDexNavSearchDataPtr->searchLevel, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringExpandPlaceholders(gStringVar4, sText_SearchLevel);
    AddTextPrinterParameterized3(sDexNavSearchDataPtr->windowId, FONT_SMALL, SPECIES_ICON_X + 4, 12, sSearchFontColor, TEXT_SKIP_DRAW, gStringVar4);
    CopyWindowToVram(sDexNavSearchDataPtr->windowId, 2);
}

static void DexNavDrawHiddenIcons(void)
{
    u16 species = sDexNavSearchDataPtr->species;

    DrawHiddenSearchWindow(12);
    DrawSearchIcon();

    if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT))
        sDexNavSearchDataPtr->ownedIconSpriteId = CreateSpriteUnchecked(&sOwnedIconTemplate, SPECIES_ICON_X + 6, GetSearchWindowY() + 2, 0);

    if (sDexNavSearchDataPtr->isHiddenMon)
        sDexNavSearchDataPtr->exclamationSpriteId = CreateSpriteUnchecked(&sHiddenMonIconTemplate, SPECIES_ICON_X + 34, GetSearchWindowY() + 8, 0);
}

/////////////////////////
//// GENERAL UTILITY ////
/////////////////////////
u32 CalculateDexNavShinyRolls(void)
{
    u32 chainBonus, rndBonus;
    u8 chain = gSaveBlock3Ptr->dexNavChain;

    chainBonus = (chain >= 100) ? 10 : (chain >= 50) ? 5 : 0;
    rndBonus = (Random() % 100 < 4) ? 4 : 0;
    return chainBonus + rndBonus;
}

void TryIncrementSpeciesSearchLevel()
{
#if USE_DEXNAV_SEARCH_LEVELS == DEXNAV_SEARCH_LEVELS_PER_SPECIES
    if (gMapHeader.regionMapSectionId != MAPSEC_BATTLE_FRONTIER && gSaveBlock3Ptr->dexNavSearchLevels[gDexNavSpecies] < 255)
        gSaveBlock3Ptr->dexNavSearchLevels[gDexNavSpecies]++;
#elif USE_DEXNAV_SEARCH_LEVELS == DEXNAV_SEARCH_LEVELS_REGISTERED_SPECIES
    u16 searchLevel = VarGet(DN_VAR_SEARCH_LEVEL);

    if (gMapHeader.regionMapSectionId != MAPSEC_BATTLE_FRONTIER
     && IsRegisteredDexNavSpecies(gDexNavSpecies)
     && searchLevel < 255)
        VarSet(DN_VAR_SEARCH_LEVEL, searchLevel + 1);
#endif
}

void ResetDexNavSearch(void)
{
    gSaveBlock3Ptr->dexNavChain = 0;    //reset dex nav chaining on new map
    VarSet(DN_VAR_STEP_COUNTER, 0); //reset hidden pokemon step counter
    if (FlagGet(DN_FLAG_SEARCHING))
        EndDexNavSearch();   //moving to new map ends dexnav search
}

void IncrementDexNavChain(void)
{
#if USE_DEXNAV_SEARCH_LEVELS == DEXNAV_SEARCH_LEVELS_REGISTERED_SPECIES
    if (!IsRegisteredDexNavSpecies(gDexNavSpecies))
    {
        gSaveBlock3Ptr->dexNavChain = 0;
        return;
    }
#endif

    if (gSaveBlock3Ptr->dexNavChain < DEXNAV_CHAIN_MAX)
        gSaveBlock3Ptr->dexNavChain++;
}
