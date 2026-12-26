#include "global.h"
#include "malloc.h"
#include "battle.h"
#include "pokemon.h"
#include "battle_controllers.h"
#include "battle_healthbox.h"
#include "battle_interface.h"
#include "battle_z_move.h"
#include "graphics.h"
#include "sprite.h"
#include "window.h"
#include "string_util.h"
#include "text.h"
#include "sound.h"
#include "decompress.h"
#include "task.h"
#include "util.h"
#include "gpu_regs.h"
#include "battle_message.h"
#include "pokedex.h"
#include "palette.h"
#include "international_string_util.h"
#include "safari_zone.h"
#include "battle_anim.h"
#include "data.h"
#include "pokemon_summary_screen.h"
#include "strings.h"
#include "battle_debug.h"
#include "item.h"
#include "item_icon.h"
#include "load_save.h"
#include "nuzlocke.h"
#include "item_use.h"
#include "test_runner.h"
#include "constants/battle_anim.h"
#include "option_menu.h"
#include "ui_theme.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/items.h"
#include "caps.h"
#include "battle_gfx_sfx_util.h"

static void Task_HidePartyStatusSummary_BattleStart_1(u8);
static void Task_HidePartyStatusSummary_BattleStart_2(u8);
static void Task_HidePartyStatusSummary_DuringBattle(u8);

static void SpriteCB_HealthBoxOther(struct Sprite *);
static void SpriteCB_StatusSummaryBar_Enter(struct Sprite *);
static void SpriteCB_StatusSummaryBar_Exit(struct Sprite *);
static void SpriteCB_StatusSummaryBalls_Enter(struct Sprite *);
static void SpriteCB_StatusSummaryBalls_Exit(struct Sprite *);
static void SpriteCB_StatusSummaryBalls_OnSwitchout(struct Sprite *);

static s32 CalcNewBarValue(s32, s32, s32, s32 *, u8, u16);
static u8 GetScaledExpFraction(s32, s32, s32, u8);
static void MoveBattleBarGraphically(enum BattlerId, u8);

static void SpriteCb_AbilityPopUp(struct Sprite *);
static void Task_FreeAbilityPopUpGfx(u8);

static void SpriteCB_LastUsedBall(struct Sprite *);
static void SpriteCB_LastUsedBallWin(struct Sprite *);
static void SpriteCB_MoveInfoWin(struct Sprite *sprite);

static void FreeAbilityPopUpPal();

static const struct OamData sOamData_64x32 =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x32),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sHealthboxPlayerSpriteTemplates[2] =
{
    {
        .tileTag = TAG_HEALTHBOX_PLAYER1_TILE,
        .paletteTag = TAG_HEALTHBOX_PAL,
        .oam = &sOamData_64x32,
    },
    {
        .tileTag = TAG_HEALTHBOX_PLAYER2_TILE,
        .paletteTag = TAG_HEALTHBOX_PAL,
        .oam = &sOamData_64x32,
    }
};

static const struct SpriteTemplate sHealthboxOpponentSpriteTemplates[2] =
{
    {
        .tileTag = TAG_HEALTHBOX_OPPONENT1_TILE,
        .paletteTag = TAG_HEALTHBOX_PAL,
        .oam = &sOamData_64x32,
    },
    {
        .tileTag = TAG_HEALTHBOX_OPPONENT2_TILE,
        .paletteTag = TAG_HEALTHBOX_PAL,
        .oam = &sOamData_64x32,
    }
};

static const struct SpriteTemplate sHealthboxSafariSpriteTemplate =
{
    .tileTag = TAG_HEALTHBOX_SAFARI_TILE,
    .paletteTag = TAG_HEALTHBOX_PAL,
    .oam = &sOamData_64x32,
};

/*                      v-- Origin
[0     ][1     ][2     ][3     ]   128x8
*/
static const struct Subsprite sStatusSummaryBar_Subsprites_Enter[] =
{
    {
        .x = 32 * -3,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x = 32 * -2,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 4,
        .priority = 1
    },
    {
        .x = 32 * -1,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 8,
        .priority = 1
    },
    {
        .x = 0,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 12,
        .priority = 1
    }
};

/*                      v-- Origin
[0     ][1     ][2     ][3     ][4     ][5     ]   192x8
                 ^-- uses same tiles --^
*/
static const struct Subsprite sStatusSummaryBar_Subsprites_Exit[] =
{
    {
        .x = 32 * -3,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x = 32 * -2,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 4,
        .priority = 1
    },
    {
        .x = 32 * -1,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 8,
        .priority = 1
    },
    {
        .x = 32 * 0,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 8,
        .priority = 1
    },
    {
        .x = 32 * 1,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 8,
        .priority = 1
    },
    {
        .x = 32 * 2,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 12,
        .priority = 1
    }
};

static const struct SubspriteTable sStatusSummaryBar_SubspriteTable_Enter[] =
{
    {ARRAY_COUNT(sStatusSummaryBar_Subsprites_Enter), sStatusSummaryBar_Subsprites_Enter}
};

static const struct SubspriteTable sStatusSummaryBar_SubspriteTable_Exit[] =
{
    {ARRAY_COUNT(sStatusSummaryBar_Subsprites_Exit), sStatusSummaryBar_Subsprites_Exit}
};

static const struct CompressedSpriteSheet sStatusSummaryBarSpriteSheet =
{
    .data = gBattleInterface_BallStatusBarGfx,
    .size = 0x200,
    .tag = TAG_STATUS_SUMMARY_BAR_TILE
};

static const struct SpritePalette sStatusSummaryBallsSpritePal =
{
    .data = gBattleInterface_BallDisplayPal,
    .tag = TAG_STATUS_SUMMARY_BALLS_PAL
};

static const struct SpriteSheet sStatusSummaryBallsSpriteSheet =
{
    .data = gBattleInterface_BallDisplayGfx,
    .size = 0x80,
    .tag = TAG_STATUS_SUMMARY_BALLS_TILE
};

// The bar the party balls slide in on is part of the HP boxes' look.
static void LoadStatusSummaryBarSpritePal(void)
{
    u16 palette[HEALTHBOX_COLOR_COUNT];
    struct SpritePalette spritePal = {palette, TAG_STATUS_SUMMARY_BAR_PAL};

    Healthbox_GetPalette(palette, FALSE);
    LoadSpritePalette(&spritePal);
}

static const struct OamData sOamData_StatusSummaryBalls =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sStatusSummaryBarSpriteTemplates[2] =
{
    { // Player
        .tileTag = TAG_STATUS_SUMMARY_BAR_TILE,
        .paletteTag = TAG_STATUS_SUMMARY_BAR_PAL,
        .oam = &sOamData_64x32,
        .callback = SpriteCB_StatusSummaryBar_Enter
    },
    { // Opponent
        .tileTag = TAG_STATUS_SUMMARY_BAR_TILE,
        .paletteTag = TAG_STATUS_SUMMARY_BAR_PAL,
        .oam = &sOamData_64x32,
        .callback = SpriteCB_StatusSummaryBar_Enter
    }
};

static const struct SpriteTemplate sStatusSummaryBallsSpriteTemplates[2] =
{
    {
        .tileTag = TAG_STATUS_SUMMARY_BALLS_TILE,
        .paletteTag = TAG_STATUS_SUMMARY_BALLS_PAL,
        .oam = &sOamData_StatusSummaryBalls,
        .callback = SpriteCB_StatusSummaryBalls_Enter
    },
    {
        .tileTag = TAG_STATUS_SUMMARY_BALLS_TILE,
        .paletteTag = TAG_STATUS_SUMMARY_BALLS_PAL,
        .oam = &sOamData_StatusSummaryBalls,
        .callback = SpriteCB_StatusSummaryBalls_Enter
    }
};

// Because the healthbox is too large to fit into one sprite, it is divided into two sprites.
// healthboxLeft  or healthboxMain  is the left part that is used as the 'main' sprite.
// healthboxRight or healthboxOther is the right part of the healthbox.
// Name, bars and all the rest are painted on their tiles (battle_healthbox.c).

// data fields for healthboxMain
// oam.affineParam holds healthboxRight spriteId
#define hMain_BarLeft               data[5] // where the HP bar begins
#define hMain_Battler               data[6]

// data fields for healthboxRight
#define hOther_ShownHp              data[2] // what the HP bar is showing, for when
#define hOther_ShownMaxHp           data[3] // the space it has changes
#define hOther_HealthBoxSpriteId    data[5]

// This function is here to cover a specific case - one player's mon in a 2 vs 1 double battle. In this scenario - display singles layout.
// The same goes for a 2 vs 1 where opponent has only one pokemon.
enum BattleCoordTypes GetBattlerCoordsIndex(enum BattlerId battler)
{
    if (GetBattlerPosition(battler) == B_POSITION_PLAYER_LEFT && gPlayerPartyCount == 1 && !(gBattleTypeFlags & BATTLE_TYPE_MULTI))
        return BATTLE_COORDS_SINGLES;
    else if (GetBattlerPosition(battler) == B_POSITION_OPPONENT_LEFT && gEnemyPartyCount == 1 && !(gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS))
        return BATTLE_COORDS_SINGLES;
    else if (IsDoubleBattle())
        return BATTLE_COORDS_DOUBLES;
    else
        return BATTLE_COORDS_SINGLES;
}

enum HealthboxKind GetHealthboxKind(enum BattlerId battler)
{
    enum BattlerPosition position = GetBattlerPosition(battler);

    if ((gBattleTypeFlags & BATTLE_TYPE_SAFARI) && IsOnPlayerSide(battler))
        return HEALTHBOX_KIND_SAFARI;
    if (GetBattlerCoordsIndex(battler) == BATTLE_COORDS_SINGLES)
        return IsOnPlayerSide(battler) ? HEALTHBOX_KIND_PLAYER : HEALTHBOX_KIND_OPPONENT;

    switch (position)
    {
    case B_POSITION_PLAYER_LEFT:
        return HEALTHBOX_KIND_PLAYER_LEFT;
    case B_POSITION_PLAYER_RIGHT:
        return HEALTHBOX_KIND_PLAYER_RIGHT;
    case B_POSITION_OPPONENT_LEFT:
        return HEALTHBOX_KIND_OPPONENT_LEFT;
    default:
        return HEALTHBOX_KIND_OPPONENT_RIGHT;
    }
}

static u32 CreateHealthboxSprites(const struct SpriteTemplate *template, enum HealthboxKind kind)
{
    u32 tiles = gHealthboxLayouts[kind].tiles;
    u32 leftSpriteId = CreateSprite(template, DISPLAY_WIDTH, DISPLAY_HEIGHT, 1);
    u32 rightSpriteId = CreateSpriteAtEnd(template, DISPLAY_WIDTH, DISPLAY_HEIGHT, 1);
    struct Sprite *left = &gSprites[leftSpriteId];
    struct Sprite *right = &gSprites[rightSpriteId];

    if (tiles == 64)
    {
        left->oam.shape = ST_OAM_SQUARE;
        right->oam.shape = ST_OAM_SQUARE;
        CalcCenterToCornerVec(left, left->oam.shape, left->oam.size, left->oam.affineMode);
        CalcCenterToCornerVec(right, right->oam.shape, right->oam.size, right->oam.affineMode);
    }
    right->oam.tileNum += tiles;
    left->oam.affineParam = rightSpriteId;
    left->invisible = TRUE;
    right->invisible = TRUE;
    right->hOther_HealthBoxSpriteId = leftSpriteId;
    right->callback = SpriteCB_HealthBoxOther;
    Healthbox_DrawPage(leftSpriteId, kind);
    return leftSpriteId;
}

u8 CreateBattlerHealthboxSprites(enum BattlerId battler)
{
    const struct SpriteTemplate *templates = IsOnPlayerSide(battler) ? sHealthboxPlayerSpriteTemplates : sHealthboxOpponentSpriteTemplates;
    u32 spriteId = CreateHealthboxSprites(&templates[GetBattlerPosition(battler) / 2], GetHealthboxKind(battler));

    gSprites[spriteId].hMain_Battler = battler;

    CreateIndicatorSprite(battler);

    gBattleStruct->ballSpriteIds[0] = MAX_SPRITES;
    gBattleStruct->ballSpriteIds[1] = MAX_SPRITES;
    gBattleStruct->moveInfoSpriteId = MAX_SPRITES;

    return spriteId;
}

