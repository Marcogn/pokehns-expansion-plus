#include "global.h"
#include "constants/party_menu.h"
#if PARTY_MENU_STYLE_OPTION
#define PARTY_MENU_VARIANT_SWSH
#include "party_menu_variant.h"
#endif

#include "malloc.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_controllers.h"
#include "battle_gfx_sfx_util.h"
#include "battle_interface.h"
#include "battle_pike.h"
#include "battle_pyramid.h"
#include "battle_pyramid_bag.h"
#include "item_icon.h"
#include "bg.h"
#include "contest.h"
#include "data.h"
#include "decompress.h"
#include "easy_chat.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "evolution_scene.h"
#include "field_control_avatar.h"
#include "field_effect.h"
#include "field_move.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "field_specials.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "fldeff.h"
#include "fldeff_misc.h"
#include "follower_npc.h"
#include "frontier_util.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "international_string_util.h"
#include "item.h"
#include "item_menu.h"
#include "item_use.h"
#include "pokemon_storage_system.h"
#include "caps.h"
#include "link.h"
#include "link_rfu.h"
#include "mail.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "menu_specialized.h"
#include "metatile_behavior.h"
#include "move_relearner.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "comfy_anim.h"
#include "player_pc.h"
#include "pokemon.h"
#include "pokerus.h"
#include "pokemon_icon.h"
#include "pokemon_jump.h"
#include "pokemon_storage_system.h"
#include "pokemon_summary_screen.h"
#include "pokedex.h"
#include "pokedex_plus_hgss.h"
#include "region_map.h"
#include "pokeball.h"
#include "reshow_battle_screen.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "start_menu.h"
#include "string_util.h"
#include "swsh_party_menu.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "option_menu.h"
#include "surfable.h"
#include "trade.h"
#include "union_room.h"
#include "window.h"
#include "constants/battle.h"
#include "constants/battle_frontier.h"
#include "constants/field_effects.h"
#include "constants/field_move.h"
#include "constants/form_change_types.h"
#include "constants/item_effects.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/party_menu.h"
#include "constants/pokemon_icon.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "ui_kit.h"
#include "ui_theme.h"

#if SWSH_PARTY_MENU || PARTY_MENU_STYLE_OPTION

enum {
    MENU_SUMMARY,
    MENU_SWITCH,
    MENU_CANCEL1,
    MENU_ITEM,
    MENU_POKEDEX,
    MENU_GIVE,
    MENU_TAKE_ITEM,
    MENU_MOVE_ITEM,
    MENU_MAIL,
    MENU_TAKE_MAIL,
    MENU_READ,
    MENU_CANCEL2,
    MENU_SHIFT,
    MENU_SEND_OUT,
    MENU_ENTER,
    MENU_NO_ENTRY,
    MENU_STORE,
    MENU_REGISTER,
    MENU_TRADE1,
    MENU_TRADE2,
    MENU_LEVEL_UP_MOVES,
    MENU_EGG_MOVES,
    MENU_TM_MOVES,
    MENU_TUTOR_MOVES,
    MENU_SUB_MOVES,
    MENU_TOSS,
    MENU_CATALOG_BULB,
    MENU_CATALOG_OVEN,
    MENU_CATALOG_WASHING,
    MENU_CATALOG_FRIDGE,
    MENU_CATALOG_FAN,
    MENU_CATALOG_MOWER,
    MENU_CHANGE_FORM,
    MENU_CHANGE_ABILITY,
    MENU_PKMN_FOLLOWER,
    MENU_FIELD_MOVES
};

// IDs for the action lists that appear when a party mon is selected
enum {
    ACTIONS_NONE,
    ACTIONS_SWITCH,
    ACTIONS_SHIFT,
    ACTIONS_SEND_OUT,
    ACTIONS_ENTER,
    ACTIONS_NO_ENTRY,
    ACTIONS_STORE,
    ACTIONS_SUMMARY_ONLY,
    ACTIONS_ITEM,
    ACTIONS_MAIL,
    ACTIONS_REGISTER,
    ACTIONS_TRADE,
    ACTIONS_SPIN_TRADE,
    ACTIONS_MOVES_SUB,
    ACTIONS_TAKEITEM_TOSS,
    ACTIONS_ROTOM_CATALOG,
    ACTIONS_ZYGARDE_CUBE,
};

enum {
    PARTY_BOX_LEFT_COLUMN,
    PARTY_BOX_RIGHT_COLUMN,
    PARTY_BOX_SWSH_COLUMN,
};

enum {
    TAG_POKEBALL = 1200,
    TAG_POKEBALL_SMALL,
    TAG_STATUS_ICONS,
};

#define TAG_HELD_ITEM               55120
#define TAG_HOVER_ITEM              55122
#define TAG_HELD_ITEM_ICON_BASE     55123
#define TAG_MON_SHADOW              55140
#define TAG_SWITCH_ITEM_1           55141
#define TAG_SWITCH_ITEM_2           55142
#define TAG_SELECTED_MON_ITEM_ICON  55170

#define MENU_DIR_DOWN     1
#define MENU_DIR_UP      -1
#define MENU_DIR_RIGHT    2
#define MENU_DIR_LEFT    -2

enum {
    // Window ids 0-5 are implicitly assigned to each party Pokémon in InitPartyMenuBoxes
    WIN_MSG = PARTY_SIZE,
    WIN_HEADER,
    WIN_PORTRAIT,
    WIN_INFO, // name, level and item of the selected Pokémon, and the buttons
};

#define POPUP_ROWS_MAX 12

// The list that opens over the menu: actions, items, moves, Yes/No.
struct PartyPopup
{
    const u8 *texts[POPUP_ROWS_MAX];
    u8 colors[POPUP_ROWS_MAX]; // of the text while the row is not selected
    u8 windowId;
    u8 count;
    u8 cursor;
    u8 rowHeight;
    u8 switchRow; // the row with an on/off ball at its end, POPUP_ROWS_MAX for none
    bool8 switchOn;
    bool8 silent; // A makes no sound here: the action does
};

struct PartyMenuBoxInfoRects
{
    void (*blitFunc)(u8, u8, u8, u8, u8, bool8);
    u8 dimensions[24];
    u8 descTextLeft;
    u8 descTextTop;
    u8 descTextWidth;
    u8 descTextHeight;
};

struct PartyMenuInternal
{
    TaskFunc task;
    MainCallback exitCallback;
    u32 chooseHalf:1;
    u32 lastSelectedSlot:3;  // Used to return to same slot when going left/right bewtween columns
    u32 spriteIdConfirmPokeball:7;
    u32 spriteIdCancelPokeball:7;
    u32 messageId:14;
    // Cursor movement state
    u8 comfyAnimX;
    u8 comfyAnimY;
    // Each party slot keeps its own animation so quickly scrolling through the
    // list leaves the previous slots smoothly returning to their resting place.
    struct ComfyAnim slotAnims[PARTY_SIZE];
    s16 slotSpriteOffsets[PARTY_SIZE];
    u8 offsetCursorSpriteId;
    s16 cursorSpriteOffset;

    // Item mode (activated by selecting Item in mon menu)
    bool8 inItemMode;

    u8 windowId[3];
    u8 actions[12];
    u8 numActions;
    struct PartyPopup popup;
    bool8 messageOpen;
    s16 switchCounter;
    s16 data[16];
};

struct PartyMenuBox
{
    const struct PartyMenuBoxInfoRects *infoRects;
    const u8 *spriteCoords;
    u8 windowId;
    u8 monSpriteId;
    u8 itemSpriteId;
    u8 pokeballSpriteId;
    u8 statusSpriteId;
};

// EWRAM vars
static EWRAM_DATA struct PartyMenuInternal *sPartyMenuInternal = NULL;
#if !PARTY_MENU_STYLE_OPTION
EWRAM_DATA struct PartyMenu gPartyMenu = {0};
#endif
static EWRAM_DATA struct PartyMenuBox *sPartyMenuBoxes = NULL;
static EWRAM_DATA u8 *sPartyBgTilemapBuffer = NULL;
static EWRAM_DATA u8 *sPartyBg3TilemapBuffer = NULL;
#if !PARTY_MENU_STYLE_OPTION
EWRAM_DATA bool8 gPartyMenuUseExitCallback = 0;
EWRAM_DATA u8 gSelectedMonPartyId = 0;
EWRAM_DATA MainCallback gPostMenuFieldCallback = NULL;
#endif
static EWRAM_DATA u16 *sSlot1TilemapBuffer = 0; // for switching party slots
static EWRAM_DATA u16 *sSlot2TilemapBuffer = 0; //
#if !PARTY_MENU_STYLE_OPTION
EWRAM_DATA u8 gSelectedOrderFromParty[MAX_FRONTIER_PARTY_SIZE] = {0};
#endif
static EWRAM_DATA u16 sPartyMenuItemId = 0;
#if !PARTY_MENU_STYLE_OPTION
EWRAM_DATA u8 gBattlePartyCurrentOrder[PARTY_SIZE / 2] = {0}; // bits 0-3 are the current pos of Slot 1, 4-7 are Slot 2, and so on
#endif
#if TESTING
static EWRAM_DATA bool8 sSkipGiveHeldItemVisualsForTest = FALSE;
static EWRAM_DATA bool8 sSkipTossHeldItemVisualsForTest = FALSE;
static EWRAM_DATA bool8 sInvalidHeldItemSpriteAccessForTest = FALSE;
#endif
static EWRAM_DATA u8 sFusionFirstMonSlot = 0; // Fusion item: selected first mon slot
static EWRAM_DATA u16 sFusionFirstMonSpecies = 0; // Fusion item: selected first mon species
static EWRAM_DATA u8 sInitialLevel = 0;
static EWRAM_DATA u8 sFinalLevel = 0;
static EWRAM_DATA bool8 sLevelUpMoveLearningInProgress = FALSE;
static EWRAM_DATA u8 sItemIconSpriteId = 0;
static EWRAM_DATA u8 sMonSpriteId = 0;
static EWRAM_DATA u8 sMonShadowSpriteId = 0;
static EWRAM_DATA u8 sSelectedMonItemSpriteId = 0;
static EWRAM_DATA u16 sMonAnimTimer = 0;
// Saved party menu state for reopening after opening the PC Move Pokémon UI
#if SWSH_PARTY_MENU_PC_ACCESS
static EWRAM_DATA u8 sSavedPartyMenuType = 0;
static EWRAM_DATA u8 sSavedPartyLayout = 0;
static EWRAM_DATA u8 sSavedPartyAction = 0;
static EWRAM_DATA u8 sSavedPartyMessageId = 0;
static EWRAM_DATA TaskFunc sSavedPartyTask = NULL;
static EWRAM_DATA MainCallback sSavedPartyExitCallback = NULL;
static EWRAM_DATA u8 sSavedPartySlotId = 0;
#endif


// IWRAM common
#if !PARTY_MENU_STYLE_OPTION
COMMON_DATA void (*gItemUseCB)(u8, TaskFunc) = NULL;
#endif

static void ResetPartyMenu(void);
static void CB2_InitPartyMenu(void);
static void CB2_ReloadPartyMenu(void);
static bool8 ShowPartyMenu(void);
static bool8 ReloadPartyMenu(void);
static void SetPartyMonsAllowedInMinigame(void);
static void ExitPartyMenu(void);
static bool8 AllocPartyMenuBg(void);
static bool8 DecompressGraphics(void);
static void InitPartyMenuWindows(u8);
static void LoadPartyMenuWindows(void);
static void ShowSelectedMonInfo(void);
static void InitPartyMenuBoxes(u8);
static void LoadPartyMenuBoxes(u8);
static bool8 CreatePartyMonSpritesLoop(void);
static bool8 RenderPartyMenuBoxes(void);
static void Task_ExitPartyMenu(u8);
static void FreePartyPointers(void);
static u8 LoadMonGfxAndSprite(struct Pokemon *, s16 *, bool32);
static u8 CreateMonSprite(struct Pokemon *, bool32);
static void DestroyMonSprite(void);
static void UpdateSelectedMonItemSprite(void);
static void DestroySelectedMonItemSprite(void);
static void UpdatePartyMonSprite(u8);
static void ShowSelectedMon(u8);
static void SpriteCB_PartyMonPokemon(struct Sprite *);
static void RunMonAnimTimer(void);
static void DisplayPartyPokemonDataForMultiBattle(u8);
static void DrawEmptySlot(u8 windowId);
static void DisplayPartyPokemonDataForRelearner(u8);
static void DisplayPartyPokemonDataForContest(u8);
static void DisplayPartyPokemonDataForChooseHalf(u8);
static void DisplayPartyPokemonDataForFusion(u8);
static void DisplayPartyPokemonDataForFormChange(u8);
static void DisplayPartyPokemonDataForWirelessMinigame(u8);
static void DisplayPartyPokemonDataForBattlePyramidHeldItem(u8);
static bool8 DisplayPartyPokemonDataForItemOrTutor(u8);
static void DisplayPartyPokemonData(u8);
static void DisplayPartyPokemonNickname(struct Pokemon *, struct PartyMenuBox *, u8);
static void DisplayPartyPokemonLevelCheck(struct Pokemon *, struct PartyMenuBox *, u8);
static void DisplayPartyPokemonGenderNidoranCheck(struct Pokemon *, struct PartyMenuBox *, u8);
static void DisplayPartyPokemonHPCheck(struct Pokemon *, struct PartyMenuBox *, u8);
static void DisplayPartyPokemonMaxHPCheck(struct Pokemon *, struct PartyMenuBox *, u8);
static void DisplayPartyPokemonHPBarCheck(struct Pokemon *, struct PartyMenuBox *);
static void DisplayPartyPokemonDescriptionText(u8, struct PartyMenuBox *, u8);
static bool8 IsMonAllowedInMinigame(u8);
static void DisplayPartyPokemonDataToTeachMove(u8, enum Move);
static enum CanMoveBeLearned CanTeachMove(struct Pokemon *, enum Move);
static void DisplayPartyPokemonBarDetail(u8, const u8 *, u8, const u8 *);
static void DisplayPartyPokemonBarDetailToFit(u8 windowId, const u8 *str, u8 color, const u8 *align, u32 width);
static void DisplayPartyPokemonLevel(u8, struct PartyMenuBox *);
static void DisplayPartyPokemonGender(u8, u16, u8 *, struct PartyMenuBox *);
static void DisplayPartyPokemonHP(u16 hp, u16 maxHp, struct PartyMenuBox *menuBox);
static void DisplayPartyPokemonMaxHP(u16, struct PartyMenuBox *);
static void DisplayPartyPokemonHPBar(u16, u16, struct PartyMenuBox *);
static void CreatePartyMonIconSpriteParameterized(u16 species, u32 pid, bool32 isShiny, bool32 isEgg, struct PartyMenuBox *menuBox, u8 priority);
static void CreatePartyMonHeldItemSpriteParameterized(u16, enum Item, struct PartyMenuBox *);
static void CreatePartyMonStatusSpriteParameterized(u16, u8, struct PartyMenuBox *);
// These next 4 functions are essentially redundant with the above 4
// The only difference is that rather than receive the data directly they retrieve it from the mon struct
static void CreatePartyMonHeldItemSprite(struct Pokemon *, struct PartyMenuBox *);
static void CreatePartyMonIconSprite(struct Pokemon *, struct PartyMenuBox *, u32);
static void CreatePartyMonStatusSprite(struct Pokemon *, struct PartyMenuBox *);
static void CreateItemIconSprite(struct PartyMenuBox *, u8, enum Item);
static void CreateItemMoveSprite(u8, u8, enum Item);
static void DestroyItemIconSprite(void);
static void AnimateSelectedPartyIcon(u8, u8);
static void PartyMenuStartSpriteAnim(u8, u8);
static enum SlotState GetSlotState(u8, bool32);
static void LoadSlotPalette(u8, enum SlotState);
static void CreateCursorItemSprite(u8);
static void CloseMessage(void);
static void UpdateSelectedMonInfoVisibility(void);
static s8 Popup_ProcessYesNoInput(void);
static bool8 PartyBoxPal_ParnterOrDisqualifiedInArena(u8);
static u8 GetPartyIdFromBattleSlot(u8);
static void Task_ClosePartyMenuAndSetCB2(u8);
static void UpdatePartyToFieldOrder(void);
static void HandleChooseMonCancel(u8, s8 *);
static void HandleChooseMonSelection(u8, s8 *);
static u16 PartyMenuButtonHandler(s8 *);
static s8 *GetCurrentPartySlotPtr(void);
static bool8 IsSelectedMonNotEgg(u8 *);
static bool8 DoesSelectedMonKnowHM(u8 *);
static void PartyMenuRemoveWindow(u8 *);
static void CB2_SetUpExitToBattleScreen(void);
static void Task_ClosePartyMenuAfterText(u8);
static void TryTutorSelectedMon(u8);
static void TryGiveMailToSelectedMon(u8);
static void TryGiveItemOrMailToSelectedMon(u8);
static void SwitchSelectedMons(u8);
static void TryEnterMonForMinigame(u8, u8);
static void Task_TryCreateSelectionWindow(u8);
static void FinishTwoMonAction(u8);
static void CancelParticipationPrompt(u8);
static bool8 DisplayCancelChooseMonYesNo(u8);
static const u8 *GetFacilityCancelString(void);
static void Task_CancelChooseMonYesNo(u8);
static void PartyMenuDisplayYesNoMenu(void);
static void Task_HandleCancelChooseMonYesNoInput(u8);
static void Task_ReturnToChooseMonAfterText(u8);
static void UpdateCurrentPartySelection(s8 *, s8);
static void InitPartySlotAnimations(void);
static void InitPartySlotScanlineEffect(void);
static void UpdatePartySlotAnimations(void);
static void ApplyPartySlotOffsetToSprite(struct PartyMenuBox *, u8);
static void UpdatePartySelectionSingleLayout(s8 *, s8);
static void UpdatePartySelectionDoubleLayout(s8 *, s8);
static s8 GetNewSlotDoubleLayout(s8, s8);
static void PrintMessage(const u8 *);
static void Task_PrintAndWaitForText(u8);
static bool16 IsMonAllowedInPokemonJump(struct Pokemon *);
static bool16 IsMonAllowedInDodrioBerryPicking(struct Pokemon *);
static void Task_CancelParticipationYesNo(u8);
static void Task_HandleCancelParticipationYesNoInput(u8);
static void SetPartyMonFieldSelectionActions(struct Pokemon *, u8);
static void SetPartyMonLearnMoveSelectionActions(struct Pokemon*, u8);
static u8 GetPartyMenuActionsTypeInBattle(struct Pokemon *);
static u8 GetPartyMenuActionsType(struct Pokemon *mon);
static u8 GetPartySlotEntryStatus(s8);
static void Task_UpdateHeldItemSprite(u8);
static void Task_HandleSelectionMenuInput(u8);
static void CB2_ShowPokemonSummaryScreen(void);
static void UpdatePartyToBattleOrder(void);
static void SlidePartyMenuBoxOneStep(u8);
static void Task_SlideSelectedSlotsOffscreen(u8);
static void SwitchPartyMon(void);
static void Task_SlideSelectedSlotsOnscreen(u8);
static void CB2_SelectBagItemToGive(void);
static void CB2_GiveHoldItem(void);
static void CB2_WriteMailToGiveMon(void);
static void Task_SwitchHoldItemsPrompt(u8);
static void Task_GiveHoldItem(u8);
static void Task_SwitchItemsYesNo(u8);
static void Task_HandleSwitchItemsYesNoInput(u8);
static void Task_WriteMailToGiveMonAfterText(u8);
static void CB2_ReturnToPartyMenuFromWritingMail(void);
static void Task_DisplayGaveMailFromPartyMessage(u8);
static void UpdatePartyMonHeldItemSprite(struct Pokemon *, struct PartyMenuBox *);
static void Task_TossHeldItemYesNo(u8 taskId);
static void Task_HandleTossHeldItemYesNoInput(u8);
static void Task_TossHeldItem(u8);
static void CB2_ReadHeldMail(void);
static void CB2_ReturnToPartyMenuFromReadingMail(void);
static void Task_SendMailToPCYesNo(u8);
static void Task_HandleSendMailToPCYesNoInput(u8);
static void Task_LoseMailMessageYesNo(u8);
static void Task_HandleLoseMailMessageYesNoInput(u8);
static bool8 TrySwitchInPokemon(void);
static void Task_SpinTradeYesNo(u8);
static void Task_HandleSpinTradeYesNoInput(u8);
static void Task_CancelAfterAorBPress(u8);
static void DisplayFieldMoveExitAreaMessage(u8);
static void DisplayCantUseFlashMessage(void);
static void DisplayCantUseSurfMessage(void);
static void Task_FieldMoveExitAreaYesNo(u8);
static void Task_HandleFieldMoveExitAreaYesNoInput(u8);
static void Task_FieldMoveWaitForFade(u8);
static u16 GetFieldMoveMonSpecies(void);
static void UpdatePartyMonHPBar(u8, struct Pokemon *);
static void SpriteCB_UpdatePartyMonIcon(struct Sprite *);
static void SpriteCB_BouncePartyMonIcon(struct Sprite *);
static void ShowOrHideHeldItemSprite(enum Item, struct PartyMenuBox *);
static void CreateHeldItemSpriteForTrade(u8, bool8);
static void SpriteCB_HeldItem(struct Sprite *);
static void SetPartyMonAilmentGfx(struct Pokemon *, struct PartyMenuBox *);
static void UpdatePartyMonAilmentGfx(u8, struct PartyMenuBox *);
static u8 GetPartyLayoutFromBattleType(void);
static void Task_SetSacredAshCB(u8);
static void CB2_ReturnToBagMenu(void);
static void Task_DisplayHPRestoredMessage(u8);
static u16 ItemEffectToMonEv(struct Pokemon *, u8);
static void ItemEffectToStatString(u8, u8 *);
static void ReturnToUseOnWhichMon(u8);
static void SetSelectedMoveForItem(u8);
static void TryUseItemOnMove(u8);
static void Task_LearnedMove(u8);
static void Task_ReplaceMoveYesNo(u8);
static void Task_DoLearnedMoveFanfareAfterText(u8);
static void Task_LearnNextMoveOrClosePartyMenu(u8);
static void Task_TryLearningNextMove(u8);
static void Task_HandleReplaceMoveYesNoInput(u8);
static void Task_ShowSummaryScreenToForgetMove(u8);
static void StopLearningMovePrompt(u8);
static void CB2_ShowSummaryScreenToForgetMove(void);
static void CB2_ReturnToPartyMenuWhileLearningMove(void);
static void Task_ReturnToPartyMenuWhileLearningMove(u8);
static void DisplayPartyMenuForgotMoveMessage(u8);
static void Task_PartyMenuReplaceMove(u8);
static void Task_HandleStopLearningMove(u8 taskId);
static void Task_StopLearningMoveYesNo(u8);
static void Task_HandleStopLearningMoveYesNoInput(u8);
static void Task_TryLearningNextMoveAfterText(u8);
static void BufferMonStatsToTaskData(struct Pokemon *, s16 *);
static void UpdateMonDisplayInfoAfterRareCandy(u8, struct Pokemon *);
static void Task_DisplayLevelUpStatsPg1(u8);
static void DisplayLevelUpStatsPg1(u8);
static void Task_DisplayLevelUpStatsPg2(u8);
static void DisplayLevelUpStatsPg2(u8);
static void Task_TryLearnNewMoves(u8);
static void PartyMenuTryEvolution(u8);
static void DisplayMonNeedsToReplaceMove(u8);
static void DisplayMonLearnedMove(u8, u16);
static void UseSacredAsh(u8);
static void Task_SacredAshLoop(u8);
static void Task_SacredAshDisplayHPRestored(u8);
static void GiveItemOrMailToSelectedMon(u8);
static void DisplayItemMustBeRemovedFirstMessage(u8);
static void Task_SwitchItemsFromBagYesNo(u8);
static void CB2_WriteMailToGiveMonFromBag(void);
static void GiveItemToSelectedMon(u8);
static void Task_UpdateHeldItemSpriteAndClosePartyMenu(u8);
static void CB2_ReturnToPartyOrBagMenuFromWritingMail(void);
static bool8 ReturnGiveItemToBagOrPC(enum Item);
static void Task_DisplayGaveMailFromBagMessage(u8);
static void Task_HandleSwitchItemsFromBagYesNoInput(u8);
static void Task_ValidateChosenHalfParty(u8);
static void Task_ShowChosenHalfPartyYesNo(u8);
static void Task_HandleChosenHalfPartyYesNoInput(u8);
static void UnselectLastBattleEntry(void);
static bool8 GetBattleEntryEligibility(struct Pokemon *);
static bool8 HasPartySlotAlreadyBeenSelected(u8);
static u8 GetBattleEntryLevelCap(void);
static u8 GetMaxBattleEntries(void);
static u8 GetMinBattleEntries(void);
static void Task_ContinueChoosingHalfParty(u8);
static void BufferBattlePartyOrder(u8 *, bool8);
static void BufferBattlePartyOrderBySide(u8 *, u8, enum BattlerId);
static void Task_InitMultiPartnerPartySlideIn(u8);
static void Task_MultiPartnerPartySlideIn(u8);
static void SlideMultiPartyMenuBoxSpritesOneStep(u8);
static void Task_WaitAfterMultiPartnerPartySlideIn(u8);
static void BufferMonSelection(void);
static void Task_PartyMenuWaitForFade(u8 taskId);
static void Task_ChooseContestMon(u8 taskId);
static void CB2_ChooseContestMon(void);
static void Task_ChoosePartyMon(u8 taskId);
static void Task_ChooseMonForMoveRelearner(u8);
static void CB2_ChooseMonForMoveRelearner(void);
static void Task_BattlePyramidChooseMonHeldItems(u8);
static void ShiftMoveSlot(struct BoxPokemon *, u8, u8);
static void DrawSlotBody(u8, u8, u8, u8, u8, bool8);
static void CursorCb_Summary(u8);
static void CursorCb_Switch(u8);
static void CursorCb_Cancel1(u8);
static void CursorCb_Item(u8);
static void CursorCb_Pokedex(u8);
static void CB2_OpenPartyPokedex(void);
static void CB2_ReturnToPartyMenuFromPokedex(void);
static void CursorCb_Give(u8);
static void CursorCb_TakeItem(u8);
static void CursorCb_MoveItem(u8);
static void CursorCb_Mail(u8);
static void CursorCb_Read(u8);
static void CursorCb_TakeMail(u8);
static void CursorCb_Cancel2(u8);
static void CursorCb_SendMon(u8);
static void CursorCb_Enter(u8);
static void CursorCb_NoEntry(u8);
static void CursorCb_Store(u8);
static void CursorCb_Register(u8);
static void CursorCb_Trade1(u8);
static void CursorCb_Trade2(u8);
static void CursorCb_Toss(u8);
static void CursorCb_FieldMove(u8);
static void CursorCb_ChangeLevelUpMoves(u8);
static void CursorCb_ChangeEggMoves(u8);
static void CursorCb_ChangeTMMoves(u8);
static void CursorCb_ChangeTutorMoves(u8);
static void CursorCb_LearnMovesSubMenu(u8);
static void CursorCb_CatalogBulb(u8);
static void CursorCb_CatalogOven(u8);
static void CursorCb_CatalogWashing(u8);
static void CursorCb_CatalogFridge(u8);
static void CursorCb_CatalogFan(u8);
static void CursorCb_CatalogMower(u8);
static void CursorCb_ChangeForm(u8);
static void CursorCb_ChangeAbility(u8);
static void CursorCb_PkmnFollower(u8);
static u8 GetFirstLiveMonIndex(void);
void TryItemHoldFormChange(struct Pokemon *mon, s8 slotId);
static void ShowMoveSelectWindow(u8 slot);
static void Task_HandleWhichMoveInput(u8 taskId);
static u8 IsFusionMon(u16 species);
static void Task_HideFollowerNPCForTeleport(u8);
static void FieldCallback_RockClimb(void);
#if SWSH_PARTY_MENU_PC_ACCESS
static void SavePartyMenuStateForPC(void);
static void CB2_ReopenPartyMenuFromPC(void);
#endif
// Multiuse item code from Kasen
static void DisplayGiveHowManyMessage(void);
static bool8 DoesItemIncreaseEV(u8 itemType);
static bool32 CanItemBeTossed(enum Item);
static bool8 ShouldLevelUpItemUseLevelCap(void);
static u16 GetMaxLevelUpItemQuantity(struct Pokemon *mon, u8 holdEffectParam, u16 quantityInBag);
static void ClearHowManyItemsWindow(u8 taskId);
static void PrintHowManyItemsWindow(u8 taskId);
static void Task_GiveHowManyItems(u8 taskId);
static void Task_GiveHowManyItemsHandleInput(u8 taskId);
static void Task_ReturnToUseOnWhichMonAfterText(u8 taskId);
static void ItemUse_ApplyEvReduceBerry(u8 taskId);
static void ItemUse_ApplyEvIncreaseItem(u8 taskId);
static void ItemUse_ApplyExpCandy(u8 taskId);

static void Task_FirstBattleEnterParty_DarkenScreen(u8 taskId);
static void Task_FirstBattleEnterParty_WaitDarken(u8 taskId);
static void Task_FirstBattleEnterParty_CreatePrinter(u8 taskId);
static void Task_FirstBattleEnterParty_RunPrinterMsg1(u8 taskId);
static void Task_FirstBattleEnterParty_LightenFirstMonIcon(u8 taskId);
static void Task_FirstBattleEnterParty_WaitLightenFirstMonIcon(u8 taskId);
static void Task_FirstBattleEnterParty_StartPrintMsg2(u8 taskId);
static void Task_FirstBattleEnterParty_RunPrinterMsg2(u8 taskId);
static void Task_FirstBattleEnterParty_FadeNormal(u8 taskId);
static void Task_FirstBattleEnterParty_WaitFadeNormal(u8 taskId);

static const u8 sText_askText[] = _("Would you like to change {STR_VAR_1}'s\nability to {STR_VAR_2}?");
static const u8 sText_doneText[] = _("{STR_VAR_1}'s ability became\n{STR_VAR_2}!{PAUSE_UNTIL_PRESS}");
static const u8 sText_ChangePokeballAsk[] = _("Use the {STR_VAR_2} to change\n{STR_VAR_1}'s Ball?");
static const u8 sText_ChangePokeballDone[] = _("{STR_VAR_1}'s Ball was changed\nto the {STR_VAR_2}.{PAUSE_UNTIL_PRESS}");
static const u8 sText_PokeballAlreadyMatches[] = _("That Pokémon is already in\nthat kind of Ball.{PAUSE_UNTIL_PRESS}");
static const u8 sText_askShinyText[] = _("Would you like to turn {STR_VAR_1}\nshiny?");
static const u8 sText_doneShinyText[] = _("{STR_VAR_1} became shiny!{PAUSE_UNTIL_PRESS}");
static const u8 sText_BasePointsResetToZero[] = _("{STR_VAR_1}'s base points\nwere all reset to zero!{PAUSE_UNTIL_PRESS}");
static const u8 sText_CannotSendMonToBoxHM[] = _("Cannot send that mon to the box,\nbecause it knows a HM move.{PAUSE_UNTIL_PRESS}");
static const u8 sText_CannotSendMonToBoxPartner[] = _("Cannot send a mon that doesn't\nbelong to you to the box.{PAUSE_UNTIL_PRESS}");
static const u8 sText_GoWithThisTeam[] = _("Go with this team?");

#define tItemCount          data[5]
#define tMaxItemQuantity    data[6]
#define tQuantityInBag      data[7]
#define tWindowId           data[8]
#define tItemEffect         data[9]
#define tHoldEffectParam    data[10]

// static const data
#include "data/swsh_party_menu.h"

