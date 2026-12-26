#include "global.h"
#include "battle_main.h"
#include "battle_util.h"
#include "bg.h"
#include "contest.h"
#include "contest_effect.h"
#include "data.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "international_string_util.h"
#include "list_menu.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "move.h"
#include "move_relearner_screen.h"
#include "palette.h"
#include "pokeball.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "trainer_pokemon_sprites.h"
#include "ui_theme.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

#define ROW_Y(row)          ((row) * 28)    // of a plate, as in the summary
#define PAL_TEXT_KIT        6               // the summary's text palette
#define PAL_MESSAGE         13
#define PAL_FRAME           14
#define PAL_STD             15
#define PAL_MON_PIC         12              // OBJ; 13-15 are the type icons'
#define TAG_SCROLL_ARROWS   5525
#define PICTURE_X           204
#define PICTURE_Y           76

// The window tiles start past the frame (1) and the message box (10).
enum
{
    WIN_TITLE,
    WIN_HINT,
    WIN_PORTRAIT,
    WIN_LIST,
    WIN_DETAILS,
    WIN_MESSAGE,
    WIN_COUNT
};

static const struct BgTemplate sBgTemplates[] =
{
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 28, .priority = 0 },
    { .bg = 1, .charBaseIndex = 2, .mapBaseIndex = 29, .priority = 1 },
    { .bg = 2, .charBaseIndex = 2, .mapBaseIndex = 30, .priority = 2 },
    { .bg = 3, .charBaseIndex = 2, .mapBaseIndex = 31, .priority = 3 },
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_TITLE]    = { .bg = 0, .tilemapLeft = 0,  .tilemapTop = 0,  .width = 13, .height = 2,  .paletteNum = PAL_TEXT_KIT, .baseBlock = 0x20 },
    [WIN_HINT]     = { .bg = 0, .tilemapLeft = 20, .tilemapTop = 0,  .width = 10, .height = 2,  .paletteNum = PAL_TEXT_KIT, .baseBlock = 0x3A },
    [WIN_PORTRAIT] = { .bg = 0, .tilemapLeft = 20, .tilemapTop = 2,  .width = 10, .height = 3,  .paletteNum = PAL_TEXT_KIT, .baseBlock = 0x4E },
    [WIN_LIST]     = { .bg = 0, .tilemapLeft = 1,  .tilemapTop = 2,  .width = 14, .height = 18, .paletteNum = PAL_TEXT_KIT, .baseBlock = 0x6C },
    [WIN_DETAILS]  = { .bg = 0, .tilemapLeft = 15, .tilemapTop = 10, .width = 15, .height = 10, .paletteNum = PAL_TEXT_KIT, .baseBlock = 0x168 },
    [WIN_MESSAGE]  = { .bg = 0, .tilemapLeft = 2,  .tilemapTop = 15, .width = 27, .height = 4,  .paletteNum = PAL_STD,      .baseBlock = 0x1FE },
    DUMMY_WIN_TEMPLATE
};

static const struct WindowTemplate sYesNoTemplate =
{
    .bg = 0,
    .tilemapLeft = 23,
    .tilemapTop = 9,
    .width = 5,
    .height = 4,
    .paletteNum = PAL_STD,
    .baseBlock = 0x26A,
};

static const struct ScrollArrowsTemplate sScrollArrows =
{
    .firstArrowType = SCROLL_ARROW_UP,
    .firstX = 80,
    .firstY = 17,
    .secondArrowType = SCROLL_ARROW_DOWN,
    .secondX = 80,
    .secondY = 156,
    .tileTag = TAG_SCROLL_ARROWS,
    .palTag = TAG_SCROLL_ARROWS,
};

static const u8 sTextOnPaper[] = {0, UI_KIT_TEXT, UI_KIT_SHADOW};
static const u8 sTextOnPanel[] = {0, UI_KIT_WHITE, UI_KIT_GREY};
static const u8 sTextMale[]    = {0, SUMMARY_TEXT_BLUE, UI_KIT_SHADOW};
static const u8 sTextFemale[]  = {0, SUMMARY_TEXT_RED, UI_KIT_SHADOW};
static const u8 sText_Contest[] = _("{SELECT_BUTTON} CONTEST");
static const u8 sText_Battle[]  = _("{SELECT_BUTTON} BATTLE");