u8 CreateSafariPlayerHealthboxSprites(void)
{
    return CreateHealthboxSprites(&sHealthboxSafariSpriteTemplate, HEALTHBOX_KIND_SAFARI);
}

static void SpriteCB_HealthBoxOther(struct Sprite *sprite)
{
    u8 healthboxMainSpriteId = sprite->hOther_HealthBoxSpriteId;

    sprite->x = gSprites[healthboxMainSpriteId].x + 64;
    sprite->y = gSprites[healthboxMainSpriteId].y;

    sprite->x2 = gSprites[healthboxMainSpriteId].x2;
    sprite->y2 = gSprites[healthboxMainSpriteId].y2;
}

void SetBattleBarStruct(enum BattlerId battler, u8 healthboxSpriteId, s32 maxVal, s32 oldVal, s32 receivedValue)
{
    gBattleSpritesDataPtr->battleBars[battler].healthboxSpriteId = healthboxSpriteId;
    gBattleSpritesDataPtr->battleBars[battler].maxValue = maxVal;
    gBattleSpritesDataPtr->battleBars[battler].oldValue = oldVal;
    gBattleSpritesDataPtr->battleBars[battler].receivedValue = receivedValue;
    gBattleSpritesDataPtr->battleBars[battler].currValue = -32768;
}

void SetHealthboxSpriteInvisible(u8 healthboxSpriteId)
{
    gSprites[healthboxSpriteId].invisible = TRUE;
    gSprites[gSprites[healthboxSpriteId].oam.affineParam].invisible = TRUE;
    UpdateIndicatorVisibilityAndType(healthboxSpriteId, TRUE);
}

void SetHealthboxSpriteVisible(u8 healthboxSpriteId)
{
    gSprites[healthboxSpriteId].invisible = FALSE;
    gSprites[gSprites[healthboxSpriteId].oam.affineParam].invisible = FALSE;
    UpdateIndicatorVisibilityAndType(healthboxSpriteId, FALSE);
}

static void UpdateSpritePos(u8 spriteId, s16 x, s16 y)
{
    gSprites[spriteId].x = x;
    gSprites[spriteId].y = y;
}

void DummyBattleInterfaceFunc(u8 healthboxSpriteId, bool8 isDoubleBattleBattlerOnly)
{

}

static void TryToggleHealboxVisibility(u32 priority, u32 healthboxLeftSpriteId, u32 healthboxRightSpriteId)
{
    bool32 invisible = FALSE;

    if (priority == 0)  // start of anim -> make invisible
        invisible = TRUE;
    else if (priority == 1) // end of anim -> make visible
        invisible = FALSE;

    gSprites[healthboxLeftSpriteId].invisible = invisible;
    gSprites[healthboxRightSpriteId].invisible = invisible;

    UpdateIndicatorVisibilityAndType(healthboxLeftSpriteId, invisible);
}

void UpdateOamPriorityInAllHealthboxes(u8 priority, bool32 hideHPBoxes)
{
    for (enum BattlerId i = 0; i < gBattlersCount; i++)
    {
        u8 healthboxLeftSpriteId = gHealthboxSpriteIds[i];
        u8 healthboxRightSpriteId = gSprites[gHealthboxSpriteIds[i]].oam.affineParam;

        gSprites[healthboxLeftSpriteId].oam.priority = priority;
        gSprites[healthboxRightSpriteId].oam.priority = priority;

        UpdateIndicatorOamPriority(healthboxLeftSpriteId, priority);

        if (B_HIDE_HEALTHBOX_IN_ANIMS == TRUE && hideHPBoxes && IsBattlerAlive(i))
            TryToggleHealboxVisibility(priority, healthboxLeftSpriteId, healthboxRightSpriteId);
    }
}

void GetBattlerHealthboxCoords(enum BattlerId battler, s16 *x, s16 *y)
{
    enum HealthboxKind kind = GetHealthboxKind(battler);

    *x = gHealthboxLayouts[kind].x;
    *y = gHealthboxLayouts[kind].y;
}

void InitBattlerHealthboxCoords(enum BattlerId battler)
{
    s16 x, y;

    GetBattlerHealthboxCoords(battler, &x, &y);
    UpdateSpritePos(gHealthboxSpriteIds[battler], x, y);
}

static void UpdateLvlInHealthbox(u8 healthboxSpriteId, u8 lvl)
{
    enum BattlerId battler = gSprites[healthboxSpriteId].hMain_Battler;
    // The indicator of an active gimmick takes the place of "Lv".
    bool32 hasIndicator = GetIndicatorPalTag(battler) != TAG_NONE;
    u32 left = Healthbox_DrawLevel(healthboxSpriteId, GetHealthboxKind(battler), lvl, hasIndicator);

    if (hasIndicator)
        UpdateIndicatorLevelData(healthboxSpriteId, left);
    UpdateIndicatorVisibilityAndType(healthboxSpriteId, !hasIndicator);
}

// The player's numbers: under the bar in singles, in its place in doubles once
// START has swapped them.
static bool32 ShowsHpNumbers(enum BattlerId battler)
{
    if (!IsOnPlayerSide(battler) || (gBattleTypeFlags & BATTLE_TYPE_SAFARI))
        return FALSE;
    return GetBattlerCoordsIndex(battler) == BATTLE_COORDS_SINGLES || gBattleSpritesDataPtr->battlerData[battler].hpNumbersNoBars;
}

static void DrawHealthboxHpBar(u32 healthboxSpriteId, s32 value, s32 maxValue, s32 hp, s32 maxHp)
{
    enum BattlerId battler = gSprites[healthboxSpriteId].hMain_Battler;
    enum HealthboxKind kind = GetHealthboxKind(battler);
    u32 left = gSprites[healthboxSpriteId].hMain_BarLeft;
    u32 width = gHealthboxLayouts[kind].levelRight - left - 2;
    u32 color;

    switch (GetHPBarLevel(hp, maxHp))
    {
    case HP_BAR_FULL:
    case HP_BAR_GREEN:
        color = HEALTHBOX_GREEN;
        break;
    case HP_BAR_YELLOW:
        color = HEALTHBOX_YELLOW;
        break;
    default:
        color = HEALTHBOX_RED;
        break;
    }
    Healthbox_DrawHpBar(healthboxSpriteId, kind, left, Healthbox_GetBarPixels(value, maxValue, width), color);
}

static void SetShownHp(u32 healthboxSpriteId, s32 hp, s32 maxHp)
{
    struct Sprite *right = &gSprites[gSprites[healthboxSpriteId].oam.affineParam];

    right->hOther_ShownHp = hp;
    right->hOther_ShownMaxHp = maxHp;
}

void UpdateHpTextInHealthbox(u32 healthboxSpriteId, u32 maxOrCurrent, s16 currHp, s16 maxHp)
{
    enum BattlerId battler = gSprites[healthboxSpriteId].hMain_Battler;
    enum HealthboxKind kind = GetHealthboxKind(battler);

    if (!ShowsHpNumbers(battler))
        return;
    SetShownHp(healthboxSpriteId, currHp, maxHp);
    Healthbox_DrawHpNumbers(healthboxSpriteId, kind, kind == HEALTHBOX_KIND_PLAYER ? gHealthboxLayouts[kind].nameX : gSprites[healthboxSpriteId].hMain_BarLeft, currHp, maxHp);
}

// START in doubles.
void SwapHpBarsWithHpText(void)
{
    for (enum BattlerId i = 0; i < gBattlersCount; i++)
    {
        if (gSprites[gHealthboxSpriteIds[i]].callback == SpriteCallbackDummy
         && IsOnPlayerSide(i)
         && GetBattlerCoordsIndex(i) != BATTLE_COORDS_SINGLES
         && !(gBattleTypeFlags & BATTLE_TYPE_SAFARI))
        {
            gBattleSpritesDataPtr->battlerData[i].hpNumbersNoBars ^= 1;
            UpdateHealthboxMarks(gHealthboxSpriteIds[i]);
        }
    }
}

#undef tBattler
#undef tType
#undef tPosX
#undef tLevelXDelta

#define tBattler                data[0]
#define tSummaryBarSpriteId     data[1]
#define tBallIconSpriteId(n)    data[3 + n]
#define tIsBattleStart          data[10]
#define tBlend                  data[15]

u8 CreatePartyStatusSummarySprites(enum BattlerId battler, struct HpAndStatus *partyInfo, bool8 skipPlayer, bool8 isBattleStart)
{
    bool8 isOpponent;
    s16 bar_X, bar_Y, bar_pos2_X, bar_data0;
    s32 i, j, var;
    u8 summaryBarSpriteId;
    u8 ballIconSpritesIds[PARTY_SIZE];
    u8 taskId;

    if (!skipPlayer || GetBattlerPosition(battler) != B_POSITION_OPPONENT_RIGHT)
    {
        if (IsOnPlayerSide(battler))
        {
            isOpponent = FALSE;
            bar_X = 136, bar_Y = 96;
            bar_pos2_X = 100;
            bar_data0 = -5;
        }
        else
        {
            isOpponent = TRUE;

            if (!skipPlayer || GetBattlerCoordsIndex(battler) == BATTLE_COORDS_SINGLES)
                bar_X = 104, bar_Y = 40;
            else
                bar_X = 104, bar_Y = 16;

            bar_pos2_X = -100;
            bar_data0 = 5;
        }
    }
    else
    {
        isOpponent = TRUE;
        bar_X = 104, bar_Y = 40;
        bar_pos2_X = -100;
        bar_data0 = 5;
    }

    {
        LoadCompressedSpriteSheetUsingHeap(&sStatusSummaryBarSpriteSheet);
        LoadSpriteSheet(&sStatusSummaryBallsSpriteSheet);
        LoadStatusSummaryBarSpritePal();
        LoadSpritePalette(&sStatusSummaryBallsSpritePal);
    }

    summaryBarSpriteId = CreateSprite(&sStatusSummaryBarSpriteTemplates[isOpponent], bar_X, bar_Y, 10);
    SetSubspriteTables(&gSprites[summaryBarSpriteId], sStatusSummaryBar_SubspriteTable_Enter);
    gSprites[summaryBarSpriteId].x2 = bar_pos2_X;
    gSprites[summaryBarSpriteId].data[0] = bar_data0;

    if (isOpponent)
    {
        gSprites[summaryBarSpriteId].x -= 96;
        gSprites[summaryBarSpriteId].oam.matrixNum = ST_OAM_HFLIP;
    }
    else
    {
        gSprites[summaryBarSpriteId].x += 96;
    }

    for (i = 0; i < PARTY_SIZE; i++)
    {
        ballIconSpritesIds[i] = CreateSpriteAtEnd(&sStatusSummaryBallsSpriteTemplates[isOpponent], bar_X, bar_Y - 4, 9);

        if (!isBattleStart)
            gSprites[ballIconSpritesIds[i]].callback = SpriteCB_StatusSummaryBalls_OnSwitchout;

        if (!isOpponent)
        {
            gSprites[ballIconSpritesIds[i]].x2 = 0;
            gSprites[ballIconSpritesIds[i]].y2 = 0;
        }

        gSprites[ballIconSpritesIds[i]].data[0] = summaryBarSpriteId;

        if (!isOpponent)
        {
            gSprites[ballIconSpritesIds[i]].x += 10 * i + 24;
            gSprites[ballIconSpritesIds[i]].data[1] = i * 7 + 10;
            gSprites[ballIconSpritesIds[i]].x2 = 120;
        }
        else
        {
            gSprites[ballIconSpritesIds[i]].x -= 10 * (5 - i) + 24;
            gSprites[ballIconSpritesIds[i]].data[1] = (6 - i) * 7 + 10;
            gSprites[ballIconSpritesIds[i]].x2 = -120;
        }

        gSprites[ballIconSpritesIds[i]].data[2] = isOpponent;
    }

    if (IsOnPlayerSide(battler))
    {
        if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
        {
            for (i = 0; i < PARTY_SIZE; i++)
            {
                if (partyInfo[i].hp == HP_EMPTY_SLOT)
                {
                    // empty slot or an egg
                    gSprites[ballIconSpritesIds[i]].oam.tileNum += 1;
                    gSprites[ballIconSpritesIds[i]].data[7] = 1;
                }
                else if (partyInfo[i].hp == 0)
                {
                    // fainted mon
                    gSprites[ballIconSpritesIds[i]].oam.tileNum += 3;
                }
                else if (partyInfo[i].status != 0)
                {
                    // mon with major status
                    gSprites[ballIconSpritesIds[i]].oam.tileNum += 2;
                }
            }
        }
        else
        {
            for (i = 0, var = PARTY_SIZE - 1, j = 0; j < PARTY_SIZE; j++)
            {
                if (partyInfo[j].hp == HP_EMPTY_SLOT)
                {
                     // empty slot or an egg
                    gSprites[ballIconSpritesIds[var]].oam.tileNum += 1;
                    gSprites[ballIconSpritesIds[var]].data[7] = 1;
                    var--;
                    continue;
                }
                else if (partyInfo[j].hp == 0)
                {
                    // fainted mon
                    gSprites[ballIconSpritesIds[i]].oam.tileNum += 3;
                }
                else if (gBattleTypeFlags & BATTLE_TYPE_ARENA && gBattleStruct->arenaLostPlayerMons & (1u << j))
                {
                    // fainted arena mon
                    gSprites[ballIconSpritesIds[i]].oam.tileNum += 3;
                }
                else if (partyInfo[j].status != 0)
                {
                    // mon with primary status
                    gSprites[ballIconSpritesIds[i]].oam.tileNum += 2;
                }
                i++;
            }
        }
    }
    else
    {
        if (gBattleTypeFlags & (BATTLE_TYPE_MULTI | BATTLE_TYPE_TWO_OPPONENTS))
        {
            for (var = PARTY_SIZE - 1, i = 0; i < PARTY_SIZE; i++)
            {
                if (partyInfo[i].hp == HP_EMPTY_SLOT)
                {
                    // empty slot or an egg
                    gSprites[ballIconSpritesIds[var]].oam.tileNum += 1;
                    gSprites[ballIconSpritesIds[var]].data[7] = 1;
                }
                else if (partyInfo[i].hp == 0)
                {
                    // fainted mon
                    gSprites[ballIconSpritesIds[var]].oam.tileNum += 3;
                }
                else if (partyInfo[i].status != 0)
                {
                    // mon with primary status
                    gSprites[ballIconSpritesIds[var]].oam.tileNum += 2;
                }
                var--;
            }
        }
        else
        {
            for (var = 0, i = 0, j = 0; j < PARTY_SIZE; j++)
            {
                if (partyInfo[j].hp == HP_EMPTY_SLOT)
                {
                    // empty slot or an egg
                    gSprites[ballIconSpritesIds[i]].oam.tileNum += 1;
                    gSprites[ballIconSpritesIds[i]].data[7] = 1;
                    i++;
                    continue;
                }
                else if (partyInfo[j].hp == 0)
                {
                     // fainted mon
                    gSprites[ballIconSpritesIds[PARTY_SIZE - 1 - var]].oam.tileNum += 3;
                }
                else if (gBattleTypeFlags & BATTLE_TYPE_ARENA && gBattleStruct->arenaLostOpponentMons & (1u << j))
                {
                     // fainted arena mon
                    gSprites[ballIconSpritesIds[PARTY_SIZE - 1 - var]].oam.tileNum += 3;
                }
                else if (partyInfo[j].status != 0)
                {
                     // mon with primary status
                    gSprites[ballIconSpritesIds[PARTY_SIZE - 1 - var]].oam.tileNum += 2;
                }
                var++;
            }
        }
    }

    taskId = CreateTask(TaskDummy, 5);
    gTasks[taskId].tBattler = battler;
    gTasks[taskId].tSummaryBarSpriteId = summaryBarSpriteId;

    for (i = 0; i < PARTY_SIZE; i++)
        gTasks[taskId].tBallIconSpriteId(i) = ballIconSpritesIds[i];

    gTasks[taskId].tIsBattleStart = isBattleStart;

    if (isBattleStart)
    {
        gBattleSpritesDataPtr->animationData->field_9_x1C++;
    }

    PlaySE12WithPanning(SE_BALL_TRAY_ENTER, 0);
    return taskId;
}

