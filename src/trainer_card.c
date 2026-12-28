#include "global.h"
#include "scanline_effect.h"
#include "palette.h"
#include "task.h"
#include "main.h"
#include "window.h"
#include "malloc.h"
#include "link.h"
#include "bg.h"
#include "sound.h"
#include "frontier_pass.h"
#include "overworld.h"
#include "menu.h"
#include "text_window.h"
#include "text.h"
#include "event_data.h"
#include "easy_chat.h"
#include "money.h"
#include "mom_savings.h"
#include "strings.h"
#include "string_util.h"
#include "trainer_card.h"
#include "ui_kit.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "pokedex.h"
#include "pokemon_icon.h"
#include "graphics.h"
#include "pokemon_icon.h"
#include "trainer_pokemon_sprites.h"
#include "contest_util.h"
#include "decompress.h"
#include "constants/songs.h"
#include "constants/game_stat.h"
#include "constants/battle_frontier.h"
#include "constants/rgb.h"
#include "constants/trainers.h"
#include "constants/union_room.h"

#define NUM_BADGES_FRONT    8
#define NUM_BADGES_EXTRA    8

// The card is one window of the UI kit on BG 0, which the flip squashes; the
// picture of the Trainer and the badges are tiles of BG 3 over it.
#define PAL_CARD            0
#define PAL_BADGES_FRONT    3
#define PAL_BADGES_EXTRA    6
#define PAL_PIC             8
#define CARD_WINDOW_TILES   (30 * 20)
#define BADGE_TILE          (1 + CARD_WINDOW_TILES + 9)
#define BADGE_TILES_SIZE    (0x80 * NUM_BADGES)
#define PIC_BASE_BLOCK      (BADGE_TILE + BADGE_TILES_SIZE / TILE_SIZE_4BPP + 6)

#define ROW_X               4
#define ROW_LABEL_WIDTH     54
#define ROW_Y               20
#define ROW_HEIGHT          17
#define PANEL_X             164
#define PANEL_BOTTOM        109
#define BALL_X              201
#define BALL_Y              64
#define BALL_RADIUS         38
#define BACK_ROW_Y          20
#define BACK_ROW_HEIGHT     14
#define FRONT_BADGE_ROW     15
#define EXTRA_BADGE_ROW     12

enum {
    WIN_MSG,
    WIN_TRAINER_PIC,
    WIN_CARD,
};

struct TrainerCardData
{
    u8 mainState;
    u8 flipDrawState;
    u8 bgPalLoadState;
    bool8 isLink;
    u8 timeColonBlinkTimer;
    bool8 timeColonInvisible;
    bool8 onBack;
    bool8 allowDMACopy;
    bool8 timeColonNeedDraw;
    u8 badgeCount[NUM_BADGES];
    u8 easyChatProfile[TRAINER_CARD_PROFILE_LENGTH][13];
    s8 flipBlendY;
    u8 cardType;
    u16 blendColor;
    MainCallback callback2;
    struct TrainerCard trainerCard;
    u8 badgeTiles[BADGE_TILES_SIZE];
    u16 cardTop;
    u8 language;
};

// EWRAM
EWRAM_DATA struct TrainerCard gTrainerCards[4] = {0};
EWRAM_DATA static struct TrainerCardData *sData = NULL;
static EWRAM_DATA u8 sMonIconSpriteIds[PARTY_SIZE] = {};

//this file's functions
static void VblankCb_TrainerCard(void);
static void HblankCb_TrainerCard(void);
static void BlinkTimeColon(void);
static void CB2_TrainerCard(void);
static void CloseTrainerCard(u8 task);
static void DrawCardFace(bool32 back);
static void CreateTrainerCardTrainerPic(void);
static void DrawBadges(bool32 back);
static void DrawTimeRow(void);
static void FlipTrainerCard(void);
static bool8 IsCardFlipTaskActive(void);
static void CB2_InitTrainerCard(void);
static u32 GetCappedGameStat(u8 statId, u32 maxValue);
static bool8 HasAllFrontierSymbols(void);
#if !IS_HNS
static u8 GetRubyTrainerStars(struct TrainerCard *);
#endif
static u16 GetCaughtMonsCount(void);
static void SetPlayerCardData(struct TrainerCard *, u8);
static void TrainerCard_GenerateCardForPlayer(struct TrainerCard *);
static u8 VersionToCardType(enum GameVersion);
static void SetDataFromTrainerCard(void);
static void InitGpuRegs(void);
static void ResetGpuRegs(void);
static void InitBgsAndWindows(void);
static void SetTrainerCardCb2(void);
static void SetUpTrainerCardTask(void);
static void InitTrainerCardData(void);
static u8 GetSetCardType(void);
static u8 SetCardBgsAndPals(void);
static void Task_DoCardFlipTask(u8);
static bool8 Task_BeginCardFlip(struct Task *task);
static bool8 Task_AnimateCardFlipDown(struct Task *task);
static bool8 Task_DrawFlippedCardSide(struct Task *task);
static bool8 Task_SetCardFlipped(struct Task *task);
static bool8 Task_AnimateCardFlipUp(struct Task *task);
static bool8 Task_EndCardFlip(struct Task *task);
static void UpdateCardFlipRegs(u16);
static void UpdateTrainerCardMonIcons(void);
static void DestroyTrainerCardMonIcons(void);

static const u16 sHnsTrainerCardBronze_Pal[] = INCBIN_U16("graphics/trainer_card/hns/bronze.gbapal");
static const u16 sHnsTrainerCardCopper_Pal[] = INCBIN_U16("graphics/trainer_card/hns/copper.gbapal");
static const u16 sHnsTrainerCardSilver_Pal[] = INCBIN_U16("graphics/trainer_card/hns/silver.gbapal");
static const u16 sHnsTrainerCardGold_Pal[]   = INCBIN_U16("graphics/trainer_card/hns/gold.gbapal");
static const u32 sHnsTrainerCardBadgesCombined_Gfx[] = INCBIN_U32("graphics/trainer_card/hns/combined_badges.4bpp.smol");
static const u16 sHnsTrainerCardBadges_Pal[] = INCGFX_U16("graphics/trainer_card/badges.png", ".gbapal");
static const u16 sKantoTrainerCardBadges_Pal[] = INCGFX_U16("graphics/trainer_card/frlg/badges.png", ".gbapal");

// The tier of the card, by the stars: entry 13 of the palette of the art it had.
static const u16 *const sCardTierPals[] =
{
    gHnsTrainerCardGreen_Pal,  // Default (0 stars)
    sHnsTrainerCardBronze_Pal, // 1 star
    sHnsTrainerCardCopper_Pal, // 2 stars
    sHnsTrainerCardSilver_Pal, // 3 stars
    sHnsTrainerCardGold_Pal,   // 4 stars
};

