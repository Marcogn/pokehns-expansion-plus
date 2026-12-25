// Pixels of a slot's window. The slot is a band like the kit's, its right
// part ending where BAND_LOW does in UiKit_DrawBand.
#define SLOT_LEFT                              12
#define SLOT_RIGHT                             140
#define SLOT_TOP                               1
#define SLOT_BOTTOM                            21
#define SLOT_NAME_X                            36
#define SLOT_NAME_WIDTH                        62
#define SLOT_GENDER_X                          99
#define SLOT_TEXT_RIGHT                        133  // level
#define SLOT_NUMBERS_RIGHT                     129  // HP: lower, so more to the left
#define SLOT_NUMBERS_LEFT                      90   // after the HP bar, all on the right color
#define SLOT_NUMBERS_TOP                       12   // under the shadow of the level
#define SLOT_WINDOW_TOP_TILES                  2    // below the header
#define SLOT_FAINTED_RED                       RGB(27, 5, 5)

#define SWSH_PARTY_SELECTED_SLOT_X_OFFSET      6
#define SWSH_PARTY_SLOT_ANIM_DURATION_FRAMES   12
#define SWSH_PARTY_CURSOR_ITEM_X_OFFSET        134
#define SWSH_PARTY_HELD_ITEM_X_OFFSET          0
#define SWSH_PARTY_HELD_ITEM_Y_OFFSET          0

// Right part of the screen
#define PORTRAIT_WINDOW_LEFT                   19
#define PORTRAIT_WINDOW_TOP                    3
#define PORTRAIT_WINDOW_SIZE                   11
#define PORTRAIT_CENTER                        44   // in its window
#define PORTRAIT_RADIUS                        42
#define SWSH_PARTY_FRONT_SPRITE_X              (PORTRAIT_WINDOW_LEFT * TILE_WIDTH + PORTRAIT_CENTER)
#define SWSH_PARTY_FRONT_SPRITE_Y              (PORTRAIT_WINDOW_TOP * TILE_HEIGHT + PORTRAIT_CENTER)
#define INFO_WINDOW_LEFT                       17
#define INFO_WINDOW_TOP                        14
#define INFO_WINDOW_WIDTH                      13
#define INFO_WINDOW_HEIGHT                     6
#define INFO_RIGHT                             (INFO_WINDOW_WIDTH * TILE_WIDTH - 1)
#define INFO_NAME_X                            24
#define INFO_ITEM_X                            30
// From the middle of the portrait to the icon beside the item's name
#define SWSH_PARTY_SELECTED_ITEM_X_OFFSET      (INFO_WINDOW_LEFT * TILE_WIDTH + 21 - SWSH_PARTY_FRONT_SPRITE_X)
#define SWSH_PARTY_SELECTED_ITEM_Y_OFFSET      (INFO_WINDOW_TOP * TILE_HEIGHT + 24 - SWSH_PARTY_FRONT_SPRITE_Y)

#define MESSAGE_WINDOW_TOP                     16
#define MESSAGE_HEIGHT                         (4 * TILE_HEIGHT)
#define MESSAGE_STRIP_WIDTH                    14
#define MESSAGE_TEXT_X                         16

#define POPUP_WINDOW_LEFT                      18
#define YES_NO_WINDOW_LEFT                     22
#define POPUP_ROW_HEIGHT                       16   // 15 and a dark line
#define POPUP_LEFT                             14
#define POPUP_SELECTED_LEFT                    8
#define POPUP_TEXT_X                           17

// Tiles. BG0 and BG2 share the character blocks 0 and 1; tile 0 stays blank.
#define SLOT_BASE_BLOCK(slot)                  (1 + (slot) * 18 * 3)
#define MESSAGE_BASE_BLOCK                     SLOT_BASE_BLOCK(PARTY_SIZE)
#define POPUP_BASE_BLOCK                       (MESSAGE_BASE_BLOCK + 30 * 4)
#define SECOND_POPUP_BASE_BLOCK                (POPUP_BASE_BLOCK + 12 * DISPLAY_TILE_HEIGHT)
#define LEVEL_UP_EDGE_TILE                     (SECOND_POPUP_BASE_BLOCK + 8 * 4)
// BG1 and BG3 share the blocks 2 and 3, up to the tilemaps (from block 27).
#define PAGE_BASE_TILE                         1
#define HEADER_BASE_BLOCK                      (PAGE_BASE_TILE + UI_KIT_PAGE_TILES)
#define PORTRAIT_BASE_BLOCK                    (HEADER_BASE_BLOCK + 30 * 2)
#define INFO_BASE_BLOCK                        (PORTRAIT_BASE_BLOCK + PORTRAIT_WINDOW_SIZE * PORTRAIT_WINDOW_SIZE)
STATIC_ASSERT(LEVEL_UP_EDGE_TILE < 0x8000 / TILE_SIZE_4BPP, partyPopupsFitBeforeThePage);
STATIC_ASSERT(INFO_BASE_BLOCK + INFO_WINDOW_WIDTH * INFO_WINDOW_HEIGHT <= (27 * 0x800 - 0x8000) / TILE_SIZE_4BPP, partyChromeFitsBeforeTheTilemaps);