struct RelearnerScreen
{
    u16 pageTilemaps[2][BG_SCREEN_SIZE / 2];    // battle, contest
    u16 popupTilemaps[2][BG_SCREEN_SIZE / 2];
    u16 backgroundTilemap[BG_SCREEN_SIZE / 2];
    struct SummaryScreenMovesGfx gfx;
    u16 monSpriteId;
    u8 shadowSpriteId;
    u8 ballSpriteId;
    u8 categorySpriteId;
    u8 typeSpriteIds[RELEARNER_ROWS];
    u8 cursorSpriteIds[2];
    u8 arrowTask;
    u16 arrowScroll;
    u16 chosenMove;
    bool8 messageShown;
    bool8 contest;
    u8 cursorRow;
    u8 page, pageCount;
};

static EWRAM_DATA struct RelearnerScreen *sScreen = NULL;

static void Print(u32 windowId, u32 fontId, s32 x, s32 y, const u8 *colors, const u8 *string)
{
    AddTextPrinterParameterized4(windowId, fontId, x, y, 0, 0, colors, TEXT_SKIP_DRAW, string);
}

// The shadow of the picture: its own tiles and matrix in one color, blended.
static void SpriteCB_Shadow(struct Sprite *sprite)
{
    struct Sprite *mon = &gSprites[sprite->data[0]];

    sprite->x = mon->x - 5;
    sprite->y = mon->y - 2;
    sprite->centerToCornerVecX = mon->centerToCornerVecX;
    sprite->centerToCornerVecY = mon->centerToCornerVecY;
    sprite->oam.tileNum = mon->oam.tileNum;
    sprite->oam.affineMode = mon->oam.affineMode;
    sprite->oam.matrixNum = mon->oam.matrixNum;
}

static void CreatePicture(struct BoxPokemon *boxMon)
{
    static const struct OamData sShadowOam =
    {
        .objMode = ST_OAM_OBJ_BLEND,
        .shape = SPRITE_SHAPE(64x64),
        .size = SPRITE_SIZE(64x64),
        .priority = 2,
    };
    struct SpriteTemplate shadow =
    {
        .tileTag = sScreen->gfx.selectorSheet->tag, // any sheet: the tiles are the picture's
        .paletteTag = SUMMARY_TAG_MON_SHADOW,
        .oam = &sShadowOam,
        .anims = gDummySpriteAnimTable,
        .callback = SpriteCB_Shadow,
    };
    u16 species = GetBoxMonData(boxMon, MON_DATA_SPECIES_OR_EGG);
    enum PokeBall ball = GetBoxMonData(boxMon, MON_DATA_POKEBALL);

    sScreen->shadowSpriteId = MAX_SPRITES;
    sScreen->monSpriteId = CreateMonPicSprite(species, GetBoxMonData(boxMon, MON_DATA_IS_SHINY),
                                              GetBoxMonData(boxMon, MON_DATA_PERSONALITY), TRUE,
                                              PICTURE_X, PICTURE_Y, PAL_MON_PIC, TAG_NONE);
    if (sScreen->monSpriteId < MAX_SPRITES)
    {
        gSprites[sScreen->monSpriteId].oam.priority = 2; // the box of a move covers its feet
        gSprites[sScreen->monSpriteId].subpriority = 5;
        sScreen->shadowSpriteId = CreateSprite(&shadow, PICTURE_X, PICTURE_Y, 6);
        if (sScreen->shadowSpriteId < MAX_SPRITES)
            gSprites[sScreen->shadowSpriteId].data[0] = sScreen->monSpriteId;
    }

    LoadBallGfx(ball);
    sScreen->ballSpriteId = CreateSprite(&gPokeBalls[ball].spriteTemplate, 231, 37, 0);
    if (sScreen->ballSpriteId < MAX_SPRITES)
    {
        gSprites[sScreen->ballSpriteId].callback = SpriteCallbackDummy;
        gSprites[sScreen->ballSpriteId].oam.priority = 1;
    }
}