// Defined in party_menu_shared.inc.c, included at the end of this file.
static void DisplayPartyPokemonDescriptionData(u8 slot, u8 stringID);
static void SwapPartyPokemon(struct Pokemon *mon1, struct Pokemon *mon2);
static void Task_ClosePartyMenu(u8 taskId);
static void DisplayGaveHeldItemMessage(struct Pokemon *mon, enum Item item, bool8 keepOpen, u8 unused);
static void DisplayTookHeldItemMessage(struct Pokemon *mon, enum Item item, bool8 keepOpen);
static void DisplayAlreadyHoldingItemSwitchMessage(struct Pokemon *mon, enum Item item, bool8 keepOpen);
static void DisplaySwitchedHeldItemMessage(enum Item item, enum Item item2, bool8 keepOpen);
static void GiveItemToMon(struct Pokemon *mon, enum Item item);
static u8 TryTakeMonItem(struct Pokemon *mon);
static void BufferBagFullCantTakeItemMessage(u16 itemUnused);
static void ResetHPTaskData(u8 taskId, u8 caseId, u32 hp);
static void RemoveLevelUpStatsWindow(void);
static void SetPartyMonSelectionActions(struct Pokemon *mons, u8 slotId, u8 action);
static bool8 TryMovePartySlot(s16 x, s16 width, u8 *leftMove, u8 *newX, u8 *newWidth);
static void SlidePartyMenuBoxSpritesOneStep(u8 taskId);
static void FieldCallback_Surf(void);
static void FieldCallback_Waterfall(void);
static void FieldCallback_Dive(void);
static void UpdateHPBar(u8 spriteId, u16 hp, u16 maxhp);
static bool32 IsHPRecoveryItem(enum Item item);
static void GetMedicineItemEffectMessage(enum Item item, u32 statusCured);
static bool32 NotUsingHPEVItemOnShedinja(struct Pokemon *mon, enum Item item);
static bool32 IsEVItemBlockedByChallenge(enum Item item);
static bool32 IsItemFlute(enum Item item);
static void DisplayLearnMoveMessage(const u8 *str);
static void UNUSED DisplayExpPoints(u8 taskId, TaskFunc task, u8 holdEffectParam);
static void CB2_ReturnToPartyMenuUsingRareCandy(void);
void Task_DynamaxCandy(u8 taskId);
void FormChangeTeachMove(u8 taskId, enum Move move, u32 slot);
void DeleteMove(struct Pokemon *mon, enum Move move);
bool32 DoesMonHaveAnyMoves(struct Pokemon *mon);
bool32 TryItemUseFusionChange(u8 taskId, TaskFunc task);
static void RestoreFusionMon(struct Pokemon *mon);
static void DeleteInvalidFusionMoves(struct Pokemon *mon, u32 species);
bool32 TryMultichoiceFormChange(u8 taskId);
static void SetPartyIdAtBattleSlot(u8 slot, u8 setVal);
static void UNUSED SwitchAliveMonIntoLeadSlot(void);
static void MoveMultiPartyMenuBoxSprite(u8 spriteId, s16 x);
static void UNUSED ChoosePartyMonByMenuType(u8 menuType);
static void PartyMenu_Oak_PrintText(u8 windowId, const u8 *str);
static void FirstBattleEnterParty_DestroyVoiceoverWindow(u8 windowId);
static void RestoreLevelAfterMoveSummary(struct Pokemon *mon);
static void ResetLevelUpMoveLearningState(void);
static void Task_PartyMenuModifyHP(u8 taskId);
static void MoveAndBufferPartySlot(const void *rectSrc, s16 x, s16 y, s16 width, s16 height, s16 dir);

// code
static void InitPartyMenu(u8 menuType, u8 layout, u8 partyAction, bool8 keepCursorPos, u8 messageId, TaskFunc task, MainCallback callback)
{
    u16 i;

    ResetPartyMenu();
    sPartyMenuInternal = Alloc(sizeof(struct PartyMenuInternal));
    if (sPartyMenuInternal == NULL)
    {
        SetMainCallback2(callback);
    }
    else
    {
        gPartyMenu.menuType = menuType;
        gPartyMenu.exitCallback = callback;
        gPartyMenu.action = partyAction;
        sPartyMenuInternal->messageId = messageId;
        sPartyMenuInternal->task = task;
        sPartyMenuInternal->exitCallback = NULL;
        sPartyMenuInternal->lastSelectedSlot = 0;
        sPartyMenuInternal->spriteIdConfirmPokeball = 0x7F;
        sPartyMenuInternal->spriteIdCancelPokeball = 0x7F;

        if (menuType == PARTY_MENU_TYPE_CHOOSE_HALF)
            sPartyMenuInternal->chooseHalf = TRUE;
        else
            sPartyMenuInternal->chooseHalf = FALSE;

        if (layout != KEEP_PARTY_LAYOUT)
            gPartyMenu.layout = layout;

        for (i = 0; i < ARRAY_COUNT(sPartyMenuInternal->data); i++)
            sPartyMenuInternal->data[i] = 0;
        for (i = 0; i < ARRAY_COUNT(sPartyMenuInternal->windowId); i++)
            sPartyMenuInternal->windowId[i] = WINDOW_NONE;
        for (i = 0; i < PARTY_SIZE; i++)
            sPartyMenuInternal->slotSpriteOffsets[i] = 0;

        sPartyMenuInternal->inItemMode = FALSE;
        sPartyMenuInternal->messageOpen = FALSE;
        sPartyMenuInternal->comfyAnimX = INVALID_COMFY_ANIM;
        sPartyMenuInternal->comfyAnimY = INVALID_COMFY_ANIM;
        sPartyMenuInternal->offsetCursorSpriteId = MAX_SPRITES;
        if (!keepCursorPos)
            gPartyMenu.slotId = 0;

        else if (gPartyMenu.slotId > PARTY_SIZE - 1 || GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES) == SPECIES_NONE)
            gPartyMenu.slotId = 0;

        if (gPlayerPartyCount == 0)
            gPartyMenu.slotId = PARTY_SIZE + 1; // Cancel

        gTextFlags.autoScroll = 0;
        CalculatePlayerPartyCount();
        SetMainCallback2(CB2_InitPartyMenu);
    }
}

static void RefreshPartyMenu(void) //Refreshes the party menu without restarting tasks
{
    u16 i;
    for (i = 0; i < ARRAY_COUNT(sPartyMenuInternal->data); i++)
        sPartyMenuInternal->data[i] = 0;
    for (i = 0; i < ARRAY_COUNT(sPartyMenuInternal->windowId); i++)
        sPartyMenuInternal->windowId[i] = WINDOW_NONE;
    gTextFlags.autoScroll = 0;
    CalculatePlayerPartyCount();
    SetMainCallback2(CB2_ReloadPartyMenu);
}

static void CB2_UpdatePartyMenu(void)
{
    RunTasks();
    u8 cursorSpriteId = MAX_SPRITES;
    if (sItemIconSpriteId != MAX_SPRITES)
        cursorSpriteId = sItemIconSpriteId;

    if (cursorSpriteId != MAX_SPRITES)
    {
        AdvanceComfyAnimations();

        if (sPartyMenuInternal->comfyAnimX != INVALID_COMFY_ANIM)
        {
            struct ComfyAnim *anim = &gComfyAnims[sPartyMenuInternal->comfyAnimX];
            if (anim->inUse)
            {
                gSprites[cursorSpriteId].x = ReadComfyAnimValueSmooth(anim);
                if (anim->completed)
                {
                    ReleaseComfyAnim(sPartyMenuInternal->comfyAnimX);
                    sPartyMenuInternal->comfyAnimX = INVALID_COMFY_ANIM;
                }
            }
            else
            {
                sPartyMenuInternal->comfyAnimX = INVALID_COMFY_ANIM;
            }
        }

        if (sPartyMenuInternal->comfyAnimY != INVALID_COMFY_ANIM)
        {
            struct ComfyAnim *anim = &gComfyAnims[sPartyMenuInternal->comfyAnimY];
            if (anim->inUse)
            {
                gSprites[cursorSpriteId].y = ReadComfyAnimValueSmooth(anim);
                if (anim->completed)
                {
                    ReleaseComfyAnim(sPartyMenuInternal->comfyAnimY);
                    sPartyMenuInternal->comfyAnimY = INVALID_COMFY_ANIM;
                }
            }
            else
            {
                sPartyMenuInternal->comfyAnimY = INVALID_COMFY_ANIM;
            }
        }
    }
    UpdatePartySlotAnimations();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlankCB_PartyMenu(void)
{
    ScanlineEffect_InitHBlankDmaTransfer();
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    if (SWSH_PARTY_MON_IDLE_ANIMS && sMonSpriteId != 0 && sMonSpriteId != MAX_SPRITES)
    {
        RunMonAnimTimer();
    }
}

static bool8 ShowPartyMenu(void)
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
        gPaletteFade.bufferTransferDisabled = TRUE;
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
        if (!MenuHelpers_IsLinkActive())
            ResetTasks();
        gMain.state++;
        break;
    case 6:
        SetPartyMonsAllowedInMinigame();
        gMain.state++;
        break;
    case 7:
        if (!AllocPartyMenuBg())
        {
            ExitPartyMenu();
            return TRUE;
        }
        else
        {
            sPartyMenuInternal->switchCounter = 0;
            gMain.state++;
        }
        break;
    case 8:
        if (DecompressGraphics())
            gMain.state++;
        break;
    case 9:
        InitPartyMenuWindows(gPartyMenu.layout);
        gMain.state++;
        break;
    case 10:
        InitPartyMenuBoxes(gPartyMenu.layout);
        sPartyMenuInternal->switchCounter = 0;
        gMain.state++;
        break;
    case 11:
        if (gMonSpritesGfxPtr == NULL)
            CreateMonSpritesGfxManager(MON_SPR_GFX_MANAGER_A, MON_SPR_GFX_MODE_NORMAL);
        gMain.state++;
        break;
    case 12:
        if (CreatePartyMonSpritesLoop())
        {
            sPartyMenuInternal->switchCounter = 0;
            gMain.state++;
        }
        break;
    case 13:
        if (RenderPartyMenuBoxes())
        {
            sPartyMenuInternal->switchCounter = 0;
            gMain.state++;
        }
        break;
    case 14:
        gMain.state++;
        break;
    case 15:
        AnimatePartySlot(gPartyMenu.slotId, 1);
        CreateCursorItemSprite(gPartyMenu.slotId);
        InitPartySlotAnimations();
        InitPartySlotScanlineEffect();
        gMain.state++;
        break;
    case 16:
        sPartyMenuInternal->switchCounter = 0;
        gMain.state++;
        break;
    case 17:
        if (gPartyMenu.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE
            && gPartyMenu.slotId < gPlayerPartyCount
            && GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES) != SPECIES_NONE)
        {
            sMonSpriteId = LoadMonGfxAndSprite(&gPlayerParty[gPartyMenu.slotId], &sPartyMenuInternal->switchCounter, FALSE);
            if (sMonSpriteId != 0xFF)
                gMain.state++;
        }
        else
            gMain.state++;
        break;
    case 18:
        sPartyMenuInternal->switchCounter = 0;
        gMain.state++;
        break;
    case 19:
        if (gPartyMenu.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE
            && gPartyMenu.slotId < gPlayerPartyCount
            && GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES) != SPECIES_NONE)
        {
            sMonShadowSpriteId = LoadMonGfxAndSprite(&gPlayerParty[gPartyMenu.slotId], &sPartyMenuInternal->switchCounter, TRUE);
            if (sMonShadowSpriteId != 0xFF)
                gMain.state++;
        }
        else
            gMain.state++;
        break;
    case 20:
        UpdateSelectedMonItemSprite();
        CreateTask(sPartyMenuInternal->task, 0);
        gMain.state++;
        break;
    case 21:
        BlendPalettes(PALETTES_ALL, 16, 0);
        gPaletteFade.bufferTransferDisabled = FALSE;
        gMain.state++;
        break;
    case 22:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gMain.state++;
        break;
    default:
        SetVBlankCallback(VBlankCB_PartyMenu);
        SetMainCallback2(CB2_UpdatePartyMenu);
        return TRUE;
    }
    return FALSE;
}

static bool8 ReloadPartyMenu(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ClearScheduledBgCopiesToVram();
        gMain.state++;
        break;
    case 1:
        gMain.state++;
        break;
    case 2:
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 3:
        ResetPaletteFade();
        gPaletteFade.bufferTransferDisabled = TRUE;
        gMain.state++;
        break;
    case 4:
        ResetSpriteData();
        sItemIconSpriteId = MAX_SPRITES;
        gMain.state++;
        break;
    case 5:
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 6:
        SetPartyMonsAllowedInMinigame();
        sPartyMenuInternal->switchCounter = 0;
        gMain.state++;
        break;
    case 7:
        if (DecompressGraphics())
            gMain.state++;
        break;
    case 8:
        LoadPartyMenuWindows();
        gMain.state++;
        break;
    case 9:
        LoadPartyMenuBoxes(gPartyMenu.layout);
        sPartyMenuInternal->switchCounter = 0;
        gMain.state++;
        break;
    case 10:
        if (CreatePartyMonSpritesLoop())
        {
            sPartyMenuInternal->switchCounter = 0;
            gMain.state++;
        }
        break;
    case 11:
        if (RenderPartyMenuBoxes())
        {
            sPartyMenuInternal->switchCounter = 0;
            gMain.state++;
        }
        break;
    case 12:
        gMain.state++;
        break;
    case 13:
        sPartyMenuInternal->switchCounter = 0;
        gMain.state++;
        break;
    case 14:
        if (gPartyMenu.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE
            && gPartyMenu.slotId < gPlayerPartyCount
            && GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES) != SPECIES_NONE)
        {
            sMonSpriteId = LoadMonGfxAndSprite(&gPlayerParty[gPartyMenu.slotId], &sPartyMenuInternal->switchCounter, FALSE);
            if (sMonSpriteId != 0xFF)
                gMain.state++;
        }
        else
            gMain.state++;
        break;
    case 15:
        sPartyMenuInternal->switchCounter = 0;
        gMain.state++;
        break;
    case 16:
        if (gPartyMenu.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE
            && gPartyMenu.slotId < gPlayerPartyCount
            && GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES) != SPECIES_NONE)
        {
            sMonShadowSpriteId = LoadMonGfxAndSprite(&gPlayerParty[gPartyMenu.slotId], &sPartyMenuInternal->switchCounter, TRUE);
            if (sMonShadowSpriteId != 0xFF)
                gMain.state++;
        }
        else
            gMain.state++;
        break;
    case 17:
        UpdateSelectedMonItemSprite();
        InitPartySlotAnimations();
        InitPartySlotScanlineEffect();
        BlendPalettes(PALETTES_ALL, 16, RGB_WHITEALPHA);
        gPaletteFade.bufferTransferDisabled = FALSE;
        gMain.state++;
        break;
    case 18:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_WHITEALPHA);
        gMain.state++;
        break;
    default:
        SetVBlankCallback(VBlankCB_PartyMenu);
        SetMainCallback2(CB2_UpdatePartyMenu);
        return TRUE;
    }
    return FALSE;
}

static void ResetPartyMenu(void)
{
    sPartyMenuInternal = NULL;
    sPartyBgTilemapBuffer = NULL;
    sPartyBg3TilemapBuffer = NULL;
    sPartyMenuBoxes = NULL;
    sItemIconSpriteId = MAX_SPRITES;
    sMonSpriteId = MAX_SPRITES;
    sMonShadowSpriteId = MAX_SPRITES;
    sSelectedMonItemSpriteId = MAX_SPRITES;
    sMonAnimTimer = 0;
}

static bool8 AllocPartyMenuBg(void)
{
    sPartyBgTilemapBuffer = Alloc(0x800);
    if (sPartyBgTilemapBuffer == NULL)
        return FALSE;

    sPartyBg3TilemapBuffer = Alloc(0x800);
    if (sPartyBg3TilemapBuffer == NULL)
        return FALSE;

    memset(sPartyBgTilemapBuffer, 0, 0x800);
    memset(sPartyBg3TilemapBuffer, 0, 0x800);
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sPartyMenuBgTemplates, ARRAY_COUNT(sPartyMenuBgTemplates));
    SetBgTilemapBuffer(1, sPartyBgTilemapBuffer);
    SetBgTilemapBuffer(3, sPartyBg3TilemapBuffer);
    ResetAllBgsCoordinates();
    ScheduleBgCopyTilemapToVram(1);
    ScheduleBgCopyTilemapToVram(3);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);

    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_BG3 | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG1 | BLDCNT_EFFECT_BLEND);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(14, 6));

    ShowBg(0);
    ShowBg(1);
    ShowBg(2);
    ShowBg(3);
    return TRUE;
}

static bool8 DecompressGraphics(void)
{
    switch (sPartyMenuInternal->switchCounter)
    {
    case 0:
        UiKit_LoadPalette(0);
        UiKit_LoadPage(3, PAGE_BASE_TILE, 0);
        LoadBgTiles(2, sLevelUpEdgeTile, sizeof(sLevelUpEdgeTile), LEVEL_UP_EDGE_TILE);
        sPartyMenuInternal->switchCounter++;
        break;
    case 1:
        LoadSpriteSheet(&gSpriteSheet_HeldItem);
        LoadSpritePalette(&sSpritePalette_HeldItem);
        sPartyMenuInternal->switchCounter++;
        break;
    case 2:
        LoadCompressedSpriteSheet(&sSpriteSheet_StatusIcons);
        LoadSpritePalette(&sSpritePalette_StatusIcons);
        sPartyMenuInternal->switchCounter++;
        break;
    case 3:
        LoadMonIconPalettes();
        sPartyMenuInternal->switchCounter = 0;
        return TRUE;
    }
    return FALSE;
}

// What a slot is drawn with, in the entries of the kit's palette.
struct SlotLook
{
    u8 left;
    u8 right;
    u8 text;
    u8 shadow;
};

static const struct SlotLook sSlotLooks[SLOT_STATE_COUNT] =
{
    [SLOT_NORMAL]           = {UI_KIT_TAB,       UI_KIT_TAB,       UI_KIT_WHITE,    UI_KIT_GREY},
    [SLOT_SELECTED]         = {UI_KIT_BAND_LIT,  UI_KIT_BAND_LOW,  UI_KIT_WHITE,    UI_KIT_BAND_LOW},
    [SLOT_FAINTED]          = {UI_KIT_TAB,       UI_KIT_TAB,       UI_KIT_BAND_DIM, UI_KIT_BASE},
    [SLOT_FAINTED_SELECTED] = {UI_KIT_BAND_LIT,  UI_KIT_TAB,       UI_KIT_WHITE,    UI_KIT_BASE},
    [SLOT_PARTNER]          = {UI_KIT_TAB_LIGHT, UI_KIT_TAB_LIGHT, UI_KIT_TEXT,     UI_KIT_SHADOW},
    [SLOT_PICKED]           = {UI_KIT_WHITE,     UI_KIT_WHITE,     UI_KIT_BAND_LOW, UI_KIT_WHITE},
    [SLOT_EMPTY]            = {UI_KIT_LINE,      UI_KIT_LINE,      UI_KIT_LINE,     UI_KIT_LINE},
};

static void GetSlotPalette(u16 *palette, enum SlotState state)
{
    const struct SlotLook *look = &sSlotLooks[state];
    u16 kit[UI_KIT_COLOR_COUNT];
    bool32 lightBody;

    UiKit_GetPalette(kit);
    palette[SLOT_COLOR_TRANSPARENT] = kit[UI_KIT_PAGE];
    palette[SLOT_COLOR_TROUGH] = kit[UI_KIT_BASE];
    palette[SLOT_COLOR_LEFT] = kit[look->left];
    palette[SLOT_COLOR_RIGHT] = kit[look->right];
    palette[SLOT_COLOR_TEXT] = kit[look->text];
    palette[SLOT_COLOR_SHADOW] = kit[look->shadow];

    // Fainted keeps its red in every theme (ui-theme.md, D10), dark enough
    // not to be taken for the band of the selected slot.
    if (state == SLOT_FAINTED || state == SLOT_FAINTED_SELECTED)
    {
        palette[SLOT_COLOR_RIGHT] = MixUiThemeColor(kit[UI_KIT_BASE], SLOT_FAINTED_RED, 3);
        if (state == SLOT_FAINTED)
            palette[SLOT_COLOR_LEFT] = palette[SLOT_COLOR_RIGHT];
    }
    if (state == SLOT_PICKED)
        palette[SLOT_COLOR_SHADOW] = MixUiThemeColor(kit[UI_KIT_WHITE], kit[UI_KIT_BAND_LOW], 2);

    // The bar has its own dark trough, so its colors are the same everywhere.
    palette[SLOT_COLOR_HP_GREEN] = RGB(0, 27, 0);
    palette[SLOT_COLOR_HP_YELLOW] = RGB(31, 23, 0);
    palette[SLOT_COLOR_HP_RED] = RGB(31, 9, 9);

    lightBody = state == SLOT_PICKED || (state == SLOT_PARTNER && !IsDarkUiEnabled());
    palette[SLOT_COLOR_MALE] = lightBody ? RGB(3, 10, 24) : RGB(17, 25, 31);
    palette[SLOT_COLOR_FEMALE] = lightBody ? RGB(24, 3, 5) : RGB(31, 21, 21);
}

static void LoadSlotPalette(u8 slot, enum SlotState state)
{
    u16 palette[SLOT_COLOR_COUNT];

    GetSlotPalette(palette, state);
    LoadPalette(palette, BG_PLTT_ID(GetWindowAttribute(sPartyMenuBoxes[slot].windowId, WINDOW_PALETTE_NUM)), sizeof(palette));
}

static void FreePartyPointers(void)
{
    ScanlineEffect_Stop();
    DestroyMonSprite();
    DestroyMonSpritesGfxManager(MON_SPR_GFX_MANAGER_A);
    // Clear alpha blending from party mon shadows
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);

    if (sPartyMenuInternal)
    {
        if (sPartyMenuInternal->comfyAnimX != INVALID_COMFY_ANIM)
            ReleaseComfyAnim(sPartyMenuInternal->comfyAnimX);
        if (sPartyMenuInternal->comfyAnimY != INVALID_COMFY_ANIM)
            ReleaseComfyAnim(sPartyMenuInternal->comfyAnimY);
        Free(sPartyMenuInternal);
        sPartyMenuInternal = NULL;
    }
    if (sPartyBgTilemapBuffer)
    {
        Free(sPartyBgTilemapBuffer);
        sPartyBgTilemapBuffer = NULL;
    }
    if (sPartyBg3TilemapBuffer)
    {
        Free(sPartyBg3TilemapBuffer);
        sPartyBg3TilemapBuffer = NULL;
    }
    if (sPartyMenuBoxes)
    {
        Free(sPartyMenuBoxes);
        sPartyMenuBoxes = NULL;
    }
    FreeAllWindowBuffers();
}

static void LoadPartyMenuBoxes(u8 layout)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        sPartyMenuInternal->slotSpriteOffsets[i] = 0;
        sPartyMenuBoxes[i].infoRects = &sPartyBoxInfoRects[PARTY_BOX_SWSH_COLUMN];
        sPartyMenuBoxes[i].spriteCoords = sPartyMenuSpriteCoords[layout][i];
        sPartyMenuBoxes[i].windowId = i;
        sPartyMenuBoxes[i].monSpriteId = SPRITE_NONE;
        sPartyMenuBoxes[i].itemSpriteId = SPRITE_NONE;
        sPartyMenuBoxes[i].pokeballSpriteId = SPRITE_NONE;
        sPartyMenuBoxes[i].statusSpriteId = SPRITE_NONE;
    }
}

static void RenderPartyMenuBox(u8 slot)
{
    if (gPartyMenu.menuType == PARTY_MENU_TYPE_MULTI_SHOWCASE && slot >= MULTI_PARTY_SIZE)
    {
        DisplayPartyPokemonDataForMultiBattle(slot);
        if (gMultiPartnerParty[slot - MULTI_PARTY_SIZE].species == SPECIES_NONE)
            LoadSlotPalette(slot, SLOT_EMPTY);
        else
            LoadSlotPalette(slot, gMultiPartnerParty[slot - MULTI_PARTY_SIZE].hp == 0 ? SLOT_FAINTED : SLOT_PARTNER);
        CopyWindowToVram(sPartyMenuBoxes[slot].windowId, COPYWIN_GFX);
        PutWindowTilemap(sPartyMenuBoxes[slot].windowId);
        ScheduleBgCopyTilemapToVram(2);
    }
    else if (gPlayerPartyCount != 0)
    {
        if (GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES) == SPECIES_NONE)
        {
            DrawEmptySlot(sPartyMenuBoxes[slot].windowId);
            LoadSlotPalette(slot, SLOT_EMPTY);
            CopyWindowToVram(sPartyMenuBoxes[slot].windowId, COPYWIN_GFX);
        }
        else
        {
            if (gPartyMenu.menuType == PARTY_MENU_TYPE_MOVE_RELEARNER)
                DisplayPartyPokemonDataForRelearner(slot);
            else if (gPartyMenu.menuType == PARTY_MENU_TYPE_CONTEST)
                DisplayPartyPokemonDataForContest(slot);
            else if (gPartyMenu.menuType == PARTY_MENU_TYPE_CHOOSE_HALF)
                DisplayPartyPokemonDataForChooseHalf(slot);
            else if (gPartyMenu.menuType == PARTY_MENU_TYPE_MINIGAME)
                DisplayPartyPokemonDataForWirelessMinigame(slot);
            else if (gPartyMenu.menuType == PARTY_MENU_TYPE_STORE_PYRAMID_HELD_ITEMS)
                DisplayPartyPokemonDataForBattlePyramidHeldItem(slot);
            else if (!DisplayPartyPokemonDataForItemOrTutor(slot))
                DisplayPartyPokemonData(slot);

            if (gPartyMenu.menuType == PARTY_MENU_TYPE_MULTI_SHOWCASE)
                AnimatePartySlot(slot, 0);
            else if (gPartyMenu.slotId == slot)
                AnimatePartySlot(slot, 1);
            else
                AnimatePartySlot(slot, 0);
        }
        PutWindowTilemap(sPartyMenuBoxes[slot].windowId);
        ScheduleBgCopyTilemapToVram(0);
    }
}


enum ItemUseType
{
    ITEM_USE_NONE,
    ITEM_USE_TM_HM,
    ITEM_USE_EVOLUTION_STONE,
    ITEM_USE_FORM_CHANGE,
    ITEM_USE_FUSION,
};

static bool8 IsFusionItem(enum Item item)
{
    return GetItemFieldFunc(item) == ItemUseOutOfBattle_Fusion;
}

static bool8 IsFormChangeItem(enum Item item)
{
    ItemUseFunc fieldFunc = GetItemFieldFunc(item);
    return fieldFunc == ItemUseOutOfBattle_FormChange
        || fieldFunc == ItemUseOutOfBattle_FormChange_ConsumedOnUse;
}

static u8 CheckItemUseType(enum Item item)
{
    u8 tmhmOrStone = CheckIfItemIsTMHMOrEvolutionStone(item);

    if (tmhmOrStone != 0)
        return tmhmOrStone;

    if (IsFormChangeItem(item))
        return ITEM_USE_FORM_CHANGE;

    if (IsFusionItem(item))
        return ITEM_USE_FUSION;

    return ITEM_USE_NONE;
}

// static bool8 DisplayPartyPokemonDataForMoveTutorOrEvolutionItem(u8 slot) -- vanilla reference
static bool8 DisplayPartyPokemonDataForItemOrTutor(u8 slot)
{
    struct Pokemon *currentPokemon = &gPlayerParty[slot];
    enum Item item = gSpecialVar_ItemId;

    if (gPartyMenu.action == PARTY_ACTION_MOVE_TUTOR)
    {
        gSpecialVar_Result = FALSE;
        DisplayPartyPokemonDataToTeachMove(slot, gSpecialVar_0x8005);
    }
    else
    {
        if (gPartyMenu.action != PARTY_ACTION_USE_ITEM)
            return FALSE;

        switch (CheckItemUseType(item))
        {
        default:
        case ITEM_USE_NONE:
            return FALSE;
        case ITEM_USE_TM_HM:
            DisplayPartyPokemonDataToTeachMove(slot, ItemIdToBattleMoveId(item));
            break;
        case ITEM_USE_EVOLUTION_STONE:
            if (!GetMonData(currentPokemon, MON_DATA_IS_EGG) && GetEvolutionTargetSpecies(currentPokemon, EVO_MODE_ITEM_CHECK, item, NULL, NULL, CHECK_EVO) != SPECIES_NONE)
                return FALSE;
            DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_NO_USE);
            break;
        case ITEM_USE_FORM_CHANGE:
            DisplayPartyPokemonDataForFormChange(slot);
            break;
        case ITEM_USE_FUSION:
            if (sFusionFirstMonSlot < PARTY_SIZE)
            {
                sFusionFirstMonSlot = PARTY_SIZE;
                sFusionFirstMonSpecies = 0;
            }
            DisplayPartyPokemonDataForFusion(slot);
            break;
        }
    }
    return TRUE;
}

static bool8 RenderPartyMenuBoxes(void)
{
    RenderPartyMenuBox(sPartyMenuInternal->switchCounter);
    if (++sPartyMenuInternal->switchCounter == PARTY_SIZE)
        return TRUE;
    else
        return FALSE;
}

static void CreatePartyMonSprites(u8 slot)
{
    u8 actualSlot;

    if (gPartyMenu.menuType == PARTY_MENU_TYPE_MULTI_SHOWCASE && slot >= MULTI_PARTY_SIZE)
    {
        u32 multi;
        actualSlot = slot - MULTI_PARTY_SIZE;

        if (gMultiPartnerParty[actualSlot].species != SPECIES_NONE)
        {
            CreatePartyMonIconSpriteParameterized(gMultiPartnerParty[actualSlot].species, gMultiPartnerParty[actualSlot].personality, FALSE, FALSE, &sPartyMenuBoxes[slot], 0);
            CreatePartyMonHeldItemSpriteParameterized(gMultiPartnerParty[actualSlot].species, gMultiPartnerParty[actualSlot].heldItem, &sPartyMenuBoxes[slot]);
            if (gMultiPartnerParty[actualSlot].hp == 0)
                multi = AILMENT_FNT;
            else
                multi = GetAilmentFromStatus(gMultiPartnerParty[actualSlot].status);
            CreatePartyMonStatusSpriteParameterized(gMultiPartnerParty[actualSlot].species, multi, &sPartyMenuBoxes[slot]);
        }
    }
    else if (GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES) != SPECIES_NONE)
    {
        CreatePartyMonIconSprite(&gPlayerParty[slot], &sPartyMenuBoxes[slot], slot);
        CreatePartyMonHeldItemSprite(&gPlayerParty[slot], &sPartyMenuBoxes[slot]);
        CreatePartyMonStatusSprite(&gPlayerParty[slot], &sPartyMenuBoxes[slot]);
    }
}

static bool8 CreatePartyMonSpritesLoop(void)
{
    CreatePartyMonSprites(sPartyMenuInternal->switchCounter);
    if (++sPartyMenuInternal->switchCounter == PARTY_SIZE)
        return TRUE;
    else
        return FALSE;
}

void AnimatePartySlot(u8 slot, u8 animNum)
{
    u8 spriteId;

    switch (slot)
    {
    default:
        if (GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES) != SPECIES_NONE)
        {
            LoadSlotPalette(slot, GetSlotState(slot, animNum == 1));
            AnimateSelectedPartyIcon(sPartyMenuBoxes[slot].monSpriteId, animNum);
            ApplyPartySlotOffsetToSprite(&sPartyMenuBoxes[slot], sPartyMenuBoxes[slot].monSpriteId);
            PartyMenuStartSpriteAnim(sPartyMenuBoxes[slot].pokeballSpriteId, animNum);
        }
        return;
    case PARTY_SIZE: // Confirm
        if (animNum == 0)
        {
            // Disabled: SetBgTilemapPalette(1, 23, 16, 7, 2, 1);
        }
        else
        {
            // Disabled: SetBgTilemapPalette(1, 23, 16, 7, 2, 2);
        }
        spriteId = sPartyMenuInternal->spriteIdConfirmPokeball;
        break;
    case PARTY_SIZE + 1: // Cancel
        // The position of the Cancel button changes if Confirm is present
        if (!sPartyMenuInternal->chooseHalf)
        {
            if (animNum == 0)
            {
                // Disabled: SetBgTilemapPalette(1, 23, 17, 7, 2, 1);
            }
            else
            {
                // Disabled: SetBgTilemapPalette(1, 23, 17, 7, 2, 2);
            }
        }
        else if (animNum == 0)
        {
            // Disabled: SetBgTilemapPalette(1, 23, 18, 7, 2, 1);
        }
        else
        {
            // Disabled: SetBgTilemapPalette(1, 23, 18, 7, 2, 2);
        }
        spriteId = sPartyMenuInternal->spriteIdCancelPokeball;
        break;
    }
    PartyMenuStartSpriteAnim(spriteId, animNum);
    // Disabled: ScheduleBgCopyTilemapToVram(1);
}