// UI_KIT_BASE with the band's color on its first pixels
static const u32 sLevelUpEdgeTile[] =
{
    0xAAAAADDD, 0xAAAAADDD, 0xAAAAADDD, 0xAAAAADDD, 0xAAAAADDD, 0xAAAAADDD, 0xAAAAADDD, 0xAAAAADDD,
};
STATIC_ASSERT(UI_KIT_BASE == 0xA && UI_KIT_BAND_LIT == 0xD, levelUpEdgeTileColors);

static const u8 sText_Party[]       = _("Party");
static const u8 sText_Yes[]         = _("Yes");
static const u8 sText_No[]          = _("No");
static const u8 sText_HintMenu[]    = _("{A_BUTTON}Menu");
static const u8 sText_HintChoose[]  = _("{A_BUTTON}Choose");
static const u8 sText_HintMove[]    = _("{A_BUTTON}Move");
static const u8 sText_HintUse[]     = _("{A_BUTTON}Use");
static const u8 sText_HintGive[]    = _("{A_BUTTON}Give");
static const u8 sText_HintSwitch[]  = _(" {L_BUTTON}Switch");
static const u8 sText_HintConfirm[] = _(" {START_BUTTON}OK");
static const u8 sText_HintBack[]    = _(" {B_BUTTON}Back");

#if SWSH_PARTY_MENU == TRUE
static const u32 sStatusGfx_Icons_SwSh[] = INCBIN_U32("graphics/party_menu/swsh/status_icons.4bpp.smol");
// Palette loaded to keep with vanilla structure, but not actually used
static const u16 sStatusPal_Icons_SwSh[] = INCBIN_U16("graphics/party_menu/swsh/status_icons.gbapal");

static const u32 sHeldItemGfx[]          = INCBIN_U32("graphics/party_menu/swsh/hold_icons.4bpp");
const u16 gHeldItemPalette[]             = INCBIN_U16("graphics/party_menu/swsh/hold_icons.gbapal");
#else
static const u32 sHeldItemGfx[]          = INCBIN_U32("graphics/party_menu/hold_icons.4bpp");
const u16 gHeldItemPalette[]             = INCBIN_U16("graphics/party_menu/hold_icons.gbapal");
#endif

static const u16 sMonShadowPalette[]      = INCBIN_U16("graphics/party_menu/swsh/shadow.gbapal");
static const u8 sText_EggNickname[POKEMON_NAME_LENGTH + 1]  = _("Egg");
static const u8 sText_SendThisMonToPC[]                     = _("Send {STR_VAR_1} to the PC?");

static const struct BgTemplate sPartyMenuBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 2, // with the page: 0 and 1 are full of the slots and what opens over them
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 0,
        .mapBaseIndex = 28,
        .screenSize = 1,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 2,
        .mapBaseIndex = 27,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    },
};

static const struct PartyMenuBoxInfoRects sPartyBoxInfoRects[] =
{
    [PARTY_BOX_SWSH_COLUMN] =
    {
        DrawSlotBody,
        {
            // x, y, width, height
            SLOT_NAME_X, 0, SLOT_NAME_WIDTH, 13,                         // Nickname
            SLOT_TEXT_RIGHT - 32, 0, 32, 13,                             // Level, right-aligned
            SLOT_GENDER_X, 0, 6, 13,                                     // Gender
            SLOT_NUMBERS_RIGHT - 40, 9, 40, 13,                          // HP
            SLOT_NUMBERS_RIGHT - 40, 9, 40, 13,                          // Max HP, right-aligned with its slash
            SLOT_NAME_X + 1, 15, 48, 3                                   // HP bar
        },
        SLOT_NAME_X, 9, 64, 13 // Description text
    }
};

// By layout and slot: Pokémon icon, held item, status condition, menu Poké
// Ball (never created here), x and y of each. The slots after the first of
// each side are a tile to the right where there are two sides.
#define SLOT_SPRITES(left, row) \
    { \
         16 + (left) * TILE_WIDTH, SLOT_WINDOW_TOP_TILES * TILE_HEIGHT + 10 + (row) * 24, \
         27 + (left) * TILE_WIDTH, SLOT_WINDOW_TOP_TILES * TILE_HEIGHT + 19 + (row) * 24, \
        121 + (left) * TILE_WIDTH, SLOT_WINDOW_TOP_TILES * TILE_HEIGHT + 7 + (row) * 24, \
        0, 0 \
    }