// Slide the party summary tray back offscreen
void Task_HidePartyStatusSummary(u8 taskId)
{
    u8 ballIconSpriteIds[PARTY_SIZE];
    bool8 isBattleStart;
    u8 summaryBarSpriteId;
    enum BattlerId battler;
    s32 i;

    isBattleStart = gTasks[taskId].tIsBattleStart;
    summaryBarSpriteId = gTasks[taskId].tSummaryBarSpriteId;
    battler = gTasks[taskId].tBattler;

    for (i = 0; i < PARTY_SIZE; i++)
        ballIconSpriteIds[i] = gTasks[taskId].tBallIconSpriteId(i);

    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_ALL | BLDCNT_EFFECT_BLEND);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(16, 0));

    gTasks[taskId].tBlend = 16;

    for (i = 0; i < PARTY_SIZE; i++)
        gSprites[ballIconSpriteIds[i]].oam.objMode = ST_OAM_OBJ_BLEND;

    gSprites[summaryBarSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;

    if (isBattleStart)
    {
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (!IsOnPlayerSide(battler))
            {
                gSprites[ballIconSpriteIds[PARTY_SIZE - 1 - i]].data[1] = 7 * i;
                gSprites[ballIconSpriteIds[PARTY_SIZE - 1 - i]].data[3] = 0;
                gSprites[ballIconSpriteIds[PARTY_SIZE - 1 - i]].data[4] = 0;
                gSprites[ballIconSpriteIds[PARTY_SIZE - 1 - i]].callback = SpriteCB_StatusSummaryBalls_Exit;
            }
            else
            {
                gSprites[ballIconSpriteIds[i]].data[1] = 7 * i;
                gSprites[ballIconSpriteIds[i]].data[3] = 0;
                gSprites[ballIconSpriteIds[i]].data[4] = 0;
                gSprites[ballIconSpriteIds[i]].callback = SpriteCB_StatusSummaryBalls_Exit;
            }
        }
        gSprites[summaryBarSpriteId].data[0] /= 2;
        gSprites[summaryBarSpriteId].data[1] = 0;
        gSprites[summaryBarSpriteId].callback = SpriteCB_StatusSummaryBar_Exit;
        SetSubspriteTables(&gSprites[summaryBarSpriteId], sStatusSummaryBar_SubspriteTable_Exit);
        gTasks[taskId].func = Task_HidePartyStatusSummary_BattleStart_1;
    }
    else
    {
        gTasks[taskId].func = Task_HidePartyStatusSummary_DuringBattle;
    }
}

static void Task_HidePartyStatusSummary_BattleStart_1(u8 taskId)
{
    if ((gTasks[taskId].data[11]++ % 2) == 0)
    {
        if (--gTasks[taskId].tBlend < 0)
            return;

        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(gTasks[taskId].tBlend, 16 - gTasks[taskId].tBlend));
    }
    if (gTasks[taskId].tBlend == 0)
        gTasks[taskId].func = Task_HidePartyStatusSummary_BattleStart_2;
}

static void Task_HidePartyStatusSummary_BattleStart_2(u8 taskId)
{
    u8 ballIconSpriteIds[PARTY_SIZE];
    s32 i;

    enum BattlerId battler = gTasks[taskId].tBattler;
    if (--gTasks[taskId].tBlend == -1)
    {
        u8 summaryBarSpriteId = gTasks[taskId].tSummaryBarSpriteId;

        for (i = 0; i < PARTY_SIZE; i++)
            ballIconSpriteIds[i] = gTasks[taskId].tBallIconSpriteId(i);

        gBattleSpritesDataPtr->animationData->field_9_x1C--;
        if (gBattleSpritesDataPtr->animationData->field_9_x1C == 0)
        {
            DestroySpriteAndFreeResources(&gSprites[summaryBarSpriteId]);
            DestroySpriteAndFreeResources(&gSprites[ballIconSpriteIds[0]]);
        }
        else
        {
            FreeSpriteOamMatrix(&gSprites[summaryBarSpriteId]);
            DestroySprite(&gSprites[summaryBarSpriteId]);
            FreeSpriteOamMatrix(&gSprites[ballIconSpriteIds[0]]);
            DestroySprite(&gSprites[ballIconSpriteIds[0]]);
        }

        for (i = 1; i < PARTY_SIZE; i++)
            DestroySprite(&gSprites[ballIconSpriteIds[i]]);
    }
    else if (gTasks[taskId].tBlend == -3)
    {
        gBattleSpritesDataPtr->healthBoxesData[battler].partyStatusSummaryShown = 0;
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        DestroyTask(taskId);
    }
}

static void Task_HidePartyStatusSummary_DuringBattle(u8 taskId)
{
    u8 ballIconSpriteIds[PARTY_SIZE];
    s32 i;
    enum BattlerId battler = gTasks[taskId].tBattler;

    if (--gTasks[taskId].tBlend >= 0)
    {
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(gTasks[taskId].tBlend, 16 - gTasks[taskId].tBlend));
    }
    else if (gTasks[taskId].tBlend == -1)
    {
        u8 summaryBarSpriteId = gTasks[taskId].tSummaryBarSpriteId;

        for (i = 0; i < PARTY_SIZE; i++)
            ballIconSpriteIds[i] = gTasks[taskId].tBallIconSpriteId(i);

        DestroySpriteAndFreeResources(&gSprites[summaryBarSpriteId]);
        DestroySpriteAndFreeResources(&gSprites[ballIconSpriteIds[0]]);

        for (i = 1; i < PARTY_SIZE; i++)
            DestroySprite(&gSprites[ballIconSpriteIds[i]]);
    }
    else if (gTasks[taskId].tBlend == -3)
    {
        gBattleSpritesDataPtr->healthBoxesData[battler].partyStatusSummaryShown = 0;
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        DestroyTask(taskId);
    }
}

#undef tBattler
#undef tSummaryBarSpriteId
#undef tBallIconSpriteId
#undef tIsBattleStart
#undef tBlend

static void SpriteCB_StatusSummaryBar_Enter(struct Sprite *sprite)
{
    if (sprite->x2 != 0)
        sprite->x2 += sprite->data[0];
}

static void SpriteCB_StatusSummaryBar_Exit(struct Sprite *sprite)
{
    sprite->data[1] += 32;
    if (sprite->data[0] > 0)
        sprite->x2 += sprite->data[1] >> 4;
    else
        sprite->x2 -= sprite->data[1] >> 4;
    sprite->data[1] &= 0xF;
}

static void SpriteCB_StatusSummaryBalls_Enter(struct Sprite *sprite)
{
    u8 var1;
    u16 var2;
    s8 pan;

    if (sprite->data[1] > 0)
    {
        sprite->data[1]--;
        return;
    }

    var1 = sprite->data[2];
    var2 = sprite->data[3];
    var2 += 56;
    sprite->data[3] = var2 & 0xFFF0;

    if (var1 != 0)
    {
        sprite->x2 += var2 >> 4;
        if (sprite->x2 > 0)
            sprite->x2 = 0;
    }
    else
    {
        sprite->x2 -= var2 >> 4;
        if (sprite->x2 < 0)
            sprite->x2 = 0;
    }

    if (sprite->x2 == 0)
    {
        pan = SOUND_PAN_TARGET;
        if (var1 != 0)
            pan = SOUND_PAN_ATTACKER;

        if (sprite->data[7] != 0)
            PlaySE2WithPanning(SE_BALL_TRAY_EXIT, pan);
        else
            PlaySE1WithPanning(SE_BALL_TRAY_BALL, pan);

        sprite->callback = SpriteCallbackDummy;
    }
}

static void SpriteCB_StatusSummaryBalls_Exit(struct Sprite *sprite)
{
    u8 var1;
    u16 var2;

    if (sprite->data[1] > 0)
    {
        sprite->data[1]--;
        return;
    }
    var1 = sprite->data[2];
    var2 = sprite->data[3];
    var2 += 56;
    sprite->data[3] = var2 & 0xFFF0;
    if (var1 != 0)
        sprite->x2 += var2 >> 4;
    else
        sprite->x2 -= var2 >> 4;
    if (sprite->x2 + sprite->x > 248
     || sprite->x2 + sprite->x < -8)
    {
        sprite->invisible = TRUE;
        sprite->callback = SpriteCallbackDummy;
    }
}

static void SpriteCB_StatusSummaryBalls_OnSwitchout(struct Sprite *sprite)
{
    u8 barSpriteId = sprite->data[0];

    sprite->x2 = gSprites[barSpriteId].x2;
    sprite->y2 = gSprites[barSpriteId].y2;
}