static const struct BgTemplate sTrainerCardBgTemplates[3] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 27,
        .screenSize = 2,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 2,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
};

static const struct WindowTemplate sTrainerCardWindowTemplates[] =
{
    [WIN_MSG] = {
        .bg = 1,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 27,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 0x253,
    },
    [WIN_TRAINER_PIC] = {
        .bg = 3,
        .tilemapLeft = 21,
        .tilemapTop = 4,
        .width = 9,
        .height = 10,
        .paletteNum = PAL_PIC,
        .baseBlock = PIC_BASE_BLOCK,
    },
    [WIN_CARD] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 20,
        .paletteNum = PAL_CARD,
        .baseBlock = 1,
    },
    DUMMY_WIN_TEMPLATE
};

static const u8 sTrainerPicOffset[GENDER_COUNT][2] =
{
    [MALE]   = {1, 0},
    [FEMALE] = {1, 0},
};

static const u8 sTrainerPicFacilityClass[][GENDER_COUNT] =
{
    [CARD_TYPE_FRLG] =
    {
        [MALE]   = FACILITY_CLASS_RED,
        [FEMALE] = FACILITY_CLASS_LEAF
    },
    [CARD_TYPE_RS] =
    {
        [MALE]   = FACILITY_CLASS_RS_BRENDAN,
        [FEMALE] = FACILITY_CLASS_RS_MAY
    },
    [CARD_TYPE_EMERALD] =
    {
        [MALE]   = FACILITY_CLASS_BRENDAN,
        [FEMALE] = FACILITY_CLASS_MAY
    },
    [CARD_TYPE_HNS] =
    {
        [MALE]   = FACILITY_CLASS_GOLD_HNS,
        [FEMALE] = FACILITY_CLASS_KRIS_HNS
    },
};

static bool8 (*const sTrainerCardFlipTasks[])(struct Task *) =
{
    Task_BeginCardFlip,
    Task_AnimateCardFlipDown,
    Task_DrawFlippedCardSide,
    Task_SetCardFlipped,
    Task_AnimateCardFlipUp,
    Task_EndCardFlip,
};

static void VblankCb_TrainerCard(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    BlinkTimeColon();
    if (sData->allowDMACopy)
        DmaCopy16(3, &gScanlineEffectRegBuffers[0], &gScanlineEffectRegBuffers[1], 0x140);
}

static void HblankCb_TrainerCard(void)
{
    u16 backup;
    u16 bgVOffset;

    backup = REG_IME;
    REG_IME = 0;
    bgVOffset = gScanlineEffectRegBuffers[1][REG_VCOUNT & 0xFF];
    REG_BG0VOFS = bgVOffset;
    REG_IME = backup;
}

static void CB2_TrainerCard(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void CloseTrainerCard(u8 taskId)
{
    SetMainCallback2(sData->callback2);
    FreeAllWindowBuffers();
    FREE_AND_SET_NULL(sData);
    DestroyTask(taskId);
}

// States for Task_TrainerCard. Skips the initial states, which are done once in order
#define STATE_HANDLE_INPUT_FRONT  10
#define STATE_HANDLE_INPUT_BACK   11
#define STATE_WAIT_FLIP_TO_BACK   12
#define STATE_WAIT_FLIP_TO_FRONT  13
#define STATE_CLOSE_CARD          14
#define STATE_WAIT_LINK_PARTNER   15
#define STATE_CLOSE_CARD_LINK     16

static void Task_TrainerCard(u8 taskId)
{
    switch (sData->mainState)
    {
    // Draw card initially
    case 0:
        if (!IsDma3ManagerBusyWithBgCopy())
            sData->mainState++;
        break;
    case 1:
        DrawCardFace(FALSE);
        sData->mainState++;
        break;
    case 2:
        sData->mainState++;
        break;
    case 3:
        FillWindowPixelBuffer(WIN_TRAINER_PIC, PIXEL_FILL(0));
        CreateTrainerCardTrainerPic();
        PutWindowTilemap(WIN_TRAINER_PIC);
        CopyWindowToVram(WIN_TRAINER_PIC, COPYWIN_FULL);
        sData->mainState++;
        break;
    case 4:
    case 5:
        sData->mainState++;
        break;
    case 6:
        DrawBadges(FALSE);
        sData->mainState++;
        break;
    // Fade in
    case 7:
        if (gWirelessCommType == 1 && gReceivedRemoteLinkPlayers == TRUE)
        {
            LoadWirelessStatusIndicatorSpriteGfx();
            CreateWirelessStatusIndicatorSprite(DISPLAY_WIDTH - 10, DISPLAY_HEIGHT - 10);
        }
        BlendPalettes(PALETTES_ALL, 16, sData->blendColor);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, sData->blendColor);
        SetVBlankCallback(VblankCb_TrainerCard);
        sData->mainState++;
        break;
    case 8:
        if (!UpdatePaletteFade() && !IsDma3ManagerBusyWithBgCopy())
        {
            PlaySE(SE_RG_CARD_OPEN);
            sData->mainState = STATE_HANDLE_INPUT_FRONT;
        }
        break;
    case 9:
        if (!IsSEPlaying())
            sData->mainState++;
        break;
    case STATE_HANDLE_INPUT_FRONT:
        // Blink the : in play time
        if (!gReceivedRemoteLinkPlayers && sData->timeColonNeedDraw)
        {
            DrawTimeRow();
            CopyWindowToVram(WIN_CARD, COPYWIN_GFX);
            sData->timeColonNeedDraw = FALSE;
        }
        if (JOY_NEW(A_BUTTON))
        {
            FlipTrainerCard();
            PlaySE(SE_RG_CARD_FLIP);
            sData->mainState = STATE_WAIT_FLIP_TO_BACK;
        }
        else if (JOY_NEW(B_BUTTON))
        {
            if (gReceivedRemoteLinkPlayers && sData->isLink && InUnionRoom() == TRUE)
            {
                sData->mainState = STATE_WAIT_LINK_PARTNER;
            }
            else
            {
                BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, sData->blendColor);
                sData->mainState = STATE_CLOSE_CARD;
            }
        }
        break;
    case STATE_WAIT_FLIP_TO_BACK:
        if (IsCardFlipTaskActive() && Overworld_IsRecvQueueAtMax() != TRUE)
        {
            UpdateTrainerCardMonIcons();
            PlaySE(SE_RG_CARD_OPEN);
            sData->mainState = STATE_HANDLE_INPUT_BACK;
        }
        break;
    case STATE_HANDLE_INPUT_BACK:
        if (JOY_NEW(B_BUTTON))
        {
            if (gReceivedRemoteLinkPlayers && sData->isLink && InUnionRoom() == TRUE)
            {
                sData->mainState = STATE_WAIT_LINK_PARTNER;
            }
            else if (gReceivedRemoteLinkPlayers)
            {
                BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, sData->blendColor);
                sData->mainState = STATE_CLOSE_CARD;
            }
            else
            {
                DestroyTrainerCardMonIcons();
                FlipTrainerCard();
                sData->mainState = STATE_WAIT_FLIP_TO_FRONT;
                PlaySE(SE_RG_CARD_FLIP);
            }
        }
        else if (JOY_NEW(A_BUTTON))
        {
           if (gReceivedRemoteLinkPlayers && sData->isLink && InUnionRoom() == TRUE)
           {
               sData->mainState = STATE_WAIT_LINK_PARTNER;
           }
           else
           {
               BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, sData->blendColor);
               sData->mainState = STATE_CLOSE_CARD;
           }
        }
        break;
    case STATE_WAIT_LINK_PARTNER:
        SetCloseLinkCallback();
        DrawDialogueFrame(WIN_MSG, TRUE);
        AddTextPrinterParameterized(WIN_MSG, FONT_NORMAL, gText_WaitingTrainerFinishReading, 0, 1, 255, 0);
        CopyWindowToVram(WIN_MSG, COPYWIN_FULL);
        sData->mainState = STATE_CLOSE_CARD_LINK;
        break;
    case STATE_CLOSE_CARD_LINK:
        if (!gReceivedRemoteLinkPlayers)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, sData->blendColor);
            sData->mainState = STATE_CLOSE_CARD;
        }
        break;
    case STATE_CLOSE_CARD:
        if (!UpdatePaletteFade())
            CloseTrainerCard(taskId);
        break;
    case STATE_WAIT_FLIP_TO_FRONT:
        if (IsCardFlipTaskActive() && Overworld_IsRecvQueueAtMax() != TRUE)
        {
            sData->mainState = STATE_HANDLE_INPUT_FRONT;
            PlaySE(SE_RG_CARD_OPEN);
        }
        break;
   }
}