static const u8 sPartyMenuSpriteCoords[PARTY_LAYOUT_COUNT][PARTY_SIZE][4 * 2] =
{
    [PARTY_LAYOUT_SINGLE]         = {SLOT_SPRITES(0, 0), SLOT_SPRITES(0, 1), SLOT_SPRITES(0, 2), SLOT_SPRITES(0, 3), SLOT_SPRITES(0, 4), SLOT_SPRITES(0, 5)},
    [PARTY_LAYOUT_DOUBLE]         = {SLOT_SPRITES(0, 0), SLOT_SPRITES(0, 1), SLOT_SPRITES(1, 2), SLOT_SPRITES(1, 3), SLOT_SPRITES(1, 4), SLOT_SPRITES(1, 5)},
    [PARTY_LAYOUT_MULTI]          = {SLOT_SPRITES(0, 0), SLOT_SPRITES(0, 1), SLOT_SPRITES(1, 2), SLOT_SPRITES(1, 3), SLOT_SPRITES(1, 4), SLOT_SPRITES(1, 5)},
    [PARTY_LAYOUT_MULTI_SHOWCASE] = {SLOT_SPRITES(0, 0), SLOT_SPRITES(1, 2), SLOT_SPRITES(1, 3), SLOT_SPRITES(0, 1), SLOT_SPRITES(1, 4), SLOT_SPRITES(1, 5)},
};

// Used only when both Cancel and Confirm are present
static const u32 sConfirmButton_Tilemap[] = INCBIN_U32("graphics/party_menu/confirm_button.bin");
static const u32 sCancelButton_Tilemap[] = INCBIN_U32("graphics/party_menu/cancel_button.bin");

// Text colors for BG, FG, and Shadow in that order
static const u8 sFontColorTable[][3] =
{
    {TEXT_COLOR_TRANSPARENT, SLOT_COLOR_TEXT,   SLOT_COLOR_SHADOW}, // On a slot
    {TEXT_COLOR_TRANSPARENT, SLOT_COLOR_MALE,   SLOT_COLOR_SHADOW},
    {TEXT_COLOR_TRANSPARENT, SLOT_COLOR_FEMALE, SLOT_COLOR_SHADOW},
};

#define SLOT_WINDOW(slot, bgNum, left, row, palNum) \
    [slot] = { \
        .bg = bgNum, \
        .tilemapLeft = left, \
        .tilemapTop = SLOT_WINDOW_TOP_TILES + (row) * 3, \
        .width = 18, \
        .height = 3, \
        .paletteNum = palNum, \
        .baseBlock = SLOT_BASE_BLOCK(slot), \
    }

#define SHARED_WINDOWS \
    [WIN_MSG] = { \
        .bg = 2, \
        .tilemapLeft = 0, \
        .tilemapTop = MESSAGE_WINDOW_TOP, \
        .width = 30, \
        .height = 4, \
        .paletteNum = 0, \
        .baseBlock = MESSAGE_BASE_BLOCK, \
    }, \
    [WIN_HEADER] = { \
        .bg = 1, \
        .tilemapLeft = 0, \
        .tilemapTop = 0, \
        .width = 30, \
        .height = 2, \
        .paletteNum = 0, \
        .baseBlock = HEADER_BASE_BLOCK, \
    }, \
    [WIN_PORTRAIT] = { \
        .bg = 1, \
        .tilemapLeft = PORTRAIT_WINDOW_LEFT, \
        .tilemapTop = PORTRAIT_WINDOW_TOP, \
        .width = PORTRAIT_WINDOW_SIZE, \
        .height = PORTRAIT_WINDOW_SIZE, \
        .paletteNum = 0, \
        .baseBlock = PORTRAIT_BASE_BLOCK, \
    }, \
    [WIN_INFO] = { \
        .bg = 1, \
        .tilemapLeft = INFO_WINDOW_LEFT, \
        .tilemapTop = INFO_WINDOW_TOP, \
        .width = INFO_WINDOW_WIDTH, \
        .height = INFO_WINDOW_HEIGHT, \
        .paletteNum = 0, \
        .baseBlock = INFO_BASE_BLOCK, \
    }, \
    DUMMY_WIN_TEMPLATE

static const struct WindowTemplate sSinglePartyMenuWindowTemplate_SwSh[] =
{
    SLOT_WINDOW(0, 0, 0, 0, 3),
    SLOT_WINDOW(1, 0, 0, 1, 4),
    SLOT_WINDOW(2, 0, 0, 2, 5),
    SLOT_WINDOW(3, 0, 0, 3, 6),
    SLOT_WINDOW(4, 0, 0, 4, 7),
    SLOT_WINDOW(5, 0, 0, 5, 8),
    SHARED_WINDOWS
};