static enum SlotState GetSlotState(u8 slot, bool32 selected)
{
    // The one picked first stays marked while the cursor looks for the second.
    if (slot == gPartyMenu.slotId && GetCurrentPartySlotPtr() == &gPartyMenu.slotId2)
        return SLOT_PICKED;
    if (GetMonData(&gPlayerParty[slot], MON_DATA_HP) == 0 && !GetMonData(&gPlayerParty[slot], MON_DATA_IS_EGG))
        return selected ? SLOT_FAINTED_SELECTED : SLOT_FAINTED;
    if (selected)
        return SLOT_SELECTED;
    if (PartyBoxPal_ParnterOrDisqualifiedInArena(slot) == TRUE)
        return SLOT_PARTNER;
    return SLOT_NORMAL;
}

// Save states to recreate the party menu when exiting PC storage
#if SWSH_PARTY_MENU_PC_ACCESS
static void SavePartyMenuStateForPC(void)
{
    sSavedPartyMenuType = gPartyMenu.menuType;
    sSavedPartyLayout = gPartyMenu.layout;
    sSavedPartyAction = gPartyMenu.action;
    sSavedPartySlotId = 0;
    sSavedPartyMessageId = PARTY_MSG_NONE;
    sSavedPartyTask = Task_HandleChooseMonInput;
    sSavedPartyExitCallback = gPartyMenu.exitCallback;
}
#endif

#if SWSH_PARTY_MENU_PC_ACCESS
static void CB2_ReopenPartyMenuFromPC(void)
{
    if (sSavedPartyTask == NULL)
        sSavedPartyTask = Task_HandleChooseMonInput;
    if (sSavedPartyExitCallback == NULL)
        sSavedPartyExitCallback = CB2_ReturnToField;
    if (sSavedPartySlotId > PARTY_SIZE)
        sSavedPartySlotId = 0;
    gPartyMenu.slotId = sSavedPartySlotId;

    InitPartyMenu(sSavedPartyMenuType, sSavedPartyLayout, sSavedPartyAction, TRUE, sSavedPartyMessageId, sSavedPartyTask, sSavedPartyExitCallback);
}
#endif

void Task_HandleChooseMonInput(u8 taskId)
{
    if (!gPaletteFade.active && MenuHelpers_ShouldWaitForLinkRecv() != TRUE)
    {
        s8 *slotPtr = GetCurrentPartySlotPtr();

        switch (PartyMenuButtonHandler(slotPtr))
        {
        case A_BUTTON: // Selected mon
            HandleChooseMonSelection(taskId, slotPtr);
            break;
        case B_BUTTON: // Selected Cancel / pressed B
            HandleChooseMonCancel(taskId, slotPtr);
            break;
        case START_BUTTON:
            if (sPartyMenuInternal->chooseHalf)
            {
                PlaySE(SE_SELECT);
                gPartyMenu.task(taskId);
            }
            break;
        case L_BUTTON: // Switch mon
        {
            struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
            u8 actionsType = GetPartyMenuActionsType(mon);

            if (gPartyMenu.action == PARTY_ACTION_SWITCH)
            {
                HandleChooseMonSelection(taskId, slotPtr);
                break;
            }
            if (actionsType == ACTIONS_SWITCH
                || (actionsType == ACTIONS_NONE
                    && !InBattlePike()
                    && GetMonData(&gPlayerParty[1], MON_DATA_SPECIES) != SPECIES_NONE))
            {
                CursorCb_Switch(taskId);
            }
            break;
        }
        case R_BUTTON:
#if SWSH_PARTY_MENU_PC_ACCESS
            if (gPartyMenu.action == PARTY_ACTION_CHOOSE_MON
                && gPartyMenu.layout == PARTY_LAYOUT_SINGLE
                && (gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD
                    || gPartyMenu.menuType == PARTY_MENU_TYPE_DAYCARE))
            {
                PlaySE(SE_SELECT);
                SavePartyMenuStateForPC();
                PokemonPC_SetReturnToPartyCallback(CB2_ReopenPartyMenuFromPC);
                sPartyMenuInternal->exitCallback = CB2_ShowPokemonPCFromParty;
                PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
                Task_ClosePartyMenu(taskId);
            }
#endif
            break;
        }
    }
}

static s8 *GetCurrentPartySlotPtr(void)
{
    if (gPartyMenu.action == PARTY_ACTION_SWITCH
        || gPartyMenu.action == PARTY_ACTION_SOFTBOILED
        || gPartyMenu.action == PARTY_ACTION_MOVE_ITEM
        || gPartyMenu.action == PARTY_ACTION_FUSION)
        return &gPartyMenu.slotId2;
    else
        return &gPartyMenu.slotId;
}

static void Task_HandleSendMonToBoxYesNoInput(u8 taskId)
{
    switch (Popup_ProcessYesNoInput())
    {
    case 0:
        PlaySE(SE_SELECT);
        gSelectedMonPartyId = GetPartyIdFromBattleSlot(gPartyMenu.slotId);
        Task_ClosePartyMenu(taskId);
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
    case 1:
        Task_ReturnToChooseMonAfterText(taskId);
        break;
    }
}

static void Task_SendMonToBoxYesNo(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleSendMonToBoxYesNoInput;
    }
}

static void HandleChooseMonSelection(u8 taskId, s8 *slotPtr)
{
    if (*slotPtr == PARTY_SIZE)
    {
        gPartyMenu.task(taskId);
    }
    else
    {
        switch (gPartyMenu.action)
        {
        case PARTY_ACTION_SOFTBOILED:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
                Task_TryUseSoftboiledOnPartyMon(taskId);
            }
            break;
        case PARTY_ACTION_USE_ITEM:
        case PARTY_ACTION_FUSION:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                if (gPartyMenu.menuType == PARTY_MENU_TYPE_IN_BATTLE)
                    sPartyMenuInternal->exitCallback = CB2_SetUpExitToBattleScreen;

                PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
                gItemUseCB(taskId, Task_ClosePartyMenuAfterText);
            }
            break;
        case PARTY_ACTION_MOVE_TUTOR:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                PlaySE(SE_SELECT);
                PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
                TryTutorSelectedMon(taskId);
            }
            break;
        case PARTY_ACTION_GIVE_MAILBOX_MAIL:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                PlaySE(SE_SELECT);
                PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
                TryGiveMailToSelectedMon(taskId);
            }
            break;
        case PARTY_ACTION_GIVE_ITEM:
        case PARTY_ACTION_GIVE_PC_ITEM:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                PlaySE(SE_SELECT);
                PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
                TryGiveItemOrMailToSelectedMon(taskId);
            }
            break;
        case PARTY_ACTION_SWITCH:
            PlaySE(SE_SELECT);
            SwitchSelectedMons(taskId);
            break;
        case PARTY_ACTION_CHOOSE_AND_CLOSE:
            PlaySE(SE_SELECT);
            Task_ClosePartyMenu(taskId);
            break;
        case PARTY_ACTION_MINIGAME:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                TryEnterMonForMinigame(taskId, (u8)*slotPtr);
            }
            break;
        case PARTY_ACTION_CHOOSE_FAINTED_MON:
        {
            u8 partyId = GetPartyIdFromBattleSlot((u8)*slotPtr);
            if (GetMonData(&gPlayerParty[*slotPtr], MON_DATA_HP) > 0
                || GetMonData(&gPlayerParty[*slotPtr], MON_DATA_SPECIES_OR_EGG) == SPECIES_EGG
                || ((gBattleTypeFlags & BATTLE_TYPE_MULTI) && partyId >= (PARTY_SIZE / 2)))
            {
                // Can't select if egg, alive, or doesn't belong to you
                PlaySE(SE_FAILURE);
            }
            else
            {
                PlaySE(SE_SELECT);
                gSelectedMonPartyId = partyId;
                Task_ClosePartyMenu(taskId);
            }
            break;
        }
        case PARTY_ACTION_SEND_MON_TO_BOX:
        {
            u8 partyId = (u8)*slotPtr;
            if ((gBattleTypeFlags & BATTLE_TYPE_MULTI) && partyId >= (PARTY_SIZE / 2))
            {
                // Can't select if mon doesn't belong to you
                PlaySE(SE_FAILURE);
                DisplayPartyMenuMessage(sText_CannotSendMonToBoxPartner, FALSE);
                ScheduleBgCopyTilemapToVram(2);
                gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
            }
            else if (DoesSelectedMonKnowHM((u8 *)slotPtr))
            {
                PlaySE(SE_FAILURE);
                DisplayPartyMenuMessage(sText_CannotSendMonToBoxHM, FALSE);
                ScheduleBgCopyTilemapToVram(2);
                gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
            }
            else
            {
                PlaySE(SE_SELECT);
                GetMonNickname(&gPlayerParty[partyId], gStringVar1);
                StringExpandPlaceholders(gStringVar4, sText_SendThisMonToPC);
                DisplayPartyMenuMessage(gStringVar4, TRUE);
                ScheduleBgCopyTilemapToVram(2);
                gTasks[taskId].func = Task_SendMonToBoxYesNo;
            }
            break;
        }
        default:
        case PARTY_ACTION_ABILITY_PREVENTS:
        case PARTY_ACTION_SWITCHING:
            PlaySE(SE_SELECT);
            Task_TryCreateSelectionWindow(taskId);
            break;
        }
    }
}

static void HandleChooseMonCancel(u8 taskId, s8 *slotPtr)
{
    switch (gPartyMenu.action)
    {
    case PARTY_ACTION_SEND_OUT:
    case PARTY_ACTION_CHOOSE_FAINTED_MON:
        PlaySE(SE_FAILURE);
        break;
    case PARTY_ACTION_SWITCH:
    case PARTY_ACTION_SOFTBOILED:
    case PARTY_ACTION_MOVE_ITEM:
    case PARTY_ACTION_FUSION:
        PlaySE(SE_SELECT);
        FinishTwoMonAction(taskId);
        break;
    case PARTY_ACTION_MINIGAME:
        PlaySE(SE_SELECT);
        CancelParticipationPrompt(taskId);
        break;
    case PARTY_ACTION_SEND_MON_TO_BOX:
        PlaySE(SE_SELECT);
        gSelectedMonPartyId = PARTY_SIZE + 1;
        Task_ClosePartyMenu(taskId);
        break;
    default:
        PlaySE(SE_SELECT);
        if (DisplayCancelChooseMonYesNo(taskId) != TRUE)
        {
            if (!MenuHelpers_IsLinkActive())
                gSpecialVar_0x8004 = PARTY_SIZE + 1;
            gPartyMenuUseExitCallback = FALSE;
            *slotPtr = PARTY_SIZE + 1;
            Task_ClosePartyMenu(taskId);
        }
        break;
    }
}

static bool8 DisplayCancelChooseMonYesNo(u8 taskId)
{
    const u8 *stringPtr = NULL;

    if (gPartyMenu.menuType == PARTY_MENU_TYPE_CONTEST)
        stringPtr = gText_CancelParticipation;
    else if (gPartyMenu.menuType == PARTY_MENU_TYPE_CHOOSE_HALF)
        stringPtr = GetFacilityCancelString();

    if (stringPtr == NULL)
        return FALSE;

    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    StringExpandPlaceholders(gStringVar4, stringPtr);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = Task_CancelChooseMonYesNo;
    return TRUE;
}

static u16 PartyMenuButtonHandler(s8 *slotPtr)
{
    s8 movementDir;

    switch (gMain.newAndRepeatedKeys)
    {
    case DPAD_UP:
        movementDir = MENU_DIR_UP;
        break;
    case DPAD_DOWN:
        movementDir = MENU_DIR_DOWN;
        break;
    case DPAD_LEFT:
        movementDir = MENU_DIR_LEFT;
        break;
    case DPAD_RIGHT:
        movementDir = MENU_DIR_RIGHT;
        break;
    default:
        movementDir = 0;
        break;
    }
    if (gSaveBlock2Ptr->optionsButtonMode != OPTIONS_BUTTON_MODE_L_EQUALS_A && JOY_NEW(L_BUTTON))
        return L_BUTTON;

    if (JOY_NEW(R_BUTTON))
        return R_BUTTON;

    if (JOY_NEW(START_BUTTON))
        return START_BUTTON;

    if (JOY_NEW(SELECT_BUTTON))
        return SELECT_BUTTON;

    if (movementDir && gPlayerPartyCount != 0)
    {
        UpdateCurrentPartySelection(slotPtr, movementDir);
        return 0;
    }

    // Pressed Cancel
    // if (JOY_NEW(A_BUTTON) && *slotPtr == PARTY_SIZE + 1)
    //     return B_BUTTON;

    return JOY_NEW(A_BUTTON | B_BUTTON);
}


static void UpdatePartyMonSprite(u8 slotId)
{
    s16 state;
    u8 spriteId;

    if (gPartyMenu.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE
        && slotId < gPlayerPartyCount
        && GetMonData(&gPlayerParty[slotId], MON_DATA_SPECIES) != SPECIES_NONE)
    {
        DestroyMonSprite();
        state = 0;
        do
        {
            spriteId = LoadMonGfxAndSprite(&gPlayerParty[slotId], &state, TRUE);
        } while (spriteId == 0xFF);
        sMonShadowSpriteId = spriteId;

        state = 0;
        do
        {
            spriteId = LoadMonGfxAndSprite(&gPlayerParty[slotId], &state, FALSE);
        } while (spriteId == 0xFF);
        sMonSpriteId = spriteId;
        UpdateSelectedMonItemSprite();
    }
    else
    {
        DestroyMonSprite();
    }
}

// What follows the selection outside the slots: the item in use, the portrait,
// the name and the held item.
static void ShowSelectedMon(u8 slot)
{
    CreateCursorItemSprite(slot);
    UpdatePartyMonSprite(slot);
}

static void UpdateCurrentPartySelection(s8 *slotPtr, s8 movementDir)
{
    s8 newSlotId = *slotPtr;
    u8 layout = gPartyMenu.layout;

    if (layout == PARTY_LAYOUT_SINGLE)
        UpdatePartySelectionSingleLayout(slotPtr, movementDir);
    else
        UpdatePartySelectionDoubleLayout(slotPtr, movementDir);

    if (*slotPtr != newSlotId)
    {
        PlaySE(SE_SELECT);
        AnimatePartySlot(newSlotId, 0);
        AnimatePartySlot(*slotPtr, 1);
        ShowSelectedMon(*slotPtr);
    }
}

static bool8 ShouldOffsetPartySlot(u8 slot)
{
    return gPartyMenu.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE
        && *GetCurrentPartySlotPtr() == slot
        && slot < gPlayerPartyCount
        && GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES) != SPECIES_NONE;
}

static void StartPartySlotAnimation(struct ComfyAnim *anim, s32 from, s32 to)
{
    struct ComfyAnimEasingConfig config;

    InitComfyAnimConfig_Easing(&config);
    config.durationFrames = SWSH_PARTY_SLOT_ANIM_DURATION_FRAMES;
    config.from = from;
    config.to = to;
    config.easingFunc = ComfyAnimEasing_EaseOutCubic;
    InitComfyAnim_Easing(&config, anim);
}

static void InitPartySlotAnimations(void)
{
    u8 slot;

    for (slot = 0; slot < PARTY_SIZE; slot++)
    {
        s32 target = ShouldOffsetPartySlot(slot) ? Q_24_8(SWSH_PARTY_SELECTED_SLOT_X_OFFSET) : 0;

        sPartyMenuInternal->slotSpriteOffsets[slot] = 0;
        StartPartySlotAnimation(&sPartyMenuInternal->slotAnims[slot], 0, target);
    }

    sPartyMenuInternal->offsetCursorSpriteId = MAX_SPRITES;
    sPartyMenuInternal->cursorSpriteOffset = 0;
}

static void InitPartySlotScanlineEffect(void)
{
    struct ScanlineEffectParams params;

    ScanlineEffect_Clear();
    params.dmaDest = &REG_BG0HOFS;
    params.dmaControl = SCANLINE_EFFECT_DMACNT_16BIT;
    params.initState = 1;
    params.unused9 = 0;
    ScanlineEffect_SetParams(params);
}

static void OffsetSpriteX(u8 spriteId, s16 offset)
{
    if (spriteId < MAX_SPRITES && gSprites[spriteId].inUse)
        gSprites[spriteId].x2 += offset;
}

static void OffsetPartyMenuBoxSprites(struct PartyMenuBox *menuBox, s16 offset)
{
    OffsetSpriteX(menuBox->pokeballSpriteId, offset);
    OffsetSpriteX(menuBox->itemSpriteId, offset);
    OffsetSpriteX(menuBox->monSpriteId, offset);
    OffsetSpriteX(menuBox->statusSpriteId, offset);
}

static void ApplyPartySlotOffsetToSprite(struct PartyMenuBox *menuBox, u8 spriteId)
{
    u8 slot;

    if (sPartyMenuInternal == NULL || sPartyMenuBoxes == NULL)
        return;

    slot = menuBox - sPartyMenuBoxes;
    if (slot < PARTY_SIZE)
        OffsetSpriteX(spriteId, sPartyMenuInternal->slotSpriteOffsets[slot]);
}

static void UpdatePartySlotAnimations(void)
{
    u8 slot;
    u8 cursorSpriteId = MAX_SPRITES;
    u16 *scanlineBuffer;

    if (sPartyMenuInternal == NULL || sPartyMenuBoxes == NULL)
        return;

    scanlineBuffer = gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer];

    CpuFill16(0, scanlineBuffer, DISPLAY_HEIGHT * sizeof(*scanlineBuffer));

    for (slot = 0; slot < PARTY_SIZE; slot++)
    {
        s16 xOffset;
        s16 spriteDelta;
        s32 target = ShouldOffsetPartySlot(slot) ? Q_24_8(SWSH_PARTY_SELECTED_SLOT_X_OFFSET) : 0;
        struct ComfyAnim *anim = &sPartyMenuInternal->slotAnims[slot];

        if (anim->config.type != COMFY_ANIM_TYPE_EASING || anim->config.data.easing.to != target)
            StartPartySlotAnimation(anim, anim->position, target);

        TryAdvanceComfyAnim(anim);
        xOffset = ReadComfyAnimValueSmooth(anim);
        spriteDelta = xOffset - sPartyMenuInternal->slotSpriteOffsets[slot];
        if (spriteDelta != 0)
            OffsetPartyMenuBoxSprites(&sPartyMenuBoxes[slot], spriteDelta);
        sPartyMenuInternal->slotSpriteOffsets[slot] = xOffset;

        if (GetWindowAttribute(sPartyMenuBoxes[slot].windowId, WINDOW_BG) == 0)
        {
            u8 y;
            u8 top = GetWindowAttribute(sPartyMenuBoxes[slot].windowId, WINDOW_TILEMAP_TOP) * TILE_WIDTH;
            u8 bottom = min(top + GetWindowAttribute(sPartyMenuBoxes[slot].windowId, WINDOW_HEIGHT) * TILE_HEIGHT, DISPLAY_HEIGHT);

            for (y = top; y < bottom; y++)
                scanlineBuffer[y] = -xOffset;
        }
    }

    if (sItemIconSpriteId < MAX_SPRITES && gSprites[sItemIconSpriteId].inUse)
        cursorSpriteId = sItemIconSpriteId;

    if (cursorSpriteId != MAX_SPRITES)
    {
        s16 target = (gPartyMenu.slotId < PARTY_SIZE) ? SWSH_PARTY_SELECTED_SLOT_X_OFFSET : 0;

        if (sPartyMenuInternal->offsetCursorSpriteId != cursorSpriteId)
        {
            sPartyMenuInternal->offsetCursorSpriteId = cursorSpriteId;
            sPartyMenuInternal->cursorSpriteOffset = 0;
        }
        OffsetSpriteX(cursorSpriteId, target - sPartyMenuInternal->cursorSpriteOffset);
        sPartyMenuInternal->cursorSpriteOffset = target;
    }
    else
    {
        sPartyMenuInternal->offsetCursorSpriteId = MAX_SPRITES;
        sPartyMenuInternal->cursorSpriteOffset = 0;
    }
}

static void UpdatePartySelectionSingleLayout(s8 *slotPtr, s8 movementDir)
{
    // PARTY_SIZE + 1 is Cancel, PARTY_SIZE is Confirm
    switch (movementDir)
    {
    case MENU_DIR_UP:
        if (*slotPtr == 0)
        {
            // *slotPtr = PARTY_SIZE + 1;
            *slotPtr = gPlayerPartyCount - 1; // Disable cursor going to Cancel
        }
        else if (*slotPtr == PARTY_SIZE)
        {
            *slotPtr = gPlayerPartyCount - 1;
        }
        else if (*slotPtr == PARTY_SIZE + 1)
        {
            // // Disable cursor going to Cancel
            //  if (sPartyMenuInternal->chooseHalf)
            //     *slotPtr = PARTY_SIZE;
            // else
            *slotPtr = gPlayerPartyCount - 1;
        }
        else
        {
            (*slotPtr)--;
        }
        break;
    case MENU_DIR_DOWN:
        if (*slotPtr == PARTY_SIZE + 1)
        {
            *slotPtr = 0;
        }
        else
        {
            if (*slotPtr == gPlayerPartyCount - 1)
            {
                *slotPtr = 0;
            }
            else
            {
                (*slotPtr)++;
            }
        }
        break;
    }
}

static void UpdatePartySelectionDoubleLayout(s8 *slotPtr, s8 movementDir)
{
    // PARTY_SIZE + 1 is Cancel, PARTY_SIZE is Confirm
    // newSlot is used temporarily as a movement direction during its later assignment
    s8 newSlot = movementDir;

    switch (movementDir)
    {
    case MENU_DIR_UP:
        if (*slotPtr == 0)
        {
            // *slotPtr = PARTY_SIZE + 1; // Disable cursor going to Cancel
            *slotPtr = gPlayerPartyCount - 1;
            break;
        }
        else if (*slotPtr == PARTY_SIZE)
        {
            *slotPtr = gPlayerPartyCount - 1;
            break;
        }
        else if (*slotPtr == PARTY_SIZE + 1)
        {
            // if (sPartyMenuInternal->chooseHalf) // Disable cursor going to Cancel
            // {
            //     *slotPtr = PARTY_SIZE;
            //     break;
            // }
            // (*slotPtr)--;
            *slotPtr = gPlayerPartyCount - 1;
            break;
        }
        newSlot = GetNewSlotDoubleLayout(*slotPtr, newSlot);
        if (newSlot != -1)
            *slotPtr = newSlot;
        break;
    case MENU_DIR_DOWN:
        if (*slotPtr == PARTY_SIZE)
        {
            // *slotPtr = PARTY_SIZE + 1; // Disable cursor going to Cancel
            *slotPtr = 0;
        }
        else if (*slotPtr == PARTY_SIZE + 1)
        {
            *slotPtr = 0;
        }
        else
        {
            newSlot = GetNewSlotDoubleLayout(*slotPtr, MENU_DIR_DOWN);
            if (newSlot == -1)
            {
                // if (sPartyMenuInternal->chooseHalf) // Disable cursor going to Cancel
                //     *slotPtr = PARTY_SIZE;
                // else
                //     *slotPtr = PARTY_SIZE + 1;
                *slotPtr = 0;
            }
            else
            {
                *slotPtr = newSlot;
            }
        }
        break;
    }
}

u8 *GetMonNickname(struct Pokemon *mon, u8 *dest)
{
    if (GetMonData(mon, MON_DATA_IS_EGG))
    {
        StringCopy(dest, sText_EggNickname);
        return dest;
    }
    else
    {
        GetMonData(mon, MON_DATA_NICKNAME, dest);
        return StringGet_Nickname(dest);
    }
}

#define tKeepOpen  data[0]

static void DrawMessageStrip(void)
{
    UiKit_FillLean(WIN_MSG, 0, 0, MESSAGE_STRIP_WIDTH - 1, MESSAGE_HEIGHT - 1, UI_KIT_BAND_LIT, UI_KIT_LEAN_RIGHT);
}

// The lists and the messages stand on the name, the item and the button hints,
// and would let them show at their oblique edges.
static void UpdateSelectedMonInfoVisibility(void)
{
    bool32 hide = sPartyMenuInternal->messageOpen || sPartyMenuInternal->windowId[0] != WINDOW_NONE;

    if (hide)
        ClearWindowTilemap(WIN_INFO);
    else
        PutWindowTilemap(WIN_INFO);
    if (sSelectedMonItemSpriteId < MAX_SPRITES)
        gSprites[sSelectedMonItemSpriteId].invisible = hide;
    ScheduleBgCopyTilemapToVram(1);
}

static void CloseMessage(void)
{
    ClearWindowTilemap(WIN_MSG);
    ScheduleBgCopyTilemapToVram(2);
    sPartyMenuInternal->messageOpen = FALSE;
    UpdateSelectedMonInfoVisibility();
}

static void Task_PrintAndWaitForText(u8 taskId)
{
    bool32 active = RunTextPrintersRetIsActive(WIN_MSG);

    // A new page of text clears the whole window, the strip at its left too.
    if ((*(u32 *)gWindows[WIN_MSG].tileData & 0xF) != UI_KIT_BAND_LIT)
    {
        DrawMessageStrip();
        CopyWindowToVram(WIN_MSG, COPYWIN_GFX);
    }
    if (!active)
    {
        gTextFlags.useAlternateDownArrow = FALSE;
        if (gTasks[taskId].tKeepOpen == FALSE)
            CloseMessage();
        DestroyTask(taskId);
    }
}

#undef tKeepOpen

static void Task_WaitForLinkAndReturnToChooseMon(u8 taskId)
{
    if (MenuHelpers_ShouldWaitForLinkRecv() != TRUE)
    {
        gTasks[taskId].func = Task_HandleChooseMonInput;
    }
}

static void Task_ReturnToChooseMonAfterText(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        CloseMessage();
        if (MenuHelpers_IsLinkActive() == TRUE)
        {
            gTasks[taskId].func = Task_WaitForLinkAndReturnToChooseMon;
        }
        else
        {
            gTasks[taskId].func = Task_HandleChooseMonInput;
        }
    }
}

#define tHP           data[0]
#define tMaxHP        data[1]
#define tHPIncrement  data[2]
#define tHPToAdd      data[3]
#define tPartyId      data[4]
#define tStartHP      data[5]

#undef tHP
#undef tMaxHP
#undef tHPIncrement
#undef tHPToAdd
#undef tPartyId
#undef tStartHP


static void InitPartyMenuWindows(u8 layout)
{
    switch (layout)
    {
    case PARTY_LAYOUT_SINGLE:
        InitWindows(sSinglePartyMenuWindowTemplate_SwSh);
        break;
    case PARTY_LAYOUT_DOUBLE:
        InitWindows(sDoublePartyMenuWindowTemplate_SwSh);
        break;
    case PARTY_LAYOUT_MULTI:
        InitWindows(sDoublePartyMenuWindowTemplate_SwSh);
        break;
    default: // PARTY_LAYOUT_MULTI_SHOWCASE
        InitWindows(sShowcaseMultiPartyMenuWindowTemplate_SwSh);
        break;
    }
    LoadPartyMenuWindows();
}

static void LoadPartyMenuWindows(void)
{
    u8 count[8];
    u8 *end;
    u32 i;

    DeactivateAllTextPrinters();
    for (i = 0; i < PARTY_SIZE; i++)
        FillWindowPixelBuffer(i, PIXEL_FILL(0));
    ClearWindowTilemap(WIN_MSG);

    end = ConvertIntToDecimalStringN(count, gPlayerPartyCount, STR_CONV_MODE_LEFT_ALIGN, 1);
    *end++ = CHAR_SLASH;
    ConvertIntToDecimalStringN(end, PARTY_SIZE, STR_CONV_MODE_LEFT_ALIGN, 1);
    UiKit_DrawHeader(WIN_HEADER, sText_Party, 0, 1, count);
    PutWindowTilemap(WIN_HEADER);
    CopyWindowToVram(WIN_HEADER, COPYWIN_GFX);

    FillWindowPixelBuffer(WIN_PORTRAIT, PIXEL_FILL(UI_KIT_PAGE));
    UiKit_DrawBall(WIN_PORTRAIT, PORTRAIT_CENTER, PORTRAIT_CENTER, PORTRAIT_RADIUS,
                   gPartyMenu.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE && gPlayerPartyCount != 0,
                   IsDarkUiEnabled() ? UI_KIT_BASE : UI_KIT_WHITE);
    PutWindowTilemap(WIN_PORTRAIT);
    CopyWindowToVram(WIN_PORTRAIT, COPYWIN_GFX);

    ShowSelectedMonInfo();
}

static bool32 CanSwitchWithL(void)
{
    u32 actionsType;

    if (gSaveBlock2Ptr->optionsButtonMode == OPTIONS_BUTTON_MODE_L_EQUALS_A)
        return FALSE;
    actionsType = GetPartyMenuActionsType(&gPlayerParty[gPartyMenu.slotId]);
    return actionsType == ACTIONS_SWITCH
        || (actionsType == ACTIONS_NONE
            && !InBattlePike()
            && GetMonData(&gPlayerParty[1], MON_DATA_SPECIES) != SPECIES_NONE);
}

// What the buttons do now: this menu never asks "Choose a Pokémon".
static void GetButtonHints(u8 *text, bool32 chooseHalf)
{
    const u8 *choose = sText_HintChoose;
    const u8 *back = sText_HintBack;

    switch (gPartyMenu.action)
    {
    case PARTY_ACTION_SWITCH:
    case PARTY_ACTION_MOVE_ITEM:
        choose = sText_HintMove;
        break;
    case PARTY_ACTION_USE_ITEM:
        choose = sText_HintUse;
        break;
    case PARTY_ACTION_GIVE_ITEM:
        choose = sText_HintGive;
        break;
    case PARTY_ACTION_SEND_OUT:
    case PARTY_ACTION_CHOOSE_FAINTED_MON:
        back = NULL; // B is refused
        break;
    case PARTY_ACTION_CHOOSE_MON:
        choose = sText_HintMenu;
        break;
    }

    StringCopy(text, choose);
    if (chooseHalf)
        StringAppend(text, sText_HintConfirm);
    else if (gPartyMenu.action == PARTY_ACTION_CHOOSE_MON && CanSwitchWithL())
        StringAppend(text, sText_HintSwitch);
    if (back != NULL)
        StringAppend(text, back);
}

static void DrawButtonHints(void)
{
    u8 text[48];

    GetButtonHints(text, sPartyMenuInternal->chooseHalf);
    UiKit_FillLean(WIN_INFO, 10, 33, INFO_RIGHT, 46, UI_KIT_BASE, UI_KIT_LEAN_LEFT);
    UiKit_Print(WIN_INFO, FONT_SMALL_NARROWER, INFO_RIGHT - 2 - GetStringWidth(FONT_SMALL_NARROWER, text, 0), 32,
                UI_KIT_WHITE, UI_KIT_GREY, text);
}