void UpdateNickInHealthbox(u8 healthboxSpriteId, struct Pokemon *mon)
{
    u8 nickname[POKEMON_NAME_LENGTH + 1];
    void *ptr;
    u32 species;
    u8 gender;
    struct Pokemon *illusionMon = GetIllusionMonPtr(gSprites[healthboxSpriteId].hMain_Battler);
    if (illusionMon != NULL)
        mon = illusionMon;

    GetMonData(mon, MON_DATA_NICKNAME, nickname);
    StringGet_Nickname(nickname);
    ptr = StringCopy(gDisplayedStringBattle, nickname);

    gender = GetMonGender(mon);
    species = GetMonData(mon, MON_DATA_SPECIES);

    if ((species == SPECIES_NIDORAN_F || species == SPECIES_NIDORAN_M) && StringCompare(nickname, GetSpeciesName(species)) == 0)
        gender = 100;

    if (GetBattlerSide(gSprites[healthboxSpriteId].hMain_Battler) == B_SIDE_OPPONENT && IsGhostBattleWithoutScope())
        gender = 100;

    switch (gender)
    {
    default:
        StringCopy(ptr, gText_HealthboxGender_None);
        break;
    case MON_MALE:
        StringCopy(ptr, gText_HealthboxGender_Male);
        break;
    case MON_FEMALE:
        StringCopy(ptr, gText_HealthboxGender_Female);
        break;
    }

    Healthbox_DrawName(healthboxSpriteId, GetHealthboxKind(gSprites[healthboxSpriteId].hMain_Battler), gDisplayedStringBattle);
}

static u32 RemapPixelIndex(u32 pixels, u32 from, u32 to)
{
    u32 remapped = 0;

    for (u32 shift = 0; shift < 32; shift += 4)
    {
        u32 index = (pixels >> shift) & 0xF;

        if (index == from)
            index = to;
        remapped |= index << shift;
    }

    return remapped;
}

// The last-used-ball tab and the move-info tab share the ability pop-up's
// palette, and the entries they draw with have to stay dark there because the
// pop-up needs them: entry 7 is its ability panel, entry 5 its name strip. Both
// tabs therefore lose their contrast, and they move onto entry 9, which is
// already white on that palette and which none of the three sheets uses.
//
// Which entries to move differs per sheet, because entry 5 does not mean the
// same thing in both: on the ball tab it is the R itself, which has to stay
// dark against the badge that entry 7 draws, while on the move-info tab it is
// the MOVE INFO caption sitting on the tab body and so has to go white.
#define TAB_WHITE_DST_PAL_INDEX 9

static const u8 sTabWhites_LastUsedBall[] = { 7 };
static const u8 sTabWhites_MoveInfo[] = { 5, 7 };

static void RecolorTabWhitesForDarkUi(u16 tileTag, u32 size, const u8 *srcIndexes, u32 srcCount)
{
    u16 tileStart = GetSpriteTileStartByTag(tileTag);
    u32 *vram;
    u32 i;

    if (!IsDarkUiEnabled() || tileStart == 0xFFFF)
        return;

    vram = (u32 *)(OBJ_VRAM0 + tileStart * TILE_SIZE_4BPP);
    for (i = 0; i < size / sizeof(u32); i++)
    {
        u32 pixels = vram[i];
        u32 j;

        for (j = 0; j < srcCount; j++)
            pixels = RemapPixelIndex(pixels, srcIndexes[j], TAB_WHITE_DST_PAL_INDEX);
        vram[i] = pixels;
    }
}

u32 GetHealthboxMarks(enum BattlerId battler)
{
    struct Pokemon *mon;
    bool32 isCaught;
    u32 marks = 0;

    if (IsOnPlayerSide(battler) || (gBattleTypeFlags & BATTLE_TYPE_CATCH_TUTORIAL))
        return 0;

    mon = GetBattlerMon(battler);
    isCaught = GetSetPokedexFlag(SpeciesToNationalPokedexNum(GetMonData(mon, MON_DATA_SPECIES)), FLAG_GET_CAUGHT);
    // Trainer battles (#221, plan open-issues-2 D7): a species already caught
    // gets a dim ball, if the TcloneR can take this Trainer's Pokemon. Nothing
    // else is shown there, not even the shiny star.
    if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        return isCaught && CanCatchTrainerMon() ? HEALTHBOX_MARK_CAUGHT_DIM : 0;
    if (IsGhostBattleWithoutScope())
        return 0;

    NuzlockeSelectDoubleOpponent(gBattlerPartyIndexes[battler]);
    if (IsMonShiny(mon))
        marks |= HEALTHBOX_MARK_SHINY;
    if (isCaught)
        marks |= HEALTHBOX_MARK_CAUGHT;
    // The Safari Zone and Bug Contest suspend the one-encounter-per-zone rule, so
    // the "first encounter" indicator would be misleading there.
    else if ((IsNuzlockeActive() || OneTypeChallengeCaptureBlocked)
          && !(NuzlockeIsSpeciesClauseActive || NuzlockeIsCaptureBlocked || OneTypeChallengeCaptureBlocked)
          && !IsNuzlockeCaptureSuspended())
        marks |= HEALTHBOX_MARK_FIRST;
    return marks;
}

// The second row: marks and status, then the bar (or the numbers) in the space
// they leave, still showing what it was showing.
void UpdateHealthboxMarks(u32 healthboxSpriteId)
{
    enum BattlerId battler = gSprites[healthboxSpriteId].hMain_Battler;
    struct Sprite *right = &gSprites[gSprites[healthboxSpriteId].oam.affineParam];
    enum HealthboxStatus status = Healthbox_GetStatus(GetMonData(GetBattlerMon(battler), MON_DATA_STATUS));
    u32 statusColor = HEALTHBOX_STATUS + battler;

    if (status != HEALTHBOX_STATUS_NONE)
    {
        u32 offset = OBJ_PLTT_ID(gSprites[healthboxSpriteId].oam.paletteNum) + statusColor;

        FillPalette(Healthbox_GetStatusColor(status), offset, PLTT_SIZEOF(1));
        CpuCopy16(&gPlttBufferUnfaded[offset], (u16 *)PLTT + offset, PLTT_SIZEOF(1));
    }

    gSprites[healthboxSpriteId].hMain_BarLeft = Healthbox_DrawMarks(healthboxSpriteId, GetHealthboxKind(battler), GetHealthboxMarks(battler), status, statusColor);
    if (!gBattleSpritesDataPtr->battlerData[battler].hpNumbersNoBars)
        DrawHealthboxHpBar(healthboxSpriteId, right->hOther_ShownHp, right->hOther_ShownMaxHp, right->hOther_ShownHp, right->hOther_ShownMaxHp);
    else
        UpdateHpTextInHealthbox(healthboxSpriteId, HP_BOTH, right->hOther_ShownHp, right->hOther_ShownMaxHp);
}

static void UpdateSafariTextOnHealthbox(u8 healthboxSpriteId)
{
    u8 text[16];

    ConvertIntToDecimalStringN(StringCopy(text, gText_SafariBallLeft), gNumSafariBalls, STR_CONV_MODE_LEFT_ALIGN, 2);
    Healthbox_DrawSafari(healthboxSpriteId, gText_SafariBalls, text);
}

// A shiny Pokemon gets a gold (or ruby) healthbox. The safari box has
// no Pokemon behind it, so it always keeps the normal palette.
static void UpdateHealthboxPalette(u8 healthboxSpriteId, struct Pokemon *mon, u8 elementId)
{
    enum BattlerId battler = gSprites[healthboxSpriteId].hMain_Battler;
    u32 paletteNum;

    if (!((gBattleTypeFlags & BATTLE_TYPE_SAFARI) && IsOnPlayerSide(battler))
     && elementId != HEALTHBOX_SAFARI_ALL_TEXT
     && elementId != HEALTHBOX_SAFARI_BALLS_TEXT
     && IsMonShiny(mon))
    {
        // Loaded here rather than alongside the other two, so a battle without a
        // shiny Pokemon does not spend an OBJ palette slot on it. LoadSpritePalette
        // is idempotent and returns 0xFF when the table is full, in which case the
        // box falls back to the normal palette instead of drawing with a stale one.
        u16 palette[HEALTHBOX_COLOR_COUNT];
        struct SpritePalette spritePal = {palette, TAG_HEALTHBOX_SHINY_PAL};

        Healthbox_GetPalette(palette, TRUE);
        paletteNum = LoadSpritePalette(&spritePal);
    }
    else
    {
        paletteNum = IndexOfSpritePaletteTag(TAG_HEALTHBOX_PAL);
    }

    if (paletteNum == 0xFF)
        paletteNum = IndexOfSpritePaletteTag(TAG_HEALTHBOX_PAL);
    if (paletteNum == 0xFF)
        return;

    gSprites[healthboxSpriteId].oam.paletteNum = paletteNum;
    gSprites[gSprites[healthboxSpriteId].oam.affineParam].oam.paletteNum = paletteNum;
}

// Puts back the battler's own healthbox palette (gold if it is shiny). Used by
// the level-up flash, which borrows a copy of the palette for the animation and
// used to hand back the normal one: a shiny box showed the normal palette until
// the level text was redrawn.
void RestoreHealthboxPalette(enum BattlerId battler)
{
    UpdateHealthboxPalette(gHealthboxSpriteIds[battler], GetBattlerMon(battler), HEALTHBOX_ALL);
}

static void UpdateExpBarInHealthbox(u32 healthboxSpriteId, struct Pokemon *mon)
{
    enum BattlerId battler = gSprites[healthboxSpriteId].hMain_Battler;
    const u32 *expTable = gExperienceTables[gSpeciesInfo[GetMonData(mon, MON_DATA_SPECIES)].growthRate];
    u32 level = GetMonData(mon, MON_DATA_LEVEL);
    s32 currExpBarValue = GetMonData(mon, MON_DATA_EXP) - expTable[level];
    s32 maxExpBarValue = expTable[level + 1] - expTable[level];

    SetBattleBarStruct(battler, healthboxSpriteId, maxExpBarValue, currExpBarValue, 0);
    MoveBattleBar(battler, healthboxSpriteId, EXP_BAR, 0);
}

void UpdateHealthboxAttribute(u8 healthboxSpriteId, struct Pokemon *mon, u8 elementId)
{
    enum BattlerId battler = gSprites[healthboxSpriteId].hMain_Battler;
    s32 maxHp = GetMonData(mon, MON_DATA_MAX_HP);
    s32 currHp = GetMonData(mon, MON_DATA_HP);
    bool32 all = elementId == HEALTHBOX_ALL;

    UpdateHealthboxPalette(healthboxSpriteId, mon, elementId);

    if (elementId == HEALTHBOX_SAFARI_ALL_TEXT || elementId == HEALTHBOX_SAFARI_BALLS_TEXT)
    {
        if (IsOnPlayerSide(battler))
            UpdateSafariTextOnHealthbox(healthboxSpriteId);
        return;
    }

    if (all || elementId == HEALTHBOX_LEVEL)
        UpdateLvlInHealthbox(healthboxSpriteId, GetMonData(mon, MON_DATA_LEVEL));
    if (all)
        SetShownHp(healthboxSpriteId, currHp, maxHp);
    // Before the bar and the numbers: it says where they begin.
    if (all || elementId == HEALTHBOX_STATUS_ICON)
        UpdateHealthboxMarks(healthboxSpriteId);
    if (all || elementId == HEALTHBOX_MAX_HP || elementId == HEALTHBOX_CURRENT_HP)
        UpdateHpTextInHealthbox(healthboxSpriteId, HP_BOTH, currHp, maxHp);
    if (all || elementId == HEALTHBOX_HEALTH_BAR)
    {
        SetBattleBarStruct(battler, healthboxSpriteId, maxHp, currHp, 0);
        MoveBattleBar(battler, healthboxSpriteId, HEALTH_BAR, 0);
    }
    if ((all || elementId == HEALTHBOX_EXP_BAR) && GetHealthboxKind(battler) == HEALTHBOX_KIND_PLAYER)
        UpdateExpBarInHealthbox(healthboxSpriteId, mon);
    if (all || elementId == HEALTHBOX_NICK)
        UpdateNickInHealthbox(healthboxSpriteId, mon);
}

#define B_EXPBAR_PIXELS 64
#define B_HEALTHBAR_PIXELS 48