// Double and multi battles: the two Pokémon on the field, then the others
static const struct WindowTemplate sDoublePartyMenuWindowTemplate_SwSh[] =
{
    SLOT_WINDOW(0, 0, 0, 0, 3),
    SLOT_WINDOW(1, 0, 0, 1, 4),
    SLOT_WINDOW(2, 0, 1, 2, 5),
    SLOT_WINDOW(3, 0, 1, 3, 6),
    SLOT_WINDOW(4, 0, 1, 4, 7),
    SLOT_WINDOW(5, 0, 1, 5, 8),
    SHARED_WINDOWS
};

// The partner's slots are on BG2, which slides in (Task_MultiPartnerPartySlideIn)
static const struct WindowTemplate sShowcaseMultiPartyMenuWindowTemplate_SwSh[] =
{
    SLOT_WINDOW(0, 0, 0, 0, 3),
    SLOT_WINDOW(1, 0, 1, 2, 5),
    SLOT_WINDOW(2, 0, 1, 3, 6),
    SLOT_WINDOW(3, 2, 0, 1, 4),
    SLOT_WINDOW(4, 2, 1, 4, 7),
    SLOT_WINDOW(5, 2, 1, 5, 8),
    SHARED_WINDOWS
};

static const struct WindowTemplate sLevelUpStatsWindowTemplate =
{
    .bg = 2,
    .tilemapLeft = 19,
    .tilemapTop = 3,
    .width = 11,
    .height = 12,
    .paletteNum = 0,
    .baseBlock = POPUP_BASE_BLOCK,
};

static const struct WindowTemplate sGiveHowManyItemsWindowTemplate =
{
    .bg = 2,
    .tilemapLeft = YES_NO_WINDOW_LEFT,
    .tilemapTop = MESSAGE_WINDOW_TOP - 2,
    .width = DISPLAY_TILE_WIDTH - YES_NO_WINDOW_LEFT,
    .height = 2,
    .paletteNum = 0,
    .baseBlock = SECOND_POPUP_BASE_BLOCK,
};

static const struct WindowTemplate sWindowTemplate_FirstBattleOakVoiceover =
{
    .bg = 2,
    .tilemapLeft = 2,
    .tilemapTop = 15,
    .width = 27,
    .height = 4,
    .paletteNum = 14,
    .baseBlock = 0x1DF,
};

static const u8 *const sActionStringTable[] =
{
    [PARTY_MSG_CHOOSE_MON]             = gText_ChoosePokemon,
    [PARTY_MSG_CHOOSE_MON_OR_CANCEL]   = gText_ChoosePokemonCancel,
    [PARTY_MSG_CHOOSE_MON_AND_CONFIRM] = gText_ChoosePokemonConfirm,
    [PARTY_MSG_MOVE_TO_WHERE]          = gText_MoveToWhere,
    [PARTY_MSG_TEACH_WHICH_MON]        = gText_TeachWhichPokemon,
    [PARTY_MSG_USE_ON_WHICH_MON]       = gText_UseOnWhichPokemon,
    [PARTY_MSG_GIVE_TO_WHICH_MON]      = gText_GiveToWhichPokemon,
    [PARTY_MSG_NOTHING_TO_CUT]         = gText_NothingToCut,
    [PARTY_MSG_CANT_SURF_HERE]         = gText_CantSurfHere,
    [PARTY_MSG_ALREADY_SURFING]        = gText_AlreadySurfing,
    [PARTY_MSG_CURRENT_TOO_FAST]       = gText_CurrentIsTooFast,
    [PARTY_MSG_ENJOY_CYCLING]          = gText_EnjoyCycling,
    [PARTY_MSG_ALREADY_IN_USE]         = gText_InUseAlready_PM,
    [PARTY_MSG_CANT_USE_HERE]          = gText_CantUseHere,
    [PARTY_MSG_NO_MON_FOR_BATTLE]      = gText_NoPokemonForBattle,
    [PARTY_MSG_CHOOSE_MON_2]           = gText_ChoosePokemon2,
    [PARTY_MSG_NOT_ENOUGH_HP]          = gText_NotEnoughHp,
    [PARTY_MSG_X_MONS_ARE_NEEDED]      = gText_PokemonAreNeeded,
    [PARTY_MSG_MONS_CANT_BE_SAME]      = gText_PokemonCantBeSame, //TODO: regular dialog
    [PARTY_MSG_NO_SAME_HOLD_ITEMS]     = gText_NoIdenticalHoldItems, //TODO: regular dialog
    [PARTY_MSG_UNUSED]                 = gText_EmptyString2,
    [PARTY_MSG_DO_WHAT_WITH_MON]       = gText_DoWhatWithPokemon,
    [PARTY_MSG_RESTORE_WHICH_MOVE]     = gText_RestoreWhichMove, //TODO: set cursor on move slots
    [PARTY_MSG_BOOST_PP_WHICH_MOVE]    = gText_BoostPp,
    [PARTY_MSG_DO_WHAT_WITH_ITEM]      = gText_DoWhatWithItem,
    [PARTY_MSG_DO_WHAT_WITH_MAIL]      = gText_DoWhatWithMail,
    [PARTY_MSG_ALREADY_HOLDING_ONE]    = gText_AlreadyHoldingOne,
    [PARTY_MSG_WHICH_APPLIANCE]        = gText_WhichAppliance,
    [PARTY_MSG_CHOOSE_SECOND_FUSION]   = gText_NextFusionMon,
    [PARTY_MSG_NO_POKEMON]             = COMPOUND_STRING("You have no Pokémon."),
    [PARTY_MSG_CHOOSE_MON_FOR_BOX]     = gText_SendWhichMonToPC,
    [PARTY_MSG_SEND_MON_TO_BOX]        = sText_SendThisMonToPC,
    [PARTY_MSG_MOVE_ITEM_WHERE]        = gText_MoveItemWhere,
};