static void ShowSelectedMonInfo(void)
{
    u8 slot = *GetCurrentPartySlotPtr();

    FillWindowPixelBuffer(WIN_INFO, PIXEL_FILL(UI_KIT_PAGE));
    if (gPartyMenu.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE
        && slot < gPlayerPartyCount
        && GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES) != SPECIES_NONE)
    {
        struct Pokemon *mon = &gPlayerParty[slot];
        enum Item item = GetMonData(mon, MON_DATA_HELD_ITEM);
        const u8 *name = sText_EggNickname;
        s32 right = INFO_RIGHT - 3;

        UiKit_FillLean(WIN_INFO, 17, 1, 20, 14, UI_KIT_BAND_LIT, UI_KIT_LEAN_BOTH);
        UiKit_FillLean(WIN_INFO, 23, 1, INFO_RIGHT, 14, UI_KIT_TAB, UI_KIT_LEAN_LEFT);
        if (!GetMonData(mon, MON_DATA_IS_EGG))
        {
            u8 level[8];

            name = GetSpeciesName(GetMonData(mon, MON_DATA_SPECIES));
            ConvertIntToDecimalStringN(StringCopy(level, gText_LevelSymbol), GetMonData(mon, MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
            right -= GetStringWidth(FONT_SMALL, level, 0);
            UiKit_Print(WIN_INFO, FONT_SMALL, right, 0, UI_KIT_GLOW, UI_KIT_BASE, level);
        }
        UiKit_Print(WIN_INFO, GetFontIdToFit(name, FONT_SMALL, 0, right - INFO_NAME_X - 2), INFO_NAME_X, 0, UI_KIT_WHITE, UI_KIT_GREY, name);

        UiKit_FillLean(WIN_INFO, 19, 17, INFO_RIGHT, 30, UI_KIT_LINE, UI_KIT_LEAN_LEFT);
        name = item != ITEM_NONE ? GetItemName(item) : gText_None;
        UiKit_Print(WIN_INFO, GetFontIdToFit(name, FONT_SMALL, 0, INFO_RIGHT - INFO_ITEM_X - 1), INFO_ITEM_X, 16,
                    item != ITEM_NONE ? UI_KIT_TEXT : UI_KIT_DIM, UI_KIT_SHADOW, name);

        DrawButtonHints();
    }
    CopyWindowToVram(WIN_INFO, COPYWIN_GFX);
    UpdateSelectedMonInfoVisibility();
}

// The whole slot, without what is written on it. A part of it is asked for
// only when the level comes back after a cure (DisplayPartyPokemonLevelCheck),
// on a spot where nothing was written: there is nothing to erase.
static void DrawSlotBody(u8 windowId, u8 x, u8 y, u8 width, u8 height, bool8 hideHP)
{
    if (width != 0 || height != 0)
        return;
    FillWindowPixelBuffer(windowId, PIXEL_FILL(SLOT_COLOR_TRANSPARENT));
    UiKit_FillLean(windowId, SLOT_LEFT, SLOT_TOP, SLOT_RIGHT, SLOT_BOTTOM, SLOT_COLOR_RIGHT, UI_KIT_LEAN_BOTH);
    UiKit_FillLean(windowId, SLOT_LEFT, SLOT_TOP, SLOT_LEFT + (SLOT_RIGHT - SLOT_LEFT) * 5 / 8, SLOT_BOTTOM, SLOT_COLOR_LEFT, UI_KIT_LEAN_BOTH);
}

static void DrawEmptySlot(u8 windowId)
{
    DrawSlotBody(windowId, 0, 0, 0, 0, TRUE);
}

static void DisplayPartyPokemonLevel(u8 level, struct PartyMenuBox *menuBox)
{
    const u8 *dimensions = &menuBox->infoRects->dimensions[4];
    u8 align[2] = {dimensions[0] + dimensions[2], dimensions[1]};

    ConvertIntToDecimalStringN(StringCopy(gStringVar1, gText_LevelSymbol), level, STR_CONV_MODE_LEFT_ALIGN, 3);
    align[0] -= GetStringWidth(FONT_SMALL, gStringVar1, 0);
    DisplayPartyPokemonBarDetail(menuBox->windowId, gStringVar1, 0, align);
}

static void DisplayPartyPokemonGender(u8 gender, u16 species, u8 *nickname, struct PartyMenuBox *menuBox)
{
    if (species == SPECIES_NONE || (gender != MON_MALE && gender != MON_FEMALE))
        return;
    if ((species == SPECIES_NIDORAN_M || species == SPECIES_NIDORAN_F) && StringCompare(nickname, GetSpeciesName(species)) == 0)
        return;
    DisplayPartyPokemonBarDetail(menuBox->windowId, gender == MON_MALE ? gText_MaleSymbol : gText_FemaleSymbol,
                                 gender == MON_MALE ? 1 : 2, &menuBox->infoRects->dimensions[8]);
}

// While the HP go up or down this runs for every point: a whole slot takes
// more than a frame, and the bar would fill slowly.
static void RedrawPartyPokemonHP(u16 hp, u16 maxhp, struct PartyMenuBox *menuBox)
{
    UiKit_FillRect(menuBox->windowId, SLOT_NUMBERS_LEFT, SLOT_NUMBERS_TOP, SLOT_NUMBERS_RIGHT, SLOT_BOTTOM, SLOT_COLOR_RIGHT);
    DisplayPartyPokemonHP(hp, maxhp, menuBox);
    DisplayPartyPokemonMaxHP(maxhp, menuBox);
}

static void DisplayPartyPokemonHPCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox, u8 redraw)
{
    u32 hp = GetMonData(mon, MON_DATA_HP), maxhp = GetMonData(mon, MON_DATA_MAX_HP);

    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
        return;
    if (redraw)
        RedrawPartyPokemonHP(hp, maxhp, menuBox);
    else
        DisplayPartyPokemonHP(hp, maxhp, menuBox);
}

static u32 GetHPFont(u16 maxhp)
{
    return maxhp >= 1000 ? FONT_SMALL_NARROWER : FONT_SMALL;
}

// "107/107", from the right end: the maximum with its slash, then the rest.
static void DisplayPartyPokemonHP(u16 hp, u16 maxhp, struct PartyMenuBox *menuBox)
{
    const u8 *dimensions = &menuBox->infoRects->dimensions[16];
    u32 fontId = GetHPFont(maxhp);

    StringCopy(gStringVar1, gText_Slash);
    ConvertIntToDecimalStringN(gStringVar1 + 1, maxhp, STR_CONV_MODE_LEFT_ALIGN, 4);
    u32 right = dimensions[0] + dimensions[2] - GetStringWidth(fontId, gStringVar1, 0);

    ConvertIntToDecimalStringN(gStringVar1, hp, STR_CONV_MODE_LEFT_ALIGN, 4);
    AddTextPrinterParameterized3(menuBox->windowId, fontId, right - GetStringWidth(fontId, gStringVar1, 0),
                                 dimensions[1], sFontColorTable[0], 0, gStringVar1);
}

static void DisplayPartyPokemonMaxHPCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox, u8 redraw)
{
    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
        return;
    if (redraw)
        DisplayPartyPokemonData(menuBox - sPartyMenuBoxes);
    else
        DisplayPartyPokemonMaxHP(GetMonData(mon, MON_DATA_MAX_HP), menuBox);
}

static void DisplayPartyPokemonMaxHP(u16 maxhp, struct PartyMenuBox *menuBox)
{
    const u8 *dimensions = &menuBox->infoRects->dimensions[16];
    u32 fontId = GetHPFont(maxhp);

    StringCopy(gStringVar1, gText_Slash);
    ConvertIntToDecimalStringN(gStringVar1 + 1, maxhp, STR_CONV_MODE_LEFT_ALIGN, 4);
    AddTextPrinterParameterized3(menuBox->windowId, fontId, dimensions[0] + dimensions[2] - GetStringWidth(fontId, gStringVar1, 0),
                                 dimensions[1], sFontColorTable[0], 0, gStringVar1);
}

static void DisplayPartyPokemonHPBar(u16 hp, u16 maxhp, struct PartyMenuBox *menuBox)
{
    s32 x = menuBox->infoRects->dimensions[20];
    s32 y = menuBox->infoRects->dimensions[21];
    s32 width = menuBox->infoRects->dimensions[22];
    s32 bottom = y + menuBox->infoRects->dimensions[23] - 1;
    s32 filled = GetScaledHPFraction(hp, maxhp, width);
    u32 color;

    switch (GetHPBarLevel(hp, maxhp))
    {
    case HP_BAR_GREEN:
    case HP_BAR_FULL:
        color = SLOT_COLOR_HP_GREEN;
        break;
    case HP_BAR_YELLOW:
        color = SLOT_COLOR_HP_YELLOW;
        break;
    default:
        color = SLOT_COLOR_HP_RED;
        break;
    }
    UiKit_FillRect(menuBox->windowId, x - 1, y - 1, x + width, bottom + 1, SLOT_COLOR_TROUGH);
    if (filled != 0)
        UiKit_FillRect(menuBox->windowId, x, y, x + filled - 1, bottom, color);
    CopyWindowToVram(menuBox->windowId, COPYWIN_GFX);
}

static void DisplayPartyPokemonDescriptionText(u8 stringID, struct PartyMenuBox *menuBox, u8 redraw)
{
    if (redraw)
        DisplayPartyPokemonDescriptionData(menuBox - sPartyMenuBoxes, stringID); // comes back here for the text
    else
        AddTextPrinterParameterized3(menuBox->windowId, FONT_SMALL, menuBox->infoRects->descTextLeft, menuBox->infoRects->descTextTop, sFontColorTable[0], 0, sDescriptionStringTable[stringID]);
}

// Here the button hints say what to choose, never a message: what is left of
// this function is to close the one that is open.
void DisplayPartyMenuStdMessage(u32 stringId)
{
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    if (stringId != PARTY_MSG_NONE)
    {
        CloseMessage();
        ShowSelectedMonInfo(); // what the buttons do may have changed
    }
}

static void PartyMenuRemoveWindow(u8 *ptr)
{
    if (*ptr != WINDOW_NONE)
    {
        ClearStdWindowAndFrameToTransparent(*ptr, FALSE);
        RemoveWindow(*ptr);
        *ptr = WINDOW_NONE;
        ScheduleBgCopyTilemapToVram(2);
        if (ptr == &sPartyMenuInternal->windowId[0])
            UpdateSelectedMonInfoVisibility();
    }
}

static void DrawPopupRow(u32 row)
{
    const struct PartyPopup *popup = &sPartyMenuInternal->popup;
    s32 right = WindowWidthPx(popup->windowId) - 1;
    s32 y = gWindows[popup->windowId].window.height * TILE_HEIGHT - (popup->count - row) * popup->rowHeight;
    s32 bottom = y + popup->rowHeight - 2;
    bool32 selected = row == popup->cursor;

    UiKit_FillRect(popup->windowId, 0, y, right, bottom + 1, UI_KIT_PAGE);
    // The line under the row: dark, or the portrait shows through it.
    UiKit_FillLean(popup->windowId, selected ? POPUP_SELECTED_LEFT : POPUP_LEFT, y, right, bottom + 1, UI_KIT_BASE, UI_KIT_LEAN_LEFT);
    if (selected)
        UiKit_DrawBand(popup->windowId, POPUP_SELECTED_LEFT, y, right + POPUP_ROW_HEIGHT, bottom);
    else
        UiKit_FillLean(popup->windowId, POPUP_LEFT, y, right, bottom, UI_KIT_TAB, UI_KIT_LEAN_LEFT);
    UiKit_Print(popup->windowId, GetFontIdToFit(popup->texts[row], FONT_NORMAL, 0, right - POPUP_TEXT_X - 1), POPUP_TEXT_X, y,
                selected ? UI_KIT_WHITE : popup->colors[row],
                selected ? UI_KIT_BAND_LOW : popup->colors[row] == UI_KIT_GLOW ? UI_KIT_BASE : UI_KIT_GREY, popup->texts[row]);
    if (row == popup->switchRow)
        UiKit_DrawBall(popup->windowId, right - 8, y + 7, 6, popup->switchOn, popup->switchOn ? UI_KIT_WHITE : UI_KIT_BASE);
}

static void SetPopupRow(u32 row, const u8 *text, u32 color)
{
    sPartyMenuInternal->popup.texts[row] = text;
    sPartyMenuInternal->popup.colors[row] = color;
}

// Eleven actions (four field moves and the relearner on the Pokémon that
// follows) are more than the screen is high.
static u32 GetPopupRowHeight(u32 count)
{
    return min(POPUP_ROW_HEIGHT, DISPLAY_HEIGHT / count);
}

// The rows are already set, by SetPopupRow. They end on the line above bottom.
static u8 OpenPopup(u32 count, u32 left, u32 bottom, u32 baseBlock, bool32 silent)
{
    struct PartyPopup *popup = &sPartyMenuInternal->popup;
    struct WindowTemplate window;
    u32 i, height;

    popup->rowHeight = GetPopupRowHeight(count);
    height = DIV_ROUND_UP(count * popup->rowHeight, TILE_HEIGHT);
    SetWindowTemplateFields(&window, 2, left, bottom - height, DISPLAY_TILE_WIDTH - left, height, 0, baseBlock);
    popup->windowId = AddWindow(&window);
    popup->count = count;
    popup->cursor = 0;
    popup->silent = silent;
    popup->switchRow = POPUP_ROWS_MAX;
    for (i = 0; i < count; i++)
        DrawPopupRow(i);
    PutWindowTilemap(popup->windowId);
    CopyWindowToVram(popup->windowId, COPYWIN_GFX);
    ScheduleBgCopyTilemapToVram(2);
    return popup->windowId;
}

static void SetPopupSwitch(u32 row, bool32 on)
{
    sPartyMenuInternal->popup.switchRow = row;
    sPartyMenuInternal->popup.switchOn = on;
    DrawPopupRow(row);
    CopyWindowToVram(sPartyMenuInternal->popup.windowId, COPYWIN_GFX);
}

static u32 GetNextPopupRow(u32 cursor, u32 count, bool32 down, bool32 wrap)
{
    if (down)
        return cursor + 1 < count ? cursor + 1 : wrap ? 0 : cursor;
    return cursor != 0 ? cursor - 1 : wrap ? count - 1 : cursor;
}

// The buttons of the Menu module (Menu_ProcessInput and the others), which
// can't draw a cursor other than the arrow.
static s8 Popup_ProcessInput(bool32 wrap, bool32 repeat)
{
    struct PartyPopup *popup = &sPartyMenuInternal->popup;
    u32 keys = (repeat ? gMain.newAndRepeatedKeys : gMain.newKeys) & DPAD_ANY;
    u32 before = popup->cursor;

    if (JOY_NEW(A_BUTTON))
    {
        if (!popup->silent)
            PlaySE(SE_SELECT);
        return popup->cursor;
    }
    if (JOY_NEW(B_BUTTON))
        return MENU_B_PRESSED;
    if (keys != DPAD_UP && keys != DPAD_DOWN)
        return MENU_NOTHING_CHOSEN;

    popup->cursor = GetNextPopupRow(before, popup->count, keys == DPAD_DOWN, wrap);
    if (popup->cursor != before)
    {
        PlaySE(SE_SELECT);
        DrawPopupRow(before);
        DrawPopupRow(popup->cursor);
        CopyWindowToVram(popup->windowId, COPYWIN_GFX);
    }
    return MENU_NOTHING_CHOSEN;
}

static s8 Popup_ProcessYesNoInput(void)
{
    s8 input = Popup_ProcessInput(FALSE, FALSE);

    if (input != MENU_NOTHING_CHOSEN)
    {
        ClearWindowTilemap(sPartyMenuInternal->popup.windowId);
        RemoveWindow(sPartyMenuInternal->popup.windowId);
        ScheduleBgCopyTilemapToVram(2);
    }
    return input;
}

static u8 DisplaySelectionWindow(u8 windowType)
{
    u32 i, follower = POPUP_ROWS_MAX;

    for (i = 0; i < sPartyMenuInternal->numActions; i++)
    {
        u32 action = sPartyMenuInternal->actions[i];

        // Another color for what is done on the field and for the moves to relearn
        if (action >= MENU_FIELD_MOVES)
            SetPopupRow(i, GetMoveName(FieldMove_GetMoveId(action - MENU_FIELD_MOVES)), UI_KIT_GLOW);
        else
            SetPopupRow(i, sCursorOptions[action].text, action >= MENU_LEVEL_UP_MOVES && action <= MENU_SUB_MOVES ? UI_KIT_GLOW : UI_KIT_WHITE);
        if (action == MENU_PKMN_FOLLOWER)
            follower = i;
    }
    sPartyMenuInternal->windowId[0] = OpenPopup(sPartyMenuInternal->numActions, POPUP_WINDOW_LEFT, DISPLAY_TILE_HEIGHT, POPUP_BASE_BLOCK, TRUE);
    UpdateSelectedMonInfoVisibility();
    if (follower != POPUP_ROWS_MAX)
        SetPopupSwitch(follower, !gSaveBlock3Ptr->challengeSettings.followerEnable); // 0 is on
    return sPartyMenuInternal->windowId[0];
}

static void CursorCb_PkmnFollower(u8 taskId)
{
    PlaySE(SE_SELECT);
    gSaveBlock3Ptr->challengeSettings.followerEnable ^= 1;
    SetPopupSwitch(sPartyMenuInternal->popup.cursor, !gSaveBlock3Ptr->challengeSettings.followerEnable);
    gTasks[taskId].data[0] = sPartyMenuInternal->popup.cursor;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

static void ShowMoveSelectWindow(u8 slot)
{
    u32 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move move = GetMonData(&gPlayerParty[slot], MON_DATA_MOVE1 + i);

        if (move == MOVE_NONE)
            break;
        SetPopupRow(i, GetMoveName(move), UI_KIT_WHITE);
    }
    sPartyMenuInternal->windowId[0] = OpenPopup(i, POPUP_WINDOW_LEFT, DISPLAY_TILE_HEIGHT, POPUP_BASE_BLOCK, FALSE);
    UpdateSelectedMonInfoVisibility();
}

static void PrintMessage(const u8 *text)
{
    static const u8 sColors[] = {UI_KIT_BASE, UI_KIT_WHITE, UI_KIT_GREY};

    FillWindowPixelBuffer(WIN_MSG, PIXEL_FILL(UI_KIT_BASE));
    DrawMessageStrip();
    PutWindowTilemap(WIN_MSG);
    sPartyMenuInternal->messageOpen = TRUE;
    UpdateSelectedMonInfoVisibility();
    CopyWindowToVram(WIN_MSG, COPYWIN_GFX);
    ScheduleBgCopyTilemapToVram(2);
    gTextFlags.canABSpeedUpPrint = TRUE;
    gTextFlags.useAlternateDownArrow = TRUE; // drawn with entries 1 and 2: white and grey here
    AddTextPrinterParameterized4(WIN_MSG, FONT_NORMAL, MESSAGE_TEXT_X, 0, 0, 0, sColors, GetPlayerTextSpeedDelay(), text);
}

static void PartyMenuDisplayYesNoMenu(void)
{
    SetPopupRow(0, sText_Yes, UI_KIT_WHITE);
    SetPopupRow(1, sText_No, UI_KIT_WHITE);
    OpenPopup(2, YES_NO_WINDOW_LEFT, MESSAGE_WINDOW_TOP, SECOND_POPUP_BASE_BLOCK, FALSE);
}

static u8 CreateLevelUpStatsWindow(void)
{
    const struct WindowTemplate *window = &sLevelUpStatsWindowTemplate;

    sPartyMenuInternal->windowId[0] = AddWindow(window);
    UpdateSelectedMonInfoVisibility();
    PutWindowTilemap(sPartyMenuInternal->windowId[0]);
    // The margin: the numbers fill the window from its first column.
    // PartyMenuRemoveWindow clears a tile around the window, this one too.
    FillBgTilemapBufferRect(2, LEVEL_UP_EDGE_TILE, window->tilemapLeft - 1, window->tilemapTop, 1, window->height, 0);
    return sPartyMenuInternal->windowId[0];
}

static void SetPartyMonFieldSelectionActions(struct Pokemon *mons, u8 slotId)
{
    u8 i, j;

    sPartyMenuInternal->numActions = 0;
    AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_SUMMARY);

    if (P_PARTY_MOVE_RELEARNER
        && GetMonData(&mons[slotId], MON_DATA_SPECIES)
        && CanBoxMonRelearnAnyMove(&mons[slotId].box))
    {
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_SUB_MOVES);
    }
    // Add field moves to action list
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        for (j = 0; j != FIELD_MOVES_COUNT; j++)
        {
            if (GetMonData(&mons[slotId], i + MON_DATA_MOVE1) == FieldMove_GetMoveId(j))
            {
                // If Mon already knows FLY and the HM is in the bag, prevent it from being added to action list
                if (FieldMove_GetMoveId(j) != MOVE_FLY || !CheckBagHasItem(ITEM_HM02, 1)){
                    // If Mon already knows FLASH and the HM is in the bag, prevent it from being added to action list
                    if (FieldMove_GetMoveId(j) != MOVE_FLASH || !CheckBagHasItem(ITEM_HM05, 1)){ 
                        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, j + MENU_FIELD_MOVES);
                    }
                }
                break;
            }
        }
    }

    // If Mon can learn HM02 and action list consists of < 4 moves, add FLY to action list
    if (sPartyMenuInternal->numActions < 5 && CanLearnTeachableMove(GetMonData(&mons[slotId], MON_DATA_SPECIES), ItemIdToBattleMoveId(ITEM_HM02)) && CheckBagHasItem(ITEM_HM02, 1)) 
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, 5 + MENU_FIELD_MOVES);
    // If Mon can learn HM05 and action list consists of < 4 moves, add FLASH to action list
    if (sPartyMenuInternal->numActions < 5 && CanLearnTeachableMove(GetMonData(&mons[slotId], MON_DATA_SPECIES), ItemIdToBattleMoveId(ITEM_HM05)) && CheckBagHasItem(ITEM_HM05, 1)) 
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, 1 + MENU_FIELD_MOVES);


    if (!InBattlePike())
    {
        if (GetMonData(&mons[1], MON_DATA_SPECIES) != SPECIES_NONE)
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_SWITCH);
        for (i = 0; i < MAX_MON_ITEMS; i++)
        {
            if (!ItemIsMail(GetMonData(&mons[slotId], MON_DATA_HELD_ITEM + i)))
            {
                AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_ITEM);
                break;
            }
        }
        if (!GetMonData(&mons[slotId], MON_DATA_IS_EGG)
         && GetSetPokedexFlag(SpeciesToNationalPokedexNum(GetMonData(&mons[slotId], MON_DATA_SPECIES)), FLAG_GET_SEEN))
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_POKEDEX);
        for (i = 0; i < MAX_MON_ITEMS; i++)
        {
            if (ItemIsMail(GetMonData(&mons[slotId], MON_DATA_HELD_ITEM + i)))
            {
                AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_MAIL);
                break;
            }
        }
    }

    // Show the follower toggle on whichever Pokemon is actually following the
    // player, as the classic party menu does. This variant never had it.
    if (slotId == GetFirstLiveMonIndex())
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_PKMN_FOLLOWER);

    AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_CANCEL1);
}

static bool8 CreateSelectionWindow(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    enum Item item;

    GetMonNickname(mon, gStringVar1);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    if (gPartyMenu.menuType != PARTY_MENU_TYPE_STORE_PYRAMID_HELD_ITEMS)
    {
        SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, GetPartyMenuActionsType(mon));
        DisplaySelectionWindow(SELECTWINDOW_ACTIONS);
    }
    else
    {
        item = GetMonData(mon, MON_DATA_HELD_ITEM);
        if (item != ITEM_NONE)
        {
            SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, GetPartyMenuActionsType(mon));
            DisplaySelectionWindow(SELECTWINDOW_ITEM);
            CopyItemName(item, gStringVar2);
        }
        else
        {
            StringExpandPlaceholders(gStringVar4, gText_PkmnNotHolding);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_UpdateHeldItemSprite;
            return FALSE;
        }
    }
    return TRUE;
}

static void CursorCb_Switch(u8 taskId)
{
    // Reset follower steps when the party leader is changed
    if (gPartyMenu.slotId == 0 || gPartyMenu.slotId2 == 0)
        gFollowerSteps = 0;
    PlaySE(SE_SELECT);
    gPartyMenu.action = PARTY_ACTION_SWITCH;
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    // Keep the switch origin visually selected, but leave its icon idle.
    AnimatePartySlot(gPartyMenu.slotId, 0);
    gPartyMenu.slotId2 = gPartyMenu.slotId;
    UpdateSelectedMonItemSprite();
    gTasks[taskId].func = Task_HandleChooseMonInput;
}

#define tSlot1Left     data[0]
#define tSlot1Top      data[1]
#define tSlot1Width    data[2]
#define tSlot1Height   data[3]
#define tSlot2Left     data[4]
#define tSlot2Top      data[5]
#define tSlot2Width    data[6]
#define tSlot2Height   data[7]
#define tSlot1Offset   data[8]
#define tSlot2Offset   data[9]
#define tSlot1SlideDir data[10]
#define tSlot2SlideDir data[11]

static void SwitchSelectedMons(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 windowIds[2];

    DestroyMonSprite();

    if (gPartyMenu.slotId2 == gPartyMenu.slotId)
    {
        FinishTwoMonAction(taskId);
    }
    else
    {
        // Initialize switching party mons slide animation
        windowIds[0] = sPartyMenuBoxes[gPartyMenu.slotId].windowId;
        tSlot1Left = GetWindowAttribute(windowIds[0], WINDOW_TILEMAP_LEFT);
        tSlot1Top = GetWindowAttribute(windowIds[0], WINDOW_TILEMAP_TOP);
        tSlot1Width = GetWindowAttribute(windowIds[0], WINDOW_WIDTH);
        tSlot1Height = GetWindowAttribute(windowIds[0], WINDOW_HEIGHT);
        tSlot1Offset = 0;
        tSlot1SlideDir = -1;
        windowIds[1] = sPartyMenuBoxes[gPartyMenu.slotId2].windowId;
        tSlot2Left = GetWindowAttribute(windowIds[1], WINDOW_TILEMAP_LEFT);
        tSlot2Top = GetWindowAttribute(windowIds[1], WINDOW_TILEMAP_TOP);
        tSlot2Width = GetWindowAttribute(windowIds[1], WINDOW_WIDTH);
        tSlot2Height = GetWindowAttribute(windowIds[1], WINDOW_HEIGHT);
        tSlot2Offset = 0;
        tSlot2SlideDir = -1;
        sSlot1TilemapBuffer = Alloc(tSlot1Width * (tSlot1Height << 1));
        sSlot2TilemapBuffer = Alloc(tSlot2Width * (tSlot2Height << 1));
        CopyToBufferFromBgTilemap(0, sSlot1TilemapBuffer, tSlot1Left, tSlot1Top, tSlot1Width, tSlot1Height);
        CopyToBufferFromBgTilemap(0, sSlot2TilemapBuffer, tSlot2Left, tSlot2Top, tSlot2Width, tSlot2Height);
        ClearWindowTilemap(windowIds[0]);
        ClearWindowTilemap(windowIds[1]);
        gPartyMenu.action = PARTY_ACTION_SWITCHING;
        AnimatePartySlot(gPartyMenu.slotId, 1);
        AnimatePartySlot(gPartyMenu.slotId2, 1);
        SlidePartyMenuBoxOneStep(taskId);
        gTasks[taskId].func = Task_SlideSelectedSlotsOffscreen;
    }
}

static void MovePartyMenuBoxSprites(struct PartyMenuBox *menuBox, s16 offset)
{
    OffsetPartyMenuBoxSprites(menuBox, offset * TILE_WIDTH);
}

static void Task_SlideSelectedSlotsOffscreen(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s16 slidingSlotPositions[2];

    SlidePartyMenuBoxOneStep(taskId);
    SlidePartyMenuBoxSpritesOneStep(taskId);
    tSlot1Offset += tSlot1SlideDir;
    tSlot2Offset += tSlot2SlideDir;
    slidingSlotPositions[0] = tSlot1Left + tSlot1Offset;
    slidingSlotPositions[1] = tSlot2Left + tSlot2Offset;

    // Both slots have slid offscreen
    if (slidingSlotPositions[0] + tSlot1Width < 0 && slidingSlotPositions[1] + tSlot2Width < 0)
    {
        tSlot1SlideDir *= -1;
        tSlot2SlideDir *= -1;
        SwitchPartyMon();
        DisplayPartyPokemonData(gPartyMenu.slotId);
        DisplayPartyPokemonData(gPartyMenu.slotId2);
        PutWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId].windowId);
        PutWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId2].windowId);
        CopyToBufferFromBgTilemap(0, sSlot1TilemapBuffer, tSlot1Left, tSlot1Top, tSlot1Width, tSlot1Height);
        CopyToBufferFromBgTilemap(0, sSlot2TilemapBuffer, tSlot2Left, tSlot2Top, tSlot2Width, tSlot2Height);
        ClearWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId].windowId);
        ClearWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId2].windowId);
        gTasks[taskId].func = Task_SlideSelectedSlotsOnscreen;
    }
}

static void SwitchMenuBoxSprites(u8 *spriteIdPtr1, u8 *spriteIdPtr2)
{
    u8 spriteId1 = *spriteIdPtr1;
    u8 spriteId2 = *spriteIdPtr2;
    s16 xBuffer1, yBuffer1, xBuffer2, yBuffer2;

    *spriteIdPtr1 = spriteId2;
    *spriteIdPtr2 = spriteId1;

    // SwSh does not create the legacy Poké Ball slot sprites, so their IDs
    // remain SPRITE_NONE. Sprite allocation can also return MAX_SPRITES.
    if (spriteId1 >= MAX_SPRITES || spriteId2 >= MAX_SPRITES
        || !gSprites[spriteId1].inUse || !gSprites[spriteId2].inUse)
        return;

    xBuffer1 = gSprites[spriteId2].x;
    yBuffer1 = gSprites[spriteId2].y;
    xBuffer2 = gSprites[spriteId2].x2;
    yBuffer2 = gSprites[spriteId2].y2;
    gSprites[spriteId2].x = gSprites[spriteId1].x;
    gSprites[spriteId2].y = gSprites[spriteId1].y;
    gSprites[spriteId2].x2 = gSprites[spriteId1].x2;
    gSprites[spriteId2].y2 = gSprites[spriteId1].y2;
    gSprites[spriteId1].x = xBuffer1;
    gSprites[spriteId1].y = yBuffer1;
    gSprites[spriteId1].x2 = xBuffer2;
    gSprites[spriteId1].y2 = yBuffer2;
}

// Finish switching mons or using Softboiled
static void FinishTwoMonAction(u8 taskId)
{
    u8 i;
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);

    if (gPartyMenu.action == PARTY_ACTION_FUSION)
    {
        sFusionFirstMonSlot = 0;
        sFusionFirstMonSpecies = 0;
    }

    gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
    AnimatePartySlot(gPartyMenu.slotId, 0);
    gPartyMenu.slotId = gPartyMenu.slotId2;
    AnimatePartySlot(gPartyMenu.slotId2, 1);
    UpdatePartyMonSprite(gPartyMenu.slotId);
    CreateCursorItemSprite(gPartyMenu.slotId);

    // Reset item icons to generic if we were in item mode
    if (sPartyMenuInternal->inItemMode)
    {
        sPartyMenuInternal->inItemMode = FALSE;
        for (i = 0; i < PARTY_SIZE; i++)
            UpdatePartyMonHeldItemSprite(&gPlayerParty[i], &sPartyMenuBoxes[i]);
    }
    else
    {
        // Make sure item sprites are visible again (e.g., after canceling MOVE_ITEM)
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (sPartyMenuBoxes[i].itemSpriteId != MAX_SPRITES)
            {
                enum Item item = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);
                if (item != ITEM_NONE)
                    gSprites[sPartyMenuBoxes[i].itemSpriteId].invisible = FALSE;
            }
        }
    }

    UpdateSelectedMonItemSprite();

    gTasks[taskId].func = Task_HandleChooseMonInput;
}

#undef tSlot1Left
#undef tSlot1Top
#undef tSlot1Width
#undef tSlot1Height
#undef tSlot2Left
#undef tSlot2Top
#undef tSlot2Width
#undef tSlot2Height
#undef tSlot1Offset
#undef tSlot2Offset
#undef tSlot1SlideDir
#undef tSlot2SlideDir

static void CursorCb_Cancel1(u8 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    ShowSelectedMonInfo();
    gTasks[taskId].func = Task_HandleChooseMonInput;
}