static void PrintPortrait(struct BoxPokemon *boxMon)
{
    u32 species = GetBoxMonData(boxMon, MON_DATA_SPECIES);
    u32 gender = GetGenderFromSpeciesAndPersonality(species, GetBoxMonData(boxMon, MON_DATA_PERSONALITY));
    u8 name[POKEMON_NAME_BUFFER_SIZE];
    u8 level[8], *end;

    FillWindowPixelBuffer(WIN_PORTRAIT, PIXEL_FILL(0));
    GetBoxMonData(boxMon, MON_DATA_NICKNAME, name);
    StringGet_Nickname(name);
    Print(WIN_PORTRAIT, GetFontIdToFit(name, FONT_SMALL, 0, 60), 4, 0, sTextOnPaper, name);
    end = StringCopy(level, gText_LevelSymbol);
    ConvertIntToDecimalStringN(end, GetLevelFromBoxMonExp(boxMon), STR_CONV_MODE_LEFT_ALIGN, 3);
    Print(WIN_PORTRAIT, FONT_SMALL, 4, 12, sTextOnPaper, level);
    if (species != SPECIES_NIDORAN_M && species != SPECIES_NIDORAN_F)
    {
        if (gender == MON_MALE)
            Print(WIN_PORTRAIT, FONT_SMALL, 67, 0, sTextMale, gText_MaleSymbol);
        else if (gender == MON_FEMALE)
            Print(WIN_PORTRAIT, FONT_SMALL, 67, 0, sTextFemale, gText_FemaleSymbol);
    }
    PutWindowTilemap(WIN_PORTRAIT);
    CopyWindowToVram(WIN_PORTRAIT, COPYWIN_FULL);
}

static void CreateMoveSprites(void)
{
    u32 i;

    LoadCompressedSpriteSheet(sScreen->gfx.selectorSheet);
    for (i = 0; i < ARRAY_COUNT(sScreen->cursorSpriteIds); i++)
    {
        sScreen->cursorSpriteIds[i] = CreateSprite(sScreen->gfx.selector, 32 + i * 56, 32, 4);
        if (sScreen->cursorSpriteIds[i] < MAX_SPRITES)
            gSprites[sScreen->cursorSpriteIds[i]].hFlip = i;
    }

    // The type and category icons keep their fixed palettes, 13-15.
    LoadCompressedSpriteSheet(&gSpriteSheet_MoveTypes);
    LoadPalette(gMoveTypes_Pal, OBJ_PLTT_ID(13), 3 * PLTT_SIZE_4BPP);
    for (i = 0; i < RELEARNER_ROWS; i++)
    {
        sScreen->typeSpriteIds[i] = CreateSprite(&gSpriteTemplate_MoveTypes, 0, 0, 2);
        if (sScreen->typeSpriteIds[i] < MAX_SPRITES)
        {
            gSprites[sScreen->typeSpriteIds[i]].invisible = TRUE;
            gSprites[sScreen->typeSpriteIds[i]].oam.priority = 1; // below the message box
        }
    }

    LoadCompressedSpriteSheet(&gSpriteSheet_CategoryIcons);
    LoadSpritePalette(&gSpritePal_CategoryIcons);
    sScreen->categorySpriteId = CreateSprite(&gSpriteTemplate_CategoryIcons, 223, 96, 0);
    if (sScreen->categorySpriteId < MAX_SPRITES)
    {
        gSprites[sScreen->categorySpriteId].invisible = TRUE;
        gSprites[sScreen->categorySpriteId].oam.priority = 1;
    }
}