static const u8 sText_NoUse[] = _("NO USE");

static const u8 *const sDescriptionStringTable[] =
{
    [PARTYBOX_DESC_NO_USE]     = sText_NoUse,
    [PARTYBOX_DESC_ABLE_3]     = gText_Able,
    [PARTYBOX_DESC_FIRST]      = gText_First_PM,
    [PARTYBOX_DESC_SECOND]     = gText_Second_PM,
    [PARTYBOX_DESC_THIRD]      = gText_Third_PM,
    [PARTYBOX_DESC_FOURTH]     = gText_Fourth,
    [PARTYBOX_DESC_ABLE]       = gText_Able2,
    [PARTYBOX_DESC_NOT_ABLE]   = gText_NotAble,
    [PARTYBOX_DESC_ABLE_2]     = gText_Able3,
    [PARTYBOX_DESC_NOT_ABLE_2] = gText_NotAble2,
    [PARTYBOX_DESC_LEARNED]    = gText_Learned,
    [PARTYBOX_DESC_HAVE]       = gText_Have,
    [PARTYBOX_DESC_DONT_HAVE]  = gText_DontHave,
};

static const u16 sUnusedData[] =
{
    0x0108, 0x0151, 0x0160, 0x015b, 0x002e, 0x005c, 0x0102, 0x0153, 0x014b, 0x00ed, 0x00f1, 0x010d, 0x003a, 0x003b, 0x003f, 0x0071,
    0x00b6, 0x00f0, 0x00ca, 0x00db, 0x00da, 0x004c, 0x00e7, 0x0055, 0x0057, 0x0059, 0x00d8, 0x005b, 0x005e, 0x00f7, 0x0118, 0x0068,
    0x0073, 0x015f, 0x0035, 0x00bc, 0x00c9, 0x007e, 0x013d, 0x014c, 0x0103, 0x0107, 0x0122, 0x009c, 0x00d5, 0x00a8, 0x00d3, 0x011d,
    0x0121, 0x013b, 0x000f, 0x0013, 0x0039, 0x0046, 0x0094, 0x00f9, 0x007f, 0x0123,
};

static const u8 sText_Trade4[] = _("TRADE");