static void CB2_InitTrainerCard(void)
{
    switch (gMain.state)
    {
    case 0:
        ResetGpuRegs();
        SetUpTrainerCardTask();
        gMain.state++;
        break;
    case 1:
        DmaClear32(3, (void *)OAM, OAM_SIZE);
        gMain.state++;
        break;
    case 2:
        if (!sData->blendColor)
            DmaClear16(3, (void *)PLTT, PLTT_SIZE);
        gMain.state++;
        break;
    case 3:
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetPaletteFade();
        gMain.state++;
    case 4:
        InitBgsAndWindows();
        gMain.state++;
        break;
    case 5:
        InitGpuRegs();
        gMain.state++;
        break;
    case 6:
        if (SetCardBgsAndPals() == TRUE)
            gMain.state++;
        break;
    default:
        SetTrainerCardCb2();
        break;
    }
}

static u32 GetCappedGameStat(u8 statId, u32 maxValue)
{
    u32 statValue = GetGameStat(statId);

    return min(maxValue, statValue);
}

static bool8 HasAllFrontierSymbols(void)
{
    u8 i;
    for (i = 0; i < NUM_FRONTIER_FACILITIES; i++)
    {
        if (!FlagGet(FLAG_SYS_TOWER_SILVER + 2 * i) || !FlagGet(FLAG_SYS_TOWER_GOLD + 2 * i))
            return FALSE;
    }
    return TRUE;
}

u32 CountPlayerTrainerStars(void)
{
    u8 stars = 0;

    if (GetGameStat(GAME_STAT_ENTERED_HOF))
        stars++;
    if (HasAllRegionalMons())
        stars++;
    if (CountPlayerMuseumPaintings() >= CONTEST_CATEGORIES_COUNT)
        stars++;
    if (HasAllFrontierSymbols())
        stars++;

    return stars;
}

#if IS_HNS
static u8 GetHnSTrainerStars(struct TrainerCard *trainerCard)
{
    u8 stars = 0;

    if (FlagGet(FLAG_IS_CHAMPION))
        stars++;
    if (trainerCard->caughtAllHoenn)
        stars++;
    if (FlagGet(TRAINER_FLAGS_START + TRAINER_RED_HNS))
        stars++;
    if (FlagGet(FLAG_IS_KANTO_CHAMPION))
        stars++;

    return stars;
}
#endif

#if !IS_HNS
static u8 GetRubyTrainerStars(struct TrainerCard *trainerCard)
{
    u8 stars = 0;

    if (trainerCard->hofDebutHours || trainerCard->hofDebutMinutes || trainerCard->hofDebutSeconds)
        stars++;
    if (trainerCard->caughtAllHoenn)
        stars++;
    if (trainerCard->battleTowerStraightWins > 49)
        stars++;
    if (trainerCard->hasAllPaintings)
        stars++;

    return stars;
}
#endif

static void SetPlayerCardData(struct TrainerCard *trainerCard, u8 cardType)
{
    u32 playTime;
    u8 i;

    trainerCard->gender = gSaveBlock2Ptr->playerGender;
    trainerCard->playTimeHours = gSaveBlock2Ptr->playTimeHours;
    trainerCard->playTimeMinutes = gSaveBlock2Ptr->playTimeMinutes;

    playTime = GetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME);
    if (!GetGameStat(GAME_STAT_ENTERED_HOF))
        playTime = 0;

    trainerCard->hofDebutHours = playTime >> 16;
    trainerCard->hofDebutMinutes = (playTime >> 8) & 0xFF;
    trainerCard->hofDebutSeconds = playTime & 0xFF;
    if ((playTime >> 16) > 999)
    {
        trainerCard->hofDebutHours = 999;
        trainerCard->hofDebutMinutes = 59;
        trainerCard->hofDebutSeconds = 59;
    }

    trainerCard->hasPokedex = FlagGet(FLAG_SYS_POKEDEX_GET);
    trainerCard->caughtAllHoenn = HasAllRegionalMons();
    trainerCard->caughtMonsCount = GetCaughtMonsCount();

    trainerCard->trainerId = (gSaveBlock2Ptr->playerTrainerId[1] << 8) | gSaveBlock2Ptr->playerTrainerId[0];

    trainerCard->linkBattleWins = GetCappedGameStat(GAME_STAT_LINK_BATTLE_WINS, 9999);
    trainerCard->linkBattleLosses = GetCappedGameStat(GAME_STAT_LINK_BATTLE_LOSSES, 9999);

    trainerCard->pokemonTrades = GetCappedGameStat(GAME_STAT_POKEMON_TRADES, 0xFFFF);

    trainerCard->money = GetMoney(&gSaveBlock1Ptr->money);

    for (i = 0; i < TRAINER_CARD_PROFILE_LENGTH; i++)
        trainerCard->easyChatProfile[i] = gSaveBlock1Ptr->easyChatProfile[i];

    StringCopy(trainerCard->playerName, gSaveBlock2Ptr->playerName);

    switch (cardType)
    {
    case CARD_TYPE_EMERALD:
    case CARD_TYPE_HNS:
        trainerCard->battleTowerWins = 0;
        trainerCard->battleTowerStraightWins = 0;
    // Seems like GF got CARD_TYPE_FRLG and CARD_TYPE_RS wrong.
    case CARD_TYPE_FRLG:
        trainerCard->contestsWithFriends = GetCappedGameStat(GAME_STAT_WON_LINK_CONTEST, 999);
        trainerCard->pokeblocksWithFriends = GetCappedGameStat(GAME_STAT_POKEBLOCKS_WITH_FRIENDS, 0xFFFF);
        if (CountPlayerMuseumPaintings() >= CONTEST_CATEGORIES_COUNT)
            trainerCard->hasAllPaintings = TRUE;
#if IS_HNS
        trainerCard->stars = GetHnSTrainerStars(trainerCard);
#else
        trainerCard->stars = GetRubyTrainerStars(trainerCard);
#endif
        break;
    case CARD_TYPE_RS:
        trainerCard->battleTowerWins = 0;
        trainerCard->battleTowerStraightWins = 0;
        trainerCard->contestsWithFriends = 0;
        trainerCard->pokeblocksWithFriends = 0;
        trainerCard->hasAllPaintings = 0;
        trainerCard->stars = 0;
        break;
    }
}