void RelearnerScreen_Init(struct BoxPokemon *boxMon)
{
    u32 i, y;

    sScreen = AllocZeroed(sizeof(*sScreen));
    SummaryScreen_GetMovesGfx(&sScreen->gfx);
    sScreen->arrowTask = TASK_NONE;
    sScreen->chosenMove = LIST_CANCEL;

    ResetVramOamAndBgCntRegs();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    ResetAllBgsCoordinates();

    DecompressDataWithHeaderVram(sScreen->gfx.tiles, (void *)BG_CHAR_ADDR(2));
    DecompressDataWithHeaderWram(sScreen->gfx.background, sScreen->backgroundTilemap);
    for (i = 0; i < 2; i++)
    {
        DecompressDataWithHeaderWram(sScreen->gfx.page[i], sScreen->pageTilemaps[i]);
        DecompressDataWithHeaderWram(sScreen->gfx.popup[i], sScreen->popupTilemaps[i]);
        // The fifth plate, 16 tiles wide, under the four of the page.
        for (y = 0; y < SUMMARY_FIFTH_MOVE_ENTRIES / SUMMARY_FIFTH_MOVE_TILE_WIDTH; y++)
            CpuCopy16(&sScreen->gfx.fifthMove[y * SUMMARY_FIFTH_MOVE_TILE_WIDTH],
                      &sScreen->pageTilemaps[i][(SUMMARY_FIFTH_MOVE_TILE_TOP + y) * 32], SUMMARY_FIFTH_MOVE_TILE_WIDTH * 2);
    }
    SetBgTilemapBuffer(1, sScreen->popupTilemaps[0]);
    SetBgTilemapBuffer(2, sScreen->pageTilemaps[0]);
    SetBgTilemapBuffer(3, sScreen->backgroundTilemap);

    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    SummaryScreen_LoadPalettes();
    // Messages and Yes/No are the slanted ones with any FRAME TYPE, as in the
    // Bag (Menu_HasSlantLook).
    LoadSlantWindowBorderGfx(WIN_MESSAGE, 1, BG_PLTT_ID(PAL_FRAME));
    LoadSlantMessageBoxGfx(WIN_MESSAGE, 10, BG_PLTT_ID(PAL_MESSAGE));
    LoadPalette(gStandardMenuPalette, BG_PLTT_ID(PAL_STD), PLTT_SIZE_4BPP);
    ApplyUiThemeTextPalette(BG_PLTT_ID(PAL_STD));

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    // Only the shadow of the picture is blended.
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_EFFECT_NONE | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(7, 9));
    for (i = 0; i < 4; i++)
    {
        ShowBg(i);
        ScheduleBgCopyTilemapToVram(i);
    }

    CreateMoveSprites();
    CreatePicture(boxMon);
    PrintPortrait(boxMon);
}

static void RemoveArrows(void)
{
    if (sScreen->arrowTask != TASK_NONE)
        RemoveScrollIndicatorArrowPair(sScreen->arrowTask);
    sScreen->arrowTask = TASK_NONE;
}

void RelearnerScreen_Free(void)
{
    if (sScreen == NULL)
        return;
    RemoveArrows();
    // Resetting the sprites does not free the picture's buffer.
    if (sScreen->monSpriteId < MAX_SPRITES)
        FreeAndDestroyMonPicSprite(sScreen->monSpriteId);
    FreeAllWindowBuffers();
    FREE_AND_SET_NULL(sScreen);
}

static void DrawHeader(const struct RelearnerScreenView *view)
{
    u32 i, k;
    const u8 *hint = view->contest ? sText_Battle : sText_Contest;

    FillWindowPixelBuffer(WIN_TITLE, PIXEL_FILL(0));
    Print(WIN_TITLE, FONT_SMALL, 6, 1, sTextOnPanel, view->title);
    FillWindowPixelBuffer(WIN_HINT, PIXEL_FILL(0));
    Print(WIN_HINT, FONT_SMALL, GetStringRightAlignXOffset(FONT_SMALL, hint, 74), 1, sTextOnPanel, hint);
    PutWindowTilemap(WIN_TITLE);
    PutWindowTilemap(WIN_HINT);
    CopyWindowToVram(WIN_TITLE, COPYWIN_FULL);
    CopyWindowToVram(WIN_HINT, COPYWIN_FULL);

    // One dot per category with moves, where the summary has its pages.
    for (k = 0; k < 2; k++)
    {
        for (i = 0; i < 4; i++)
        {
            u16 tile = SUMMARY_TILE_HEADER;

            if (view->pageCount > 1 && i < view->pageCount)
                tile = i == view->page ? SUMMARY_TILE_DOT_ON : SUMMARY_TILE_DOT_OFF;
            sScreen->pageTilemaps[k][13 + i * 2] = tile;
            sScreen->pageTilemaps[k][32 + 13 + i * 2] = tile | SUMMARY_TILE_VFLIP;
        }
    }
}