struct
{
    const u8 *text;
    TaskFunc func;
} static const sCursorOptions[MENU_FIELD_MOVES] =
{
    [MENU_SUMMARY]         = {COMPOUND_STRING("Summary"),         CursorCb_Summary},
    [MENU_SWITCH]          = {COMPOUND_STRING("Switch"),          CursorCb_Switch},
    [MENU_CANCEL1]         = {gText_Cancel2,                      CursorCb_Cancel1},
    [MENU_ITEM]            = {COMPOUND_STRING("Item"),            CursorCb_Item},
    [MENU_POKEDEX]         = {COMPOUND_STRING("Pokédex"),         CursorCb_Pokedex},
    [MENU_GIVE]            = {gMenuText_Give,                     CursorCb_Give},
    [MENU_TAKE_ITEM]       = {COMPOUND_STRING("Take"),            CursorCb_TakeItem},
    [MENU_MOVE_ITEM]       = {COMPOUND_STRING("Move"),            CursorCb_MoveItem},
    [MENU_MAIL]            = {COMPOUND_STRING("Mail"),            CursorCb_Mail},
    [MENU_TAKE_MAIL]       = {COMPOUND_STRING("Take"),            CursorCb_TakeMail},
    [MENU_READ]            = {COMPOUND_STRING("Read"),            CursorCb_Read},
    [MENU_CANCEL2]         = {gText_Cancel2,                      CursorCb_Cancel2},
    [MENU_SHIFT]           = {COMPOUND_STRING("Shift"),           CursorCb_SendMon},
    [MENU_SEND_OUT]        = {COMPOUND_STRING("Send out"),        CursorCb_SendMon},
    [MENU_ENTER]           = {COMPOUND_STRING("Enter"),           CursorCb_Enter},
    [MENU_NO_ENTRY]        = {COMPOUND_STRING("No entry"),        CursorCb_NoEntry},
    [MENU_STORE]           = {COMPOUND_STRING("Store"),           CursorCb_Store},
    [MENU_REGISTER]        = {gText_Register,                     CursorCb_Register},
    [MENU_TRADE1]          = {sText_Trade4,                       CursorCb_Trade1},
    [MENU_TRADE2]          = {sText_Trade4,                       CursorCb_Trade2},
    [MENU_TOSS]            = {gMenuText_Toss,                     CursorCb_Toss},
    [MENU_LEVEL_UP_MOVES]  = {COMPOUND_STRING("Level moves"),     CursorCb_ChangeLevelUpMoves},
	[MENU_EGG_MOVES]       = {COMPOUND_STRING("Egg moves"),       CursorCb_ChangeEggMoves},
	[MENU_TM_MOVES]        = {COMPOUND_STRING("TM moves"),        CursorCb_ChangeTMMoves},
	[MENU_TUTOR_MOVES]     = {COMPOUND_STRING("Tutor moves"),     CursorCb_ChangeTutorMoves},
    [MENU_SUB_MOVES]       = {COMPOUND_STRING("Learn moves"),     CursorCb_LearnMovesSubMenu},
    [MENU_CATALOG_BULB]    = {COMPOUND_STRING("Light bulb"),      CursorCb_CatalogBulb},
    [MENU_CATALOG_OVEN]    = {COMPOUND_STRING("Microwave oven"),  CursorCb_CatalogOven},
    [MENU_CATALOG_WASHING] = {COMPOUND_STRING("Washing machine"), CursorCb_CatalogWashing},
    [MENU_CATALOG_FRIDGE]  = {COMPOUND_STRING("Refrigerator"),    CursorCb_CatalogFridge},
    [MENU_CATALOG_FAN]     = {COMPOUND_STRING("Electric fan"),    CursorCb_CatalogFan},
    [MENU_CATALOG_MOWER]   = {COMPOUND_STRING("Lawn mower"),      CursorCb_CatalogMower},
    [MENU_CHANGE_FORM]     = {COMPOUND_STRING("Change form"),     CursorCb_ChangeForm},
    [MENU_CHANGE_ABILITY]  = {COMPOUND_STRING("Change Ability"),  CursorCb_ChangeAbility},
    [MENU_PKMN_FOLLOWER]   = {COMPOUND_STRING("{PKMN} Follower"),  CursorCb_PkmnFollower},
};

static const u8 sPartyMenuAction_SummarySwitchCancel[] = {MENU_SUMMARY, MENU_SWITCH, MENU_CANCEL1};
static const u8 sPartyMenuAction_ShiftSummaryCancel[] = {MENU_SHIFT, MENU_SUMMARY, MENU_CANCEL1};
static const u8 sPartyMenuAction_SendOutSummaryCancel[] = {MENU_SEND_OUT, MENU_SUMMARY, MENU_CANCEL1};
static const u8 sPartyMenuAction_SummaryCancel[] = {MENU_SUMMARY, MENU_CANCEL1};
static const u8 sPartyMenuAction_EnterSummaryCancel[] = {MENU_ENTER, MENU_SUMMARY, MENU_CANCEL1};
static const u8 sPartyMenuAction_NoEntrySummaryCancel[] = {MENU_NO_ENTRY, MENU_SUMMARY, MENU_CANCEL1};
static const u8 sPartyMenuAction_StoreSummaryCancel[] = {MENU_STORE, MENU_SUMMARY, MENU_CANCEL1};
static const u8 sPartyMenuAction_GiveTakeItemCancel[] = {MENU_GIVE, MENU_TAKE_ITEM, MENU_MOVE_ITEM, MENU_CANCEL2};
static const u8 sPartyMenuAction_ReadTakeMailCancel[] = {MENU_READ, MENU_TAKE_MAIL, MENU_CANCEL2};
static const u8 sPartyMenuAction_RegisterSummaryCancel[] = {MENU_REGISTER, MENU_SUMMARY, MENU_CANCEL1};
static const u8 sPartyMenuAction_TradeSummaryCancel1[] = {MENU_TRADE1, MENU_SUMMARY, MENU_CANCEL1};
static const u8 sPartyMenuAction_TradeSummaryCancel2[] = {MENU_TRADE2, MENU_SUMMARY, MENU_CANCEL1};
static const u8 sPartyMenuAction_TakeItemTossCancel[] = {MENU_TAKE_ITEM, MENU_TOSS, MENU_CANCEL1};
static const u8 sPartyMenuAction_RotomCatalog[] = {MENU_CATALOG_BULB, MENU_CATALOG_OVEN, MENU_CATALOG_WASHING, MENU_CATALOG_FRIDGE, MENU_CATALOG_FAN, MENU_CATALOG_MOWER, MENU_CANCEL1};
static const u8 sPartyMenuAction_ZygardeCube[] = {MENU_CHANGE_FORM, MENU_CHANGE_ABILITY, MENU_CANCEL1};