static void CursorCb_Item(u8 taskId)
{
    u8 i;
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, ACTIONS_ITEM);
    DisplaySelectionWindow(SELECTWINDOW_ITEM);

    // Switch from generic held item icon to actual item icons
    sPartyMenuInternal->inItemMode = TRUE;
    for (i = 0; i < PARTY_SIZE; i++)
        UpdatePartyMonHeldItemSprite(&gPlayerParty[i], &sPartyMenuBoxes[i]);

    // The item selection window and the selected-mon info panels share BG2.
    // Refreshing the info here would redraw it over the selection window.
    DestroySelectedMonItemSprite();

    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

static void CB2_GiveHoldItem(void)
{
    if (gSpecialVar_ItemId == ITEM_NONE)
    {
        InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, TRUE, PARTY_MSG_NONE, Task_TryCreateSelectionWindow, gPartyMenu.exitCallback);
    }
    else
    {
        sPartyMenuItemId = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_HELD_ITEM);

        // Already holding item
        if (sPartyMenuItemId != ITEM_NONE)
        {
            InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, PARTY_ACTION_GIVE_ITEM, TRUE, PARTY_MSG_NONE, Task_SwitchHoldItemsPrompt, gPartyMenu.exitCallback);
            gPartyMenu.bagItem = gSpecialVar_ItemId;
        }
        // Give mail
        else if (ItemIsMail(gSpecialVar_ItemId))
        {
            RemoveBagItem(gSpecialVar_ItemId, 1);
            GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], gSpecialVar_ItemId);
            CB2_WriteMailToGiveMon();
        }
        // Give item
        else
        {
            InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, PARTY_ACTION_GIVE_ITEM, TRUE, PARTY_MSG_NONE, Task_GiveHoldItem, gPartyMenu.exitCallback);
            gPartyMenu.bagItem = gSpecialVar_ItemId;
        }
    }
}

static void Task_GiveHoldItem(u8 taskId)
{
    enum Item item;

    if (!gPaletteFade.active)
    {
        item = gSpecialVar_ItemId;
        GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], item);
        RemoveBagItem(item, 1);

#if TESTING
        if (sSkipGiveHeldItemVisualsForTest)
            return;
#endif

        // Visually update cursor and held item sprites
        UpdatePartyMonHeldItemSprite(&gPlayerParty[gPartyMenu.slotId], &sPartyMenuBoxes[gPartyMenu.slotId]);
        gSpecialVar_ItemId = ITEM_NONE;
        CreateCursorItemSprite(gPartyMenu.slotId);

        DisplayGaveHeldItemMessage(&gPlayerParty[gPartyMenu.slotId], item, FALSE, 0);
        gTasks[taskId].func = Task_UpdateHeldItemSprite;
    }
}

#if TESTING
bool32 SwShPartyMenu_TestGiveHeldItemToMon(u8 partyId, enum Item item)
{
    bool8 paletteFadeActive = gPaletteFade.active;
    s8 previousSlot = gPartyMenu.slotId;
    u16 previousItem = gSpecialVar_ItemId;

    gPaletteFade.active = FALSE;
    gPartyMenu.slotId = partyId;
    gSpecialVar_ItemId = item;
    sSkipGiveHeldItemVisualsForTest = TRUE;
    Task_GiveHoldItem(0);
    sSkipGiveHeldItemVisualsForTest = FALSE;

    gPaletteFade.active = paletteFadeActive;
    gPartyMenu.slotId = previousSlot;
    gSpecialVar_ItemId = previousItem;

    return GetMonData(&gPlayerParty[partyId], MON_DATA_HELD_ITEM) == item;
}
#endif

static void CancelHeldItemSwitch(u8 taskId)
{
    gPartyMenu.action = PARTY_ACTION_GIVE_ITEM;
    gSpecialVar_ItemId = ITEM_NONE;
    gTasks[taskId].func = Task_UpdateHeldItemSprite;
}

#if TESTING
bool32 SwShPartyMenu_TestCancelHeldItemSwitch(enum Item item)
{
    u8 taskId;
    u8 previousAction = gPartyMenu.action;
    u16 previousItem = gSpecialVar_ItemId;
    bool32 canceled;

    taskId = CreateTask(TaskDummy, 0);
    if (taskId == TASK_NONE)
        return FALSE;

    gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
    gSpecialVar_ItemId = item;
    CancelHeldItemSwitch(taskId);
    canceled = (gPartyMenu.action == PARTY_ACTION_GIVE_ITEM
             && gSpecialVar_ItemId == ITEM_NONE
             && gTasks[taskId].func == Task_UpdateHeldItemSprite);

    DestroyTask(taskId);
    gPartyMenu.action = previousAction;
    gSpecialVar_ItemId = previousItem;

    return canceled;
}
#endif

static void Task_HandleSwitchItemsYesNoInput(u8 taskId)
{
    switch (Popup_ProcessYesNoInput())
    {
    case 0: // Yes, switch items
        RemoveBagItem(gSpecialVar_ItemId, 1);

        // No room to return held item to bag
        if (AddBagItem(sPartyMenuItemId, 1) == FALSE)
        {
            AddBagItem(gSpecialVar_ItemId, 1);
            BufferBagFullCantTakeItemMessage(sPartyMenuItemId);
            DisplayPartyMenuMessage(gStringVar4, FALSE);
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        }
        // Giving mail
        else if (ItemIsMail(gSpecialVar_ItemId))
        {
            GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], gSpecialVar_ItemId);
            gTasks[taskId].func = Task_WriteMailToGiveMonAfterText;
        }
        // Giving item
        else
        {
            u16 newItem = gSpecialVar_ItemId;
            GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], newItem);

            // Visually update cursor and held item sprites
            UpdatePartyMonHeldItemSprite(&gPlayerParty[gPartyMenu.slotId], &sPartyMenuBoxes[gPartyMenu.slotId]);
            gSpecialVar_ItemId = ITEM_NONE;
            CreateCursorItemSprite(gPartyMenu.slotId);

            DisplaySwitchedHeldItemMessage(newItem, sPartyMenuItemId, TRUE);
            gTasks[taskId].func = Task_UpdateHeldItemSprite;
        }
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1: // No
        CancelHeldItemSwitch(taskId);
        break;
    }
}

static void Task_UpdateHeldItemSprite(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        u8 i;
        bool8 wasGivingItem = (gPartyMenu.action == PARTY_ACTION_GIVE_ITEM);

        // Reset to generic icons after finishing item operations
        if (sPartyMenuInternal->inItemMode)
        {
            sPartyMenuInternal->inItemMode = FALSE;
            for (i = 0; i < PARTY_SIZE; i++)
                UpdatePartyMonHeldItemSprite(&gPlayerParty[i], &sPartyMenuBoxes[i]);
        }
        else
        {
            // Update the held item sprite for the selected mon
            UpdatePartyMonHeldItemSprite(mon, &sPartyMenuBoxes[gPartyMenu.slotId]);
        }

        if (gPartyMenu.menuType == PARTY_MENU_TYPE_STORE_PYRAMID_HELD_ITEMS)
        {
            if (GetMonData(mon, MON_DATA_HELD_ITEM) != ITEM_NONE)
                DisplayPartyPokemonDescriptionText(PARTYBOX_DESC_HAVE, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
            else
                DisplayPartyPokemonDescriptionText(PARTYBOX_DESC_DONT_HAVE, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
        }

        // After completing give item operation, reset cursor and icons
        if (wasGivingItem)
        {
            gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
            gSpecialVar_ItemId = ITEM_NONE;

            sPartyMenuInternal->inItemMode = FALSE;
            for (i = 0; i < PARTY_SIZE; i++)
                UpdatePartyMonHeldItemSprite(&gPlayerParty[i], &sPartyMenuBoxes[i]);
            CreateCursorItemSprite(gPartyMenu.slotId);
        }

        // The held-item info window overlaps WIN_MSG on BG2. Clear the message
        // before restoring the info window so its text cannot bleed through.
        Task_ReturnToChooseMonAfterText(taskId);
        UpdateSelectedMonItemSprite();
    }
}

static void Task_TossHeldItem(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    if (
#if TESTING
        sSkipTossHeldItemVisualsForTest ||
#endif
        IsPartyMenuTextPrinterActive() != TRUE)
    {
        enum Item heldItem = GetMonData(mon, MON_DATA_HELD_ITEM);
        enum Item item = ITEM_NONE;

        if (!CanItemBeTossed(heldItem))
        {
#if TESTING
            if (sSkipTossHeldItemVisualsForTest)
                return;
#endif
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
            return;
        }

        SetMonData(mon, MON_DATA_HELD_ITEM, &item);
#if TESTING
        if (sSkipTossHeldItemVisualsForTest)
            return;
#endif
        UpdatePartyMonHeldItemSprite(mon, &sPartyMenuBoxes[gPartyMenu.slotId]);
        DisplayPartyPokemonDescriptionText(PARTYBOX_DESC_DONT_HAVE, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
}

#if TESTING
bool32 SwShPartyMenu_TestTossHeldItem(u8 partyId)
{
    s8 previousSlot = gPartyMenu.slotId;

    gPartyMenu.slotId = partyId;
    sSkipTossHeldItemVisualsForTest = TRUE;
    Task_TossHeldItem(0);
    sSkipTossHeldItemVisualsForTest = FALSE;
    gPartyMenu.slotId = previousSlot;

    return GetMonData(&gPlayerParty[partyId], MON_DATA_HELD_ITEM) == ITEM_NONE;
}
#endif

static void CursorCb_Mail(u8 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, ACTIONS_MAIL);
    DisplaySelectionWindow(SELECTWINDOW_MAIL);
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

static void CursorCb_Cancel2(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, GetPartyMenuActionsType(mon));

    // If canceling back to main action menu from Item mode, reset to generic held item icons
    if (sPartyMenuInternal->inItemMode)
    {
        u8 i;
        sPartyMenuInternal->inItemMode = FALSE;
        for (i = 0; i < PARTY_SIZE; i++)
            UpdatePartyMonHeldItemSprite(&gPlayerParty[i], &sPartyMenuBoxes[i]);
        UpdateSelectedMonItemSprite();
    }

    if (gPartyMenu.menuType != PARTY_MENU_TYPE_STORE_PYRAMID_HELD_ITEMS)
    {
        DisplaySelectionWindow(SELECTWINDOW_ACTIONS);
    }
    else
    {
        DisplaySelectionWindow(SELECTWINDOW_ITEM);
        CopyItemName(GetMonData(mon, MON_DATA_HELD_ITEM), gStringVar2);
    }
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

static void CursorCb_Enter(u8 taskId)
{
    u8 maxBattlers;
    u8 i;

    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    maxBattlers = GetMaxBattleEntries();
    for (i = 0; i < maxBattlers; i++)
    {
        if (gSelectedOrderFromParty[i] == 0)
        {
            PlaySE(SE_SELECT);
            gSelectedOrderFromParty[i] = gPartyMenu.slotId + 1;
            DisplayPartyPokemonDescriptionText(i + PARTYBOX_DESC_FIRST, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
            ShowSelectedMonInfo();
            if (i == maxBattlers - 1)
                gPartyMenu.task(taskId);
            else
                gTasks[taskId].func = Task_HandleChooseMonInput;
            return;
        }
    }
    ConvertIntToDecimalStringN(gStringVar1, maxBattlers, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringExpandPlaceholders(gStringVar4, gText_NoMoreThanVar1Pkmn);
    PlaySE(SE_FAILURE);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
}

static void CursorCb_NoEntry(u8 taskId)
{
    u8 maxBattlers;
    u8 i, j;

    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    maxBattlers = GetMaxBattleEntries();
    for (i = 0; i < maxBattlers; i++)
    {
        if (gSelectedOrderFromParty[i] == (gPartyMenu.slotId + 1))
        {
            for (j = i; j < (maxBattlers - 1); j++)
                gSelectedOrderFromParty[j] = gSelectedOrderFromParty[j + 1];
            gSelectedOrderFromParty[j] = 0;
            break;
        }
    }
    DisplayPartyPokemonDescriptionText(PARTYBOX_DESC_ABLE_3, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
    for (i = 0; i < (maxBattlers - 1); i++)
    {
        if (gSelectedOrderFromParty[i] != 0)
            DisplayPartyPokemonDescriptionText(i + PARTYBOX_DESC_FIRST, &sPartyMenuBoxes[gSelectedOrderFromParty[i] - 1], 1);
    }
    ShowSelectedMonInfo();
    gTasks[taskId].func = Task_HandleChooseMonInput;
}

static void CursorCb_FieldMove(u8 taskId)
{
    u8 fieldMove = sPartyMenuInternal->actions[sPartyMenuInternal->popup.cursor] - MENU_FIELD_MOVES;
    const struct MapHeader *mapHeader;

    PlaySE(SE_SELECT);
    if (gFieldMoveInfo[fieldMove].fieldMoveFunc == NULL)
        return;

    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    if (MenuHelpers_IsLinkActive() == TRUE || InUnionRoom() == TRUE)
    {
        if (fieldMove == FIELD_MOVE_MILK_DRINK || fieldMove == FIELD_MOVE_SOFT_BOILED)
            DisplayPartyMenuMessage(gText_CantUseHere, TRUE);
        else
        {
            StringExpandPlaceholders(gStringVar4, sActionStringTable[FieldMove_GetPartyMsgID(fieldMove)]);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
        }

        gTasks[taskId].func = Task_CancelAfterAorBPress;
    }
    else
    {
        // All field moves before WATERFALL are HMs.
        if (!IsFieldMoveUnlocked(fieldMove))
        {
            DisplayPartyMenuMessage(gText_CantUseUntilNewBadge, TRUE);
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        }
        else if (SetUpFieldMove(fieldMove) == TRUE)
        {
            switch (fieldMove)
            {
            case FIELD_MOVE_MILK_DRINK:
            case FIELD_MOVE_SOFT_BOILED:
                ChooseMonForSoftboiled(taskId);
                break;
            case FIELD_MOVE_TELEPORT:
                mapHeader = Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->lastHealLocation.mapGroup, gSaveBlock1Ptr->lastHealLocation.mapNum);
                GetMapNameGeneric(gStringVar1, mapHeader->regionMapSectionId);
                StringExpandPlaceholders(gStringVar4, gText_ReturnToHealingSpot);
                DisplayFieldMoveExitAreaMessage(taskId);
                sPartyMenuInternal->data[0] = fieldMove;
                break;
            case FIELD_MOVE_DIG:
                mapHeader = Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->escapeWarp.mapGroup, gSaveBlock1Ptr->escapeWarp.mapNum);
                GetMapNameGeneric(gStringVar1, mapHeader->regionMapSectionId);
                StringExpandPlaceholders(gStringVar4, gText_EscapeFromHere);
                DisplayFieldMoveExitAreaMessage(taskId);
                sPartyMenuInternal->data[0] = fieldMove;
                break;
            case FIELD_MOVE_FLY:
                gPartyMenu.exitCallback = CB2_OpenFlyMap;
                Task_ClosePartyMenu(taskId);
                break;
            default:
                gPartyMenu.exitCallback = CB2_ReturnToField;
                Task_ClosePartyMenu(taskId);
                break;
            }
        }
        // Cant use Field Move
        else
        {
            switch (fieldMove)
            {
            case FIELD_MOVE_SURF:
                DisplayCantUseSurfMessage();
                break;
            case FIELD_MOVE_FLASH:
                DisplayCantUseFlashMessage();
                break;
            default:
                StringExpandPlaceholders(gStringVar4, sActionStringTable[FieldMove_GetPartyMsgID(fieldMove)]);
                DisplayPartyMenuMessage(gStringVar4, TRUE);
                break;
            }
            gTasks[taskId].func = Task_CancelAfterAorBPress;
        }
    }
}

#define taskState       task->data[0]

enum
{
    FNPC_WALK_INTO_PLAYER,
    FNPC_WAIT_FOR_ANIM_FINISH
};

#undef taskState

static void Task_CancelAfterAorBPress(u8 taskId)
{
    if ((JOY_NEW(A_BUTTON)) || (JOY_NEW(B_BUTTON)))
    {
        PlaySE(SE_SELECT);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
}

static void DisplayCantUseFlashMessage(void)
{
    if (FlagGet(FLAG_SYS_USE_FLASH) == TRUE)
    {
        DisplayPartyMenuMessage(gText_InUseAlready_PM, TRUE);
    }
    else
    {
        DisplayPartyMenuMessage(gText_CantUseHere, TRUE);
    }
}

static void DisplayCantUseSurfMessage(void)
{
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
    {
        DisplayPartyMenuMessage(gText_AlreadySurfing, TRUE);
    }
    else
    {
        DisplayPartyMenuMessage(gText_CantSurfHere, TRUE);
    }
}

bool32 SetUpFieldMove_Whirlpool(void)
{
    return FALSE;
}

static void CreatePartyMonIconSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox, u32 slot)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    bool32 isEgg = GetMonData(mon, MON_DATA_IS_EGG);
    bool32 isShiny = GetMonData(mon, MON_DATA_IS_SHINY);
    CreatePartyMonIconSpriteParameterized(species, GetMonData(mon, MON_DATA_PERSONALITY), isShiny, isEgg, menuBox, 1);
    UpdatePartyMonHPBar(menuBox->monSpriteId, mon);
}

static void CreatePartyMonIconSpriteParameterized(u16 species, u32 pid, bool32 isShiny, bool32 isEgg, struct PartyMenuBox *menuBox, u8 priority)
{
    if (species != SPECIES_NONE)
    {
        //menuBox->monSpriteId = CreateMonIconIsEgg(species, SpriteCB_MonIcon, menuBox->spriteCoords[0], menuBox->spriteCoords[1], 4, pid, isEgg);
        menuBox->monSpriteId = CreateMonIconIsEgg(species, SpriteCB_MonIcon, menuBox->spriteCoords[0], menuBox->spriteCoords[1], 4, pid, isEgg);
        gSprites[menuBox->monSpriteId].oam.priority = priority;
        ApplyPartySlotOffsetToSprite(menuBox, menuBox->monSpriteId);
    }
}

static s16 GetPartyMenuHeldItemSpriteX(const struct PartyMenuBox *menuBox)
{
    return menuBox->spriteCoords[2] + SWSH_PARTY_HELD_ITEM_X_OFFSET;
}

static s16 GetPartyMenuHeldItemSpriteY(const struct PartyMenuBox *menuBox)
{
    return menuBox->spriteCoords[3] + SWSH_PARTY_HELD_ITEM_Y_OFFSET;
}

static void AnimateSelectedPartyIcon(u8 spriteId, u8 animNum)
{
    gSprites[spriteId].data[0] = 0;
    gSprites[spriteId].x2 = 0;
    gSprites[spriteId].y2 = 0;
    gSprites[spriteId].callback = animNum == 0 ? SpriteCB_UpdatePartyMonIcon : SpriteCB_BouncePartyMonIcon;
}

static const union AffineAnimCmd sAffineAnim_ItemIcon_Small[] =
{
    // scale to 75% of original item icon sprite
    AFFINEANIMCMD_FRAME(206, 206, 0, 0),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd *const sAffineAnims_ItemIcon[] =
{
    sAffineAnim_ItemIcon_Small,
};

static bool8 ShouldShowSelectedMonItemSprite(void)
{
    u32 slot = *GetCurrentPartySlotPtr(); // with Soft-Boiled the cursor is slotId2

    if (sMonSpriteId == MAX_SPRITES || sMonSpriteId == SPRITE_NONE)
        return FALSE;
    if (gPartyMenu.menuType == PARTY_MENU_TYPE_MULTI_SHOWCASE)
        return FALSE;
    if (gPartyMenu.slotId >= gPlayerPartyCount)
        return FALSE;
    if (GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES) == SPECIES_NONE)
        return FALSE;
    if (gPartyMenu.action == PARTY_ACTION_SWITCH
        || gPartyMenu.action == PARTY_ACTION_SWITCHING)
        return FALSE;

    // Hide the selected mon item icon while item actions are already consuming
    // extra sprite slots for cursor, slot icons, or swap animations.
    if (sPartyMenuInternal != NULL
        && (sPartyMenuInternal->inItemMode
            || gPartyMenu.action == PARTY_ACTION_MOVE_ITEM
            || gPartyMenu.action == PARTY_ACTION_GIVE_ITEM))
        return FALSE;

    return slot < PARTY_SIZE && GetMonData(&gPlayerParty[slot], MON_DATA_HELD_ITEM) != ITEM_NONE;
}

static void DestroySelectedMonItemSprite(void)
{
    if (sSelectedMonItemSpriteId != MAX_SPRITES && sSelectedMonItemSpriteId != SPRITE_NONE)
    {
        FreeSpriteTilesByTag(TAG_SELECTED_MON_ITEM_ICON);
        FreeSpritePaletteByTag(TAG_SELECTED_MON_ITEM_ICON);
        FreeSpriteOamMatrix(&gSprites[sSelectedMonItemSpriteId]);
        DestroySprite(&gSprites[sSelectedMonItemSpriteId]);
        sSelectedMonItemSpriteId = MAX_SPRITES;
    }
}

static void UpdateSelectedMonItemSprite(void)
{
    enum Item item;

    ShowSelectedMonInfo();

    if (!ShouldShowSelectedMonItemSprite())
    {
        DestroySelectedMonItemSprite();
        return;
    }

    item = GetMonData(&gPlayerParty[*GetCurrentPartySlotPtr()], MON_DATA_HELD_ITEM);

    DestroySelectedMonItemSprite();
    sSelectedMonItemSpriteId = AddItemIconSprite(TAG_SELECTED_MON_ITEM_ICON, TAG_SELECTED_MON_ITEM_ICON, item);
    if (sSelectedMonItemSpriteId != MAX_SPRITES)
    {
        struct Sprite *sprite = &gSprites[sSelectedMonItemSpriteId];
        struct Sprite *monSprite = &gSprites[sMonSpriteId];

        sprite->x = monSprite->x + SWSH_PARTY_SELECTED_ITEM_X_OFFSET;
        sprite->y = monSprite->y + SWSH_PARTY_SELECTED_ITEM_Y_OFFSET;
        sprite->oam.priority = 1;
        sprite->subpriority = 5;
        sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
        sprite->affineAnims = sAffineAnims_ItemIcon;
        InitSpriteAffineAnim(sprite);
        StartSpriteAffineAnim(sprite, 0);
    }
    UpdateSelectedMonInfoVisibility();
}

static void CreatePartyMonCustomItemIcon(struct PartyMenuBox *menuBox, enum Item item)
{
    u8 slot = menuBox - sPartyMenuBoxes;
    u16 tag = TAG_HELD_ITEM_ICON_BASE + slot;
    u8 spriteId = AddItemIconSprite(tag, tag, item);

    if (spriteId != MAX_SPRITES)
    {
        menuBox->itemSpriteId = spriteId;
        gSprites[spriteId].x = GetPartyMenuHeldItemSpriteX(menuBox);
        gSprites[spriteId].y = GetPartyMenuHeldItemSpriteY(menuBox);
        gSprites[spriteId].oam.priority = 1;
        gSprites[spriteId].subpriority = 2;

        gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;
        gSprites[spriteId].affineAnims = sAffineAnims_ItemIcon;
        InitSpriteAffineAnim(&gSprites[spriteId]);
        StartSpriteAffineAnim(&gSprites[spriteId], 0);
        ApplyPartySlotOffsetToSprite(menuBox, spriteId);
    }
}

static void CreatePartyMonHeldItemSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE)
    {
        if (gPartyMenu.action == PARTY_ACTION_GIVE_ITEM || gPartyMenu.action == PARTY_ACTION_MOVE_ITEM || sPartyMenuInternal->inItemMode)
        {
            menuBox->itemSpriteId = MAX_SPRITES;
            UpdatePartyMonHeldItemSprite(mon, menuBox);
        }
        else
        {
            menuBox->itemSpriteId = CreateSprite(&sSpriteTemplate_HeldItem, GetPartyMenuHeldItemSpriteX(menuBox), GetPartyMenuHeldItemSpriteY(menuBox), 1);
            if (menuBox->itemSpriteId != MAX_SPRITES)
            {
                gSprites[menuBox->itemSpriteId].subpriority = 2;
                ApplyPartySlotOffsetToSprite(menuBox, menuBox->itemSpriteId);
            }
            UpdatePartyMonHeldItemSprite(mon, menuBox);
        }
    }
}

static void CreatePartyMonHeldItemSpriteParameterized(u16 species, enum Item item, struct PartyMenuBox *menuBox)
{
    if (species != SPECIES_NONE)
    {
        if (gPartyMenu.action == PARTY_ACTION_GIVE_ITEM || gPartyMenu.action == PARTY_ACTION_MOVE_ITEM || sPartyMenuInternal->inItemMode)
        {
            menuBox->itemSpriteId = MAX_SPRITES;
            if (item != ITEM_NONE)
                 CreatePartyMonCustomItemIcon(menuBox, item);
        }
        else
        {
            menuBox->itemSpriteId = CreateSprite(&sSpriteTemplate_HeldItem, GetPartyMenuHeldItemSpriteX(menuBox), GetPartyMenuHeldItemSpriteY(menuBox), 1);
            gSprites[menuBox->itemSpriteId].oam.priority = 1;
            gSprites[menuBox->itemSpriteId].subpriority = 2;
            ApplyPartySlotOffsetToSprite(menuBox, menuBox->itemSpriteId);
            ShowOrHideHeldItemSprite(item, menuBox);
        }
    }
}

static void DestroyPartyMonHeldItemSprite(struct PartyMenuBox *menuBox, u16 tag)
{
    if (menuBox->itemSpriteId >= MAX_SPRITES)
    {
#if TESTING
        sInvalidHeldItemSpriteAccessForTest = TRUE;
#endif
        return;
    }

    FreeSpriteOamMatrix(&gSprites[menuBox->itemSpriteId]);
    DestroySprite(&gSprites[menuBox->itemSpriteId]);
    FreeSpriteTilesByTag(tag);
    FreeSpritePaletteByTag(tag);
}

static bool8 PartyMonHeldItemSpriteUsesGenericIcon(struct PartyMenuBox *menuBox)
{
    if (menuBox->itemSpriteId >= MAX_SPRITES)
    {
#if TESTING
        sInvalidHeldItemSpriteAccessForTest = TRUE;
#endif
        return FALSE;
    }

    return gSprites[menuBox->itemSpriteId].template->tileTag == TAG_HELD_ITEM;
}

static void UpdatePartyMonHeldItemSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    u8 slot = menuBox - sPartyMenuBoxes;
    u16 tag = TAG_HELD_ITEM_ICON_BASE + slot;

    if (menuBox->itemSpriteId >= MAX_SPRITES)
        menuBox->itemSpriteId = MAX_SPRITES;

    if (gPartyMenu.action == PARTY_ACTION_GIVE_ITEM || gPartyMenu.action == PARTY_ACTION_MOVE_ITEM || sPartyMenuInternal->inItemMode)
    {
        enum Item item = GetMonData(mon, MON_DATA_HELD_ITEM);

        if (menuBox->itemSpriteId < MAX_SPRITES)
            DestroyPartyMonHeldItemSprite(menuBox, tag);
        menuBox->itemSpriteId = MAX_SPRITES;

        if (item != ITEM_NONE)
        {
            CreatePartyMonCustomItemIcon(menuBox, item);
        }
    }
    else
    {
        if (menuBox->itemSpriteId < MAX_SPRITES)
        {
            if (!PartyMonHeldItemSpriteUsesGenericIcon(menuBox))
            {
                DestroyPartyMonHeldItemSprite(menuBox, tag);
                menuBox->itemSpriteId = MAX_SPRITES;
            }
        }

        if (menuBox->itemSpriteId == MAX_SPRITES && GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE)
        {
            menuBox->itemSpriteId = CreateSprite(&sSpriteTemplate_HeldItem, GetPartyMenuHeldItemSpriteX(menuBox), GetPartyMenuHeldItemSpriteY(menuBox), 1);
            if (menuBox->itemSpriteId < MAX_SPRITES)
            {
                gSprites[menuBox->itemSpriteId].subpriority = 2;
                ApplyPartySlotOffsetToSprite(menuBox, menuBox->itemSpriteId);
            }
        }

        if (menuBox->itemSpriteId < MAX_SPRITES)
            ShowOrHideHeldItemSprite(GetMonData(mon, MON_DATA_HELD_ITEM), menuBox);
    }
}

#if TESTING
bool32 SwShPartyMenu_TestEmptyHeldItemSlotIsIgnored(bool8 inItemMode)
{
    struct PartyMenuInternal *previousInternal = sPartyMenuInternal;
    struct PartyMenuBox *previousBoxes = sPartyMenuBoxes;
    struct PartyMenuInternal *internal = AllocZeroed(sizeof(*internal));
    struct PartyMenuBox menuBox = {.itemSpriteId = SPRITE_NONE};
    struct Pokemon mon = {0};
    u8 previousAction = gPartyMenu.action;
    bool8 previousInvalidAccess = sInvalidHeldItemSpriteAccessForTest;
    bool32 result;

    if (internal == NULL)
        return FALSE;

    internal->inItemMode = inItemMode;
    sPartyMenuInternal = internal;
    sPartyMenuBoxes = &menuBox;
    gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
    sInvalidHeldItemSpriteAccessForTest = FALSE;

    UpdatePartyMonHeldItemSprite(&mon, &menuBox);
    result = !sInvalidHeldItemSpriteAccessForTest
          && menuBox.itemSpriteId == MAX_SPRITES;

    sPartyMenuInternal = previousInternal;
    sPartyMenuBoxes = previousBoxes;
    gPartyMenu.action = previousAction;
    sInvalidHeldItemSpriteAccessForTest = previousInvalidAccess;
    Free(internal);
    return result;
}
#endif

static void InitPartyMenuCursorMove(u8 spriteId, s16 targetX, s16 targetY)
{
    struct ComfyAnimEasingConfig config;

    // Release old anims
    if (sPartyMenuInternal->comfyAnimX != INVALID_COMFY_ANIM)
        ReleaseComfyAnim(sPartyMenuInternal->comfyAnimX);
    if (sPartyMenuInternal->comfyAnimY != INVALID_COMFY_ANIM)
        ReleaseComfyAnim(sPartyMenuInternal->comfyAnimY);

    InitComfyAnimConfig_Easing(&config);
    config.durationFrames = 20;
    config.easingFunc = ComfyAnimEasing_EaseOutCubic;

    // X
    config.from = Q_24_8(gSprites[spriteId].x);
    config.to = Q_24_8(targetX);
    sPartyMenuInternal->comfyAnimX = CreateComfyAnim_Easing(&config);

    // Y
    config.from = Q_24_8(gSprites[spriteId].y);
    config.to = Q_24_8(targetY);
    sPartyMenuInternal->comfyAnimY = CreateComfyAnim_Easing(&config);
}

static void ReleaseCursorAnims(void)
{
    if (sPartyMenuInternal->comfyAnimX != INVALID_COMFY_ANIM)
    {
        ReleaseComfyAnim(sPartyMenuInternal->comfyAnimX);
        sPartyMenuInternal->comfyAnimX = INVALID_COMFY_ANIM;
    }
    if (sPartyMenuInternal->comfyAnimY != INVALID_COMFY_ANIM)
    {
        ReleaseComfyAnim(sPartyMenuInternal->comfyAnimY);
        sPartyMenuInternal->comfyAnimY = INVALID_COMFY_ANIM;
    }
}

// The item being used, given or moved, at the right end of the slot.
static void CreateItemIconSprite(struct PartyMenuBox *menuBox, u8 slot, enum Item item)
{
    u8 x = menuBox->spriteCoords[0] + SWSH_PARTY_CURSOR_ITEM_X_OFFSET;
    u8 y = menuBox->spriteCoords[1];

    if (sItemIconSpriteId != MAX_SPRITES && gSprites[sItemIconSpriteId].inUse)
    {
        InitPartyMenuCursorMove(sItemIconSpriteId, x, y);
    }
    else
    {
        DestroyItemIconSprite();

        sItemIconSpriteId = AddItemIconSprite(TAG_HOVER_ITEM, TAG_HOVER_ITEM, item);

        if (sItemIconSpriteId != MAX_SPRITES)
        {
            gSprites[sItemIconSpriteId].x = x;
            gSprites[sItemIconSpriteId].y = y;
            gSprites[sItemIconSpriteId].oam.priority = 1;
            gSprites[sItemIconSpriteId].subpriority = 2;
            ReleaseCursorAnims();
        }
    }
}