static void TrainerCard_GenerateCardForPlayer(struct TrainerCard *trainerCard)
{
    memset(trainerCard, 0, sizeof(struct TrainerCard));
    trainerCard->version = GAME_VERSION;
    SetPlayerCardData(trainerCard, CARD_TYPE_EMERALD);
    trainerCard->hasAllFrontierSymbols = HasAllFrontierSymbols();
    trainerCard->frontierBP = gSaveBlock2Ptr->frontier.cardBattlePoints;
#if !IS_HNS
    if (trainerCard->hasAllFrontierSymbols)
        trainerCard->stars++;
#endif

    if (trainerCard->gender == FEMALE)
        trainerCard->unionRoomClass = gUnionRoomFacilityClasses[(trainerCard->trainerId % NUM_UNION_ROOM_CLASSES) + NUM_UNION_ROOM_CLASSES];
    else
        trainerCard->unionRoomClass = gUnionRoomFacilityClasses[trainerCard->trainerId % NUM_UNION_ROOM_CLASSES];
}

void TrainerCard_GenerateCardForLinkPlayer(struct TrainerCard *trainerCard)
{
    memset(trainerCard, 0, 0x60);
    trainerCard->version = GAME_VERSION;
    SetPlayerCardData(trainerCard, CARD_TYPE_EMERALD);
    trainerCard->linkHasAllFrontierSymbols = HasAllFrontierSymbols();
    *((u16 *)&trainerCard->linkPoints.frontier) = gSaveBlock2Ptr->frontier.cardBattlePoints;
    if (trainerCard->linkHasAllFrontierSymbols)
        trainerCard->stars++;

    if (trainerCard->gender == FEMALE)
        trainerCard->unionRoomClass = gUnionRoomFacilityClasses[(trainerCard->trainerId % NUM_UNION_ROOM_CLASSES) + NUM_UNION_ROOM_CLASSES];
    else
        trainerCard->unionRoomClass = gUnionRoomFacilityClasses[trainerCard->trainerId % NUM_UNION_ROOM_CLASSES];
}

void CopyTrainerCardData(struct TrainerCard *dst, struct TrainerCard *src, u8 gameVersion)
{
    memset(dst, 0, sizeof(struct TrainerCard));
    dst->version = gameVersion;

    switch (VersionToCardType(gameVersion))
    {
    case CARD_TYPE_FRLG:
        memcpy(dst, src, 0x60);
        break;
    case CARD_TYPE_RS:
        memcpy(dst, src, 0x38);
        break;
    case CARD_TYPE_EMERALD:
    case CARD_TYPE_HNS:
        memcpy(dst, src, 0x60);
        dst->linkPoints.frontier = 0;
        dst->hasAllFrontierSymbols = src->linkHasAllFrontierSymbols;
        dst->frontierBP = *((u16 *)&src->linkPoints.frontier);
        break;
    }
}

static void SetDataFromTrainerCard(void)
{
    u8 i;
    u32 badgeFlag;

    memset(sData->badgeCount, 0, sizeof(sData->badgeCount));
    for (i = 0, badgeFlag = FLAG_BADGE01_GET; badgeFlag < FLAG_BADGE01_GET + NUM_BADGES; badgeFlag++, i++)
    {
        if (FlagGet(badgeFlag))
            sData->badgeCount[i]++;
    }
}

static void InitGpuRegs(void)
{
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);
    ShowBg(1);
    ShowBg(3);
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_DARKEN);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN0_CLR);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG1 | WINOUT_WIN01_BG2 | WINOUT_WIN01_BG3 | WINOUT_WIN01_OBJ);
    SetGpuReg(REG_OFFSET_WIN0V, DISPLAY_HEIGHT);
    SetGpuReg(REG_OFFSET_WIN0H, DISPLAY_WIDTH);
    if (gReceivedRemoteLinkPlayers)
        EnableInterrupts(INTR_FLAG_VBLANK | INTR_FLAG_HBLANK | INTR_FLAG_VCOUNT | INTR_FLAG_TIMER3 | INTR_FLAG_SERIAL);
    else
        EnableInterrupts(INTR_FLAG_VBLANK | INTR_FLAG_HBLANK);
}

static void UpdateCardFlipRegs(u16 cardTop)
{
    s8 blendY = (cardTop + 40) / 10;

    if (blendY <= 4)
        blendY = 0;
    sData->flipBlendY = blendY;
    SetGpuReg(REG_OFFSET_BLDY, sData->flipBlendY);
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(sData->cardTop, DISPLAY_HEIGHT - sData->cardTop));
}

static void ResetGpuRegs(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BG0CNT, 0);
    SetGpuReg(REG_OFFSET_BG1CNT, 0);
    SetGpuReg(REG_OFFSET_BG2CNT, 0);
    SetGpuReg(REG_OFFSET_BG3CNT, 0);
}

static void InitBgsAndWindows(void)
{
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sTrainerCardBgTemplates, ARRAY_COUNT(sTrainerCardBgTemplates));
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    ChangeBgX(1, 0, BG_COORD_SET);
    ChangeBgY(1, 0, BG_COORD_SET);
    ChangeBgX(3, 0, BG_COORD_SET);
    ChangeBgY(3, 0, BG_COORD_SET);
    InitWindows(sTrainerCardWindowTemplates);
    DeactivateAllTextPrinters();
    // Not LoadMessageBoxAndBorderGfx: the link's "waiting" box stays as it was.
    LoadMessageBoxGfx(0, DLG_WINDOW_BASE_TILE_NUM, BG_PLTT_ID(DLG_WINDOW_PALETTE_NUM));
    LoadUserWindowBorderGfx(0, STD_WINDOW_BASE_TILE_NUM, BG_PLTT_ID(STD_WINDOW_PALETTE_NUM));
}