s32 MoveBattleBar(enum BattlerId battler, u8 healthboxSpriteId, u8 whichBar, u8 unused)
{
    s32 currentBarValue;

    if (whichBar == HEALTH_BAR) // health bar
    {
        u16 hpFraction = B_FAST_HP_DRAIN == FALSE ? 1 : max(gBattleSpritesDataPtr->battleBars[battler].maxValue / (B_HEALTHBAR_PIXELS / 2), 1);
        currentBarValue = CalcNewBarValue(gBattleSpritesDataPtr->battleBars[battler].maxValue,
                    gBattleSpritesDataPtr->battleBars[battler].oldValue,
                    gBattleSpritesDataPtr->battleBars[battler].receivedValue,
                    &gBattleSpritesDataPtr->battleBars[battler].currValue,
                    B_HEALTHBAR_PIXELS / 8, hpFraction);
    }
    else // exp bar
    {
        u16 expFraction = GetScaledExpFraction(gBattleSpritesDataPtr->battleBars[battler].oldValue,
                    gBattleSpritesDataPtr->battleBars[battler].receivedValue,
                    gBattleSpritesDataPtr->battleBars[battler].maxValue, 8);
        if (expFraction == 0)
            expFraction = 1;
        expFraction = abs(gBattleSpritesDataPtr->battleBars[battler].receivedValue / expFraction);

        currentBarValue = CalcNewBarValue(gBattleSpritesDataPtr->battleBars[battler].maxValue,
                    gBattleSpritesDataPtr->battleBars[battler].oldValue,
                    gBattleSpritesDataPtr->battleBars[battler].receivedValue,
                    &gBattleSpritesDataPtr->battleBars[battler].currValue,
                    B_EXPBAR_PIXELS / 8, expFraction);
    }

    if (whichBar == EXP_BAR || (whichBar == HEALTH_BAR && !gBattleSpritesDataPtr->battlerData[battler].hpNumbersNoBars))
        MoveBattleBarGraphically(battler, whichBar);

    if (currentBarValue == -1)
        gBattleSpritesDataPtr->battleBars[battler].currValue = 0;

    return currentBarValue;
}

static void MoveBattleBarGraphically(enum BattlerId battler, u8 whichBar)
{
    const struct BattleBarInfo *bar = &gBattleSpritesDataPtr->battleBars[battler];
    u32 scale = whichBar == HEALTH_BAR ? B_HEALTHBAR_PIXELS : B_EXPBAR_PIXELS;
    s32 value = bar->currValue;
    s32 maxValue = bar->maxValue;
    s32 shown = value;

    // CalcNewBarValue counts the small ones in fractions of a point.
    if (maxValue < (s32)scale)
    {
        shown = Q_24_8_TO_INT(value);
        maxValue = Q_24_8(maxValue);
    }

    if (whichBar == HEALTH_BAR)
    {
        SetShownHp(bar->healthboxSpriteId, shown, bar->maxValue);
        DrawHealthboxHpBar(bar->healthboxSpriteId, value, maxValue, shown, bar->maxValue);
    }
    else
    {
        enum HealthboxKind kind = GetHealthboxKind(battler);
        bool32 atMax = GetMonData(GetBattlerMon(battler), MON_DATA_LEVEL) >= MAX_LEVEL;

        Healthbox_DrawExpBar(bar->healthboxSpriteId, kind, atMax ? 0 : Healthbox_GetBarPixels(value, maxValue, Healthbox_GetExpBarWidth(kind)));
    }
}

static s32 CalcNewBarValue(s32 maxValue, s32 oldValue, s32 receivedValue, s32 *currValue, u8 scale, u16 toAdd)
{
    s32 ret, newValue;
    scale *= 8;

    if (*currValue == -32768) // first function call
    {
        if (maxValue < scale)
            *currValue = Q_24_8(oldValue);
        else
            *currValue = oldValue;
    }

    newValue = SubtractClamped(HP_EMPTY, maxValue, oldValue, receivedValue);
    if (maxValue < scale)
    {
        if (newValue == Q_24_8_TO_INT(*currValue) && (*currValue & 0xFF) == 0)
            return -1;
    }
    else
    {
        if (newValue == *currValue) // we're done, the bar's value has been updated
            return -1;
    }

    if (maxValue < scale) // handle cases of max var having less pixels than the whole bar
    {
        s32 toAdd = Q_24_8(maxValue) / scale;

        if (receivedValue < 0) // fill bar right
        {
            *currValue += toAdd;
            ret = Q_24_8_TO_INT(*currValue);
            if (ret >= newValue)
            {
                *currValue = Q_24_8(newValue);
                ret = newValue;
            }
        }
        else // move bar left
        {
            *currValue -= toAdd;
            ret = Q_24_8_TO_INT(*currValue);
            // try round up
            if ((*currValue & 0xFF) > 0)
                ret++;
            if (ret <= newValue)
            {
                *currValue = Q_24_8(newValue);
                ret = newValue;
            }
        }
    }
    else
    {
        if (receivedValue < 0) // fill bar right
        {
            *currValue += toAdd;
            if (*currValue > newValue)
                *currValue = newValue;
            ret = *currValue;
        }
        else // move bar left
        {
            *currValue -= toAdd;
            if (*currValue < newValue)
                *currValue = newValue;
            ret = *currValue;
        }
    }

    return ret;
}

static u8 GetScaledExpFraction(s32 oldValue, s32 receivedValue, s32 maxValue, u8 scale)
{
    s32 newVal, result;
    s8 oldToMax, newToMax;

    scale *= (B_FAST_EXP_GROW) ? 2 : 8;
    newVal = SubtractClamped(HP_EMPTY, maxValue, oldValue, receivedValue);

    oldToMax = oldValue * scale / maxValue;
    newToMax = newVal * scale / maxValue;
    result = oldToMax - newToMax;

    return abs(result);
}

u8 GetScaledHPFraction(s16 hp, s16 maxhp, u8 scale)
{
    u8 result = hp * scale / maxhp;

    if (result == 0 && hp > 0)
        return 1;

    return result;
}

u8 GetHPBarLevel(s16 hp, s16 maxhp)
{
    s32 currValue, maxValue;

    if (hp == maxhp)
        return HP_BAR_FULL;

    if (B_HPBAR_COLOR_THRESHOLD < GEN_5)
    {
        currValue = GetScaledHPFraction(hp, maxhp, B_HEALTHBAR_PIXELS);
        maxValue = B_HEALTHBAR_PIXELS;
    }
    else
    {
        currValue = hp;
        maxValue = maxhp;
    }

    if (currValue > (maxValue * 50 / 100)) // more than 50% hp
        return HP_BAR_GREEN;
    else if (currValue > (maxValue * 20 / 100)) // more than 20% hp
        return HP_BAR_YELLOW;
    else if (currValue > 0)
        return HP_BAR_RED; // 20% or less

    return HP_BAR_EMPTY;
}

#define ABILITY_POP_UP_POS_X_DIFF  64
#define ABILITY_POP_UP_POS_X_SLIDE 128
#define ABILITY_POP_UP_POS_X_SPEED 4

#define ABILITY_POP_UP_WIN_WIDTH   10
#define ABILITY_POP_UP_STR_WIDTH   (ABILITY_POP_UP_WIN_WIDTH * 8)

#define ABILITY_POP_UP_PLAYER_LEFT_WIN_W    6
#define ABILITY_POP_UP_PLAYER_RIGHT_WIN_W   4
#define ABILITY_POP_UP_OPPONENT_LEFT_WIN_W  7
#define ABILITY_POP_UP_OPPONENT_RIGHT_WIN_W 3

#define ABILITY_POP_UP_WAIT_FRAMES 48

/*
 * BG = BackGround
 * FG = ForeGround
 * SH = SHadow
 */
#define ABILITY_POP_UP_BATTLER_BG_TXTCLR 5
#define ABILITY_POP_UP_BATTLER_FG_TXTCLR 7
#define ABILITY_POP_UP_BATTLER_SH_TXTCLR 1

// TAG_ABILITY_POP_UP is shared by the ability pop-up, the last-used-ball tab and
// the move-info tab, and entry 7 does double duty across them: it is the white
// panel the ability name sits on, and it is also the R glyph on the ball tab. It
// cannot go black without erasing that glyph, so in dark mode it becomes a mid
// grey that works as both, with entry 4 (the inset behind the glyph) pushed
// darker to keep the contrast. The pop-up's own name text moves off entry 7 onto
// entry 9, which no artwork on this palette uses.
#define ABILITY_POP_UP_BATTLER_FG_TXTCLR_DARK 9

static u32 GetAbilityPopUpBattlerFgColor(void)
{
    return IsDarkUiEnabled() ? ABILITY_POP_UP_BATTLER_FG_TXTCLR_DARK : ABILITY_POP_UP_BATTLER_FG_TXTCLR;
}

#define ABILITY_POP_UP_ABILITY_BG_TXTCLR 7
#define ABILITY_POP_UP_ABILITY_FG_TXTCLR 9
#define ABILITY_POP_UP_ABILITY_SH_TXTCLR 1

#define sState          data[0]
#define sAutoDestroy    data[1]
#define sTimer          data[2]
#define sIsPlayerSide   data[3]
#define sBattlerId      data[4]
#define sIsMain         data[5]

enum
{
    APU_STATE_SLIDE_IN = 0,
    APU_STATE_IDLE,
    APU_STATE_SLIDE_OUT,
    APU_STATE_END
};

enum
{
    TAG_ABILITY_POP_UP = 0xD720, // Only used for the SpritePalette, the rest below is for the SpriteSheets.
    TAG_ABILITY_POP_UP_PLAYER1 = TAG_ABILITY_POP_UP,
    TAG_ABILITY_POP_UP_OPPONENT1,
    TAG_ABILITY_POP_UP_PLAYER2,
    TAG_ABILITY_POP_UP_OPPONENT2,
    TAG_LAST_BALL_WINDOW,
};

static const u32 sAbilityPopUpGfx[] = INCBIN_U32("graphics/battle_interface/ability_pop_up.4bpp");
static const u16 sAbilityPopUpPaletteGen4[] = INCBIN_U16("graphics/battle_interface/gen4/ability_pop_up.gbapal");
static const struct SpriteSheet sSpriteSheet_AbilityPopUp =
{
    sAbilityPopUpGfx, sizeof(sAbilityPopUpGfx), TAG_ABILITY_POP_UP
};

static const u16 sDarkAbilityPopUpPaletteGen4[16] =
{
    [ 0] = RGB( 0, 22, 11),
    [ 1] = RGB( 2,  2,  2),  // was RGB(23, 23, 23) - text shadow, outer border
    [ 2] = RGB( 3,  3,  3),  // was RGB(18, 18, 18) - inner border
    [ 3] = RGB( 7,  6,  8),
    [ 4] = RGB( 2,  2,  2),  // was RGB(8, 8, 8) - inset behind the R glyph, pop-up border
    [ 5] = RGB( 4,  4,  4),  // was RGB(14, 14, 14) - name strip background
    [ 6] = RGB( 3,  3,  3),  // was RGB(19, 19, 19) - divider
    [ 7] = RGB( 9,  9,  9),  // was RGB(31, 31, 31) - ability strip background and the R glyph
    [ 8] = RGB( 8,  8,  8),  // was RGB(26, 26, 25) - tab body
    [ 9] = RGB(31, 31, 31),  // was RGB(8, 8, 8) - text foreground (no artwork uses this entry)
    [10] = RGB( 4,  4,  4),  // was RGB(14, 14, 14) - tab shading
    [11] = RGB( 8,  8,  8),
    [12] = RGB( 2,  2,  2),  // was RGB(6, 6, 6) - tab shading
    [13] = RGB( 7,  7,  7),  // was RGB(23, 23, 23) - tab body
    [14] = RGB( 6,  6,  6),  // was RGB(19, 19, 19) - tab shading
    [15] = RGB( 8,  8,  8),
};