static const u8 *const sPartyMenuActions[] =
{
    [ACTIONS_NONE]          = NULL,
    [ACTIONS_SWITCH]        = sPartyMenuAction_SummarySwitchCancel,
    [ACTIONS_SHIFT]         = sPartyMenuAction_ShiftSummaryCancel,
    [ACTIONS_SEND_OUT]      = sPartyMenuAction_SendOutSummaryCancel,
    [ACTIONS_ENTER]         = sPartyMenuAction_EnterSummaryCancel,
    [ACTIONS_NO_ENTRY]      = sPartyMenuAction_NoEntrySummaryCancel,
    [ACTIONS_STORE]         = sPartyMenuAction_StoreSummaryCancel,
    [ACTIONS_SUMMARY_ONLY]  = sPartyMenuAction_SummaryCancel,
    [ACTIONS_ITEM]          = sPartyMenuAction_GiveTakeItemCancel,
    [ACTIONS_MAIL]          = sPartyMenuAction_ReadTakeMailCancel,
    [ACTIONS_REGISTER]      = sPartyMenuAction_RegisterSummaryCancel,
    [ACTIONS_TRADE]         = sPartyMenuAction_TradeSummaryCancel1,
    [ACTIONS_SPIN_TRADE]    = sPartyMenuAction_TradeSummaryCancel2,
    [ACTIONS_TAKEITEM_TOSS] = sPartyMenuAction_TakeItemTossCancel,
    [ACTIONS_ROTOM_CATALOG] = sPartyMenuAction_RotomCatalog,
    [ACTIONS_ZYGARDE_CUBE]  = sPartyMenuAction_ZygardeCube,
};

static const u8 sPartyMenuActionCounts[] =
{
    [ACTIONS_NONE]          = 0,
    [ACTIONS_SWITCH]        = ARRAY_COUNT(sPartyMenuAction_SummarySwitchCancel),
    [ACTIONS_SHIFT]         = ARRAY_COUNT(sPartyMenuAction_ShiftSummaryCancel),
    [ACTIONS_SEND_OUT]      = ARRAY_COUNT(sPartyMenuAction_SendOutSummaryCancel),
    [ACTIONS_ENTER]         = ARRAY_COUNT(sPartyMenuAction_EnterSummaryCancel),
    [ACTIONS_NO_ENTRY]      = ARRAY_COUNT(sPartyMenuAction_NoEntrySummaryCancel),
    [ACTIONS_STORE]         = ARRAY_COUNT(sPartyMenuAction_StoreSummaryCancel),
    [ACTIONS_SUMMARY_ONLY]  = ARRAY_COUNT(sPartyMenuAction_SummaryCancel),
    [ACTIONS_ITEM]          = ARRAY_COUNT(sPartyMenuAction_GiveTakeItemCancel),
    [ACTIONS_MAIL]          = ARRAY_COUNT(sPartyMenuAction_ReadTakeMailCancel),
    [ACTIONS_REGISTER]      = ARRAY_COUNT(sPartyMenuAction_RegisterSummaryCancel),
    [ACTIONS_TRADE]         = ARRAY_COUNT(sPartyMenuAction_TradeSummaryCancel1),
    [ACTIONS_SPIN_TRADE]    = ARRAY_COUNT(sPartyMenuAction_TradeSummaryCancel2),
    [ACTIONS_TAKEITEM_TOSS] = ARRAY_COUNT(sPartyMenuAction_TakeItemTossCancel),
    [ACTIONS_ROTOM_CATALOG] = ARRAY_COUNT(sPartyMenuAction_RotomCatalog),
    [ACTIONS_ZYGARDE_CUBE]  = ARRAY_COUNT(sPartyMenuAction_ZygardeCube),
};