static void SetTrainerCardCb2(void)
{
    SetMainCallback2(CB2_TrainerCard);
}

static void SetUpTrainerCardTask(void)
{
    ResetTasks();
    ScanlineEffect_Stop();
    CreateTask(Task_TrainerCard, 0);
    InitTrainerCardData();
    SetDataFromTrainerCard();
}

static u16 GetCaughtMonsCount(void)
{
    if (IsNationalPokedexEnabled())
        return GetNationalPokedexCount(FLAG_GET_CAUGHT);
    else
        return GetRegionalPokedexCount(FLAG_GET_CAUGHT);
}

// "¥money/savings", as the card of HnS has always shown it.
void TrainerCard_BufferMoney(u8 *dest, u32 money, u32 savings)
{
    u8 *end;

    ConvertIntToDecimalStringN(gStringVar1, money, STR_CONV_MODE_LEFT_ALIGN, MAX_MONEY_DIGITS);
    end = StringExpandPlaceholders(dest, gText_PokedollarVar1);
    *end++ = CHAR_SLASH;
    ConvertIntToDecimalStringN(end, savings, STR_CONV_MODE_LEFT_ALIGN, 6);
}

void TrainerCard_BufferTime(u8 *dest, u32 hours, u32 minutes, bool32 colon)
{
    dest = ConvertIntToDecimalStringN(dest, min(hours, 999), STR_CONV_MODE_LEFT_ALIGN, 3);
    *dest++ = colon ? CHAR_COLON : CHAR_SPACE;
    ConvertIntToDecimalStringN(dest, min(minutes, 59), STR_CONV_MODE_LEADING_ZEROS, 2);
}

static void PrintCardText(u32 fontId, s32 x, s32 y, u32 color, u32 shadow, const u8 *text)
{
    UiKit_Print(WIN_CARD, fontId, x, y, color, shadow, text);
}

static void PrintCardValue(s32 y, const u8 *value)
{
    u32 font = GetFontIdToFit(value, FONT_NORMAL, 0, TRAINER_CARD_VALUE_WIDTH);

    PrintCardText(font, TRAINER_CARD_VALUE_RIGHT - GetStringWidth(font, value, 0), y, UI_KIT_TEXT, UI_KIT_SHADOW, value);
}

static void DrawCardRow(u32 row, const u8 *label)
{
    s32 y = ROW_Y + row * ROW_HEIGHT;

    UiKit_FillLean(WIN_CARD, ROW_X, y, ROW_X + ROW_LABEL_WIDTH, y + 13, UI_KIT_BASE, UI_KIT_LEAN_RIGHT);
    PrintCardText(FONT_SMALL, ROW_X + 3, y, UI_KIT_WHITE, UI_KIT_GREY, label);
}

// A five-pointed star of 9x9 pixels.
static void DrawStar(s32 x, s32 y)
{
    static const u8 sRows[9][2] = {{4, 4}, {4, 4}, {3, 5}, {0, 8}, {1, 7}, {2, 6}, {2, 6}, {1, 7}, {1, 7}};
    u32 i;

    for (i = 0; i < 9; i++)
        UiKit_FillRect(WIN_CARD, x + sRows[i][0], y + i, x + sRows[i][1], y + i, UI_KIT_ACCENT);
    // the notch between the feet
    UiKit_FillRect(WIN_CARD, x + 3, y + 7, x + 5, y + 8, UI_KIT_PAGE);
}

static void DrawTimeRow(void)
{
    u32 hours = sData->trainerCard.playTimeHours;
    u32 minutes = sData->trainerCard.playTimeMinutes;
    s32 y = ROW_Y + 3 * ROW_HEIGHT;

    if (!sData->isLink)
    {
        hours = gSaveBlock2Ptr->playTimeHours;
        minutes = gSaveBlock2Ptr->playTimeMinutes;
    }
    UiKit_FillRect(WIN_CARD, TRAINER_CARD_VALUE_RIGHT - TRAINER_CARD_VALUE_WIDTH, y, TRAINER_CARD_VALUE_RIGHT, y + 13, UI_KIT_PAGE);
    TrainerCard_BufferTime(gStringVar4, hours, minutes, !sData->timeColonInvisible);
    // A space is narrower than a colon: place it by the width with one.
    TrainerCard_BufferTime(gStringVar3, hours, minutes, TRUE);
    PrintCardText(FONT_NORMAL, TRAINER_CARD_VALUE_RIGHT - GetStringWidth(FONT_NORMAL, gStringVar3, 0), y, UI_KIT_TEXT, UI_KIT_SHADOW, gStringVar4);
}

// The empty places of the badges; the badges are tiles of BG 3 over them.
static void DrawBadgeSlots(u32 row, u32 first, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++)
    {
        s32 x = 30 + i * 24;
        bool32 owned = sData->badgeCount[first + i] != 0;

        UiKit_FillLean(WIN_CARD, x + 2, row * 8 - 2, x + 21, row * 8 + 17, owned ? UI_KIT_TAB_LIGHT : UI_KIT_TAB, UI_KIT_LEAN_BOTH);
    }
}