// COLOR option (docs/plans/ui-theme.md, phase 4), over the palette of the
// current mode. Pop-up, counted on ability_pop_up.4bpp: 4 outline (and the inset
// behind the R of the ball tab), 2 inner border, 5 the name strip, 6 the
// divider, 7 the ability strip; text 7 or 9 on them, shadow 1. Tabs, counted on
// move_info_window_*.4bpp and last_used_ball_*.4bpp. Gen 3: both tabs body 13,
// shading 12/14, outline 15. Gen 4: the ball tab has body 8, the lower band 13
// (under the arrows: ArrowsChangeColorLastBallCycle hides them with 13), corners
// 14 and the outline 4/7 of the pop-up list; MOVE INFO is the same art on both
// skins (body 13, shading 12/14, outline 15), so 15 follows the ball tab's
// outline. In dark mode the tabs' whites are already moved to 9
// (RecolorTabWhitesForDarkUi), the text. The base value of each entry is
// noted as light Gen 3 / light Gen 4 (dark: Gen 3 / Gen 4).
static const struct UiThemeEntry sThemeAbilityPopUpEntries[2][7] =
{
    [FALSE] = {
        UI_THEME_MIX(  1, SHADOW, FRAME, 4),      // text shadow, outer border, was RGB(17, 16, 18) / RGB(23, 23, 23)
        UI_THEME_ENTRY(2, FRAME),                 // inner border, was RGB(12, 11, 13) / RGB(18, 18, 18)
        UI_THEME_ENTRY(4, FRAME_DARK),            // outline, inset behind R, was RGB(7, 3, 10) / RGB(8, 8, 8)
        UI_THEME_MIX(  5, FRAME_DARK, FRAME, 3),  // name strip, was RGB(12, 11, 13) / RGB(14, 14, 14)
        UI_THEME_ENTRY(6, FRAME_LIGHT),           // divider, was RGB(28, 29, 30) / RGB(19, 19, 19)
        UI_THEME_ENTRY(7, BG),                    // ability strip, R glyph, was RGB(31, 31, 31)
        UI_THEME_ENTRY(9, TEXT),                  // text, was RGB(9, 8, 10) / RGB(8, 8, 8)
    },
    [TRUE] = {
        UI_THEME_ENTRY(1, FRAME_DARK),            // was RGB(2, 2, 2)
        UI_THEME_ENTRY(2, FRAME),                 // was RGB(3, 3, 3)
        UI_THEME_ENTRY(4, FRAME_DARK),            // stays dark: the R glyph (9) sits on it, was RGB(2, 1, 2) / RGB(2, 2, 2)
        UI_THEME_ENTRY(5, BG),                    // was RGB(4, 4, 4)
        UI_THEME_ENTRY(6, FRAME_DARK),            // was RGB(3, 3, 3)
        UI_THEME_ENTRY(7, SELECT),                // was RGB(9, 9, 9)
        UI_THEME_ENTRY(9, TEXT),                  // was RGB(31, 31, 31)
    },
};

static const struct UiThemeEntry sThemeTabEntriesGen4[2][5] =
{
    [FALSE] = {
        UI_THEME_ENTRY( 8, SELECT),               // ball tab body, was RGB(26, 26, 25)
        UI_THEME_ENTRY(12, FRAME_DARK),           // MOVE INFO corners, was RGB(6, 6, 6)
        UI_THEME_MIX(  13, SELECT, FRAME, 4),     // ball tab band, MOVE INFO body, was RGB(23, 23, 23)
        UI_THEME_ENTRY(14, FRAME),                // shading, was RGB(19, 19, 19)
        UI_THEME_ENTRY(15, FRAME_DARK),           // MOVE INFO outline, as the ball tab's 4, was RGB(8, 8, 8)
    },
    [TRUE] = {
        UI_THEME_ENTRY( 8, SELECT),               // was RGB(8, 8, 8)
        UI_THEME_ENTRY(12, FRAME),                // was RGB(2, 2, 2)
        UI_THEME_MIX(  13, SELECT, FRAME_DARK, 4), // was RGB(7, 7, 7)
        UI_THEME_MIX(  14, SELECT, FRAME_DARK, 6), // was RGB(6, 6, 6)
        UI_THEME_ENTRY(15, FRAME_DARK),           // as the ball tab's 4, was RGB(8, 8, 8)
    },
};

static EWRAM_DATA u16 sThemeAbilityPopUpPal[16] = {0};

static const u16 *GetAbilityPopUpPal(void)
{
    const u16 *theme = GetUiThemeColors();
    bool32 dark = IsDarkUiEnabled() ? TRUE : FALSE;
    const u16 *base;

    base = dark ? sDarkAbilityPopUpPaletteGen4 : sAbilityPopUpPaletteGen4;

    if (theme == NULL)
        return base;

    CpuCopy16(base, sThemeAbilityPopUpPal, sizeof(sThemeAbilityPopUpPal));
    ApplyUiThemeEntries(sThemeAbilityPopUpPal, theme, sThemeAbilityPopUpEntries[dark], ARRAY_COUNT(sThemeAbilityPopUpEntries[dark]));
    ApplyUiThemeEntries(sThemeAbilityPopUpPal, theme, sThemeTabEntriesGen4[dark], ARRAY_COUNT(sThemeTabEntriesGen4[dark]));
    return sThemeAbilityPopUpPal;
}

static struct SpritePalette GetAbilityPopUpSpritePal(void)
{
    return (struct SpritePalette){ GetAbilityPopUpPal(), TAG_ABILITY_POP_UP };
}

static const struct OamData sOamData_AbilityPopUp =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(64x32),
    .size = SPRITE_SIZE(64x32),
    .priority = 0,
};

static const struct SpriteTemplate sSpriteTemplate_AbilityPopUp =
{
    .tileTag = TAG_NONE, // Changed on the fly.
    .paletteTag = TAG_ABILITY_POP_UP,
    .oam = &sOamData_AbilityPopUp,
    .callback = SpriteCb_AbilityPopUp
};

static const s16 sAbilityPopUpCoordsDoubles[MAX_BATTLERS_COUNT][2] =
{
    { 24, 80}, // Player left
    {178, 19}, // Opponent left
    { 24, 97}, // Player right
    {178, 36}, // Opponent right
};

static const s16 sAbilityPopUpCoordsSingles[MAX_BATTLERS_COUNT][2] =
{
    { 24, 97}, // Player
    {178, 57}, // Opponent
};

static u8 *AddTextPrinterAndCreateWindowOnAbilityPopUp(const u8 *str, u32 x, u32 y, u32 bgColor, u32 fgColor, u32 shadowColor, u32 *windowId)
{
    u32 fontId;
    u8 color[3] = {bgColor, fgColor, shadowColor};
    struct WindowTemplate winTemplate = {0};
    winTemplate.width = ABILITY_POP_UP_WIN_WIDTH;
    winTemplate.height = 2;

    *windowId = AddWindow(&winTemplate);
    FillWindowPixelBuffer(*windowId, PIXEL_FILL(bgColor));

    fontId = GetFontIdToFit(str, FONT_SMALL, 0, ABILITY_POP_UP_STR_WIDTH);
    AddTextPrinterParameterized4(*windowId, fontId, x, y, 0, 0, color, TEXT_SKIP_DRAW, str);

    return (u8 *)(GetWindowAttribute(*windowId, WINDOW_TILE_DATA));
}

static void TextIntoAbilityPopUp(void *dest, u8 *windowTileData, s32 windowWidth, bool32 printNickname)
{
    #define PIXELS(n) (n * 4)
    if (windowWidth > 0)
    {
        do
        {
            if (printNickname)
            {
                CpuCopy32(windowTileData + PIXELS(3), dest + PIXELS(3), PIXELS(5));
                CpuCopy32(windowTileData + TILE_OFFSET_4BPP(ABILITY_POP_UP_WIN_WIDTH), dest + TILE_OFFSET_4BPP(8), PIXELS(5));
            }
            else
            {
                CpuCopy32(windowTileData + PIXELS(7), dest + PIXELS(7), PIXELS(1));
                CpuCopy32(windowTileData + TILE_OFFSET_4BPP(ABILITY_POP_UP_WIN_WIDTH), dest + TILE_OFFSET_4BPP(8), TILE_SIZE_4BPP);
            }

            dest += TILE_SIZE_4BPP, windowTileData += TILE_SIZE_4BPP;
            windowWidth--;
        } while (windowWidth != 0);
    }
    #undef PIXELS
}

static void PrintOnAbilityPopUp(const u8 *str, u8 *spriteTileData1, u8 *spriteTileData2, u32 x, u32 y, u32 bgColor, u32 fgColor, u32 shadowColor, u32 printNickname, enum BattlerId battler)
{
    u32 windowId, fontId;
    u8 *windowTileData = AddTextPrinterAndCreateWindowOnAbilityPopUp(str, x, y, bgColor, fgColor, shadowColor, &windowId);
    u32 size1 = ABILITY_POP_UP_OPPONENT_LEFT_WIN_W, size2 = ABILITY_POP_UP_OPPONENT_RIGHT_WIN_W;

    spriteTileData1 += TILE_OFFSET_4BPP(1);
    if (IsOnPlayerSide(battler))
    {
        size1 = ABILITY_POP_UP_PLAYER_LEFT_WIN_W, size2 = ABILITY_POP_UP_PLAYER_RIGHT_WIN_W;
        // Increment again as the *first* column of the sprite
        // is not shown for player's pop up when sliding in.
        spriteTileData1 += TILE_OFFSET_4BPP(1);
    }

    TextIntoAbilityPopUp(spriteTileData1, windowTileData, size1, printNickname);
    fontId = GetFontIdToFit(str, FONT_SMALL, 0, ABILITY_POP_UP_STR_WIDTH);
    if (GetStringWidth(fontId, str, 0) > (size1 * 8))
    {
        windowTileData += TILE_OFFSET_4BPP(size1);
        TextIntoAbilityPopUp(spriteTileData2, windowTileData, size2, printNickname);
    }

    RemoveWindow(windowId);
}

static void PrintBattlerOnAbilityPopUp(enum BattlerId battler, u8 spriteId1, u8 spriteId2)
{
    u32 totalChar = 0, lastChar;
    struct Pokemon *illusionMon = GetIllusionMonPtr(battler);

    if (illusionMon != NULL)
        GetMonData(illusionMon, MON_DATA_NICKNAME, gStringVar1);
    else
        GetMonData(GetBattlerMon(battler), MON_DATA_NICKNAME, gStringVar1);

    while (gStringVar1[totalChar] != EOS)
        totalChar++;

    lastChar = gStringVar1[totalChar - 1];
    StringAppend(gStringVar1, COMPOUND_STRING("'"));
    if (lastChar != CHAR_S && lastChar != CHAR_s)
        StringAppend(gStringVar1, COMPOUND_STRING("s"));

    PrintOnAbilityPopUp(gStringVar1,
                        (void *)(OBJ_VRAM0) + TILE_OFFSET_4BPP(gSprites[spriteId1].oam.tileNum),
                        (void *)(OBJ_VRAM0) + TILE_OFFSET_4BPP(gSprites[spriteId2].oam.tileNum),
                        0, 0,
                        ABILITY_POP_UP_BATTLER_BG_TXTCLR, GetAbilityPopUpBattlerFgColor(), ABILITY_POP_UP_BATTLER_SH_TXTCLR,
                        TRUE, gSprites[spriteId1].sBattlerId);
}

static void PrintAbilityOnAbilityPopUp(enum Ability ability, u8 spriteId1, u8 spriteId2)
{
    PrintOnAbilityPopUp(COMPOUND_STRING("                    "),
                        (void *)(OBJ_VRAM0) + TILE_OFFSET_4BPP(gSprites[spriteId1].oam.tileNum) + TILE_OFFSET_4BPP(8),
                        (void *)(OBJ_VRAM0) + TILE_OFFSET_4BPP(gSprites[spriteId2].oam.tileNum) + TILE_OFFSET_4BPP(8),
                        0, 4,
                        ABILITY_POP_UP_ABILITY_BG_TXTCLR, ABILITY_POP_UP_ABILITY_FG_TXTCLR, ABILITY_POP_UP_ABILITY_SH_TXTCLR,
                        FALSE, gSprites[spriteId1].sBattlerId);
    PrintOnAbilityPopUp(gAbilitiesInfo[ability].name,
                        (void *)(OBJ_VRAM0) + TILE_OFFSET_4BPP(gSprites[spriteId1].oam.tileNum) + TILE_OFFSET_4BPP(8),
                        (void *)(OBJ_VRAM0) + TILE_OFFSET_4BPP(gSprites[spriteId2].oam.tileNum) + TILE_OFFSET_4BPP(8),
                        0, 4,
                        ABILITY_POP_UP_ABILITY_BG_TXTCLR, ABILITY_POP_UP_ABILITY_FG_TXTCLR, ABILITY_POP_UP_ABILITY_SH_TXTCLR,
                        FALSE, gSprites[spriteId1].sBattlerId);
}