static void DestroyItemIconSprite(void)
{
    if (sItemIconSpriteId != MAX_SPRITES && sItemIconSpriteId != 0)
    {
        FreeSpriteTilesByTag(TAG_HOVER_ITEM);
        FreeSpritePaletteByTag(TAG_HOVER_ITEM);
        FreeSpriteOamMatrix(&gSprites[sItemIconSpriteId]);
        DestroySprite(&gSprites[sItemIconSpriteId]);
        sItemIconSpriteId = MAX_SPRITES;
        if (sPartyMenuInternal != NULL)
        {
            sPartyMenuInternal->offsetCursorSpriteId = MAX_SPRITES;
            sPartyMenuInternal->cursorSpriteOffset = 0;
        }
    }
}

// The selected slot shows itself; only an item goes with the cursor.
static void CreateCursorItemSprite(u8 slot)
{
    if (gPartyMenu.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE
        && gSpecialVar_ItemId != ITEM_NONE
        && (gPartyMenu.action == PARTY_ACTION_USE_ITEM
            || gPartyMenu.action == PARTY_ACTION_GIVE_ITEM
            || gPartyMenu.action == PARTY_ACTION_MOVE_ITEM
            || gPartyMenu.action == PARTY_ACTION_FUSION))
        CreateItemIconSprite(&sPartyMenuBoxes[slot], slot, gSpecialVar_ItemId);
    else
        DestroyItemIconSprite();
}

// Temp item sprite traveling from mon1 held-item position (fromSlot) to the mon2 (destSlot)
// mon2 held item sprite is updated when the moving sprite finishes animation
static void SpriteCB_ItemSwap(struct Sprite *sprite)
{
    if (++sprite->data[4] > sprite->data[5])
    {
        // Animation done
        u8 destSlot = sprite->data[0];

        FreeSpriteTilesByTag(sprite->data[6]);
        FreeSpritePaletteByTag(sprite->data[6]);
        DestroySprite(sprite);

        // Recreate the item icon at the destination.
        UpdatePartyMonHeldItemSprite(&gPlayerParty[destSlot], &sPartyMenuBoxes[destSlot]);
    }
    else
    {
        s32 currentFrame = sprite->data[4];
        s32 totalFrames = sprite->data[5];
        s32 startX = sprite->data[2];
        s32 startY = sprite->data[3];
        s32 endX = GetPartyMenuHeldItemSpriteX(&sPartyMenuBoxes[sprite->data[0]]);
        s32 endY = GetPartyMenuHeldItemSpriteY(&sPartyMenuBoxes[sprite->data[0]]);

        // Linear interpolation
        sprite->x = startX + (endX - startX) * currentFrame / totalFrames;
        sprite->y = startY + (endY - startY) * currentFrame / totalFrames;

        // Clockwise parabolic curve
        // Vector (dx, dy) = End - Start
        // Clockwise Perpendicular: (dy, -dx)
        {
            s32 dx = endX - startX;
            s32 dy = endY - startY;
            s32 perpX = dy;
            s32 perpY = -dx;

            // Factor t * (1-t) where t = current/total
            s32 term = currentFrame * (totalFrames - currentFrame);
            s32 denom = totalFrames * totalFrames;

            sprite->x += (perpX * term) / denom;
            sprite->y += (perpY * term) / denom;
        }
    }
}

static void InitItemSwapMotion(struct Sprite *sprite, u8 destSlot, u16 tag)
{
    int dx, dy;

    sprite->data[0] = destSlot;
    // data[1] unused
    sprite->data[2] = sprite->x;    // Start X
    sprite->data[3] = sprite->y;    // Start Y
    sprite->data[4] = 0;            // Current Frame
    sprite->data[6] = tag;          // Store tag for cleanup

    // Calc duration based on distance
    dx = GetPartyMenuHeldItemSpriteX(&sPartyMenuBoxes[destSlot]) - sprite->x;
    dy = GetPartyMenuHeldItemSpriteY(&sPartyMenuBoxes[destSlot]) - sprite->y;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;

    // Duration: 12 to 30 frames
    sprite->data[5] = (dx + dy) / 8 + 12;
    if (sprite->data[5] > 30) sprite->data[5] = 30;

    sprite->callback = SpriteCB_ItemSwap;
}

static void CreateItemMoveSprite(u8 fromSlot, u8 toSlot, enum Item item)
{
    // Animate tasks
    // item1: mon1 (fromSlot) -> mon2 (toSlot)
    // item2: mon2 (toSlot)   -> mon1 (fromSlot)

    // item2 is currently held by fromSlot (mon1) due to the previous data swap
    enum Item item2 = GetMonData(&gPlayerParty[fromSlot], MON_DATA_HELD_ITEM);
    enum Item item1 = item;

    // 1. The item leaves the cursor
    DestroyItemIconSprite();
    sItemIconSpriteId = MAX_SPRITES;
    ReleaseCursorAnims();
    DestroySelectedMonItemSprite();

    // 2. Prep sprites
    // clear existing specific icons before creating animation sprites to make sure
    // UpdatePartyMonHeldItemSprite correctly loads NEW item graphics at anim end
    if (sPartyMenuBoxes[fromSlot].itemSpriteId != MAX_SPRITES)
    {
        u16 tag = TAG_HELD_ITEM_ICON_BASE + fromSlot;
        DestroySprite(&gSprites[sPartyMenuBoxes[fromSlot].itemSpriteId]);
        FreeSpriteTilesByTag(tag);
        FreeSpritePaletteByTag(tag);
        sPartyMenuBoxes[fromSlot].itemSpriteId = MAX_SPRITES;
    }
    if (sPartyMenuBoxes[toSlot].itemSpriteId != MAX_SPRITES)
    {
        u16 tag = TAG_HELD_ITEM_ICON_BASE + toSlot;
        DestroySprite(&gSprites[sPartyMenuBoxes[toSlot].itemSpriteId]);
        FreeSpriteTilesByTag(tag);
        FreeSpritePaletteByTag(tag);
        sPartyMenuBoxes[toSlot].itemSpriteId = MAX_SPRITES;
    }

    // 3. Create anim sprites
    // Sprite 1: item1 (mon1 -> mon2)
    if (item1 != ITEM_NONE)
    {
        u8 spriteId = AddItemIconSprite(TAG_SWITCH_ITEM_1, TAG_SWITCH_ITEM_1, item1);
        if (spriteId != MAX_SPRITES)
        {
            struct Sprite *sprite = &gSprites[spriteId];
            sprite->x = GetPartyMenuHeldItemSpriteX(&sPartyMenuBoxes[fromSlot]);
            sprite->y = GetPartyMenuHeldItemSpriteY(&sPartyMenuBoxes[fromSlot]);
            sprite->oam.priority = 1;
            sprite->subpriority = 1;
            InitItemSwapMotion(sprite, toSlot, TAG_SWITCH_ITEM_1);
        }
    }

    // Sprite 2: item2 (mon2 -> mon1)
    if (item2 != ITEM_NONE)
    {
        u8 spriteId = AddItemIconSprite(TAG_SWITCH_ITEM_2, TAG_SWITCH_ITEM_2, item2);
        if (spriteId != MAX_SPRITES)
        {
            struct Sprite *sprite = &gSprites[spriteId];
            sprite->x = GetPartyMenuHeldItemSpriteX(&sPartyMenuBoxes[toSlot]);
            sprite->y = GetPartyMenuHeldItemSpriteY(&sPartyMenuBoxes[toSlot]);
            sprite->oam.priority = 1;
            sprite->subpriority = 1;
            InitItemSwapMotion(sprite, fromSlot, TAG_SWITCH_ITEM_2);
        }
    }
}

static void CreateHeldItemSpriteForTrade(u8 spriteId, bool8 isMail)
{
    u8 newSpriteId = CreateSprite(&sSpriteTemplate_HeldItem, 250, 170, 4);

    gSprites[newSpriteId].x2 = 4;
    gSprites[newSpriteId].y2 = 10;
    gSprites[newSpriteId].callback = SpriteCB_HeldItem;
    gSprites[newSpriteId].data[7] = spriteId;
    StartSpriteAnim(&gSprites[newSpriteId], isMail);
    gSprites[newSpriteId].callback(&gSprites[newSpriteId]);
}

static void PartyMenuStartSpriteAnim(u8 spriteId, u8 animNum)
{
    if (spriteId < MAX_SPRITES && gSprites[spriteId].inUse)
        StartSpriteAnim(&gSprites[spriteId], animNum);
}

#if TESTING
bool32 SwShPartyMenu_TestMissingSlotSpritesAreIgnored(void)
{
    struct Sprite dummySprite = gSprites[MAX_SPRITES];
    struct PartyMenuBox menuBox =
    {
        .monSpriteId = MAX_SPRITES,
        .itemSpriteId = MAX_SPRITES,
        .pokeballSpriteId = SPRITE_NONE,
        .statusSpriteId = MAX_SPRITES,
    };
    u8 spriteId1 = SPRITE_NONE;
    u8 spriteId2 = MAX_SPRITES;
    bool32 result;

    gSprites[MAX_SPRITES].x = 1234;
    gSprites[MAX_SPRITES].y = -1234;
    gSprites[MAX_SPRITES].x2 = 2345;
    gSprites[MAX_SPRITES].y2 = -2345;
    gSprites[MAX_SPRITES].animNum = 3;
    gSprites[MAX_SPRITES].inUse = FALSE;

    MovePartyMenuBoxSprites(&menuBox, 1);
    SwitchMenuBoxSprites(&spriteId1, &spriteId2);
    PartyMenuStartSpriteAnim(MAX_SPRITES, 1);
    PartyMenuStartSpriteAnim(SPRITE_NONE, 1);

    result = spriteId1 == MAX_SPRITES
        && spriteId2 == SPRITE_NONE
        && gSprites[MAX_SPRITES].x == 1234
        && gSprites[MAX_SPRITES].y == -1234
        && gSprites[MAX_SPRITES].x2 == 2345
        && gSprites[MAX_SPRITES].y2 == -2345
        && gSprites[MAX_SPRITES].animNum == 3;
    gSprites[MAX_SPRITES] = dummySprite;
    return result;
}
#endif

static void CreatePartyMonStatusSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE)
    {
        menuBox->statusSpriteId = CreateSprite(&gSpriteTemplate_StatusIcons, menuBox->spriteCoords[4], menuBox->spriteCoords[5], 1);
        if (menuBox->statusSpriteId != MAX_SPRITES)
        {
            gSprites[menuBox->statusSpriteId].oam.priority = 1;
            gSprites[menuBox->statusSpriteId].subpriority = 2;
            ApplyPartySlotOffsetToSprite(menuBox, menuBox->statusSpriteId);
        }
        SetPartyMonAilmentGfx(mon, menuBox);
    }
}

static void CreatePartyMonStatusSpriteParameterized(u16 species, u8 status, struct PartyMenuBox *menuBox)
{
    if (species != SPECIES_NONE)
    {
        menuBox->statusSpriteId = CreateSprite(&gSpriteTemplate_StatusIcons, menuBox->spriteCoords[4], menuBox->spriteCoords[5], 1);
        UpdatePartyMonAilmentGfx(status, menuBox);
        gSprites[menuBox->statusSpriteId].oam.priority = 1;
        gSprites[menuBox->statusSpriteId].subpriority = 3;
        ApplyPartySlotOffsetToSprite(menuBox, menuBox->statusSpriteId);
    }
}

static u8 LoadMonGfxAndSprite(struct Pokemon *mon, s16 *state, bool32 isShadow)
{
    u16 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
    u32 pid = GetMonData(mon, MON_DATA_PERSONALITY);
    bool8 isShiny = GetMonData(mon, MON_DATA_IS_SHINY);

    switch (*state)
    {
    default:
        return CreateMonSprite(mon, isShadow);
    case 0:
        if (gMonSpritesGfxPtr != NULL)
        {
            HandleLoadSpecialPokePic(TRUE,
                                     gMonSpritesGfxPtr->spritesGfx[B_POSITION_OPPONENT_LEFT],
                                     species,
                                     pid);
        }
        else
        {
            HandleLoadSpecialPokePic(TRUE,
                                     MonSpritesGfxManager_GetSpritePtr(MON_SPR_GFX_MANAGER_A, B_POSITION_OPPONENT_LEFT),
                                     species,
                                     pid);
        }
        (*state)++;
        return 0xFF;
    case 1:
        LoadSpritePaletteWithTag(GetMonSpritePalFromSpeciesAndPersonality(species, isShiny, pid), species);
        SetMultiuseSpriteTemplateToPokemon(species, B_POSITION_OPPONENT_LEFT);
        (*state)++;
        return 0xFF;
    }
}

// Mon sprite data fields
#define sSpecies data[0]
#define sDontFlip data[1]
#define sDelayAnim data[2]
#define sIsShadow data[3]
#define sIsEgg data[4]      // for passing into onFrame in PokemonSummaryDoMonAnimation

static u8 CreateMonSprite(struct Pokemon *mon, bool32 isShadow)
{
    u16 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
    u8 shadowPalette = 0;
    u8 spriteId = CreateSprite(&gMultiuseSpriteTemplate, SWSH_PARTY_FRONT_SPRITE_X, SWSH_PARTY_FRONT_SPRITE_Y, 5);

    if (spriteId != MAX_SPRITES)
    {
        FreeSpriteOamMatrix(&gSprites[spriteId]);
        gSprites[spriteId].sSpecies = species;
        gSprites[spriteId].sDelayAnim = 0;
        gSprites[spriteId].sIsShadow = isShadow;
        gSprites[spriteId].sIsEgg = GetMonData(mon, MON_DATA_IS_EGG);
        gSprites[spriteId].oam.priority = 1;
        if (isShadow)
        {
            gSprites[spriteId].subpriority = 7;
        }
        else
        {
            gSprites[spriteId].subpriority = 6;
        }
        gSprites[spriteId].callback = SpriteCB_PartyMonPokemon;
        if (isShadow)
        {
            FreeSpritePaletteByTag(TAG_MON_SHADOW);
            shadowPalette = LoadSpritePalette(&sSpritePal_PartyMonShadow);
            gSprites[spriteId].oam.paletteNum = shadowPalette;
            gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
            gSprites[spriteId].x += 5;
            gSprites[spriteId].y += 2;
        }
    }

    return spriteId;
}

#if TESTING
// The Pokémon in the portrait of the open menu, from the tag of its palette:
// the animation of the sprite clears sSpecies.
u32 SwShPartyMenu_TestGetPortraitSpecies(void)
{
    return sMonSpriteId < MAX_SPRITES ? GetSpritePaletteTagByPaletteNum(gSprites[sMonSpriteId].oam.paletteNum) : SPECIES_NONE;
}
#endif

static void DestroyMonSprite(void)
{
    DestroySelectedMonItemSprite();

    if (sMonSpriteId != 0 && sMonSpriteId != MAX_SPRITES)
    {
        StopPokemonAnimationDelayTask();
        DestroySpriteAndFreeResources(&gSprites[sMonSpriteId]);
        sMonSpriteId = MAX_SPRITES;
    }
    if (sMonShadowSpriteId != 0 && sMonShadowSpriteId != MAX_SPRITES)
    {
        StopPokemonAnimationDelayTask();
        DestroySpriteAndFreeResources(&gSprites[sMonShadowSpriteId]);
        sMonShadowSpriteId = MAX_SPRITES;
    }
}

static void SpriteCB_PartyMonPokemon(struct Sprite *sprite)
{
    if (!gPaletteFade.active && sprite->sDelayAnim != 1)
    {
        sprite->sDontFlip = TRUE;
        PokemonSummaryDoMonAnimation(sprite, sprite->sSpecies, sprite->sIsEgg);
        // PokemonSummaryDoMonAnimation(sprite, sprite->sSpecies, sprite->sIsEgg, sprite->sIsShadow); // use this if already using swsh_summary_screen branch
    }
}

static void RunMonAnimTimer(void)
{
    u32 i;

    if (sMonSpriteId != SPRITE_NONE && gSprites[sMonSpriteId].callback == SpriteCallbackDummy) // mon anim is finished
    {
        // Sanitize OAM bits to prevent the shared animation engine's flipping bug
        gSprites[sMonSpriteId].oam.matrixNum = (gSprites[sMonSpriteId].hFlip << 3) | (gSprites[sMonSpriteId].vFlip << 4);
        if (sMonShadowSpriteId != SPRITE_NONE)
            gSprites[sMonShadowSpriteId].oam.matrixNum = (gSprites[sMonShadowSpriteId].hFlip << 3) | (gSprites[sMonShadowSpriteId].vFlip << 4);

        sMonAnimTimer++;
    }

    if (sMonAnimTimer > SWSH_PARTY_MON_IDLE_ANIMS_FRAMES && sMonSpriteId != SPRITE_NONE) // time to re-run the anim
    {
        // Clear animation data for both sprites
        for (i = 1; i < 8; i++)
        {
            gSprites[sMonSpriteId].data[i] = 0;
            if (sMonShadowSpriteId != SPRITE_NONE)
                gSprites[sMonShadowSpriteId].data[i] = 0;
        }

        // Restore species and shadow flags for both sprites
        gSprites[sMonSpriteId].sSpecies = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES_OR_EGG);
        gSprites[sMonSpriteId].sIsShadow = FALSE;
        gSprites[sMonSpriteId].sIsEgg = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_IS_EGG);

        if (sMonShadowSpriteId != SPRITE_NONE)
        {
            gSprites[sMonShadowSpriteId].sSpecies = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES_OR_EGG);
            gSprites[sMonShadowSpriteId].sIsShadow = TRUE;
            gSprites[sMonShadowSpriteId].sIsEgg = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_IS_EGG);
        }

        // Restart animation for both sprites
        gSprites[sMonSpriteId].callback = SpriteCB_PartyMonPokemon;
        if (sMonShadowSpriteId != SPRITE_NONE)
            gSprites[sMonShadowSpriteId].callback = SpriteCB_PartyMonPokemon;

        sMonAnimTimer = 0;
    }
}

#undef sSpecies
#undef sDontFlip
#undef sDelayAnim
#undef sIsShadow
#undef sIsEgg

void ItemUseCB_BattleChooseMove(u8 taskId, TaskFunc task)
{
    PlaySE(SE_SELECT);
    ShowMoveSelectWindow(gPartyMenu.slotId);
    gTasks[taskId].func = Task_HandleWhichMoveInput;
}

void ItemUseCB_Medicine(u8 taskId, TaskFunc task)
{
    s16 *data = gTasks[taskId].data;

    u16 hp = 0;
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    enum Item item = gSpecialVar_ItemId;
    bool8 canHeal = FALSE;
    bool8 cannotUse;
    u32 oldStatus = GetMonData(mon, MON_DATA_STATUS);
    tItemEffect = GetItemEffectType(item);
    u16 ev = ItemEffectToMonEv(mon, tItemEffect);
    tQuantityInBag = CountTotalItemQuantityInBag(gSpecialVar_ItemId);
    tItemCount = 1;

    if (NotUsingHPEVItemOnShedinja(mon, item) == FALSE)
    {
        cannotUse = TRUE;
    }
    else if (IsEVItemBlockedByChallenge(item))
    {
        cannotUse = TRUE;
    }
    else
    {
        canHeal = IsHPRecoveryItem(item);
        if (canHeal == TRUE)
        {
            hp = GetMonData(mon, MON_DATA_HP);
            if (hp == GetMonData(mon, MON_DATA_MAX_HP))
                canHeal = FALSE;
        }
        cannotUse = ExecuteTableBasedItemEffect(mon, item, gPartyMenu.slotId, 0, FALSE, 1);
    }

    if (cannotUse != FALSE)
    {
        gPartyMenuUseExitCallback = FALSE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        if (gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD)
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        else
            gTasks[taskId].func = task;
        return;
    }
    else
    {
        if (DoesItemIncreaseEV(tItemEffect) && tQuantityInBag > 1)
        {
            PlaySE(SE_SELECT);
            DisplayGiveHowManyMessage();

            u32 evIncrease = GetItemEffect(item)[6];
            u32 evCount = GetMonEVCount(mon);
            u32 maxAllowedEVs = B_EV_ITEMS_CAP ? GetCurrentEVCap() : MAX_TOTAL_EVS;

            u32 remainingStatEVs  = MAX_PER_STAT_EVS - ev;
            u32 remainingTotalEVs = maxAllowedEVs - evCount;

            u32 maxQuantityByStat  = (remainingStatEVs  + evIncrease - 1) / evIncrease;
            u32 maxQuantityByTotal = (remainingTotalEVs + evIncrease - 1) / evIncrease;

            tMaxItemQuantity = min(maxQuantityByStat, min(maxQuantityByTotal, tQuantityInBag));

            gTasks[taskId].func = Task_GiveHowManyItems;
        }
        else
        {
            switch (tItemEffect)
            {
            case ITEM_EFFECT_HP_EV:
            case ITEM_EFFECT_ATK_EV:
            case ITEM_EFFECT_DEF_EV:
            case ITEM_EFFECT_SPEED_EV:
            case ITEM_EFFECT_SPATK_EV:
            case ITEM_EFFECT_SPDEF_EV:
                ExecuteTableBasedItemEffect(mon, item, gPartyMenu.slotId, 0, TRUE, 1);
                break;
            default:
                break;
            }
            gPartyMenuUseExitCallback = TRUE;
            if (!IsItemFlute(item))
            {
                PlaySE(SE_USE_ITEM);
                RemoveBagItem(item, 1);
            }
            else
            {
                PlaySE(SE_GLASS_FLUTE);
            }
            switch (tItemEffect)
            {
            case ITEM_EFFECT_HP_EV:
                UpdateMonDisplayInfoAfterRareCandy(gPartyMenu.slotId, mon);
                break;
            case ITEM_EFFECT_ATK_EV:
            case ITEM_EFFECT_DEF_EV:
            case ITEM_EFFECT_SPEED_EV:
            case ITEM_EFFECT_SPATK_EV:
            case ITEM_EFFECT_SPDEF_EV:
                break;
            default:
                SetPartyMonAilmentGfx(mon, &sPartyMenuBoxes[gPartyMenu.slotId]);
                if (gSprites[sPartyMenuBoxes[gPartyMenu.slotId].statusSpriteId].invisible)
                    DisplayPartyPokemonLevelCheck(mon, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
                break;
            }
            if (canHeal == TRUE)
            {
                if (hp == 0)
                    AnimatePartySlot(gPartyMenu.slotId, 1);
                PartyMenuModifyHP(taskId, gPartyMenu.slotId, 1, GetMonData(mon, MON_DATA_HP) - hp, Task_DisplayHPRestoredMessage);
                ResetHPTaskData(taskId, 0, hp);
                return;
            }
            else
            {
                GetMonNickname(mon, gStringVar1);
                GetMedicineItemEffectMessage(item, oldStatus);
                DisplayPartyMenuMessage(gStringVar4, TRUE);
                ScheduleBgCopyTilemapToVram(2);
                if (gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD && CheckBagHasItem(item, 1))
                    gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
                else
                    gTasks[taskId].func = task;
            }
        }
    }
}

#define tState      data[0]
#define tMonId      data[1]
#define tNextFunc   2





#undef tState
#undef tMonId
#undef tNextFunc

#define tState      data[0]
#define tSpecies    data[1]
#define tAbilityNum data[2]
#define tMonId      data[3]
#define tOldFunc    4

void Task_AbilityCapsule(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (tState)
    {
    case 0:
        // Can't use.
        if (GetSpeciesAbility(tSpecies, 0) == GetSpeciesAbility(tSpecies, 1)
            || GetSpeciesAbility(tSpecies, 1) == 0
            || tAbilityNum > 1
            || !tSpecies)
        {
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            DisplayPartyMenuMessage(gText_WontHaveEffect, 1);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
            return;
        }
        gPartyMenuUseExitCallback = TRUE;
        GetMonNickname(&gPlayerParty[tMonId], gStringVar1);
        StringCopy(gStringVar2, gAbilitiesInfo[GetAbilityBySpecies(tSpecies, tAbilityNum)].name);
        StringExpandPlaceholders(gStringVar4, sText_askText);
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gStringVar4, 1);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 1:
        if (!IsPartyMenuTextPrinterActive())
        {
            PartyMenuDisplayYesNoMenu();
            tState++;
        }
        break;
    case 2:
        switch (Popup_ProcessYesNoInput())
        {
        case 0:
            tState++;
            break;
        case 1:
        case MENU_B_PRESSED:
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            ScheduleBgCopyTilemapToVram(2);
            // Don't exit party selections screen, return to choosing a mon.
            CloseMessage();
            gTasks[taskId].func = (void *)GetWordTaskArg(taskId, tOldFunc);
            return;
        }
        break;
    case 3:
        PlaySE(SE_USE_ITEM);
        StringExpandPlaceholders(gStringVar4, sText_doneText);
        DisplayPartyMenuMessage(gStringVar4, 1);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 4:
        if (!IsPartyMenuTextPrinterActive())
            tState++;
        break;
    case 5:
        SetMonData(&gPlayerParty[tMonId], MON_DATA_ABILITY_NUM, &tAbilityNum);
        RemoveBagItem(gSpecialVar_ItemId, 1);
        gTasks[taskId].func = Task_ClosePartyMenu;
        break;
    }
}

void Task_AbilityPatch(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (tState)
    {
    case 0:
        // Can't use.
        if (GetSpeciesAbility(tSpecies, tAbilityNum) == 0
            || !tSpecies
            )
        {
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            DisplayPartyMenuMessage(gText_WontHaveEffect, 1);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
            return;
        }
        gPartyMenuUseExitCallback = TRUE;
        GetMonNickname(&gPlayerParty[tMonId], gStringVar1);
        StringCopy(gStringVar2, gAbilitiesInfo[GetAbilityBySpecies(tSpecies, tAbilityNum)].name);
        StringExpandPlaceholders(gStringVar4, sText_askText);
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gStringVar4, 1);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 1:
        if (!IsPartyMenuTextPrinterActive())
        {
            PartyMenuDisplayYesNoMenu();
            tState++;
        }
        break;
    case 2:
        switch (Popup_ProcessYesNoInput())
        {
        case 0:
            tState++;
            break;
        case 1:
        case MENU_B_PRESSED:
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            ScheduleBgCopyTilemapToVram(2);
            // Don't exit party selections screen, return to choosing a mon.
            CloseMessage();
            gTasks[taskId].func = (void *)GetWordTaskArg(taskId, tOldFunc);
            return;
        }
        break;
    case 3:
        PlaySE(SE_USE_ITEM);
        StringExpandPlaceholders(gStringVar4, sText_doneText);
        DisplayPartyMenuMessage(gStringVar4, 1);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 4:
        if (!IsPartyMenuTextPrinterActive())
            tState++;
        break;
    case 5:
        SetMonData(&gPlayerParty[tMonId], MON_DATA_ABILITY_NUM, &tAbilityNum);
        RemoveBagItem(gSpecialVar_ItemId, 1);
        gTasks[taskId].func = Task_ClosePartyMenu;
        break;
    }
}

#undef tState
#undef tSpecies
#undef tAbilityNum
#undef tMonId
#undef tOldFunc

#define tState        data[0]
#define tSpecies      data[1]
#define tMonId        data[2]
#define tMonShininess data[3]
#define tOldFunc      4

void Task_ShinGenome(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    bool8 makeShiny = TRUE;

    switch (tState)
    {
    case 0:
        if (GetMonData(&gPlayerParty[tMonId], MON_DATA_IS_SHINY) == TRUE)
        {
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
            return;
        }
        gPartyMenuUseExitCallback = TRUE;
        GetMonNickname(&gPlayerParty[tMonId], gStringVar1);
        StringExpandPlaceholders(gStringVar4, sText_askShinyText);
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 1:
        if (!IsPartyMenuTextPrinterActive())
        {
            PartyMenuDisplayYesNoMenu();
            tState++;
        }
        break;
    case 2:
        switch (Popup_ProcessYesNoInput())
        {
        case 0:
            tState++;
            break;
        case 1:
        case MENU_B_PRESSED:
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            ScheduleBgCopyTilemapToVram(2);
            CloseMessage();
            gTasks[taskId].func = (void *)GetWordTaskArg(taskId, tOldFunc);
            return;
        }
        break;
    case 3:
        PlaySE(SE_USE_ITEM);
        StringExpandPlaceholders(gStringVar4, sText_doneShinyText);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 4:
        if (!IsPartyMenuTextPrinterActive())
            tState++;
        break;
    case 5:
        SetMonData(&gPlayerParty[tMonId], MON_DATA_IS_SHINY, &makeShiny);
        RemoveBagItem(gSpecialVar_ItemId, 1);
        gTasks[taskId].func = Task_ClosePartyMenu;
        break;
    }
}

void ItemUseCB_ShinGenome(u8 taskId, TaskFunc task)
{
    s16 *data = gTasks[taskId].data;

    tState = 0;
    tMonId = gPartyMenu.slotId;
    tMonShininess = GetMonData(&gPlayerParty[tMonId], MON_DATA_IS_SHINY);
    tSpecies = GetMonData(&gPlayerParty[tMonId], MON_DATA_SPECIES);
    SetWordTaskArg(taskId, tOldFunc, (uintptr_t)(gTasks[taskId].func));
    gTasks[taskId].func = Task_ShinGenome;
}

#undef tState
#undef tSpecies
#undef tMonId
#undef tMonShininess
#undef tOldFunc

#define tState      data[0]
#define tMonId      data[1]
#define tOldNature  data[2]
#define tNewNature  data[3]
#define tOldFunc    4

void Task_Mint(u8 taskId)
{
    static const u8 sText_askText[] = _("It might affect {STR_VAR_1}'s stats.\nAre you sure you want to use it?");
    static const u8 sText_doneText[] = _("{STR_VAR_1}'s stats may have changed due\nto the effects of the {STR_VAR_2}!{PAUSE_UNTIL_PRESS}");
    s16 *data = gTasks[taskId].data;

    switch (tState)
    {
    case 0:
        // Can't use.
        if (tOldNature == tNewNature)
        {
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            DisplayPartyMenuMessage(gText_WontHaveEffect, 1);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
            return;
        }
        gPartyMenuUseExitCallback = TRUE;
        GetMonNickname(&gPlayerParty[tMonId], gStringVar1);
        CopyItemName(gSpecialVar_ItemId, gStringVar2);
        StringExpandPlaceholders(gStringVar4, sText_askText);
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gStringVar4, 1);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 1:
        if (!IsPartyMenuTextPrinterActive())
        {
            PartyMenuDisplayYesNoMenu();
            tState++;
        }
        break;
    case 2:
        switch (Popup_ProcessYesNoInput())
        {
        case 0:
            tState++;
            break;
        case 1:
        case MENU_B_PRESSED:
            gPartyMenuUseExitCallback = FALSE;
            PlaySE(SE_SELECT);
            ScheduleBgCopyTilemapToVram(2);
            // Don't exit party selections screen, return to choosing a mon.
            CloseMessage();
            gTasks[taskId].func = (void *)GetWordTaskArg(taskId, tOldFunc);
            return;
        }
        break;
    case 3:
        PlaySE(SE_USE_ITEM);
        StringExpandPlaceholders(gStringVar4, sText_doneText);
        DisplayPartyMenuMessage(gStringVar4, 1);
        ScheduleBgCopyTilemapToVram(2);
        tState++;
        break;
    case 4:
        if (!IsPartyMenuTextPrinterActive())
            tState++;
        break;
    case 5:
        SetMonData(&gPlayerParty[tMonId], MON_DATA_HIDDEN_NATURE, &tNewNature);
        CalculateMonStats(&gPlayerParty[tMonId]);
        RemoveBagItem(gSpecialVar_ItemId, 1);
        gTasks[taskId].func = Task_ClosePartyMenu;
        break;
    }
}

#undef tState
#undef tMonId
#undef tOldNature
#undef tNewNature
#undef tOldFunc