static void DrawCardFront(void)
{
    static const u8 sTitle[] = _("Trainer Card");
    u8 id[16];
    u8 *end;
    u32 i;

    end = StringCopy(id, gText_TrainerCardIDNo);
    ConvertIntToDecimalStringN(end, sData->trainerCard.trainerId, STR_CONV_MODE_LEADING_ZEROS, 5);
    UiKit_DrawHeader(WIN_CARD, sTitle, 0, 1, id);

    // The panel of the picture, with the tier of the card on its edge
    UiKit_FillLeanBy(WIN_CARD, PANEL_X, UI_KIT_HEADER_HEIGHT, 239, PANEL_BOTTOM - 1, UI_KIT_BASE, UI_KIT_LEAN_LEFT, 12);
    UiKit_FillLeanBy(WIN_CARD, PANEL_X - 4, UI_KIT_HEADER_HEIGHT, PANEL_X - 1, PANEL_BOTTOM - 1, UI_KIT_ACCENT, UI_KIT_LEAN_BOTH, 12);
    UiKit_DrawBall(WIN_CARD, BALL_X, BALL_Y, BALL_RADIUS, TRUE, UI_KIT_TAB_LIGHT);

    DrawCardRow(0, COMPOUND_STRING("Name"));
    StringCopy(gStringVar4, sData->trainerCard.playerName);
    ConvertInternationalString(gStringVar4, sData->language);
    PrintCardValue(ROW_Y, gStringVar4);

    DrawCardRow(1, COMPOUND_STRING("Money"));
    TrainerCard_BufferMoney(gStringVar4, sData->trainerCard.money, Mom_GetBalance());
    PrintCardValue(ROW_Y + ROW_HEIGHT, gStringVar4);

    if (sData->trainerCard.hasPokedex)
    {
        DrawCardRow(2, COMPOUND_STRING("Pokédex"));
        ConvertIntToDecimalStringN(gStringVar4, sData->trainerCard.caughtMonsCount, STR_CONV_MODE_LEFT_ALIGN, 4);
        PrintCardValue(ROW_Y + 2 * ROW_HEIGHT, gStringVar4);
    }

    DrawCardRow(3, COMPOUND_STRING("Time"));
    DrawTimeRow();

    DrawCardRow(4, COMPOUND_STRING("Stars"));
    for (i = 0; i < sData->trainerCard.stars; i++)
        DrawStar(TRAINER_CARD_VALUE_RIGHT - 9 - i * 11, ROW_Y + 4 * ROW_HEIGHT + 2);

    UiKit_FillRect(WIN_CARD, 0, PANEL_BOTTOM, 239, 146, UI_KIT_BASE);
    if (!sData->isLink)
    {
        DrawBadgeSlots(FRONT_BADGE_ROW, 0, NUM_BADGES_FRONT);
    }
    else
    {
        for (i = 0; i < TRAINER_CARD_PROFILE_LENGTH; i++)
        {
            s32 x = 8 + (i % 2 ? GetStringWidth(FONT_NORMAL, sData->easyChatProfile[i - 1], 0) + 6 : 0);

            PrintCardText(FONT_NORMAL, x, PANEL_BOTTOM + 3 + (i / 2) * 15, UI_KIT_WHITE, UI_KIT_GREY, sData->easyChatProfile[i]);
        }
    }
    UiKit_DrawHints(WIN_CARD, 147, COMPOUND_STRING("{A_BUTTON} Back side  {B_BUTTON} Close"));
}

static void PrintBackStat(u32 row, const u8 *name, const u8 *value)
{
    s32 y = BACK_ROW_Y + row * BACK_ROW_HEIGHT;

    PrintCardText(FONT_NARROW, 8, y, UI_KIT_TEXT, UI_KIT_SHADOW, name);
    PrintCardText(FONT_NARROW, 232 - GetStringWidth(FONT_NARROW, value, 0), y, UI_KIT_TEXT, UI_KIT_SHADOW, value);
}

// In a link the card doesn't turn back: both buttons close it.
const u8 *TrainerCard_GetBackHints(bool32 linked)
{
    static const u8 sHints[] = _("{A_BUTTON} Close  {B_BUTTON} Front side");
    static const u8 sHintsLinked[] = _("{B_BUTTON} Close");

    return linked ? sHintsLinked : sHints;
}

static void DrawCardBack(void)
{
    static const u8 sTitle[] = _("Back side");
    u32 row = 0;
    u8 name[32];

    StringCopy(name, sData->trainerCard.playerName);
    ConvertInternationalString(name, sData->language);
    UiKit_DrawHeader(WIN_CARD, sTitle, 0, 1, name);

    if (sData->trainerCard.hofDebutHours || sData->trainerCard.hofDebutMinutes || sData->trainerCard.hofDebutSeconds)
    {
        u8 *end = ConvertIntToDecimalStringN(gStringVar4, sData->trainerCard.hofDebutHours, STR_CONV_MODE_LEFT_ALIGN, 3);

        *end++ = CHAR_COLON;
        end = ConvertIntToDecimalStringN(end, sData->trainerCard.hofDebutMinutes, STR_CONV_MODE_LEADING_ZEROS, 2);
        *end++ = CHAR_COLON;
        ConvertIntToDecimalStringN(end, sData->trainerCard.hofDebutSeconds, STR_CONV_MODE_LEADING_ZEROS, 2);
        PrintBackStat(row++, gText_HallOfFameDebut, gStringVar4);
    }
    if (sData->trainerCard.linkBattleWins || sData->trainerCard.linkBattleLosses)
    {
        u8 *end = StringCopy(gStringVar4, COMPOUND_STRING("W:"));

        end = ConvertIntToDecimalStringN(end, sData->trainerCard.linkBattleWins, STR_CONV_MODE_LEFT_ALIGN, 4);
        end = StringCopy(end, COMPOUND_STRING("  L:"));
        ConvertIntToDecimalStringN(end, sData->trainerCard.linkBattleLosses, STR_CONV_MODE_LEFT_ALIGN, 4);
        PrintBackStat(row++, gText_LinkBattles, gStringVar4);
    }
    if (sData->trainerCard.pokemonTrades)
    {
        ConvertIntToDecimalStringN(gStringVar4, sData->trainerCard.pokemonTrades, STR_CONV_MODE_LEFT_ALIGN, 5);
        PrintBackStat(row++, gText_PokemonTrades, gStringVar4);
    }
    if (sData->trainerCard.pokeblocksWithFriends)
    {
        ConvertIntToDecimalStringN(gStringVar4, sData->trainerCard.pokeblocksWithFriends, STR_CONV_MODE_LEFT_ALIGN, 5);
        PrintBackStat(row++, gText_PokeblocksWithFriends, gStringVar4);
    }
    if (sData->trainerCard.contestsWithFriends)
    {
        ConvertIntToDecimalStringN(gStringVar4, sData->trainerCard.contestsWithFriends, STR_CONV_MODE_LEFT_ALIGN, 5);
        PrintBackStat(row++, gText_WonContestsWFriends, gStringVar4);
    }

    // The badges of the second region, over the icons of the party
    UiKit_FillRect(WIN_CARD, 0, 92, 239, 146, UI_KIT_BASE);
    if (!sData->isLink)
        DrawBadgeSlots(EXTRA_BADGE_ROW, NUM_BADGES_FRONT, NUM_BADGES_EXTRA);
    UiKit_DrawHints(WIN_CARD, 147, TrainerCard_GetBackHints(gReceivedRemoteLinkPlayers));
}

static void DrawCardFace(bool32 back)
{
    FillWindowPixelBuffer(WIN_CARD, PIXEL_FILL(UI_KIT_PAGE));
    if (back)
        DrawCardBack();
    else
        DrawCardFront();
    // The flip fills the lines above the card with its first one.
    UiKit_FillRect(WIN_CARD, 0, 0, 239, 0, UI_KIT_PAGE);
    PutWindowTilemap(WIN_CARD);
    CopyWindowToVram(WIN_CARD, COPYWIN_FULL);
}