static inline bool32 IsAnyAbilityPopUpActive(void)
{
    u32 activeAbilityPopUps = 0;
    for (enum BattlerId battler = 0; battler < gBattlersCount; battler++)
    {
        if (gBattleStruct->battlerState[battler].activeAbilityPopUps)
            activeAbilityPopUps++;
    }

    return activeAbilityPopUps;
}

void CreateAbilityPopUp(enum BattlerId battler, enum Ability ability, bool32 isDoubleBattle)
{
    u8 *spriteIds;
    u32 xSlide, tileTag;
    enum BattlerPosition battlerPosition = GetBattlerPosition(battler);
    struct SpriteTemplate template;
    const s16 (*coords)[2];

    if (gBattleScripting.abilityPopupOverwrite)
        ability = gBattleScripting.abilityPopupOverwrite;

    if (gTestRunnerEnabled)
    {
        TestRunner_Battle_RecordAbilityPopUp(battler, ability);
        if (gTestRunnerHeadless)
            return;
    }

    if (!IsAnyAbilityPopUpActive())
        { struct SpritePalette pal = GetAbilityPopUpSpritePal(); LoadSpritePalette(&pal); }

    tileTag = (TAG_ABILITY_POP_UP_PLAYER1 + battler);
    if (IndexOfSpriteTileTag(tileTag) == 0xFF)
    {
        struct SpriteSheet sheet = sSpriteSheet_AbilityPopUp;
        sheet.tag = tileTag;
        LoadSpriteSheet(&sheet);
    }

    coords = isDoubleBattle ? sAbilityPopUpCoordsDoubles : sAbilityPopUpCoordsSingles;
    xSlide = IsOnPlayerSide(battler) ? -ABILITY_POP_UP_POS_X_SLIDE : ABILITY_POP_UP_POS_X_SLIDE;

    template = sSpriteTemplate_AbilityPopUp;
    template.tileTag = tileTag;
    spriteIds = gBattleStruct->abilityPopUpSpriteIds[battler];
    spriteIds[0] = CreateSprite(&template, coords[battlerPosition][0] + xSlide,
                                           coords[battlerPosition][1], 0);
    spriteIds[1] = CreateSprite(&template, coords[battlerPosition][0] + xSlide + ABILITY_POP_UP_POS_X_DIFF,
                                           coords[battlerPosition][1], 0);

    if (IsOnPlayerSide(battler))
    {
        gSprites[spriteIds[0]].sIsPlayerSide = TRUE;
        gSprites[spriteIds[1]].sIsPlayerSide = TRUE;
    }

    gSprites[spriteIds[1]].oam.tileNum += 32; // Second half of the pop up tiles.

    // Create only one instance, as it's only used for
    // tracking the SpriteSheet(s) and SpritePalette.
    if (!IsAnyAbilityPopUpActive())
        CreateTask(Task_FreeAbilityPopUpGfx, 5);

    gBattleStruct->battlerState[battler].activeAbilityPopUps = TRUE;

    gSprites[spriteIds[0]].sIsMain = TRUE;
    gSprites[spriteIds[0]].sBattlerId = battler;
    gSprites[spriteIds[1]].sBattlerId = battler;

    PrintBattlerOnAbilityPopUp(battler, spriteIds[0], spriteIds[1]);
    PrintAbilityOnAbilityPopUp(ability, spriteIds[0], spriteIds[1]);
}

void UpdateAbilityPopup(enum BattlerId battler)
{
    u8 *spriteIds = gBattleStruct->abilityPopUpSpriteIds[battler];
    enum Ability ability = (gBattleScripting.abilityPopupOverwrite) ? gBattleScripting.abilityPopupOverwrite
                                                           : gBattleMons[battler].ability;
    PrintAbilityOnAbilityPopUp(ability, spriteIds[0], spriteIds[1]);
}

static void SpriteCb_AbilityPopUp(struct Sprite *sprite)
{
    s16 *data = sprite->data;
    enum BattlerPosition battlerPosition = GetBattlerPosition(sBattlerId);
    u32 fullX = sprite->x + sprite->x2;
    u32 speed;

    switch (sState)
    {
    case APU_STATE_SLIDE_IN:
    {
        const s16 (*coords)[2] = IsDoubleBattle() ? sAbilityPopUpCoordsDoubles : sAbilityPopUpCoordsSingles;
        u32 xCoord = coords[battlerPosition][0];

        if (sIsMain && ++sTimer == 4)
            PlaySE(SE_BALL_TRAY_ENTER);

        if (!sIsMain)
            xCoord += ABILITY_POP_UP_POS_X_DIFF;

        if (fullX == xCoord)
        {
            sTimer = ABILITY_POP_UP_WAIT_FRAMES;
            sState = APU_STATE_IDLE;
            break;
        }

        speed = sIsPlayerSide ? ABILITY_POP_UP_POS_X_SPEED : -ABILITY_POP_UP_POS_X_SPEED;
        sprite->x2 += speed;
        break;
    }
    case APU_STATE_IDLE:
    {
        if (!sTimer || sAutoDestroy)
        {
            sState = APU_STATE_SLIDE_OUT;
            break;
        }

        if (!gBattleScripting.fixedPopup)
            sTimer--;

        break;
    }
    case APU_STATE_SLIDE_OUT:
    {
        if (fullX == sprite->x)
    {
            sState = APU_STATE_END;
            break;
    }

        speed = sIsPlayerSide ? -ABILITY_POP_UP_POS_X_SPEED : ABILITY_POP_UP_POS_X_SPEED;
        sprite->x2 += speed;
        break;
    }
    case APU_STATE_END:
    {
        if (sIsMain)
            gBattleStruct->battlerState[sBattlerId].activeAbilityPopUps = FALSE;

        DestroySprite(sprite);
        break;
    }
    }
}

void DestroyAbilityPopUp(enum BattlerId battler)
{
    if (gBattleStruct->battlerState[battler].activeAbilityPopUps)
    {
        gSprites[gBattleStruct->abilityPopUpSpriteIds[battler][0]].sAutoDestroy = TRUE;
        gSprites[gBattleStruct->abilityPopUpSpriteIds[battler][1]].sAutoDestroy = TRUE;
    }
}

static void Task_FreeAbilityPopUpGfx(u8 taskId)
{
    if (!IsAnyAbilityPopUpActive())
    {
        for (enum BattlerId battler = 0; battler < gBattlersCount; battler++)
        {
            if (IndexOfSpriteTileTag(TAG_ABILITY_POP_UP_PLAYER1 + battler) != 0xFF)
                FreeSpriteTilesByTag(TAG_ABILITY_POP_UP_PLAYER1 + battler);
        }
        FreeAbilityPopUpPal();
        DestroyTask(taskId);
    }
}

#undef sState
#undef sAutoDestroy
#undef sTimer
#undef sIsPlayerSide
#undef sBattlerId
#undef sIsMain

// last used ball

static const struct OamData sOamData_LastUsedBall =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = (B_LAST_USED_BALL_CYCLE == TRUE ? SPRITE_SHAPE(32x64) : SPRITE_SHAPE(32x32)),
    .x = 0,
    .matrixNum = 0,
    .size = (B_LAST_USED_BALL_CYCLE == TRUE ? SPRITE_SIZE(32x64) : SPRITE_SIZE(32x32)),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sSpriteTemplate_LastUsedBallWindow =
{
    .tileTag = TAG_LAST_BALL_WINDOW,
    .paletteTag = TAG_ABILITY_POP_UP,
    .oam = &sOamData_LastUsedBall,
    .callback = SpriteCB_LastUsedBallWin
};

#define MOVE_INFO_WINDOW_TAG 0xE722

static const struct OamData sOamData_MoveInfoWindow =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sSpriteTemplate_MoveInfoWindow =
{
    .tileTag = MOVE_INFO_WINDOW_TAG,
    .paletteTag = TAG_ABILITY_POP_UP,
    .oam = &sOamData_MoveInfoWindow,
    .callback = SpriteCB_MoveInfoWin
};

static const u8 ALIGNED(4) sLastUsedBallWindowGfx[] = INCBIN_U8("graphics/battle_interface/gen4/last_used_ball_r_cycle.4bpp");
static struct SpriteSheet GetLastUsedBallWindowSpriteSheet(void)
{
    return (struct SpriteSheet){ sLastUsedBallWindowGfx, sizeof(sLastUsedBallWindowGfx), TAG_LAST_BALL_WINDOW };
}

#if B_MOVE_DESCRIPTION_BUTTON == R_BUTTON
static const u8 sMoveInfoWindowGfx[] = INCBIN_U8("graphics/battle_interface/move_info_window_r.4bpp");
#elif B_MOVE_DESCRIPTION_BUTTON == L_BUTTON
static const u8 sMoveInfoWindowGfx[] = INCBIN_U8("graphics/battle_interface/move_info_window_l.4bpp");
#else
static const u8 sMoveInfoWindowGfx[] = INCBIN_U8("graphics/battle_interface/move_info_window_start.4bpp");
#endif

static const struct SpriteSheet sSpriteSheet_MoveInfoWindow =
{
    sMoveInfoWindowGfx, sizeof(sMoveInfoWindowGfx), MOVE_INFO_WINDOW_TAG
};

#define LAST_USED_BALL_X_F    14
#define LAST_USED_BALL_X_0    -14
#define LAST_USED_BALL_Y      ((IsDoubleBattle()) ? 78 : 68)
#define LAST_USED_BALL_Y_BNC  ((IsDoubleBattle()) ? 76 : 66)

#define LAST_BALL_WIN_X_F       (LAST_USED_BALL_X_F - 0)
#define LAST_BALL_WIN_X_0       (LAST_USED_BALL_X_0 - 0)
#define LAST_USED_WIN_Y         (LAST_USED_BALL_Y - 8)

#define sHide  data[0]
#define sTimer  data[1]
#define sMoving data[2]
#define sBounce data[3] // 0 = Bounce down; 1 = Bounce up

#define sState     data[0]
#define sSameBall  data[1]

bool32 CanThrowLastUsedBall(void)
{
    if (B_LAST_USED_BALL == FALSE)
        return FALSE;
    if (gSaveblock3.challengeSettings.ballPrompt)
        return FALSE;
    if (!CanThrowBall())
        return FALSE;
    if (gBattleTypeFlags & (BATTLE_TYPE_TRAINER | BATTLE_TYPE_FRONTIER))
        return FALSE;
    if (!CheckBagHasItem(gBallToDisplay, 1))
        return FALSE;

    return TRUE;
}

void TryAddLastUsedBallItemSprites(void)
{
    if (B_LAST_USED_BALL == FALSE)
        return;
    if (gSaveblock3.challengeSettings.ballPrompt)
        return;
    if (gLastThrownBall == 0
      || (gLastThrownBall != 0 && !CheckBagHasItem(gLastThrownBall, 1)))
    {
        // we're out of the last used ball, so just set it to the first ball in the bag
        u16 firstBall;

        // we have to compact the bag first bc it is typically only compacted when you open it
        CompactItemsInBagPocket(POCKET_POKE_BALLS);

        firstBall = GetBagItemId(POCKET_POKE_BALLS, 0);
        if (firstBall > ITEM_NONE)
            gBallToDisplay = firstBall;
    }

    if (!CanThrowLastUsedBall())
        return;

    // ball
    if (gBattleStruct->ballSpriteIds[0] == MAX_SPRITES)
    {
        gBattleStruct->ballSpriteIds[0] = AddItemIconSprite(102, 102, gBallToDisplay);
        gSprites[gBattleStruct->ballSpriteIds[0]].x = LAST_USED_BALL_X_0;
        gSprites[gBattleStruct->ballSpriteIds[0]].y = LAST_USED_BALL_Y;
        gSprites[gBattleStruct->ballSpriteIds[0]].sHide = FALSE;
        gLastUsedBallMenuPresent = TRUE;
        gSprites[gBattleStruct->ballSpriteIds[0]].callback = SpriteCB_LastUsedBall;
    }

    // window
    { struct SpritePalette pal = GetAbilityPopUpSpritePal(); LoadSpritePalette(&pal); }
    if (GetSpriteTileStartByTag(TAG_LAST_BALL_WINDOW) == 0xFFFF)
    {
        struct SpriteSheet ballSheet = GetLastUsedBallWindowSpriteSheet();
        LoadSpriteSheet(&ballSheet);
        RecolorTabWhitesForDarkUi(TAG_LAST_BALL_WINDOW, ballSheet.size, sTabWhites_LastUsedBall, ARRAY_COUNT(sTabWhites_LastUsedBall));
    }

    if (gBattleStruct->ballSpriteIds[1] == MAX_SPRITES)
    {
        gBattleStruct->ballSpriteIds[1] = CreateSprite(&sSpriteTemplate_LastUsedBallWindow,
                                                       LAST_BALL_WIN_X_0,
                                                       LAST_USED_WIN_Y, 5);
        gSprites[gBattleStruct->ballSpriteIds[1]].sHide = FALSE;
        gSprites[gBattleStruct->moveInfoSpriteId].sHide = TRUE;
        gLastUsedBallMenuPresent = TRUE;
    }
    if (B_LAST_USED_BALL_CYCLE == TRUE)
        ArrowsChangeColorLastBallCycle(0); //Default the arrows to be invisible
}