static void DrawList(const struct RelearnerScreenView *view)
{
    u32 row;
    static const u8 sText_Slash[] = _("/");
    u8 pp[8], *end;

    FillWindowPixelBuffer(WIN_LIST, PIXEL_FILL(0));
    for (row = 0; row < RELEARNER_ROWS; row++)
    {
        u32 index = view->list.scroll + row;
        u32 spriteId = sScreen->typeSpriteIds[row];
        u16 move = index < view->list.count ? view->moves[index] : MOVE_NONE;
        bool32 isMove = index < view->list.count && move != (u16)LIST_CANCEL;

        if (spriteId < MAX_SPRITES)
            gSprites[spriteId].invisible = TRUE;
        if (!isMove)
        {
            const u8 *text = move == (u16)LIST_CANCEL && index < view->list.count ? gText_Cancel : gText_OneDash;

            Print(WIN_LIST, FONT_SMALL, 8, ROW_Y(row) + (text == gText_Cancel ? 7 : 2), sTextOnPanel, text);
            continue;
        }

        Print(WIN_LIST, GetFontIdToFit(GetMoveName(move), FONT_SMALL, 0, 92), 8, ROW_Y(row) + 2, sTextOnPanel, GetMoveName(move));
        end = ConvertIntToDecimalStringN(pp, GetMovePP(move), STR_CONV_MODE_LEFT_ALIGN, 2);
        end = StringCopy(end, sText_Slash);
        ConvertIntToDecimalStringN(end, GetMovePP(move), STR_CONV_MODE_LEFT_ALIGN, 2);
        Print(WIN_LIST, FONT_SMALL, GetStringRightAlignXOffset(FONT_SMALL, pp, 102), ROW_Y(row) + 13, sTextOnPanel, pp);

        if (spriteId < MAX_SPRITES)
        {
            struct Sprite *sprite = &gSprites[spriteId];
            enum Type type = GetMoveType(move);
            u32 anim = view->contest ? NUMBER_OF_MON_TYPES + GetMoveContestCategory(move) : type;

            StartSpriteAnim(sprite, anim);
            sprite->oam.paletteNum = view->contest ? gContestCategoryInfo[GetMoveContestCategory(move)].palette : gTypesInfo[type].palette;
            sprite->x = 36 + 16;
            sprite->y = 30 + ROW_Y(row) + 8;
            sprite->invisible = FALSE;
        }
    }
    PutWindowTilemap(WIN_LIST);
    CopyWindowToVram(WIN_LIST, COPYWIN_FULL);
    for (row = 0; row < ARRAY_COUNT(sScreen->cursorSpriteIds); row++)
    {
        if (sScreen->cursorSpriteIds[row] < MAX_SPRITES)
            gSprites[sScreen->cursorSpriteIds[row]].y2 = ROW_Y(view->list.row);
    }
}

static void DrawDetails(const struct RelearnerScreenView *view, u16 move)
{
    FillWindowPixelBuffer(WIN_DETAILS, PIXEL_FILL(0));
    if (sScreen->categorySpriteId < MAX_SPRITES)
        gSprites[sScreen->categorySpriteId].invisible = TRUE;
    if (move != (u16)LIST_CANCEL)
    {
        const u8 *description;
        u8 number[8];

        if (!view->contest)
        {
            u32 power = GetMovePower(move), accuracy = GetMoveAccuracy(move);

            ConvertIntToDecimalStringN(number, power, STR_CONV_MODE_LEFT_ALIGN, 3);
            Print(WIN_DETAILS, FONT_SMALL, 70, 3, sTextOnPaper, power < 2 ? gText_ThreeDashes : number);
            ConvertIntToDecimalStringN(number, accuracy, STR_CONV_MODE_LEFT_ALIGN, 3);
            Print(WIN_DETAILS, FONT_SMALL, 70, 15, sTextOnPaper, accuracy == 0 ? gText_ThreeDashes : number);
            description = GetMoveDescription(move);
            if (B_SHOW_CATEGORY_ICON == TRUE && sScreen->categorySpriteId < MAX_SPRITES)
            {
                StartSpriteAnim(&gSprites[sScreen->categorySpriteId], GetBattleMoveCategory(move));
                gSprites[sScreen->categorySpriteId].invisible = FALSE;
            }
        }
        else
        {
            description = gContestEffects[GetMoveContestEffect(move)].description;
        }
        StringCopy(gStringVar4, description);
        SummaryScreen_BreakText(gStringVar4, SUMMARY_MOVE_TEXT_WIDTH);
        Print(WIN_DETAILS, FONT_SMALL, 4, 30, sTextOnPaper, gStringVar4);
    }
    SummaryScreen_DrawContestHearts(sScreen->popupTilemaps[1], move == (u16)LIST_CANCEL ? MOVE_NONE : move);
    PutWindowTilemap(WIN_DETAILS);
    CopyWindowToVram(WIN_DETAILS, COPYWIN_FULL);
}