static void DrawBadges(bool32 back)
{
    u32 first = back ? NUM_BADGES_FRONT : 0;
    u32 count = back ? NUM_BADGES_EXTRA : NUM_BADGES_FRONT;
    u32 row = back ? EXTRA_BADGE_ROW : FRONT_BADGE_ROW;
    u32 palNum = back ? PAL_BADGES_EXTRA : PAL_BADGES_FRONT;
    u32 i, x = 4;
    u32 tile = BADGE_TILE + (back ? 32 : 0);

    FillBgTilemapBufferRect_Palette0(3, 0, 0, row, 32, 2);
    if (!sData->isLink)
    {
        for (i = 0; i < count; i++, tile += 2, x += 3)
        {
            if (sData->badgeCount[first + i])
            {
                FillBgTilemapBufferRect(3, tile, x, row, 1, 1, palNum);
                FillBgTilemapBufferRect(3, tile + 1, x + 1, row, 1, 1, palNum);
                FillBgTilemapBufferRect(3, tile + 16, x, row + 1, 1, 1, palNum);
                FillBgTilemapBufferRect(3, tile + 17, x + 1, row + 1, 1, 1, palNum);
            }
        }
    }
    CopyBgTilemapBufferToVram(3);
}

static void UpdateTrainerCardMonIcons(void)
{
    u16 species;
    u32 personality;
    bool32 isEgg;
    u8 i;
    u8 x = 40;

    LoadMonIconPalettes();
    for (i = 0; i < gPlayerPartyCount; i++, x += 32)
    {
        species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES);
        personality = GetMonData(&gPlayerParty[i], MON_DATA_PERSONALITY);
        isEgg = GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG);
        sMonIconSpriteIds[i] = CreateMonIconIsEgg(species, SpriteCB_MonIcon, x, 124, 1, personality, isEgg); // This will also set the palette, no need to also set it later
        gSprites[sMonIconSpriteIds[i]].oam.priority = 0;
        StartSpriteAnim(&gSprites[sMonIconSpriteIds[i]], 4);
    }
}

static void DestroyTrainerCardMonIcons(void)
{
    u8 i;

    for (i = 0; i < gPlayerPartyCount; i++)
        FreeAndDestroyMonIconSprite(&gSprites[sMonIconSpriteIds[i]]);
    FreeMonIconPalettes();
}

static void LoadStarPalettes(void)
{
    u16 palette[16];

    // The kit's, with the tier of the card as its word that stands out.
    UiKit_GetPalette(palette);
    palette[UI_KIT_ACCENT] = sCardTierPals[min(sData->trainerCard.stars, ARRAY_COUNT(sCardTierPals) - 1)][13];
    LoadPalette(palette, BG_PLTT_ID(PAL_CARD), sizeof(palette));
}

static u8 SetCardBgsAndPals(void)
{
    switch (sData->bgPalLoadState)
    {
    case 0:
        DecompressDataWithHeaderWram(sHnsTrainerCardBadgesCombined_Gfx, sData->badgeTiles);
        LoadBgTiles(3, sData->badgeTiles, sizeof(sData->badgeTiles), BADGE_TILE);
        break;
    case 1:
        LoadStarPalettes();
        LoadPalette(sHnsTrainerCardBadges_Pal, BG_PLTT_ID(PAL_BADGES_FRONT), PLTT_SIZE_4BPP);
        LoadPalette(sKantoTrainerCardBadges_Pal, BG_PLTT_ID(PAL_BADGES_EXTRA), PLTT_SIZE_4BPP);
        break;
    case 2:
        DmaClear16(3, (void *)BG_CHAR_ADDR(0), TILE_SIZE_4BPP);
        FillBgTilemapBufferRect_Palette0(3, 0, 0, 0, 32, 32);
        // BG 1 is over the card and only has the link's message: the field's
        // map, which is at the same address, would show through.
        DmaClear16(3, (void *)BG_CHAR_ADDR(2), TILE_SIZE_4BPP);
        FillBgTilemapBufferRect_Palette0(1, 0, 0, 0, 32, 32);
        CopyBgTilemapBufferToVram(1);
        break;
    default:
        return 1;
    }
    sData->bgPalLoadState++;
    return 0;
}

static void BlinkTimeColon(void)
{
    if (++sData->timeColonBlinkTimer > 60)
    {
        sData->timeColonBlinkTimer = 0;
        sData->timeColonInvisible ^= 1;
        sData->timeColonNeedDraw = TRUE;
    }
}

u8 GetTrainerCardStars(u8 cardId)
{
    struct TrainerCard *trainerCards = gTrainerCards;
    return trainerCards[cardId].stars;
}

#define tFlipState data[0]
#define tCardTop   data[1]

static void FlipTrainerCard(void)
{
    u8 taskId = CreateTask(Task_DoCardFlipTask, 0);
    Task_DoCardFlipTask(taskId);
    SetHBlankCallback(HblankCb_TrainerCard);
}

static bool8 IsCardFlipTaskActive(void)
{
    if (FindTaskIdByFunc(Task_DoCardFlipTask) == TASK_NONE)
        return TRUE;
    else
        return FALSE;
}

static void Task_DoCardFlipTask(u8 taskId)
{
    while (sTrainerCardFlipTasks[gTasks[taskId].tFlipState](&gTasks[taskId]))
        ;
}

static bool8 Task_BeginCardFlip(struct Task *task)
{
    u32 i;

    HideBg(1);
    HideBg(3);
    ScanlineEffect_Stop();
    ScanlineEffect_Clear();
    for (i = 0; i < DISPLAY_HEIGHT; i++)
        gScanlineEffectRegBuffers[1][i] = 0;
    task->tFlipState++;
    return FALSE;
}

// Note: Cannot be DISPLAY_HEIGHT / 2, or cardHeight will be 0
#define CARD_FLIP_Y ((DISPLAY_HEIGHT / 2) - 3)

static bool8 Task_AnimateCardFlipDown(struct Task *task)
{
    u32 cardHeight, r5, r10, cardTop, r6, var_24, cardBottom, var;
    s16 i;

    sData->allowDMACopy = FALSE;
    if (task->tCardTop >= CARD_FLIP_Y)
        task->tCardTop = CARD_FLIP_Y;
    else
        task->tCardTop += 7;

    sData->cardTop = task->tCardTop;
    UpdateCardFlipRegs(task->tCardTop);

    cardTop = task->tCardTop;
    cardBottom = DISPLAY_HEIGHT - cardTop;
    cardHeight = cardBottom - cardTop;
    r6 = -cardTop << 16;
    r5 = (DISPLAY_HEIGHT << 16) / cardHeight;
    r5 -= 1 << 16;
    var_24 = r6;
    var_24 += r5 * cardHeight;
    r10 = r5 / cardHeight;
    r5 *= 2;

    for (i = 0; i < cardTop; i++)
        gScanlineEffectRegBuffers[0][i] = -i;
    for (; i < (s16)cardBottom; i++)
    {
        var = r6 >> 16;
        r6 += r5;
        r5 -= r10;
        gScanlineEffectRegBuffers[0][i] = var;
    }
    var = var_24 >> 16;
    for (; i < DISPLAY_HEIGHT; i++)
        gScanlineEffectRegBuffers[0][i] = var;

    sData->allowDMACopy = TRUE;
    if (task->tCardTop >= CARD_FLIP_Y)
        task->tFlipState++;

    return FALSE;
}