static const u8 *const sUnionRoomTradeMessages[] =
{
    [UR_TRADE_MSG_NOT_MON_PARTNER_WANTS - 1]       = gText_NotPkmnOtherTrainerWants,
    [UR_TRADE_MSG_NOT_EGG - 1]                     = gText_ThatIsntAnEgg,
    [UR_TRADE_MSG_MON_CANT_BE_TRADED_NOW - 1]      = gText_PkmnCantBeTradedNow,
    [UR_TRADE_MSG_MON_CANT_BE_TRADED - 1]          = gText_PkmnCantBeTraded,
    [UR_TRADE_MSG_PARTNERS_MON_CANT_BE_TRADED - 1] = gText_OtherTrainersPkmnCantBeTraded,
    [UR_TRADE_MSG_EGG_CANT_BE_TRADED -1]           = gText_EggCantBeTradedNow,
    [UR_TRADE_MSG_PARTNER_CANT_ACCEPT_MON - 1]     = gText_OtherTrainerCantAcceptPkmn,
    [UR_TRADE_MSG_CANT_TRADE_WITH_PARTNER_1 - 1]   = gText_CantTradeWithTrainer,
    [UR_TRADE_MSG_CANT_TRADE_WITH_PARTNER_2 - 1]   = gText_CantTradeWithTrainer,
};

static const struct OamData sOamData_HeldItem =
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

static const union AnimCmd sSpriteAnim_HeldItem[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_HeldMail[] =
{
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_END
};

static const union AnimCmd *const sSpriteAnimTable_HeldItem[] =
{
    sSpriteAnim_HeldItem,
    sSpriteAnim_HeldMail,
};

const struct SpriteSheet gSpriteSheet_HeldItem =
{
    .data = sHeldItemGfx, .size = sizeof(sHeldItemGfx), .tag = TAG_HELD_ITEM
};

static const struct SpritePalette sSpritePalette_HeldItem =
{
    .data = gHeldItemPalette, .tag = TAG_HELD_ITEM
};

static const struct SpriteTemplate sSpriteTemplate_HeldItem =
{
    .tileTag = TAG_HELD_ITEM,
    .paletteTag = TAG_HELD_ITEM,
    .oam = &sOamData_HeldItem,
    .anims = sSpriteAnimTable_HeldItem,
};

static const struct SpritePalette sSpritePal_PartyMonShadow =
{
    .data = sMonShadowPalette,
    .tag = TAG_MON_SHADOW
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
    .affineParam = 0
};

static const union AnimCmd sSpriteAnim_StatusPoison[] =
{
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_StatusParalyzed[] =
{
    ANIMCMD_FRAME(4, 0),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_StatusSleep[] =
{
    ANIMCMD_FRAME(8, 0),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_StatusFrozen[] =
{
    ANIMCMD_FRAME(12, 0),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_StatusBurn[] =
{
    ANIMCMD_FRAME(16, 0),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_StatusPokerus[] =
{
    ANIMCMD_FRAME(20, 0),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_StatusFaint[] =
{
    ANIMCMD_FRAME(24, 0),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_StatusFrostbite[] =
{
    ANIMCMD_FRAME(28, 0),
    ANIMCMD_END
};

static const union AnimCmd *const sSpriteTemplate_StatusCondition[] =
{
    sSpriteAnim_StatusPoison,
    sSpriteAnim_StatusParalyzed,
    sSpriteAnim_StatusSleep,
    sSpriteAnim_StatusFrozen,
    sSpriteAnim_StatusBurn,
    sSpriteAnim_StatusPokerus,
    sSpriteAnim_StatusFaint,
    sSpriteAnim_StatusFrostbite
};

static const struct CompressedSpriteSheet sSpriteSheet_StatusIcons =
{
#if SWSH_PARTY_MENU == TRUE
    .data = sStatusGfx_Icons_SwSh,
#else
    .data = gStatusGfx_Icons,
#endif
    .size = 0x400,
    .tag = TAG_STATUS_ICONS
};

static const struct SpritePalette sSpritePalette_StatusIcons =
{
    .data = sStatusPal_Icons_SwSh,
    .tag = TAG_HELD_ITEM
};

const struct SpriteTemplate gSpriteTemplate_StatusIcons =
{
    .tileTag = TAG_STATUS_ICONS,
    .paletteTag = TAG_HELD_ITEM,
    .oam = &sOamData_StatusCondition,
    .anims = sSpriteTemplate_StatusCondition,
};

static const u8 *const sUnused_StatStrings[] =
{
    gText_HP4,
    gText_Attack3,
    gText_Defense3,
    gText_SpAtk4,
    gText_SpDef4,
    gText_Speed2
};

#define ROTOM_BASE_MOVE  MOVE_THUNDER_SHOCK
#define ROTOM_HEAT_MOVE  MOVE_OVERHEAT
#define ROTOM_WASH_MOVE  MOVE_HYDRO_PUMP
#define ROTOM_FROST_MOVE MOVE_BLIZZARD
#define ROTOM_FAN_MOVE   MOVE_AIR_SLASH
#define ROTOM_MOW_MOVE   MOVE_LEAF_STORM

static const u16 sRotomFormChangeMoves[5] =
{
    ROTOM_HEAT_MOVE,
    ROTOM_WASH_MOVE,
    ROTOM_FROST_MOVE,
    ROTOM_FAN_MOVE,
    ROTOM_MOW_MOVE,
};