void RelearnerScreen_Draw(const struct RelearnerScreenView *view)
{
    u16 move = view->moves[UiKitList_GetSelected(&view->list)];
    bool32 contest = view->contest != 0;

    sScreen->chosenMove = move;
    sScreen->contest = contest;
    sScreen->cursorRow = view->list.row;
    sScreen->page = view->page;
    sScreen->pageCount = view->pageCount;

    DrawHeader(view);
    DrawList(view);
    DrawDetails(view, move);
    SetBgTilemapBuffer(1, sScreen->popupTilemaps[contest]);
    SetBgTilemapBuffer(2, sScreen->pageTilemaps[contest]);
    ScheduleBgCopyTilemapToVram(1);
    ScheduleBgCopyTilemapToVram(2);
    ScheduleBgCopyTilemapToVram(0);

    // The arrows' thresholds change with the list: made again each time.
    RemoveArrows();
    if (view->list.count > view->list.shown)
    {
        struct ScrollArrowsTemplate arrows = sScrollArrows;

        arrows.fullyDownThreshold = view->list.count - view->list.shown;
        sScreen->arrowScroll = view->list.scroll;
        sScreen->arrowTask = AddScrollIndicatorArrowPair(&arrows, &sScreen->arrowScroll);
    }
}

// While a message is up it covers the bottom, and the cursor and the icons go.
void RelearnerScreen_PrintMessage(const u8 *text)
{
    u32 speed = GetPlayerTextSpeedDelay();

    RemoveArrows();
    // A Yes/No closed before this message took its cells of the tilemap away.
    PutWindowTilemap(WIN_LIST);
    PutWindowTilemap(WIN_DETAILS);
    FillWindowPixelBuffer(WIN_MESSAGE, PIXEL_FILL(1));
    DrawDialogFrameWithCustomTileAndPalette(WIN_MESSAGE, FALSE, 10, PAL_MESSAGE);
    PutWindowTilemap(WIN_MESSAGE);
    gTextFlags.canABSpeedUpPrint = TRUE;
    AddTextPrinterParameterized2(WIN_MESSAGE, FONT_NORMAL, text, speed, NULL, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_WHITE, TEXT_COLOR_LIGHT_GRAY);
    CopyWindowToVram(WIN_MESSAGE, COPYWIN_FULL);
    ScheduleBgCopyTilemapToVram(0);
    sScreen->messageShown = TRUE;
}

bool32 RelearnerScreen_RunTextPrinters(void)
{
    RunTextPrinters();
    return IsTextPrinterActiveOnWindow(WIN_MESSAGE);
}

void RelearnerScreen_CreateYesNoMenu(void)
{
    CreateYesNoMenu(&sYesNoTemplate, 1, PAL_FRAME, 0);
}

// Clears the message box: the caller draws the screen again.
void RelearnerScreen_HideMessage(void)
{
    if (!sScreen->messageShown)
        return;
    ClearDialogWindowAndFrame(WIN_MESSAGE, FALSE);
    FillBgTilemapBufferRect(0, 0, 0, 14, 30, 6, 0);
    ScheduleBgCopyTilemapToVram(0);
    sScreen->messageShown = FALSE;
}

#if TESTING
bool32 RelearnerScreen_TestGetState(struct RelearnerScreenTestState *state)
{
    if (sScreen == NULL)
        return FALSE;
    state->chosenMove = sScreen->chosenMove;
    state->messageShown = sScreen->messageShown;
    state->contest = sScreen->contest;
    state->page = sScreen->page;
    state->pageCount = sScreen->pageCount;
    state->cursorRow = sScreen->cursorRow;
    return TRUE;
}
#endif