void ItemUseCB_ReduceEV(u8 taskId, TaskFunc task)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    s16 *data = gTasks[taskId].data;
    u16 friendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
    tItemEffect = GetItemEffectType(gSpecialVar_ItemId);
    u16 ev = ItemEffectToMonEv(mon, tItemEffect);
    tQuantityInBag = CountTotalItemQuantityInBag(gSpecialVar_ItemId);
    tItemCount = 1;

    if (friendship == MAX_FRIENDSHIP && ev == 0)
    {
        gPartyMenuUseExitCallback = FALSE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = task;
    }
    else
    {
        if (tQuantityInBag > 1 && ev > 10)
        {
            PlaySE(SE_SELECT);
            DisplayGiveHowManyMessage();

            tMaxItemQuantity = (I_BERRY_EV_JUMP == GEN_4 && ev > 100) ? 11 : (ev + 9) / 10; // Currently hardcoded to assume that EV-reducing items always reduce EV by 10
            tMaxItemQuantity = min(tQuantityInBag, tMaxItemQuantity);

            gTasks[taskId].func = Task_GiveHowManyItems;
        }
        else
        {
            ItemUse_ApplyEvReduceBerry(taskId);
        }
    }
}



void ItemUseCB_PPRecovery(u8 taskId, TaskFunc task)
{
    const u8 *effect = GetItemEffect(gSpecialVar_ItemId);

    if (effect == NULL || !(effect[4] & ITEM4_HEAL_PP_ONE))
    {
        gPartyMenu.data1 = 0;
        TryUseItemOnMove(taskId);
    }
    else
    {
        PlaySE(SE_SELECT);
        ShowMoveSelectWindow(gPartyMenu.slotId);
        gTasks[taskId].func = Task_HandleWhichMoveInput;
    }
}

static void ReturnToUseOnWhichMon(u8 taskId)
{
    gTasks[taskId].func = Task_HandleChooseMonInput;
    sPartyMenuInternal->exitCallback = NULL;
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
}

void ItemUseCB_PPUp(u8 taskId, TaskFunc task)
{
    PlaySE(SE_SELECT);
    ShowMoveSelectWindow(gPartyMenu.slotId);
    gTasks[taskId].func = Task_HandleWhichMoveInput;
}

static void DisplayLearnMoveMessageAndClose(u8 taskId, const u8 *str)
{
    DisplayLearnMoveMessage(str);
    gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
}

// move[1] doesn't use constants cause I don't know if it's actually a move ID storage

#if TESTING
u8 SwShPartyMenu_TestRestoreLevelAfterMoveSummary(struct Pokemon *mon, u8 finalLevel, bool8 levelUpInProgress)
{
    u8 level;

    sFinalLevel = finalLevel;
    sLevelUpMoveLearningInProgress = levelUpInProgress;
    RestoreLevelAfterMoveSummary(mon);
    level = GetMonData(mon, MON_DATA_LEVEL);
    ResetLevelUpMoveLearningState();
    return level;
}
#endif

static void Task_HandleStopLearningMove(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        if (gPartyMenu.learnMoveState == 1)
            gTasks[taskId].func = Task_TryLearningNextMoveAfterText;
        else
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
}

static void Task_HandleStopLearningMoveYesNoInput(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    switch (Popup_ProcessYesNoInput())
    {
    case 0:
        GetMonNickname(mon, gStringVar1);
        StringCopy(gStringVar2, GetMoveName(gPartyMenu.data1));
        StringExpandPlaceholders(gStringVar4, gText_MoveNotLearned);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        if (gPartyMenu.learnMoveState == 1)
        {
            gTasks[taskId].func = Task_TryLearningNextMoveAfterText;
        }
        else
        {
            if (gPartyMenu.learnMoveState == 2) // never occurs
                gSpecialVar_Result = FALSE;
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        }
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1:
        GetMonNickname(mon, gStringVar1);
        StringCopy(gStringVar2, GetMoveName(gPartyMenu.data1));
        DisplayLearnMoveMessage(gText_PkmnNeedsToReplaceMove);
        gTasks[taskId].func = Task_ReplaceMoveYesNo;
        break;
    }
}

void ItemUseCB_RareCandy(u8 taskId, TaskFunc task)
{
    s16 *data = gTasks[taskId].data;

    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    bool8 cannotUseEffect;

    ResetLevelUpMoveLearningState();
    tHoldEffectParam = GetItemHoldEffectParam(gSpecialVar_ItemId);
    sInitialLevel = GetMonData(mon, MON_DATA_LEVEL);
    tItemEffect = GetItemEffectType(gSpecialVar_ItemId);
    tQuantityInBag = CountTotalItemQuantityInBag(gSpecialVar_ItemId);
    tItemCount = 1;
    tMaxItemQuantity = GetMaxLevelUpItemQuantity(mon, tHoldEffectParam, tQuantityInBag);

    if (tMaxItemQuantity == 0)
        cannotUseEffect = TRUE;
    else
        cannotUseEffect = ExecuteTableBasedItemEffect(mon, gSpecialVar_ItemId, gPartyMenu.slotId, 0, FALSE, 1);

    PlaySE(SE_SELECT);
    if (cannotUseEffect)
    {
        u32 targetSpecies = SPECIES_NONE;
        bool32 canStopEvo = TRUE;

        ResetLevelUpMoveLearningState();

        if (tHoldEffectParam == 0) // Rare Candy
        {
            targetSpecies = GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStopEvo, CHECK_EVO);
        }

        if (targetSpecies != SPECIES_NONE)
        {
            GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStopEvo, DO_EVO);
            RemoveBagItem(gSpecialVar_ItemId, 1);
            FreePartyPointers();
            gCB2_AfterEvolution = gPartyMenu.exitCallback;
            BeginEvolutionScene(mon, targetSpecies, canStopEvo, gPartyMenu.slotId);
            DestroyTask(taskId);
        }
        else
        {
            gPartyMenuUseExitCallback = FALSE;
            DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = task;
        }
    }
    else
    {
        if (tQuantityInBag > 1)
        {
            DisplayGiveHowManyMessage();

            gTasks[taskId].func = Task_GiveHowManyItems;
        }
        else
        {
            ItemUse_ApplyExpCandy(taskId);
        }
    }
}



static void UpdateMonDisplayInfoAfterRareCandy(u8 slot, struct Pokemon *mon)
{
    SetPartyMonAilmentGfx(mon, &sPartyMenuBoxes[slot]);
    DisplayPartyPokemonData(slot);
    ShowSelectedMonInfo();
    UpdatePartyMonHPBar(sPartyMenuBoxes[slot].monSpriteId, mon);
    AnimatePartySlot(slot, 1);
    ScheduleBgCopyTilemapToVram(0);
}

#define tState        data[0]
#define tMonId        data[1]
#define tDynamaxLevel data[2]
#define tOldFunc      4

#undef tState
#undef tMonId
#undef tDynamaxLevel
#undef tOldFunc

#define tUsedOnSlot   data[0]
#define tHadEffect    data[1]
#define tLastSlotUsed data[2]

#undef tUsedOnSlot
#undef tHadEffect
#undef tLastSlotUsed

void ItemUseCB_EvolutionStone(u8 taskId, TaskFunc task)
{
    PlaySE(SE_SELECT);
    gCB2_AfterEvolution = gPartyMenu.exitCallback;
    if (ExecuteTableBasedItemEffect(&gPlayerParty[gPartyMenu.slotId], gSpecialVar_ItemId, gPartyMenu.slotId, 0, TRUE, 1))
    {
        gPartyMenuUseExitCallback = FALSE;
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
    else
    {
        if (GetItemPocket(gSpecialVar_ItemId) != POCKET_KEY_ITEMS)
            RemoveBagItem(gSpecialVar_ItemId, 1);
        FreePartyPointers();
    }
}

#define tState          data[0]
#define tTargetSpecies  data[1]
#define tAnimWait       data[2]
#define tNextFunc       3

#define fusionType           data[6]
#define firstFusion          data[7]
#define firstFusionSlot      data[8]
#define fusionResult         data[9]
#define secondFusionSlot     data[10]
#define unfuseSecondMon      data[11]
#define moveToLearn          data[12]
#define tExtraMoveHandling   data[13]
#define forgetMove           data[14]
#define storageIndex         data[15]

#define MOSAIC_ANIM_DURATION 15

static void SpriteCB_MosaicAnim(struct Sprite *sprite)
{
    if (sprite->data[5] > 0)
        sprite->data[5]--;

    SetGpuReg(REG_OFFSET_MOSAIC, (sprite->data[5] << 12) | (sprite->data[5] << 8));

    if (sprite->data[5] == 0)
    {
        sprite->oam.mosaic = FALSE;
        if (sprite->data[6] == 1) // Restore MonIcon
            sprite->callback = SpriteCB_MonIcon;
        else // Restore PartyMon / Shadow
            sprite->callback = SpriteCB_PartyMonPokemon;
    }
}

static u8 LoadAndApplyMosaicToMonSprite(struct Pokemon *mon, bool32 isShadow)
{
    s16 state = 0;
    u8 spriteId;
    while ((spriteId = LoadMonGfxAndSprite(mon, &state, isShadow)) == 0xFF);

    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].oam.mosaic = TRUE;
        gSprites[spriteId].data[5] = MOSAIC_ANIM_DURATION;
        gSprites[spriteId].data[6] = 0; // Restore PartyMon
        gSprites[spriteId].callback = SpriteCB_MosaicAnim;
    }
    return spriteId;
}

#define FUSE_MON        1
#define UNFUSE_MON      2
#define SECOND_FUSE_MON 3

static bool8 CanUseFusionItem(const struct Fusion *itemFusion, enum Item itemId, bool8 checkUnfuse)
{
    u16 i;
    for (i = 0; itemFusion[i].fusionStorageIndex != FUSION_TERMINATOR; i++)
    {
        if (itemFusion[i].itemId != itemId)
            continue;

        if (!checkUnfuse)
            return TRUE;

        if (gPokemonStoragePtr->fusions[itemFusion[i].fusionStorageIndex].level != 0
            && GetMonData(&gPokemonStoragePtr->fusions[itemFusion[i].fusionStorageIndex], MON_DATA_SPECIES) == itemFusion[i].targetSpecies2)
        {
            return TRUE;
        }
    }
    return FALSE;
}

static bool8 IsSecondFusionMon(const struct Fusion *itemFusion, enum Item itemId, u16 firstSpecies, u16 secondSpecies)
{
    u16 i;
    for (i = 0; itemFusion[i].fusionStorageIndex != FUSION_TERMINATOR; i++)
    {
        if (gPokemonStoragePtr->fusions[itemFusion[i].fusionStorageIndex].level != 0)
            continue;
        if (itemFusion[i].itemId == itemId
            && itemFusion[i].targetSpecies1 == firstSpecies
            && itemFusion[i].targetSpecies2 == secondSpecies)
        {
            return TRUE;
        }
    }
    return FALSE;
}

static void DisplayPartyPokemonDataForFusion(u8 slot)
{
    struct Pokemon *mon = &gPlayerParty[slot];
    u16 species = GetMonData(mon, MON_DATA_SPECIES);
    const struct Fusion *itemFusion = gFusionTablePointers[species];
    u8 fusionMonType = IsFusionMon(species);
    bool8 canUse;

    // No mon selected yet
    if (sFusionFirstMonSlot >= PARTY_SIZE)
    {
        switch (fusionMonType)
        {
        case UNFUSE_MON:
            canUse = CanUseFusionItem(itemFusion, gSpecialVar_ItemId, TRUE);
            break;
        case FUSE_MON:
            canUse = CanUseFusionItem(itemFusion, gSpecialVar_ItemId, FALSE);
            break;
        case SECOND_FUSE_MON:
        default: // Non-fusion mon
            canUse = FALSE;
            break;
        }
        DisplayPartyPokemonDescriptionData(slot, canUse ? PARTYBOX_DESC_ABLE : PARTYBOX_DESC_NOT_ABLE);
    }
    else
    {
        // First mon selected
        if (slot == sFusionFirstMonSlot)
        {
            DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_FIRST);
        }
        else if (fusionMonType == SECOND_FUSE_MON)
        {
            canUse = IsSecondFusionMon(itemFusion, gSpecialVar_ItemId, sFusionFirstMonSpecies, species);
            DisplayPartyPokemonDescriptionData(slot, canUse ? PARTYBOX_DESC_ABLE : PARTYBOX_DESC_NOT_ABLE);
        }
        else
        {
            DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_NOT_ABLE);
        }
    }
}

static void DisplayPartyPokemonDataForFormChange(u8 slot)
{
    struct Pokemon *mon = &gPlayerParty[slot];
    u16 species = GetMonData(mon, MON_DATA_SPECIES);
    u16 targetSpecies;
    bool8 canUse;

    targetSpecies = GetFormChangeTargetSpecies(mon, FORM_CHANGE_ITEM_USE);
    canUse = (targetSpecies != species);

    DisplayPartyPokemonDescriptionData(slot, canUse ? PARTYBOX_DESC_ABLE : PARTYBOX_DESC_NOT_ABLE);
}

static void Task_TryItemUseFusionChange(u8 taskId);
static void SpriteCB_FormChangeIconMosaic(struct Sprite *sprite);

static u8 IsFusionMon(u16 species)
{
    u16 i;
    const struct Fusion *itemFusion = gFusionTablePointers[species];
    if (itemFusion == NULL)
        return FALSE;
    for (i = 0; itemFusion[i].fusionStorageIndex != FUSION_TERMINATOR; i++)
    {
        if (itemFusion[i].fusingIntoMon == species)
            return UNFUSE_MON;
        else if (itemFusion[i].targetSpecies1 == species)
            return FUSE_MON;
        else if (itemFusion[i].targetSpecies2 == species)
            return SECOND_FUSE_MON;
    }
    return FALSE;
}

#if P_FUSION_FORMS
static void SwapFusionMonMoves(struct Pokemon *mon, const u16 moveTable[][2], u32 mode)
{
    u32 oldMoveIndex, newMoveIndex;
    if (mode == FUSE_MON)
    {
        oldMoveIndex = 0;
        newMoveIndex = 1;
    }
    else //mode == UNFUSE_MON
    {
        oldMoveIndex = 1;
        newMoveIndex = 0;
    }
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move move = GetMonData(mon, MON_DATA_MOVE1 + i);
        for (u32 j = 0; j < 2; j++)
        {
            if (move == moveTable[j][oldMoveIndex])
            {
                u32 pp = GetMovePP(moveTable[j][newMoveIndex]);
                SetMonData(mon, MON_DATA_MOVE1 + i, &moveTable[j][newMoveIndex]);
                SetMonData(mon, MON_DATA_PP1 + i, &pp);
            }
        }
    }

}
#endif //P_FUSION_FORMS

static void Task_TryItemUseFusionChange(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gTasks[taskId].firstFusionSlot];
    struct Sprite *icon = &gSprites[sPartyMenuBoxes[gTasks[taskId].firstFusionSlot].monSpriteId];
    struct Pokemon *mon2;
    struct Sprite *icon2 = &gSprites[sPartyMenuBoxes[gTasks[taskId].secondFusionSlot].monSpriteId];
    u16 targetSpecies;

    switch (gTasks[taskId].tState)
    {
    case 0:
        if (gTasks[taskId].fusionType == FUSE_MON)
        {
            mon2 = &gPlayerParty[gTasks[taskId].secondFusionSlot];
            CopyMon(&gPokemonStoragePtr->fusions[gTasks[taskId].storageIndex], mon2, sizeof(*mon2));
            ZeroMonData(&gPlayerParty[gTasks[taskId].secondFusionSlot]);
        }
        else
        {
            mon2 = &gPokemonStoragePtr->fusions[gTasks[taskId].storageIndex];
            RestoreFusionMon(mon2);
            ZeroMonData(&gPokemonStoragePtr->fusions[gTasks[taskId].storageIndex]);
        }
        targetSpecies = gTasks[taskId].tTargetSpecies;
        SetMonData(mon, MON_DATA_SPECIES, &targetSpecies);
        CalculateMonStats(mon);
        CompactPartySlots();
        CalculatePlayerPartyCount();
        gTasks[taskId].tState++;
        PlaySE(SE_M_TELEPORT);
        break;
    case 1:
        targetSpecies = gTasks[taskId].tTargetSpecies;
        if (gTasks[taskId].tAnimWait == 0)
        {
            icon->oam.mosaic = TRUE;
            icon->data[0] = MOSAIC_ANIM_DURATION;
            icon->data[1] = 1;
            icon->data[2] = taskId;
            icon->callback = SpriteCB_FormChangeIconMosaic;
            SetGpuReg(REG_OFFSET_MOSAIC, (icon->data[0] << 12) | (icon->data[1] << 8));
            if (gTasks[taskId].fusionType == FUSE_MON)
            {
                icon2->oam.mosaic = TRUE;
                icon2->data[0] = MOSAIC_ANIM_DURATION;
                icon2->data[1] = 1;
                icon2->data[2] = taskId;
                icon2->callback = SpriteCB_FormChangeIconMosaic;
                SetGpuReg(REG_OFFSET_MOSAIC, (icon2->data[0] << 12) | (icon2->data[1] << 8));
            }
            DestroyMonSprite();
            sMonSpriteId = LoadAndApplyMosaicToMonSprite(mon, FALSE);
            sMonShadowSpriteId = LoadAndApplyMosaicToMonSprite(mon, TRUE);
            UpdateSelectedMonItemSprite();
        }

        if (++gTasks[taskId].tAnimWait == 60)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITEALPHA);
            gTasks[taskId].tState++;
        }
        break;
    case 2:
        if (gPaletteFade.active)
            break;
        if (gTasks[taskId].fusionType == FUSE_MON && gTasks[taskId].firstFusionSlot > gTasks[taskId].secondFusionSlot)
        {
            gTasks[taskId].firstFusionSlot--;
            gPartyMenu.slotId--;
        }
        RefreshPartyMenu();
        gTasks[taskId].tState++;
        break;
    case 3:
        BeginNormalPaletteFade(PALETTES_ALL, 16, 0, 0, RGB_WHITEALPHA);
        gTasks[taskId].tState++;
        break;
    case 4:
        targetSpecies = gTasks[taskId].tTargetSpecies;
        PlayCry_Normal(targetSpecies, 0);
        gTasks[taskId].tState++;
        break;
    case 5:
        if (IsCryFinished())
        {
            GetMonNickname(mon, gStringVar1);
            StringExpandPlaceholders(gStringVar4, gText_PkmnTransformed);
            DisplayPartyMenuMessage(gStringVar4, FALSE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].tState++;
        }
        break;
    case 6:
        if (!IsPartyMenuTextPrinterActive())
        {
            if (gTasks[taskId].fusionType == FUSE_MON)
            {
#if P_FUSION_FORMS
#if P_FAMILY_KYUREM
#if P_FAMILY_RESHIRAM
                if (gTasks[taskId].tExtraMoveHandling == SWAP_EXTRA_MOVES_KYUREM_WHITE)
                    SwapFusionMonMoves(mon, gKyuremWhiteSwapMoveTable, FUSE_MON);
#endif //P_FAMILY_RESHIRAM
#if P_FAMILY_ZEKROM
                if (gTasks[taskId].tExtraMoveHandling == SWAP_EXTRA_MOVES_KYUREM_BLACK)
                    SwapFusionMonMoves(mon, gKyuremBlackSwapMoveTable, FUSE_MON);
#endif //P_FAMILY_ZEKROM
#endif //P_FAMILY_KYUREM
#endif //P_FUSION_FORMS
                if (gTasks[taskId].moveToLearn != 0)
                    FormChangeTeachMove(taskId, gTasks[taskId].moveToLearn, gTasks[taskId].firstFusionSlot);
            }
            else //(gTasks[taskId].fusionType == UNFUSE_MON)
            {
#if P_FUSION_FORMS
#if P_FAMILY_KYUREM
#if P_FAMILY_RESHIRAM
                if (gTasks[taskId].tExtraMoveHandling == SWAP_EXTRA_MOVES_KYUREM_WHITE)
                    SwapFusionMonMoves(mon, gKyuremWhiteSwapMoveTable, UNFUSE_MON);
#endif //P_FAMILY_RESHIRAM
#if P_FAMILY_ZEKROM
                if (gTasks[taskId].tExtraMoveHandling == SWAP_EXTRA_MOVES_KYUREM_BLACK)
                    SwapFusionMonMoves(mon, gKyuremBlackSwapMoveTable, UNFUSE_MON);
#endif //P_FAMILY_ZEKROM
#endif //P_FAMILY_KYUREM
#endif //P_FUSION_FORMS
                if ( gTasks[taskId].tExtraMoveHandling == FORGET_EXTRA_MOVES)
                {
                    DeleteInvalidFusionMoves(mon, gTasks[taskId].fusionResult);
                    if (!DoesMonHaveAnyMoves(mon))
                        FormChangeTeachMove(taskId, MOVE_CONFUSION, gTasks[taskId].firstFusionSlot);
                }
            }
            gTasks[taskId].tState++;
        }
        break;
    case 7:
        gTasks[taskId].func = (void *)GetWordTaskArg(taskId, tNextFunc);
        break;
    }
}

void ItemUseCB_Fusion(u8 taskId, TaskFunc taskFunc)
{
    u16 i;
    struct Task *task = &gTasks[taskId];
    u8 slotId = gPartyMenu.slotId;

    if (gPartyMenu.action == PARTY_ACTION_FUSION)
        slotId = gPartyMenu.slotId2;

    u16 species = GetMonData(&gPlayerParty[slotId], MON_DATA_SPECIES);
    const struct Fusion *itemFusion = gFusionTablePointers[species];

    PlaySE(SE_SELECT);
    switch (IsFusionMon(species))
    {
    case FALSE: // Cancel if Not a Fuse Mon
        break;
    case UNFUSE_MON:
        if (task->fusionType == FUSE_MON) // Cancel if An already Fused Mon Is Chosen For The Second Fusion Mon
            break;
        if (gPlayerPartyCount == PARTY_SIZE)
        {
            gPartyMenuUseExitCallback = FALSE;
            DisplayPartyMenuMessage(gText_YourPartysFull, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            task->func = Task_ReturnToChooseMonAfterText;
            return;
        }
        for (i = 0; itemFusion[i].fusionStorageIndex != FUSION_TERMINATOR; i++) // Loops through fusion table and checks if the mon can be unfused
        {
            if (gPokemonStoragePtr->fusions[itemFusion[i].fusionStorageIndex].level == 0)
                continue;
            if (itemFusion[i].itemId == gSpecialVar_ItemId && GetMonData(&gPokemonStoragePtr->fusions[itemFusion[i].fusionStorageIndex], MON_DATA_SPECIES) == itemFusion[i].targetSpecies2)
            {
                task->fusionType = UNFUSE_MON;
                task->firstFusion = species;
                task->firstFusionSlot = gPartyMenu.slotId;
                task->storageIndex = itemFusion[i].fusionStorageIndex;
                task->fusionResult = itemFusion[i].targetSpecies1;
                task->unfuseSecondMon = itemFusion[i].targetSpecies2;
                task->tExtraMoveHandling = itemFusion[i].extraMoveHandling;
                task->forgetMove = itemFusion[i].fusionMove;

                sFusionFirstMonSlot = 0;
                sFusionFirstMonSpecies = 0;
                TryItemUseFusionChange(taskId, taskFunc);
                return;
            }
        }
        break;
    case FUSE_MON:
        if (task->fusionType == FUSE_MON) // Cancel If Second Mon is Another First Fusion Mon
            break;
        for (i = 0; itemFusion[i].fusionStorageIndex != FUSION_TERMINATOR; i++) // Run through the Fusion table for each species and check if the item matches one of the entries
        {
            if (itemFusion[i].itemId == gSpecialVar_ItemId)
            {
                task->fusionType = FUSE_MON;
                task->firstFusion = species;
                task->firstFusionSlot = gPartyMenu.slotId;
                task->storageIndex = itemFusion[i].fusionStorageIndex;

                sFusionFirstMonSlot = gPartyMenu.slotId;
                sFusionFirstMonSpecies = species;
                DisplayPartyPokemonDataForFusion(gPartyMenu.slotId);
                CopyWindowToVram(sPartyMenuBoxes[gPartyMenu.slotId].windowId, COPYWIN_GFX);
                for (i = 0; i < PARTY_SIZE; i++)
                {
                    u16 slotSpecies;
                    u8 fusionType;

                    if (i == gPartyMenu.slotId)
                        continue;

                    slotSpecies = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES);
                    if (slotSpecies == SPECIES_NONE)
                        continue;

                    fusionType = IsFusionMon(slotSpecies);
                    if (fusionType != FALSE)
                    {
                        DisplayPartyPokemonDataForFusion(i);
                        CopyWindowToVram(sPartyMenuBoxes[i].windowId, COPYWIN_GFX);
                    }
                }
                ScheduleBgCopyTilemapToVram(2);
                task->func = Task_HandleChooseMonInput;
                gPartyMenuUseExitCallback = FALSE;
                sPartyMenuInternal->exitCallback = NULL;
                PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
                return;
            }
        }
        break;
    case SECOND_FUSE_MON:
        if (task->fusionType != FUSE_MON) // Cancel if Secondary Fusion Mon Chosen First
            break;
        for (i = 0; itemFusion[i].fusionStorageIndex != FUSION_TERMINATOR; i++) // run through fusion table and check if the fusion works
        {
            if (gPokemonStoragePtr->fusions[itemFusion[i].fusionStorageIndex].level != 0)
                continue;
            if (itemFusion[i].itemId == gSpecialVar_ItemId && itemFusion[i].targetSpecies1 == task->firstFusion && itemFusion[i].targetSpecies2 == species)
            {
                task->storageIndex = itemFusion[i].fusionStorageIndex;
                task->fusionResult = itemFusion[i].fusingIntoMon;
                task->secondFusionSlot = slotId;
                task->moveToLearn = itemFusion[i].fusionMove;
                task->tExtraMoveHandling = itemFusion[i].extraMoveHandling;

                sFusionFirstMonSlot = 0;
                sFusionFirstMonSpecies = 0;
                // Start Fusion
                TryItemUseFusionChange(taskId, taskFunc);
                return;
            }
        }
        break;
    }
    // No Effect - stay party menu
    gPartyMenuUseExitCallback = FALSE;
    DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    if (task->fusionType != FUSE_MON)
    {
        sFusionFirstMonSlot = 0;
        sFusionFirstMonSpecies = 0;
    }
    task->func = Task_ReturnToChooseMonAfterText;
    return;
}

#undef fusionType
#undef firstFusion
#undef firstFusionSlot
#undef fusionResult
#undef secondFusionSlot
#undef unfuseSecondMon
#undef moveToLearn
#undef forgetMove
#undef storageIndex

#undef FUSE_MON
#undef UNFUSE_MON
#undef SECOND_FUSE_MON

static void SpriteCB_FormChangeIconMosaic(struct Sprite *sprite)
{
    u8 taskId = sprite->data[2];

    sprite->data[0] -= sprite->data[1];

    if (sprite->data[0] <= 0)
    {
        if (gTasks[taskId].tAnimWait == 60)
            sprite->data[0] = 0;
        else
            sprite->data[0] = MOSAIC_ANIM_DURATION;
    }

    SetGpuReg(REG_OFFSET_MOSAIC, (sprite->data[0] << 12) | (sprite->data[1] << 8));

    if (sprite->data[0] == 0)
    {
        sprite->oam.mosaic = FALSE;
        sprite->callback = SpriteCallbackDummy;
    }
}

static void Task_TryItemUseFormChange(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    struct Sprite *icon = &gSprites[sPartyMenuBoxes[gPartyMenu.slotId].monSpriteId];

    switch (gTasks[taskId].tState)
    {
    case 0:
        PlaySE(SE_M_TELEPORT);
        gTasks[taskId].tState++;
        break;
    case 1:
        if (gTasks[taskId].tAnimWait == 0)
        {
            FreeAndDestroyMonIconSprite(icon);
            CreatePartyMonIconSpriteParameterized(gTasks[taskId].tTargetSpecies, GetMonData(mon, MON_DATA_PERSONALITY), GetMonData(mon, MON_DATA_IS_SHINY, NULL), FALSE, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
            icon->oam.mosaic = TRUE;
            icon->data[5] = MOSAIC_ANIM_DURATION;
            icon->data[6] = 1;
            icon->callback = SpriteCB_MosaicAnim;
            SetGpuReg(REG_OFFSET_MOSAIC, (icon->data[5] << 12) | (icon->data[5] << 8));

            DestroyMonSprite();
            sMonSpriteId = LoadAndApplyMosaicToMonSprite(mon, FALSE);
            sMonShadowSpriteId = LoadAndApplyMosaicToMonSprite(mon, TRUE);
            UpdateSelectedMonItemSprite();
        }
        if (++gTasks[taskId].tAnimWait == 60)
            gTasks[taskId].tState++;
        break;
    case 2:
        PlayCry_Normal(gTasks[taskId].tTargetSpecies, 0);
        gTasks[taskId].tState++;
        break;
    case 3:
        if (IsCryFinished())
        {
            GetMonNickname(mon, gStringVar1);
            StringExpandPlaceholders(gStringVar4, gText_PkmnTransformed);
            DisplayPartyMenuMessage(gStringVar4, FALSE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].tState++;
        }

        break;
    case 4:
        if (!IsPartyMenuTextPrinterActive())
        {
            if (gSpecialVar_ItemId == ITEM_ROTOM_CATALOG) //only for Rotom currently
            {
                u32 i;
                for (i = 0; i < ARRAY_COUNT(sRotomFormChangeMoves); i++)
                    DeleteMove(mon, sRotomFormChangeMoves[i]);

                if (I_ROTOM_CATALOG_THUNDER_SHOCK < GEN_9 && gSpecialVar_0x8000 == ROTOM_BASE_MOVE)
                {
                    if (!DoesMonHaveAnyMoves(mon))
                        FormChangeTeachMove(taskId, gSpecialVar_0x8000, gPartyMenu.slotId);
                }
                else
                    FormChangeTeachMove(taskId, gSpecialVar_0x8000, gPartyMenu.slotId);
            }

            gTasks[taskId].tState++;
        }
        break;
    case 5:
        gTasks[taskId].func = (void *)GetWordTaskArg(taskId, tNextFunc);
        break;
    }
}

bool32 TryItemUseFormChange(u8 taskId, TaskFunc task)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    if (TryFormChange(mon, FORM_CHANGE_ITEM_USE))
    {
        gPartyMenuUseExitCallback = TRUE;
        SetWordTaskArg(taskId, tNextFunc, (u32)task);
        gTasks[taskId].func = Task_TryItemUseFormChange;
        gTasks[taskId].tState = 0;
        gTasks[taskId].tTargetSpecies = GetMonData(mon, MON_DATA_SPECIES);
        gTasks[taskId].tAnimWait = 0;
        return TRUE;
    }
    else
    {
        gPartyMenuUseExitCallback = FALSE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        return FALSE;
    }
}

static bool32 IsRotomFormSpecies(u16 species)
{
    return GET_BASE_SPECIES_ID(species) == SPECIES_ROTOM;
}

static u16 GetRotomSpeciesForFormMove(enum Move move)
{
    switch (move)
    {
    case MOVE_THUNDER_SHOCK:
        return SPECIES_ROTOM;
    case MOVE_OVERHEAT:
        return SPECIES_ROTOM_HEAT;
    case MOVE_HYDRO_PUMP:
        return SPECIES_ROTOM_WASH;
    case MOVE_BLIZZARD:
        return SPECIES_ROTOM_FROST;
    case MOVE_AIR_SLASH:
        return SPECIES_ROTOM_FAN;
    case MOVE_LEAF_STORM:
        return SPECIES_ROTOM_MOW;
    default:
        return SPECIES_NONE;
    }
}