static void DestroyLastUsedBallWinGfx(struct Sprite *sprite)
{
    FreeSpriteTilesByTag(TAG_LAST_BALL_WINDOW);
    FreeAbilityPopUpPal();
    DestroySprite(sprite);
    gBattleStruct->ballSpriteIds[1] = MAX_SPRITES;
}

static void DestroyLastUsedBallGfx(struct Sprite *sprite)
{
    FreeSpriteTilesByTag(102);
    FreeSpritePaletteByTag(102);
    DestroySprite(sprite);
    gBattleStruct->ballSpriteIds[0] = MAX_SPRITES;
}

void TryToAddMoveInfoWindow(void)
{
    if (!B_SHOW_MOVE_DESCRIPTION)
        return;

    if (B_MOVE_DESCRIPTION_BUTTON == L_BUTTON && gSaveBlock2Ptr->optionsButtonMode == OPTIONS_BUTTON_MODE_L_EQUALS_A)
        return;

    { struct SpritePalette pal = GetAbilityPopUpSpritePal(); LoadSpritePalette(&pal); }
    if (GetSpriteTileStartByTag(MOVE_INFO_WINDOW_TAG) == 0xFFFF)
    {
        LoadSpriteSheet(&sSpriteSheet_MoveInfoWindow);
        RecolorTabWhitesForDarkUi(MOVE_INFO_WINDOW_TAG, sSpriteSheet_MoveInfoWindow.size, sTabWhites_MoveInfo, ARRAY_COUNT(sTabWhites_MoveInfo));
    }

    if (gBattleStruct->moveInfoSpriteId == MAX_SPRITES)
    {
        gBattleStruct->moveInfoSpriteId = CreateSprite(&sSpriteTemplate_MoveInfoWindow, LAST_BALL_WIN_X_0, LAST_USED_WIN_Y + 32, 6);
        gSprites[gBattleStruct->moveInfoSpriteId].sHide = FALSE;
    }
}

void TryToHideMoveInfoWindow(void)
{
    gSprites[gBattleStruct->moveInfoSpriteId].sHide = TRUE;
}

static void DestroyMoveInfoWinGfx(struct Sprite *sprite)
{
    FreeSpriteTilesByTag(MOVE_INFO_WINDOW_TAG);
    FreeAbilityPopUpPal();
    DestroySprite(sprite);
    gBattleStruct->moveInfoSpriteId = MAX_SPRITES;
}

static void SpriteCB_LastUsedBallWin(struct Sprite *sprite)
{
    if (sprite->sHide)
    {
        if (sprite->x != LAST_BALL_WIN_X_0)
            sprite->x--;

        if (sprite->x == LAST_BALL_WIN_X_0)
            DestroyLastUsedBallWinGfx(sprite);
    }
    else
    {
        if (sprite->x != LAST_BALL_WIN_X_F)
            sprite->x++;
    }
}

static void SpriteCB_LastUsedBall(struct Sprite *sprite)
{
    if (sprite->sHide)
    {
        if (sprite->y < LAST_USED_BALL_Y) // Used to recover from an incomplete bounce before hiding the window
            sprite->y++;

        if (sprite->x != LAST_USED_BALL_X_0)
            sprite->x--;

        if (sprite->x == LAST_USED_BALL_X_0)
            DestroyLastUsedBallGfx(sprite);
    }
    else
    {
        if (sprite->x != LAST_USED_BALL_X_F)
            sprite->x++;
    }
}

static void SpriteCB_MoveInfoWin(struct Sprite *sprite)
{
    if (sprite->sHide)
    {
        if (sprite->x != LAST_BALL_WIN_X_0)
            sprite->x--;

        if (sprite->x == LAST_BALL_WIN_X_0)
            DestroyMoveInfoWinGfx(sprite);
    }
    else
    {
        if (sprite->x != LAST_BALL_WIN_X_F)
            sprite->x++;
    }
}

static void TryHideOrRestoreLastUsedBall(u8 caseId)
{
    if (B_LAST_USED_BALL == FALSE)
        return;
    if (gSaveblock3.challengeSettings.ballPrompt)
        return;
    if (gBattleStruct->ballSpriteIds[0] == MAX_SPRITES)
        return;

    switch (caseId)
    {
    case 0: // hide
        if (gBattleStruct->ballSpriteIds[0] != MAX_SPRITES)
            gSprites[gBattleStruct->ballSpriteIds[0]].sHide = TRUE;
        if (gBattleStruct->ballSpriteIds[1] != MAX_SPRITES)
            gSprites[gBattleStruct->ballSpriteIds[1]].sHide = TRUE;
        gLastUsedBallMenuPresent = FALSE;
        break;
    case 1: // restore
        if (gBattleStruct->ballSpriteIds[0] != MAX_SPRITES)
            gSprites[gBattleStruct->ballSpriteIds[0]].sHide = FALSE;
        if (gBattleStruct->ballSpriteIds[1] != MAX_SPRITES)
            gSprites[gBattleStruct->ballSpriteIds[1]].sHide = FALSE;
        gLastUsedBallMenuPresent = TRUE;
        break;
    }
    if (B_LAST_USED_BALL_CYCLE == TRUE)
        ArrowsChangeColorLastBallCycle(0); //Default the arrows to be invisible
}

void TryHideLastUsedBall(void)
{
    if (B_LAST_USED_BALL_BUTTON == L_BUTTON && gSaveBlock2Ptr->optionsButtonMode == OPTIONS_BUTTON_MODE_L_EQUALS_A)
        return;

    if (B_LAST_USED_BALL == TRUE)
        TryHideOrRestoreLastUsedBall(0);
}

void TryRestoreLastUsedBall(void)
{
    if (B_LAST_USED_BALL == FALSE)
        return;

    if (B_LAST_USED_BALL_BUTTON == L_BUTTON && gSaveBlock2Ptr->optionsButtonMode == OPTIONS_BUTTON_MODE_L_EQUALS_A)
        return;

    if (gBattleStruct->ballSpriteIds[0] != MAX_SPRITES)
        TryHideOrRestoreLastUsedBall(1);
    else
        TryAddLastUsedBallItemSprites();
}

static void SpriteCB_LastUsedBallBounce(struct Sprite *sprite)
{
    if ((sprite->sTimer++ % 4) != 0)  // Change the image every 4 frame
        return;
    if (sprite->sBounce)
    {
        if (sprite->y > LAST_USED_BALL_Y_BNC)
            sprite->y--;
        else
            sprite->sMoving = FALSE;
    }
    else
    {
        if (sprite->y < LAST_USED_BALL_Y)
            sprite->y++;
        else
            sprite->sMoving = FALSE;
    }
}

static void Task_BounceBall(u8 taskId)
{
    struct Sprite *sprite = &gSprites[gBattleStruct->ballSpriteIds[0]];
    struct Task *task = &gTasks[taskId];
    switch (task->sState)
    {
    case 0:  // Bounce up
        sprite->sBounce = TRUE;
        sprite->sMoving = TRUE;
        sprite->callback = SpriteCB_LastUsedBallBounce;
        if (task->sSameBall)
            task->sState = 3;
        else
            task->sState = 1;
        break;
    case 1:  // Destroy Icon
        if (!sprite->sMoving)
        {
            DestroyLastUsedBallGfx(sprite);
            task->sState++;
        }  // Passthrough
    case 2: //Create New Icon
        if (!sprite->inUse)
        {
            gBattleStruct->ballSpriteIds[0] = AddItemIconSprite(102, 102, gBallToDisplay);
            gSprites[gBattleStruct->ballSpriteIds[0]].x = LAST_USED_BALL_X_F;
            gSprites[gBattleStruct->ballSpriteIds[0]].y = LAST_USED_BALL_Y_BNC;
            sprite = &gSprites[gBattleStruct->ballSpriteIds[0]];
            task->sState++;
        }  // Fallthrough
    case 3: // Bounce Down
        if (!sprite->sMoving)
        {
            sprite->sBounce = FALSE;
            sprite->sMoving = TRUE;
            sprite->callback = SpriteCB_LastUsedBallBounce; //Show and bounce down
            task->sState++;
        }
        break;
    case 4:  // Destroy Task
        if (!sprite->sMoving)
        {
            sprite->callback = SpriteCB_LastUsedBall;
            DestroyTask(taskId);
        }
    }
    if (!gLastUsedBallMenuPresent)
    {
        // Used to check if the R button was released before the animation was complete
        sprite->callback = SpriteCB_LastUsedBall;
        DestroyTask(taskId);
    }
}

void SwapBallToDisplay(bool32 sameBall)
{
    u8 taskId;
    taskId = CreateTask(Task_BounceBall, 10);
    gTasks[taskId].sSameBall = sameBall;
}

void ArrowsChangeColorLastBallCycle(bool32 showArrows)
{
#if B_LAST_USED_BALL == TRUE && B_LAST_USED_BALL_CYCLE == TRUE
    u16 paletteNum = 16 + gSprites[gBattleStruct->ballSpriteIds[1]].oam.paletteNum;
    struct PlttData *defaultPlttArrow;
    struct PlttData *defaultPlttOutline;
    struct PlttData *pltArrow;
    struct PlttData *pltOutline;
    if (gBattleStruct->ballSpriteIds[1] == MAX_SPRITES)
        return;
    paletteNum *= 16;
    pltArrow = (struct PlttData *)&gPlttBufferFaded[paletteNum + 11];  // Arrow color is in idx 11
    pltOutline = (struct PlttData *)&gPlttBufferFaded[paletteNum + 10];  // Arrow outline is in idx 10
    if (!showArrows) //Make invisible
    {
        defaultPlttArrow = (struct PlttData *)&GetAbilityPopUpPal()[13];  // Background color is idx 13
        pltArrow->r = defaultPlttArrow->r;
        pltArrow->g = defaultPlttArrow->g;
        pltArrow->b = defaultPlttArrow->b;
        pltOutline->r = defaultPlttArrow->r;
        pltOutline->g = defaultPlttArrow->g;
        pltOutline->b = defaultPlttArrow->b;
    }
    else // Make gray
    {
        defaultPlttArrow = (struct PlttData *)&GetAbilityPopUpPal()[11];  // Grey color is idx 11
        defaultPlttOutline = (struct PlttData *)&GetAbilityPopUpPal()[10];  //Light grey color for outline is idx 10
        pltArrow->r = defaultPlttArrow->r;
        pltArrow->g = defaultPlttArrow->g;
        pltArrow->b = defaultPlttArrow->b;
        pltOutline->r = defaultPlttOutline->r;
        pltOutline->g = defaultPlttOutline->g;
        pltOutline->b = defaultPlttOutline->b;
    }
#endif
}

void CategoryIcons_LoadSpritesGfx(void)
{
    LoadCompressedSpriteSheet(&gSpriteSheet_CategoryIcons);
    LoadSpritePalette(&gSpritePal_CategoryIcons);
}

static void FreeAbilityPopUpPal()
{
    if (GetSpriteTileStartByTag(TAG_LAST_BALL_WINDOW) == 0xFFFF && GetSpriteTileStartByTag(MOVE_INFO_WINDOW_TAG) == 0xFFFF && !IsAnyAbilityPopUpActive())
        FreeSpritePaletteByTag(TAG_ABILITY_POP_UP);
}