static bool8 Task_DrawFlippedCardSide(struct Task *task)
{
    sData->allowDMACopy = FALSE;
    if (Overworld_IsRecvQueueAtMax() == TRUE)
        return FALSE;

    do
    {
        switch (sData->flipDrawState)
        {
        case 0:
            FillBgTilemapBufferRect_Palette0(3, 0, 0, 0, 0x20, 0x20);
            CopyBgTilemapBufferToVram(3);
            break;
        case 1:
            DrawCardFace(!sData->onBack);
            break;
        case 2:
            break;
        case 3:
            if (!sData->onBack)
                DrawBadges(TRUE);
            else
                FillWindowPixelBuffer(WIN_TRAINER_PIC, PIXEL_FILL(0));
            break;
        case 4:
            if (sData->onBack)
                CreateTrainerCardTrainerPic();
            break;
        default:
            task->tFlipState++;
            sData->allowDMACopy = TRUE;
            sData->flipDrawState = 0;
            return FALSE;
        }
        sData->flipDrawState++;
    } while (gReceivedRemoteLinkPlayers == 0);

    return FALSE;
}

static bool8 Task_SetCardFlipped(struct Task *task)
{
    sData->allowDMACopy = FALSE;

    // If on back of card, draw front of card because its being flipped
    if (sData->onBack)
    {
        PutWindowTilemap(WIN_TRAINER_PIC);
        CopyWindowToVram(WIN_TRAINER_PIC, COPYWIN_FULL);
        DrawBadges(FALSE);
    }
    sData->onBack ^= 1;
    task->tFlipState++;
    sData->allowDMACopy = TRUE;
    PlaySE(SE_RG_CARD_FLIPPING);
    return FALSE;
}

static bool8 Task_AnimateCardFlipUp(struct Task *task)
{
    u32 cardHeight, r5, r10, cardTop, r6, var_24, cardBottom, var;
    s16 i;

    sData->allowDMACopy = FALSE;
    if (task->tCardTop <= 5)
        task->tCardTop = 0;
    else
        task->tCardTop -= 5;

    sData->cardTop = task->tCardTop;
    UpdateCardFlipRegs(task->tCardTop);

    cardTop = task->tCardTop;
    cardBottom = DISPLAY_HEIGHT - cardTop;
    cardHeight = cardBottom - cardTop;
    r6 = -cardTop << 16;
    r5 = (DISPLAY_HEIGHT << 16) / cardHeight;
    r5 -= 1 << 16;
    var_24 = r6;
    var_24 += r5 * cardHeight;
    r10 = r5 / cardHeight;
    r5 /= 2;

    for (i = 0; i < cardTop; i++)
        gScanlineEffectRegBuffers[0][i] = -i;
    for (; i < (s16)cardBottom; i++)
    {
        var = r6 >> 16;
        r6 += r5;
        r5 += r10;
        gScanlineEffectRegBuffers[0][i] = var;
    }
    var = var_24 >> 16;
    for (; i < DISPLAY_HEIGHT; i++)
        gScanlineEffectRegBuffers[0][i] = var;

    sData->allowDMACopy = TRUE;
    if (task->tCardTop <= 0)
        task->tFlipState++;

    return FALSE;
}

static bool8 Task_EndCardFlip(struct Task *task)
{
    ShowBg(1);
    ShowBg(3);
    SetHBlankCallback(NULL);
    DestroyTask(FindTaskIdByFunc(Task_DoCardFlipTask));
    return FALSE;
}

void ShowPlayerTrainerCard(void (*callback)(void))
{
    sData = AllocZeroed(sizeof(*sData));
    sData->callback2 = callback;
    if (callback == CB2_ReshowFrontierPass)
        sData->blendColor = RGB_WHITE;
    else
        sData->blendColor = RGB_BLACK;

    if (InUnionRoom() == TRUE)
        sData->isLink = TRUE;
    else
        sData->isLink = FALSE;

    sData->language = GAME_LANGUAGE;
    TrainerCard_GenerateCardForPlayer(&sData->trainerCard);
    SetMainCallback2(CB2_InitTrainerCard);
}

void ShowTrainerCardInLink(u8 cardId, void (*callback)(void))
{
    sData = AllocZeroed(sizeof(*sData));
    sData->callback2 = callback;
    sData->isLink = TRUE;
    sData->trainerCard = gTrainerCards[cardId];
    sData->language = gLinkPlayers[cardId].language;
    SetMainCallback2(CB2_InitTrainerCard);
}

static void InitTrainerCardData(void)
{
    u8 i;

    sData->mainState = 0;
    sData->timeColonBlinkTimer = gSaveBlock2Ptr->playTimeVBlanks;
    sData->timeColonInvisible = FALSE;
    sData->onBack = FALSE;
    sData->flipBlendY = 0;
    sData->cardType = GetSetCardType();
    for (i = 0; i < TRAINER_CARD_PROFILE_LENGTH; i++)
        CopyEasyChatWord(sData->easyChatProfile[i], sData->trainerCard.easyChatProfile[i]);
}

static u8 GetSetCardType(void)
{
    return CARD_TYPE_HNS;
}

static u8 VersionToCardType(enum GameVersion version)
{
    if (version == VERSION_FIRE_RED || version == VERSION_LEAF_GREEN)
        return CARD_TYPE_FRLG;
    else if (version == VERSION_EMERALD)
    {
#if IS_HNS
        return CARD_TYPE_HNS;
#else
        return CARD_TYPE_EMERALD;
#endif
    }
    else
        return CARD_TYPE_RS;
}

static void CreateTrainerCardTrainerPic(void)
{
    if (InUnionRoom() == TRUE && gReceivedRemoteLinkPlayers == 1)
    {
        CreateTrainerCardTrainerPicSprite(FacilityClassToPicIndex(sData->trainerCard.unionRoomClass),
                    TRUE,
                    sTrainerPicOffset[sData->trainerCard.gender][0],
                    sTrainerPicOffset[sData->trainerCard.gender][1],
                    8,
                    WIN_TRAINER_PIC);
    }
    else
    {
        CreateTrainerCardTrainerPicSprite(FacilityClassToPicIndex(sTrainerPicFacilityClass[sData->cardType][sData->trainerCard.gender]),
                    TRUE,
                    sTrainerPicOffset[sData->trainerCard.gender][0],
                    sTrainerPicOffset[sData->trainerCard.gender][1],
                    8,
                    WIN_TRAINER_PIC);
    }
}