void ChangeRotomForm(void)
{
    struct Pokemon *mon;
    u32 i;
    u16 move = gSpecialVar_0x8000;
    u16 targetSpecies = GetRotomSpeciesForFormMove(move);
    u16 currentSpecies;

    gSpecialVar_Result = FALSE;
    if (gSpecialVar_0x8004 >= PARTY_SIZE || targetSpecies == SPECIES_NONE)
        return;

    mon = &gPlayerParty[gSpecialVar_0x8004];
    currentSpecies = GetMonData(mon, MON_DATA_SPECIES);
    if (!IsRotomFormSpecies(currentSpecies))
        return;

    if (currentSpecies == targetSpecies)
    {
        targetSpecies = SPECIES_ROTOM;
        move = MOVE_THUNDER_SHOCK;
    }

    for (i = 0; i < ARRAY_COUNT(sRotomFormChangeMoves); i++)
        DeleteMove(mon, sRotomFormChangeMoves[i]);

    if (move != MOVE_THUNDER_SHOCK || I_ROTOM_CATALOG_THUNDER_SHOCK >= GEN_9 || !DoesMonHaveAnyMoves(mon))
    {
        if (GiveMoveToMon(mon, move) == MON_HAS_MAX_MOVES)
            SetMonMoveSlot(mon, move, MAX_MON_MOVES - 1);
    }

    SetMonData(mon, MON_DATA_SPECIES, &targetSpecies);
    CalculateMonStats(mon);
    UpdateFollowingPokemon();
    gSpecialVar_Result = TRUE;
}

void ItemUseCB_RotomCatalog(u8 taskId, TaskFunc task)
{
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, ACTIONS_ROTOM_CATALOG);
    DisplaySelectionWindow(SELECTWINDOW_CATALOG);
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

void TryItemHoldFormChange(struct Pokemon *mon, s8 slotId)
{
    if (TryFormChange(mon, FORM_CHANGE_ITEM_HOLD))
    {
        u32 species = GetMonData(mon, MON_DATA_SPECIES);
        PlayCry_NormalNoDucking(species, 0, CRY_VOLUME_RS, CRY_VOLUME_RS);
        FreeAndDestroyMonIconSprite(&gSprites[sPartyMenuBoxes[slotId].monSpriteId]);
        //CreatePartyMonIconSpriteParameterized(species, GetMonData(mon, MON_DATA_PERSONALITY), FALSE, &sPartyMenuBoxes[slotId], 1);
        CreatePartyMonIconSpriteParameterized(species, GetMonData(mon, MON_DATA_PERSONALITY), GetMonData(mon, MON_DATA_IS_SHINY), FALSE, &sPartyMenuBoxes[slotId], 1);
        
        UpdatePartyMonHeldItemSprite(mon, &sPartyMenuBoxes[slotId]);

        // Mosaic anim for animated mon sprite
        if (slotId == gPartyMenu.slotId)
        {
            DestroyMonSprite();
            sMonSpriteId = LoadAndApplyMosaicToMonSprite(mon, FALSE);
            sMonShadowSpriteId = LoadAndApplyMosaicToMonSprite(mon, TRUE);
            UpdateSelectedMonItemSprite();
        }
    }
}

#undef tState
#undef tTargetSpecies
#undef tAnimWait
#undef tNextFunc

static void GiveItemToSelectedMon(u8 taskId)
{
    enum Item item;

    if (!gPaletteFade.active)
    {
        item = gPartyMenu.bagItem;
        GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], item);
        RemoveBagItem(item, 1);

        // Visually update cursor and held item sprites
        UpdatePartyMonHeldItemSprite(&gPlayerParty[gPartyMenu.slotId], &sPartyMenuBoxes[gPartyMenu.slotId]);
        gSpecialVar_ItemId = ITEM_NONE;
        CreateCursorItemSprite(gPartyMenu.slotId);

        DisplayGaveHeldItemMessage(&gPlayerParty[gPartyMenu.slotId], item, FALSE, 1);
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
    }
}

static void Task_HandleSwitchItemsFromBagYesNoInput(u8 taskId)
{
    enum Item item;

    switch (Popup_ProcessYesNoInput())
    {
    case 0: // Yes, switch items
        item = gPartyMenu.bagItem;
        RemoveBagItem(item, 1);
        if (AddBagItem(sPartyMenuItemId, 1) == FALSE)
        {
            ReturnGiveItemToBagOrPC(item);
            BufferBagFullCantTakeItemMessage(sPartyMenuItemId);
            DisplayPartyMenuMessage(gStringVar4, FALSE);
            gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
        }
        else if (ItemIsMail(item))
        {
            sPartyMenuInternal->exitCallback = CB2_WriteMailToGiveMonFromBag;
            Task_ClosePartyMenu(taskId);
        }
        else
        {
            GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], item);

            // Visually update cursor and held item sprites
            UpdatePartyMonHeldItemSprite(&gPlayerParty[gPartyMenu.slotId], &sPartyMenuBoxes[gPartyMenu.slotId]);
            gSpecialVar_ItemId = ITEM_NONE;
            CreateCursorItemSprite(gPartyMenu.slotId);

            DisplaySwitchedHeldItemMessage(item, sPartyMenuItemId, TRUE);
            gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
        }
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1: // No, dont switch items
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
        break;
    }
}

static const u8 *CheckBattleEntriesAndGetMessage(void)
{
    u8 maxBattlers;
    u8 i, j;
    u8 facility;
    struct Pokemon *party = gPlayerParty;
    u8 minBattlers = GetMinBattleEntries();
    u8 *order = gSelectedOrderFromParty;

    if (order[minBattlers - 1] == 0)
    {
        if (minBattlers == 1)
            return sActionStringTable[PARTY_MSG_NO_MON_FOR_BATTLE];
        ConvertIntToDecimalStringN(gStringVar1, minBattlers, STR_CONV_MODE_LEFT_ALIGN, 1);
        StringExpandPlaceholders(gStringVar4, sActionStringTable[PARTY_MSG_X_MONS_ARE_NEEDED]);
        return gStringVar4;
    }

    facility = VarGet(VAR_FRONTIER_FACILITY);
    if (facility == FACILITY_UNION_ROOM || facility == FACILITY_MULTI_OR_EREADER)
        return NULL;

    maxBattlers = GetMaxBattleEntries();
    for (i = 0; i < maxBattlers - 1; i++)
    {
        u16 species = GetMonData(&party[order[i] - 1], MON_DATA_SPECIES);
        enum Item item = GetMonData(&party[order[i] - 1], MON_DATA_HELD_ITEM);
        for (j = i + 1; j < maxBattlers; j++)
        {
            if (species == GetMonData(&party[order[j] - 1], MON_DATA_SPECIES))
                return sActionStringTable[PARTY_MSG_MONS_CANT_BE_SAME];
            if (item != ITEM_NONE && item == GetMonData(&party[order[j] - 1], MON_DATA_HELD_ITEM))
                return sActionStringTable[PARTY_MSG_NO_SAME_HOLD_ITEMS];
        }
    }

    return NULL;
}

static void Task_ValidateChosenHalfParty(u8 taskId)
{
    const u8 *msg = CheckBattleEntriesAndGetMessage();

    if (msg != NULL)
    {
        PlaySE(SE_FAILURE);
        DisplayPartyMenuMessage(msg, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_ContinueChoosingHalfParty;
    }
    else
    {
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(sText_GoWithThisTeam, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_ShowChosenHalfPartyYesNo;
    }
}

static void Task_ShowChosenHalfPartyYesNo(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleChosenHalfPartyYesNoInput;
    }
}

static void Task_HandleChosenHalfPartyYesNoInput(u8 taskId)
{
    switch (Popup_ProcessYesNoInput())
    {
    case 0:
        Task_ClosePartyMenu(taskId);
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case 1:
        UnselectLastBattleEntry();
        Task_ReturnToChooseMonAfterText(taskId);
        break;
    }
}

static void UnselectLastBattleEntry(void)
{
    u8 i;
    u8 maxBattlers = GetMaxBattleEntries();
    u8 numSelected = maxBattlers;
    u8 slot;

    // The Confirm button (and START) can validate a team smaller than the
    // maximum: the last selected entry is not necessarily the last slot.
    while (numSelected != 0 && gSelectedOrderFromParty[numSelected - 1] == 0)
        numSelected--;
    if (numSelected == 0)
        return;

    slot = gSelectedOrderFromParty[numSelected - 1] - 1;
    gSelectedOrderFromParty[numSelected - 1] = 0;
    DisplayPartyPokemonDescriptionText(PARTYBOX_DESC_ABLE_3, &sPartyMenuBoxes[slot], 1);
    for (i = 0; i < maxBattlers - 1; i++)
    {
        if (gSelectedOrderFromParty[i] != 0)
            DisplayPartyPokemonDescriptionText(i + PARTYBOX_DESC_FIRST, &sPartyMenuBoxes[gSelectedOrderFromParty[i] - 1], 1);
    }
    ShowSelectedMonInfo();
}

static void Task_ContinueChoosingHalfParty(u8 taskId)
{
    if ((JOY_NEW(A_BUTTON)) || (JOY_NEW(B_BUTTON)))
    {
        PlaySE(SE_SELECT);
        gTasks[taskId].func = Task_HandleChooseMonInput;
    }
}

static u8 GetBattleEntryLevelCap(void)
{
    switch (VarGet(VAR_FRONTIER_FACILITY))
    {
    case FACILITY_MULTI_OR_EREADER:
        return MAX_LEVEL;
    case FACILITY_UNION_ROOM:
        return UNION_ROOM_MAX_LEVEL;
    default: // Battle Frontier
        return FRONTIER_MAX_LEVEL_OPEN;
    }
}

void OpenPartyMenuInBattle(u8 partyAction)
{
    if (partyAction == PARTY_ACTION_SEND_MON_TO_BOX)
            InitPartyMenu(PARTY_MENU_TYPE_IN_BATTLE, GetPartyLayoutFromBattleType(), partyAction, FALSE, PARTY_MSG_CHOOSE_MON_FOR_BOX, Task_HandleChooseMonInput, ReshowBlankBattleScreenAfterMenu);
        else
            InitPartyMenu(PARTY_MENU_TYPE_IN_BATTLE, GetPartyLayoutFromBattleType(), partyAction, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, CB2_SetUpReshowBattleScreenAfterMenu);
    ReshowBattleScreenDummy();
    UpdatePartyToBattleOrder();
}

#define tXPos  data[0]

#undef tXpos

static void CursorCb_LearnMovesSubMenu(u8 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, ACTIONS_MOVES_SUB);
    DisplaySelectionWindow(SELECTWINDOW_ACTIONS);
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

void CursorCb_MoveItemCallback(u8 taskId)
{
    enum Item item1, item2;
    u8 buffer[100];

    if (gPaletteFade.active || MenuHelpers_ShouldWaitForLinkRecv())
        return;

    switch (PartyMenuButtonHandler(&gPartyMenu.slotId2))
    {
    case 2:     // User hit B or A while on Cancel
        HandleChooseMonCancel(taskId, &gPartyMenu.slotId2);
        break;
    case 1:     // User hit A on a Pokemon
        // Pokemon can't give away items to eggs
        if (GetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_IS_EGG))
        {
            PlaySE(SE_FAILURE);
            return;
        }
        // If pressing A on the same Pokemon, cancel the move action
        if (gPartyMenu.slotId == gPartyMenu.slotId2)
        {
            HandleChooseMonCancel(taskId, &gPartyMenu.slotId2);
            return;
        }

        PlaySE(SE_SELECT);
        gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;

        // look up held items
        item1 = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_HELD_ITEM);
        item2 = GetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_HELD_ITEM);

        // swap the held items
        SetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_HELD_ITEM, &item2);
        SetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_HELD_ITEM, &item1);

        TryItemHoldFormChange(&gPlayerParty[gPartyMenu.slotId], gPartyMenu.slotId);
        TryItemHoldFormChange(&gPlayerParty[gPartyMenu.slotId2], gPartyMenu.slotId2);

        // Animate item swapping:
        // - Hide both party mon held-item sprites during animation
        // - Create moving sprite first, then update the destination's held item afterwards
        if (item2 != ITEM_NONE)
        {
            // Hide item sprites
            if (sPartyMenuBoxes[gPartyMenu.slotId].itemSpriteId != MAX_SPRITES)
                gSprites[sPartyMenuBoxes[gPartyMenu.slotId].itemSpriteId].invisible = TRUE;
            if (sPartyMenuBoxes[gPartyMenu.slotId2].itemSpriteId != MAX_SPRITES)
                gSprites[sPartyMenuBoxes[gPartyMenu.slotId2].itemSpriteId].invisible = TRUE;

            // Create moving sprite
            CreateItemMoveSprite(gPartyMenu.slotId2, gPartyMenu.slotId, item2);

            // Update destination slot to show its new item (item1)
            UpdatePartyMonHeldItemSprite(&gPlayerParty[gPartyMenu.slotId2], &sPartyMenuBoxes[gPartyMenu.slotId2]);
            if (sPartyMenuBoxes[gPartyMenu.slotId2].itemSpriteId != MAX_SPRITES)
                gSprites[sPartyMenuBoxes[gPartyMenu.slotId2].itemSpriteId].invisible = TRUE;
        }
        else
        {
            UpdatePartyMonHeldItemSprite(&gPlayerParty[gPartyMenu.slotId2], &sPartyMenuBoxes[gPartyMenu.slotId2]);
            UpdatePartyMonHeldItemSprite(&gPlayerParty[gPartyMenu.slotId], &sPartyMenuBoxes[gPartyMenu.slotId]);
        }

        // create the string describing the move
        if (item2 == ITEM_NONE)
        {
            GetMonNickname(&gPlayerParty[gPartyMenu.slotId2], gStringVar1);
            CopyItemName(item1, gStringVar2);
            StringExpandPlaceholders(gStringVar4, gText_PkmnWasGivenItem);
        }
        else
        {
            GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
            CopyItemName(item1, gStringVar2);
            StringExpandPlaceholders(buffer, gText_XsYAnd);

            StringAppend(buffer, gText_XsYWereSwapped);
            GetMonNickname(&gPlayerParty[gPartyMenu.slotId2], gStringVar1);
            CopyItemName(item2, gStringVar2);
            StringExpandPlaceholders(gStringVar4, buffer);
        }

        // display the string
        DisplayPartyMenuMessage(gStringVar4, TRUE);

        // update colors of selected boxes
        AnimatePartySlot(gPartyMenu.slotId, 0);
        gPartyMenu.slotId = gPartyMenu.slotId2;
        AnimatePartySlot(gPartyMenu.slotId, 1);

        // return to the main party menu
        ScheduleBgCopyTilemapToVram(2);
        CreateCursorItemSprite(gPartyMenu.slotId);
        gTasks[taskId].func = Task_UpdateHeldItemSprite;
        break;
    }
}

void CursorCb_MoveItem(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    PlaySE(SE_SELECT);

    // delete old windows
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);

    if (GetMonData(mon, MON_DATA_HELD_ITEM) != ITEM_NONE)
    {
        gSpecialVar_ItemId = GetMonData(mon, MON_DATA_HELD_ITEM);
        gPartyMenu.action = PARTY_ACTION_MOVE_ITEM;
        gPartyMenu.slotId2 = gPartyMenu.slotId;
        UpdateSelectedMonItemSprite();

        // Keep the move origin visually selected, but leave its icon idle.
        AnimatePartySlot(gPartyMenu.slotId, 0);

        // Hide the item sprite on the source Pokemon before showing it on cursor
        if (sPartyMenuBoxes[gPartyMenu.slotId].itemSpriteId != MAX_SPRITES)
            gSprites[sPartyMenuBoxes[gPartyMenu.slotId].itemSpriteId].invisible = TRUE;

        CreateCursorItemSprite(gPartyMenu.slotId);

        // set up callback
        gTasks[taskId].func = CursorCb_MoveItemCallback;
    }
    else
    {
        // create and display string about lack of hold item
        GetMonNickname(mon, gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_PkmnNotHolding);
        DisplayPartyMenuMessage(gStringVar4, TRUE);

        // return to the main party menu
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_UpdateHeldItemSprite;
    }
}

static void DisplayGiveHowManyMessage(void)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    CopyItemNameHandlePlural(gSpecialVar_ItemId, gStringVar1, 2);
    GetMonNickname(mon, gStringVar2);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Give how many {STR_VAR_1}\nto {STR_VAR_2}?"));
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
}

static bool8 DoesItemIncreaseEV(u8 itemType)
{
    switch (itemType)
    {
    case ITEM_EFFECT_ATK_EV:
    case ITEM_EFFECT_HP_EV:
    case ITEM_EFFECT_SPATK_EV:
    case ITEM_EFFECT_SPDEF_EV:
    case ITEM_EFFECT_SPEED_EV:
    case ITEM_EFFECT_DEF_EV:
        return TRUE;
    default:
        return FALSE;
    }
}



static bool8 ShouldLevelUpItemUseLevelCap(void)
{
    // soulgold reads the cap from a per-save option; here it is the
    // compile-time B_EXP_CAP_TYPE config, or the LEVEL CAP challenge.
    return (B_RARE_CANDY_CAP && (B_EXP_CAP_TYPE == EXP_CAP_SOFT || B_EXP_CAP_TYPE == EXP_CAP_HARD))
        || gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap;
}

static u16 GetMaxLevelUpItemQuantity(struct Pokemon *mon, u8 holdEffectParam, u16 quantityInBag)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    u32 growthRate = gSpeciesInfo[species].growthRate;
    u32 level = GetMonData(mon, MON_DATA_LEVEL);
    u32 levelCap = GetCurrentLevelCap();
    u32 currentExp = GetMonData(mon, MON_DATA_EXP);
    u32 maxQuantity;

    if (quantityInBag == 0 || level >= MAX_LEVEL)
        return 0;

    if (ShouldLevelUpItemUseLevelCap())
    {
        levelCap = min(levelCap, MAX_LEVEL);
        if (level >= levelCap)
            return 0;
    }
    else
    {
        levelCap = MAX_LEVEL;
    }

    if (holdEffectParam == 0)
    {
        maxQuantity = levelCap - level;
    }
    else
    {
        u32 candyExp;
        u32 maxExp;
        u32 maxExpGain;

        if (holdEffectParam > EXP_30000)
            return 0;

        candyExp = sExpCandyExperienceTable[holdEffectParam - 1];
        if (candyExp == 0)
            return 0;

        maxExp = gExperienceTables[growthRate][levelCap];
        if (currentExp >= maxExp)
            return 0;

        maxExpGain = maxExp - currentExp;
        maxQuantity = (maxExpGain + candyExp - 1) / candyExp;
    }

    return min(quantityInBag, min(maxQuantity, MAX_BAG_ITEM_CAPACITY));
}

static void ClearHowManyItemsWindow(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    PlaySE(SE_SELECT);
    ClearWindowTilemap(tWindowId);
    RemoveWindow(tWindowId);
    CloseMessage();
}

static void PrintHowManyItemsWindow(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 right = WindowWidthPx(tWindowId) - 1;

    FillWindowPixelBuffer(tWindowId, PIXEL_FILL(UI_KIT_PAGE));
    UiKit_DrawBand(tWindowId, POPUP_SELECTED_LEFT, 0, right + POPUP_ROW_HEIGHT, POPUP_ROW_HEIGHT - 2);
    ConvertIntToDecimalStringN(gStringVar1, tItemCount, STR_CONV_MODE_LEADING_ZEROS, MAX_ITEM_DIGITS);
    StringExpandPlaceholders(gStringVar3, gText_xVar1);
    UiKit_Print(tWindowId, FONT_NORMAL, right - 4 - GetStringWidth(FONT_NORMAL, gStringVar3, 0), 0, UI_KIT_WHITE, UI_KIT_BAND_LOW, gStringVar3);
    CopyWindowToVram(tWindowId, COPYWIN_GFX);
}

static void Task_GiveHowManyItems(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        tWindowId = AddWindow(&sGiveHowManyItemsWindowTemplate);
        PutWindowTilemap(tWindowId);
        PrintHowManyItemsWindow(taskId);
        ScheduleBgCopyTilemapToVram(2);

        gTasks[taskId].func = Task_GiveHowManyItemsHandleInput;
    }
}

static void Task_GiveHowManyItemsHandleInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (AdjustQuantityAccordingToDPadInput(&tItemCount, tMaxItemQuantity) == TRUE)
    {
        PrintHowManyItemsWindow(taskId);
    }
    else
    {
        if (JOY_NEW(A_BUTTON))
        {
            ClearHowManyItemsWindow(taskId);

            {
                switch (tItemEffect)
                {
                case ITEM_EFFECT_HP_EV:
                case ITEM_EFFECT_ATK_EV:
                case ITEM_EFFECT_DEF_EV:
                case ITEM_EFFECT_SPEED_EV:
                case ITEM_EFFECT_SPATK_EV:
                case ITEM_EFFECT_SPDEF_EV:
                    if ((s8)GetItemEffect(gSpecialVar_ItemId)[6] < 0)
                        ItemUse_ApplyEvReduceBerry(taskId);
                    else
                        ItemUse_ApplyEvIncreaseItem(taskId);
                    break;
                case ITEM_EFFECT_RAISE_LEVEL:
                    ItemUse_ApplyExpCandy(taskId);
                    break;
                default:
                    gTasks[taskId].func = Task_ClosePartyMenuAfterText;
                    break;
                }
            }
        }
        else if (JOY_NEW(B_BUTTON))
        {
            ClearHowManyItemsWindow(taskId);
            ReturnToUseOnWhichMon(taskId);
        }
    }
}

static void Task_ReturnToUseOnWhichMonAfterText(u8 taskId)
{
    if (IsPartyMenuTextPrinterActive() != TRUE)
    {
        ReturnToUseOnWhichMon(taskId);
    }
}

static void ItemUse_ApplyEvReduceBerry(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    enum Item item = gSpecialVar_ItemId;
    u16 friendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
    u16 ev = ItemEffectToMonEv(mon, tItemEffect);

    ExecuteTableBasedItemEffect(mon, item, gPartyMenu.slotId, 0, TRUE, tItemCount);
    u16 newFriendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
    u16 newEv = ItemEffectToMonEv(mon, tItemEffect);
    gPartyMenuUseExitCallback = TRUE;
    PlaySE(SE_USE_ITEM);
    if (tItemEffect == ITEM_EFFECT_HP_EV)
        UpdateMonDisplayInfoAfterRareCandy(gPartyMenu.slotId, mon);
    RemoveBagItem(item, tItemCount);
    GetMonNickname(mon, gStringVar1);
    ItemEffectToStatString(tItemEffect, gStringVar2);
    if (friendship != newFriendship)
    {
        if (ev != newEv)
            StringExpandPlaceholders(gStringVar4, gText_PkmnFriendlyBaseVar2Fell);
        else
            StringExpandPlaceholders(gStringVar4, gText_PkmnFriendlyBaseVar2CantFall);
    }
    else
    {
        StringExpandPlaceholders(gStringVar4, gText_PkmnAdoresBaseVar2Fell);
    }
    DisplayPartyMenuMessage(gStringVar4, FALSE);
    ScheduleBgCopyTilemapToVram(2);
    if (CountTotalItemQuantityInBag(gSpecialVar_ItemId) == 0)
        gTasks[taskId].func = Task_ClosePartyMenuAfterText;
    else
        gTasks[taskId].func = Task_ReturnToUseOnWhichMonAfterText;
}

static void ItemUse_ApplyEvIncreaseItem(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    enum Item item = gSpecialVar_ItemId;

    ExecuteTableBasedItemEffect(mon, item, gPartyMenu.slotId, 0, TRUE, tItemCount);
    gPartyMenuUseExitCallback = TRUE;
    PlaySE(SE_USE_ITEM);
    if (tItemEffect == ITEM_EFFECT_HP_EV)
        UpdateMonDisplayInfoAfterRareCandy(gPartyMenu.slotId, mon);
    RemoveBagItem(item, tItemCount);
    GetMonNickname(mon, gStringVar1);
    GetMedicineItemEffectMessage(item, 0);
    DisplayPartyMenuMessage(gStringVar4, FALSE);
    ScheduleBgCopyTilemapToVram(2);
    if (CountTotalItemQuantityInBag(gSpecialVar_ItemId) == 0)
        gTasks[taskId].func = Task_ClosePartyMenuAfterText;
    else
        gTasks[taskId].func = Task_ReturnToUseOnWhichMonAfterText;
}



static void ItemUse_ApplyExpCandy(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    struct PartyMenuInternal *ptr = sPartyMenuInternal;
    s16 *arrayPtr = ptr->data;

    BufferMonStatsToTaskData(mon, arrayPtr);
    ExecuteTableBasedItemEffect(mon, gSpecialVar_ItemId, gPartyMenu.slotId, 0, TRUE, tItemCount);
    BufferMonStatsToTaskData(mon, &ptr->data[NUM_STATS]);

    sFinalLevel = GetMonData(mon, MON_DATA_LEVEL, NULL);
    gPartyMenuUseExitCallback = TRUE;
    UpdateMonDisplayInfoAfterRareCandy(gPartyMenu.slotId, mon);
    RemoveBagItem(gSpecialVar_ItemId, tItemCount);
    GetMonNickname(mon, gStringVar1);
    if (sFinalLevel > sInitialLevel)
    {
        sLevelUpMoveLearningInProgress = TRUE;
        PlayFanfareByFanfareNum(FANFARE_LEVEL_UP);
        if (tHoldEffectParam == 0) // Rare Candy
        {
            ConvertIntToDecimalStringN(gStringVar2, sFinalLevel, STR_CONV_MODE_LEFT_ALIGN, 3);
            StringExpandPlaceholders(gStringVar4, gText_PkmnElevatedToLvVar2);
        }
        else // Exp Candies
        {
            ConvertIntToDecimalStringN(gStringVar2, sExpCandyExperienceTable[tHoldEffectParam - 1] * tItemCount, STR_CONV_MODE_LEFT_ALIGN, 7);
            ConvertIntToDecimalStringN(gStringVar3, sFinalLevel, STR_CONV_MODE_LEFT_ALIGN, 3);
            StringExpandPlaceholders(gStringVar4, gText_PkmnGainedExpAndElevatedToLvVar3);
        }

        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_DisplayLevelUpStatsPg1;
    }
    else
    {
        ResetLevelUpMoveLearningState();
        PlaySE(SE_USE_ITEM);
        gPartyMenuUseExitCallback = FALSE;
        ConvertIntToDecimalStringN(gStringVar2, sExpCandyExperienceTable[tHoldEffectParam - 1] * tItemCount, STR_CONV_MODE_LEFT_ALIGN, 7);
        StringExpandPlaceholders(gStringVar4, gText_PkmnGainedExp);
        DisplayPartyMenuMessage(gStringVar4, FALSE);
        ScheduleBgCopyTilemapToVram(2);
        if (CountTotalItemQuantityInBag(gSpecialVar_ItemId) == 0)
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
        else
            gTasks[taskId].func = Task_ReturnToUseOnWhichMonAfterText;
    }
}



#undef tItemCount
#undef tMaxItemQuantity
#undef tQuantityInBag
#undef tWindowId
#undef tItemEffect
#undef tHoldEffectParam

static bool8 FirstBattleEnterParty_CreateWindowAndMsg1Printer(void)
{
    u8 windowId = AddWindow(&sWindowTemplate_FirstBattleOakVoiceover);

    LoadMessageBoxGfx(windowId, 0x4F, BG_PLTT_ID(14));
    DrawDialogFrameWithCustomTileAndPalette(windowId, 1, 0x4F, 0xE);
    return windowId;
}

static void UNUSED Task_FirstBattleEnterParty_DarkenScreen(u8 taskId)
{
    BeginNormalPaletteFade(0xFFFF1FFF, 4, 0, 6, RGB_BLACK);
    gTasks[taskId].func = Task_FirstBattleEnterParty_WaitDarken;
}

static void Task_FirstBattleEnterParty_StartPrintMsg2(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    PartyMenu_Oak_PrintText(data[0], gText_Are);
    gTasks[taskId].func = Task_FirstBattleEnterParty_RunPrinterMsg2;
}

bool8 PlayerHasMove(enum Move move)
{
    u16 item;
    switch (move)
    {
    case MOVE_CUT:
        item = ITEM_HM_CUT;
        break;
    case MOVE_FLY:
        item = ITEM_HM_FLY;
        break;
    case MOVE_SURF:
        item = ITEM_HM_SURF;
        break;
    case MOVE_STRENGTH:
        item = ITEM_HM_STRENGTH;
        break;
    case MOVE_FLASH:
        item = ITEM_HM_FLASH;
        break;
    case MOVE_ROCK_SMASH:
        item = ITEM_HM_ROCK_SMASH;
        break;
    case MOVE_WATERFALL:
        item = ITEM_HM_WATERFALL;
        break;
    case MOVE_WHIRLPOOL:
        item = ITEM_HM_WHIRLPOOL;
        break;
    default:
        return FALSE;
        break;
    }
    return CheckBagHasItem(item, 1);
}

// What the shared code asks of this variant. Its lists are the popups drawn
// here, not the ones of the Menu module.
#define PARTY_NICKNAME_WIDTH                    SLOT_NAME_WIDTH
#define LEVEL_UP_STATS_COLORS                   UI_KIT_BASE, UI_KIT_WHITE, UI_KIT_GREY
#define Menu_GetCursorPos()                     (sPartyMenuInternal->popup.cursor)
#define Menu_ProcessInput()                     Popup_ProcessInput(TRUE, FALSE)
#define ProcessMenuInput_other()                Popup_ProcessInput(TRUE, TRUE)
#define Menu_ProcessInputNoWrapAround_other()   Popup_ProcessInput(FALSE, TRUE)
#define Menu_ProcessInputNoWrapClearOnChoose()  Popup_ProcessYesNoInput()
#define SHOW_SELECTED_MON(slot) ShowSelectedMon(slot)
#include "party_menu_shared.inc.c"

#if TESTING
void SwShPartyMenu_TestGetSlotPalette(u16 *palette, u32 state)
{
    GetSlotPalette(palette, state);
}

u32 SwShPartyMenu_TestGetSlotState(u32 slot, bool32 selected)
{
    return GetSlotState(slot, selected);
}

void SwShPartyMenu_TestGetButtonHints(u8 *text, bool32 chooseHalf)
{
    GetButtonHints(text, chooseHalf);
}

u32 SwShPartyMenu_TestGetNextPopupRow(u32 cursor, u32 count, bool32 down, bool32 wrap)
{
    return GetNextPopupRow(cursor, count, down, wrap);
}

u32 SwShPartyMenu_TestGetPopupRowHeight(u32 count)
{
    return GetPopupRowHeight(count);
}

// The level and the HP of a slot whose HP went from one value to another, by
// redrawing the numbers or the whole slot.
void SwShPartyMenu_TestDrawNumbers(u32 windowId, u32 hpBefore, u32 hpAfter, u32 maxhp, bool32 wholeSlot)
{
    struct PartyMenuBox menuBox = { .infoRects = &sPartyBoxInfoRects[PARTY_BOX_SWSH_COLUMN], .windowId = windowId };

    DrawSlotBody(windowId, 0, 0, 0, 0, FALSE);
    DisplayPartyPokemonLevel(MAX_LEVEL, &menuBox);
    DisplayPartyPokemonHP(wholeSlot ? hpAfter : hpBefore, maxhp, &menuBox);
    DisplayPartyPokemonMaxHP(maxhp, &menuBox);
    if (!wholeSlot)
        RedrawPartyPokemonHP(hpAfter, maxhp, &menuBox);
}

// The actions of a Pokémon on the field: how many, and whether they fit.
u32 SwShPartyMenu_TestCountFieldActions(u32 slot, bool32 *fit)
{
    struct PartyMenuInternal *previous = sPartyMenuInternal;
    u32 count;

    sPartyMenuInternal = AllocZeroed(sizeof(struct PartyMenuInternal));
    SetPartyMonFieldSelectionActions(gPlayerParty, slot);
    count = sPartyMenuInternal->numActions;
    *fit = count <= ARRAY_COUNT(sPartyMenuInternal->actions) && count <= ARRAY_COUNT(sPartyMenuInternal->popup.texts);
    Free(sPartyMenuInternal);
    sPartyMenuInternal = previous;
    return count;
}
#endif
#endif // SWSH_PARTY_MENU || PARTY_MENU_STYLE_OPTION
