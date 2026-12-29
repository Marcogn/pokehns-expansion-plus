#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "wild_encounter_ow.h"
#include "quest_log.h"
#include "item.h"
#include "main.h"
#include "option_menu.h"
#include "string_util.h"
#include "text.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokedex.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "wild_encounter.h"
#include "randomizer.h"
#include "side_quests.h"
#include "battle_main.h"
#include "battle_partner.h"
#include "battle_setup.h"
#include "constants/battle_partner.h"
#include "constants/characters.h"
#include "ui_stat_editor.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/party_menu.h"
#include "constants/pokeball.h"
#include "constants/pokemon.h"
#include "constants/quests.h"
#include "constants/side_quests.h"
#include "constants/species.h"
#include "constants/vars.h"

// Side quests (docs/plans/side-quests.md). Phase 1 lays the ground the
// quests count on: one entry point for every catch, called by the battle
// (Cmd_givecaughtmon) and by the field throw (overworld_catch.c) once the
// Pokémon is really the player's, and the Unown letters caught.

// The letter mask has a bit per letter, and the quests read it as one.
STATIC_ASSERT(NUM_UNOWN_FORMS <= 32, SideQuestsUnownLettersFitMask);
STATIC_ASSERT(SPECIES_UNOWN_QUESTION - SPECIES_UNOWN_B + 2 == NUM_UNOWN_FORMS, SideQuestsUnownFormsContiguous);

#define NOT_UNOWN 0xFF

#if IS_HNS
// Old Emerald vars no HnS build writes (vars_hns.h). Seven of them are the
// Mystery Gift block, which ClearMysteryGiftVars zeroes when Mystery Gift is
// built in: that would wipe the quests.
#if FREE_MYSTERY_GIFT == FALSE
#error "The side quests use VAR_GIFT_UNUSED_1..7 (0x40DE-0x40E4): move them before turning Mystery Gift on"
#endif

static const u16 sSideQuestVars[] =
{
    VAR_SQ_THROW_MASTER,
    VAR_SQ_NINJA,
    VAR_SQ_OAK_STARTERS,
    VAR_SQ_KURT_BALLS,
    VAR_SQ_JOHTO_DEX,
    VAR_SQ_TYPE_COLLECTOR,
    VAR_SQ_UNOWN_REPORT,
    VAR_SQ_EGG_SURVEY,
    VAR_SQ_SAFARI_WARDEN,
    VAR_SQ_DEXNAV_CENSUS,
    VAR_SQ_DEXNAV_CALL,
};
#endif

void SideQuests_ClearVarsAndFlags(void)
{
#if IS_HNS
    for (u32 i = 0; i < ARRAY_COUNT(sSideQuestVars); i++)
        VarSet(sSideQuestVars[i], 0);
    for (u32 i = 0; i < SIDE_QUEST_FLAGS_COUNT; i++)
        FlagClear(SIDE_QUEST_FLAGS_START + i);
#endif
}

// Wild Unown are created as SPECIES_UNOWN with the letter in the personality
// (RANDOM_UNOWN_LETTER, wild_encounter.c), the way the Pokédex and the icons
// read it; a Pokémon given as one of the form species (SPECIES_UNOWN_B...) is
// that letter whatever its personality.
u32 SideQuests_GetUnownLetter(u32 species, u32 personality)
{
    if (species == SPECIES_UNOWN)
        return GetUnownLetterByPersonality(personality);
    if (species >= SPECIES_UNOWN_B && species <= SPECIES_UNOWN_QUESTION)
        return species - SPECIES_UNOWN_B + 1;
    return NOT_UNOWN;
}

static void RecordUnownLetter(u32 species, u32 personality)
{
    u32 letter = SideQuests_GetUnownLetter(species, personality);

    if (letter < NUM_UNOWN_FORMS)
        gSaveBlock3Ptr->unownLettersCaught |= 1u << letter;
}

bool32 SideQuests_IsUnownLetterCaught(u32 letter)
{
    return letter < NUM_UNOWN_FORMS && (gSaveBlock3Ptr->unownLettersCaught >> letter) & 1;
}

u32 SideQuests_CountUnownLetters(void)
{
    u32 count = 0;

    for (u32 letter = 0; letter < NUM_UNOWN_FORMS; letter++)
        count += SideQuests_IsUnownLetterCaught(letter);
    return count;
}

// The mask is new in SAVE_VERSION 16: a save from before has caught Unown
// the mask never saw. The ones the player still has, in the party and in
// the PC, are the best record there is of them (save.c's migration).
void SideQuests_SeedUnownLetters(void)
{
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
            RecordUnownLetter(GetMonData(&gPlayerParty[i], MON_DATA_SPECIES), GetMonData(&gPlayerParty[i], MON_DATA_PERSONALITY));
    }
    for (u32 box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (u32 pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            struct BoxPokemon *boxMon = GetBoxedMonPtr(box, pos);

            if (!GetBoxMonData(boxMon, MON_DATA_IS_EGG))
                RecordUnownLetter(GetBoxMonData(boxMon, MON_DATA_SPECIES), GetBoxMonData(boxMon, MON_DATA_PERSONALITY));
        }
    }
}

// ---- A: Throw Master (layout in constants/side_quests.h) ----

#define TM_UNNOTICED_SHIFT 0
#define TM_UNNOTICED_MASK  0xF
#define TM_FAR_SHIFT       4
#define TM_FAR_MASK        0x7
#define TM_WATER_SHIFT     7
#define TM_WATER_MASK      0x3
#define TM_ACCEPTED        (1 << 9)
#define TM_REWARD_SHIFT    10 // one bit per task
#define TM_CHARM_GIVEN     (1 << 13)

STATIC_ASSERT(THROW_MASTER_UNNOTICED_GOAL <= TM_UNNOTICED_MASK, ThrowMasterUnnoticedFits);
STATIC_ASSERT(THROW_MASTER_FAR_GOAL <= TM_FAR_MASK, ThrowMasterFarFits);
STATIC_ASSERT(THROW_MASTER_WATER_GOAL <= TM_WATER_MASK, ThrowMasterWaterFits);
STATIC_ASSERT(TM_REWARD_SHIFT + THROW_MASTER_TASK_COUNT <= 13, ThrowMasterRewardBitsFit);

static const struct {
    u8 shift;
    u8 mask;
    u8 goal;
    u16 reward;
} sThrowMasterTasks[THROW_MASTER_TASK_COUNT] =
{
    [THROW_MASTER_TASK_UNNOTICED] = { TM_UNNOTICED_SHIFT, TM_UNNOTICED_MASK, THROW_MASTER_UNNOTICED_GOAL, ITEM_QUICK_BALL },
    [THROW_MASTER_TASK_FAR]       = { TM_FAR_SHIFT,       TM_FAR_MASK,       THROW_MASTER_FAR_GOAL,       ITEM_ULTRA_BALL },
    [THROW_MASTER_TASK_WATER]     = { TM_WATER_SHIFT,     TM_WATER_MASK,     THROW_MASTER_WATER_GOAL,     ITEM_DIVE_BALL },
};

#define THROW_MASTER_REWARD_COUNT 10

u32 ThrowMaster_GetCount(u32 task)
{
    if (task >= THROW_MASTER_TASK_COUNT)
        return 0;
    return (VarGet(VAR_SQ_THROW_MASTER) >> sThrowMasterTasks[task].shift) & sThrowMasterTasks[task].mask;
}

bool32 ThrowMaster_IsTaskDone(u32 task)
{
    return task < THROW_MASTER_TASK_COUNT && ThrowMaster_GetCount(task) >= sThrowMasterTasks[task].goal;
}

bool32 ThrowMaster_IsAccepted(void)
{
    return (VarGet(VAR_SQ_THROW_MASTER) & TM_ACCEPTED) != 0;
}

bool32 ThrowMaster_IsCharmGiven(void)
{
    return (VarGet(VAR_SQ_THROW_MASTER) & TM_CHARM_GIVEN) != 0;
}

static bool32 IsTaskRewardGiven(u32 task)
{
    return (VarGet(VAR_SQ_THROW_MASTER) >> (TM_REWARD_SHIFT + task)) & 1;
}

// The first task done whose prize is still to hand over, THROW_MASTER_TASK_COUNT if none.
static u32 GetTaskRewardDue(void)
{
    u32 task;

    for (task = 0; task < THROW_MASTER_TASK_COUNT; task++)
    {
        if (ThrowMaster_IsTaskDone(task) && !IsTaskRewardGiven(task))
            break;
    }
    return task;
}

static bool32 AreAllTasksDone(void)
{
    for (u32 task = 0; task < THROW_MASTER_TASK_COUNT; task++)
    {
        if (!ThrowMaster_IsTaskDone(task))
            return FALSE;
    }
    return TRUE;
}

u32 ThrowMaster_GetState(void)
{
    if (!ThrowMaster_IsAccepted())
        return THROW_MASTER_STATE_NEW;
    if (ThrowMaster_IsCharmGiven())
        return THROW_MASTER_STATE_DONE;
    if (GetTaskRewardDue() < THROW_MASTER_TASK_COUNT)
        return THROW_MASTER_STATE_REWARD;
    if (AreAllTasksDone())
        return THROW_MASTER_STATE_CHARM;
    return THROW_MASTER_STATE_ACTIVE;
}

static void AddToTask(u32 task)
{
    u32 value = VarGet(VAR_SQ_THROW_MASTER);
    u32 shift = sThrowMasterTasks[task].shift;
    u32 count = (value >> shift) & sThrowMasterTasks[task].mask;

    if (count >= sThrowMasterTasks[task].goal)
        return;
    value &= ~(sThrowMasterTasks[task].mask << shift);
    value |= (count + 1) << shift;
    VarSet(VAR_SQ_THROW_MASTER, value);
}

// D2: with OVERWORLD CATCH on, "unnoticed" is a Ball thrown in the field at a
// Pokémon that had not noticed the player. Off, there is no such throw: a
// battle catch on the first turn with a Poké, Great or Ultra Ball stands in
// for it (no Quick Ball, whose first turn bonus would make it free).
static bool32 IsUnnoticedCatch(const struct SideQuestCatch *caught)
{
    if (caught->overworld)
        return caught->unnoticed;
    if (IsOverworldCatchEnabled() || caught->trainerMon || !caught->firstTurn)
        return FALSE;
    return caught->ball == ITEM_POKE_BALL || caught->ball == ITEM_GREAT_BALL || caught->ball == ITEM_ULTRA_BALL;
}

static void ThrowMaster_OnCatch(const struct SideQuestCatch *caught)
{
    // From the Camper's yes on: the catches before it were never saved.
    if (!ThrowMaster_IsAccepted() || ThrowMaster_IsCharmGiven())
        return;
    if (IsUnnoticedCatch(caught))
        AddToTask(THROW_MASTER_TASK_UNNOTICED);
    if (caught->overworld && caught->distance >= THROW_MASTER_FAR_DISTANCE)
        AddToTask(THROW_MASTER_TASK_FAR);
    // On the water, from the shore or from Surf: water Pokémon only appear
    // while the player surfs (ShouldSpawnWaterOWE, wild_encounter_ow.c), and
    // are swapped for land ones soon after the player lands, so "from the
    // shore" alone was a trick, not a test (user, 28/11).
    if (caught->overworld && caught->targetOnWater)
        AddToTask(THROW_MASTER_TASK_WATER);
}

// Specials for the Camper (data/maps/Route36_hns/scripts.inc).

// VAR_RESULT = THROW_MASTER_STATE_*; for a task's prize VAR_0x8004 = task,
// VAR_0x8005 = item, VAR_0x8006 = how many.
void ThrowMaster_GetScriptState(void)
{
    gSpecialVar_Result = ThrowMaster_GetState();
    if (gSpecialVar_Result == THROW_MASTER_STATE_REWARD)
    {
        gSpecialVar_0x8004 = GetTaskRewardDue();
        gSpecialVar_0x8005 = sThrowMasterTasks[gSpecialVar_0x8004].reward;
        gSpecialVar_0x8006 = THROW_MASTER_REWARD_COUNT;
    }
}

void ThrowMaster_Accept(void)
{
    VarSet(VAR_SQ_THROW_MASTER, TM_ACCEPTED);
}

// VAR_0x8004: a task, or THROW_MASTER_CHARM.
void ThrowMaster_MarkRewardGiven(void)
{
    u32 value = VarGet(VAR_SQ_THROW_MASTER);

    if (gSpecialVar_0x8004 == THROW_MASTER_CHARM)
        value |= TM_CHARM_GIVEN;
    else if (gSpecialVar_0x8004 < THROW_MASTER_TASK_COUNT)
        value |= 1 << (TM_REWARD_SHIFT + gSpecialVar_0x8004);
    VarSet(VAR_SQ_THROW_MASTER, value);
}

// gStringVar1/2/3 = the three counts. VAR_RESULT = TRUE if OVERWORLD CATCH is
// on, which the last two tasks need.
void ThrowMaster_BufferCounts(void)
{
    ConvertIntToDecimalStringN(gStringVar1, ThrowMaster_GetCount(THROW_MASTER_TASK_UNNOTICED), STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, ThrowMaster_GetCount(THROW_MASTER_TASK_FAR), STR_CONV_MODE_LEFT_ALIGN, 1);
    ConvertIntToDecimalStringN(gStringVar3, ThrowMaster_GetCount(THROW_MASTER_TASK_WATER), STR_CONV_MODE_LEFT_ALIGN, 1);
    gSpecialVar_Result = IsOverworldCatchEnabled();
}

// ---- B: Ninja School (layout in constants/side_quests.h) ----

#define NINJA_COUNT_MASK 0x7
#define NINJA_ACCEPTED   (1 << 3)
#define NINJA_REWARD     (1 << 4)

STATIC_ASSERT(NINJA_GOAL <= NINJA_COUNT_MASK, NinjaCountFits);

u32 Ninja_GetCount(void)
{
    return VarGet(VAR_SQ_NINJA) & NINJA_COUNT_MASK;
}

u32 Ninja_GetState(void)
{
    u32 value = VarGet(VAR_SQ_NINJA);

    // Asked only of who has not accepted yet: a quest already started goes on.
    if (!(value & NINJA_ACCEPTED))
        return FlagGet(FLAG_DEFEATED_FUCHSIA_GYM) ? NINJA_STATE_NEW : NINJA_STATE_LOCKED;
    if (value & NINJA_REWARD)
        return NINJA_STATE_DONE;
    if (Ninja_GetCount() >= NINJA_GOAL)
        return NINJA_STATE_REWARD;
    return NINJA_STATE_ACTIVE;
}

// Whether the Pokémon the player is about to touch had noticed them. Read
// when the contact script starts (data/scripts/wild_encounter.inc), before
// the Pokémon walks up and "!" shows: after that every one is aware.
static bool8 sContactWasUnnoticed;
// The contact script also runs when a wild Pokémon walks into the player or
// the follower (TryTriggerOverworldWildEncounter): that is no sneaking, even
// if it had not noticed them. Reset by every contact script.
static bool8 sOWEMovedIntoPlayer;

void SideQuests_NoteOWEMovedIntoPlayer(bool32 movedIntoPlayer)
{
    sOWEMovedIntoPlayer = movedIntoPlayer;
}

// VAR_LAST_TALKED is the wild Pokémon.
void SideQuests_NoteWildContact(void)
{
    u32 objEventId = GetObjectEventIdByLocalId(VarGet(VAR_LAST_TALKED));

    sContactWasUnnoticed = !sOWEMovedIntoPlayer
                        && objEventId < OBJECT_EVENTS_COUNT
                        && !IsOWEAwareOfPlayer(&gObjectEvents[objEventId]);
    sOWEMovedIntoPlayer = FALSE;
}

// A Pokémon sent at a wild one is not a touch.
void SideQuests_ClearWildContact(void)
{
    sContactWasUnnoticed = FALSE;
    sOWEMovedIntoPlayer = FALSE;
}

// StartWildBattleWithOWE: a wild battle with an overworld Pokémon starts.
void SideQuests_OnWildBattleStart(void)
{
    u32 value = VarGet(VAR_SQ_NINJA);
    u32 count = value & NINJA_COUNT_MASK;
    bool8 unnoticed = sContactWasUnnoticed;

    sContactWasUnnoticed = FALSE;
    if (!unnoticed || !(value & NINJA_ACCEPTED) || (value & NINJA_REWARD) || count >= NINJA_GOAL)
        return;
    VarSet(VAR_SQ_NINJA, (value & ~NINJA_COUNT_MASK) | (count + 1));
}

// Specials for the student (data/maps/FuchsiaCity_hns/scripts.inc).
void Ninja_GetScriptState(void)
{
    gSpecialVar_Result = Ninja_GetState();
}

void Ninja_Accept(void)
{
    VarSet(VAR_SQ_NINJA, NINJA_ACCEPTED);
}

void Ninja_MarkRewardGiven(void)
{
    VarSet(VAR_SQ_NINJA, VarGet(VAR_SQ_NINJA) | NINJA_REWARD);
}

// gStringVar1 = battles left to start.
void Ninja_BufferCount(void)
{
    u32 count = Ninja_GetCount();

    ConvertIntToDecimalStringN(gStringVar1, count < NINJA_GOAL ? NINJA_GOAL - count : 0, STR_CONV_MODE_LEFT_ALIGN, 1);
}

// ---- C: Eevee in the Sun (flags in flags_hns.h) ----

u32 Eevee_GetState(void)
{
    if (FlagGet(FLAG_SQ_EEVEE_DONE))
        return EEVEE_STATE_DONE;
    if (FlagGet(FLAG_SQ_EEVEE_ACCEPTED))
        return EEVEE_STATE_ACTIVE;
    // She tells the story once the player has been all the way down Red's Path.
    if (QuestLog_GetState(QUEST_REDS_PATH) != QUEST_STATE_COMPLETED)
        return EEVEE_STATE_NOT_READY;
    return EEVEE_STATE_NEW;
}

void Eevee_GetScriptState(void)
{
    gSpecialVar_Result = Eevee_GetState();
}

void Eevee_Accept(void)
{
    FlagSet(FLAG_SQ_EEVEE_ACCEPTED);
}

// After ChoosePartyMon: VAR_0x8004 is the slot.
void Eevee_IsUmbreonChosen(void)
{
    gSpecialVar_Result = gSpecialVar_0x8004 < PARTY_SIZE
                      && !GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_IS_EGG)
                      && GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_SPECIES) == SPECIES_UMBREON;
}

// Gives the Eevee (the player is its Original Trainer) and ends the quest.
// VAR_RESULT = MON_GIVEN_TO_PARTY, _TO_PC or MON_CANT_GIVE; on the last the
// quest stays open and she offers it again. Randomized like every gift
// Pokémon (ScriptGiveMon); STR_VAR_1 and VAR_TEMP_TRANSFERRED_SPECIES carry
// the species for Common_EventScript_GiftMon.
void Eevee_Give(void)
{
    struct Pokemon mon;
    u32 friendship = EEVEE_GIFT_FRIENDSHIP;
    u16 species = SPECIES_EEVEE;

#if RANDOMIZER_AVAILABLE
    if (RandomizerFeatureEnabled(RANDOMIZE_FIXED_MON))
        species = RandomizeMon(RANDOMIZER_REASON_FIXED_ENCOUNTER, GetRandomizerOption(RANDOMIZER_OPTION_SPECIES_MODE), Random32(), species);
#endif
    VarSet(VAR_TEMP_TRANSFERRED_SPECIES, species);
    StringCopy(gStringVar1, GetSpeciesName(species));
    CreateRandomMon(&mon, species, 5);
    SetMonData(&mon, MON_DATA_FRIENDSHIP, &friendship);
    gSpecialVar_Result = GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
    if (gSpecialVar_Result != MON_CANT_GIVE)
        FlagSet(FLAG_SQ_EEVEE_DONE);
}

// ---- D: Oak's Starters (VAR_SQ_OAK_STARTERS, layout in constants/side_quests.h) ----

#define OAK_GIVEN_BIT(part) (1 << (part))
#define OAK_TOLD_BIT(part)  (1 << (OAK_PART_COUNT + (part)))

static const u8 sOakChallenges[OAK_PART_COUNT] =
{
    OAK_PART_0_CHALLENGES, OAK_PART_1_CHALLENGES, OAK_PART_2_CHALLENGES,
};
static const u16 sOakSpecies[OAK_PART_COUNT] = { SPECIES_BULBASAUR, SPECIES_SQUIRTLE, SPECIES_CHARMANDER };
static const u8 sOakLevels[OAK_PART_COUNT] = { 5, 10, 5 };
static const u8 sOakName[] = _("OAK");

u32 Oak_GetChallengesWon(void)
{
    u32 i, won = 0;

    for (i = 0; i < REDS_PATH_CHALLENGE_COUNT; i++)
    {
        if (RedsPath_IsChallengeWon(i))
            won++;
    }
    return won;
}

u32 Oak_GetChallengesNeeded(u32 part)
{
    return part < OAK_PART_COUNT ? sOakChallenges[part] : 0;
}

// The first part whose starter is not handed over, OAK_PART_COUNT if none.
u32 Oak_GetPart(void)
{
    u32 part, vars = VarGet(VAR_SQ_OAK_STARTERS);

    for (part = 0; part < OAK_PART_COUNT; part++)
    {
        if (!(vars & OAK_GIVEN_BIT(part)))
            break;
    }
    return part;
}

u32 Oak_GetState(void)
{
    u32 part = Oak_GetPart();
    bool32 ready;

    if (part >= OAK_PART_COUNT)
        return OAK_STATE_DONE;
    ready = Oak_GetChallengesWon() >= sOakChallenges[part];
    // The quest shows up in the book once Oak has told the first story.
    if (!(VarGet(VAR_SQ_OAK_STARTERS) & OAK_TOLD_BIT(OAK_PART_BULBASAUR)))
        return ready ? OAK_STATE_NEW : OAK_STATE_NOT_READY;
    return ready ? OAK_STATE_READY : OAK_STATE_WAITING;
}

// VAR_RESULT = OAK_STATE_*, VAR_0x8004 = the part, VAR_0x8005 = its story
// has been told already.
void Oak_GetScriptState(void)
{
    u32 part = Oak_GetPart();

    gSpecialVar_Result = Oak_GetState();
    gSpecialVar_0x8004 = part;
    gSpecialVar_0x8005 = part < OAK_PART_COUNT && (VarGet(VAR_SQ_OAK_STARTERS) & OAK_TOLD_BIT(part));
}

void Oak_MarkStoryTold(void)
{
    u32 part = Oak_GetPart();

    if (part < OAK_PART_COUNT)
        VarSet(VAR_SQ_OAK_STARTERS, VarGet(VAR_SQ_OAK_STARTERS) | OAK_TOLD_BIT(part));
}

// Gives the starter of the current part: Original Trainer OAK, ID 15196 (plan
// D7), the Pokémon Center Ball. Randomized like every gift Pokémon. VAR_RESULT
// = MON_GIVEN_TO_PARTY / _TO_PC (a full party sends it to the PC, like the
// Eevee); STR_VAR_1 and VAR_TEMP_TRANSFERRED_SPECIES for Common_EventScript_GiftMon.
void Oak_GiveStarter(void)
{
    u32 part = Oak_GetPart();
    u16 species;
    u32 value;
    struct Pokemon mon;
    u8 otName[PLAYER_NAME_LENGTH + 1];

    gSpecialVar_Result = MON_CANT_GIVE;
    if (part >= OAK_PART_COUNT)
        return;
    species = sOakSpecies[part];
#if RANDOMIZER_AVAILABLE
    if (RandomizerFeatureEnabled(RANDOMIZE_FIXED_MON))
        species = RandomizeMon(RANDOMIZER_REASON_FIXED_ENCOUNTER, GetRandomizerOption(RANDOMIZER_OPTION_SPECIES_MODE), Random32(), species);
#endif
    VarSet(VAR_TEMP_TRANSFERRED_SPECIES, species);
    StringCopy(gStringVar1, GetSpeciesName(species));
    CreateMon(&mon, species, sOakLevels[part],
              GetMonPersonality(species, MON_GENDER_RANDOM, NATURE_RANDOM, RANDOM_UNOWN_LETTER),
              OTID_STRUCT_PRESET(OAK_STARTER_ID));
    GiveMonInitialMoveset(&mon);
    value = BALL_POKE;
    SetMonData(&mon, MON_DATA_POKEBALL, &value);
    memset(otName, EOS, sizeof(otName));
    StringCopyN(otName, sOakName, PLAYER_NAME_LENGTH);
    SetMonData(&mon, MON_DATA_OT_NAME, otName);
    value = MALE;
    SetMonData(&mon, MON_DATA_OT_GENDER, &value);
    CalculateMonStats(&mon);
    gSpecialVar_Result = GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
    if (gSpecialVar_Result != MON_CANT_GIVE)
        VarSet(VAR_SQ_OAK_STARTERS, VarGet(VAR_SQ_OAK_STARTERS) | OAK_GIVEN_BIT(part));
}

// ---- J: Hyper Training (flags in flags_hns.h) ----

bool32 Hyper_IvsUnlocked(void)
{
    return FlagGet(FLAG_SQ_HYPER_DONE) || FlagGet(FLAG_SQ_HYPER_IV_UNLOCKED);
}

// Plan D6: read every time, the option can change at any moment.
u32 Hyper_GetState(void)
{
    bool32 optionActive = gSaveBlock3Ptr->challengeSettings.tx_Challenges_MaxPartyIVs != 0;

    if (FlagGet(FLAG_SQ_HYPER_PAID))
    {
        if (optionActive)
            return HYPER_STATE_EDITOR_EV;
        return Hyper_IvsUnlocked() ? HYPER_STATE_EDITOR : HYPER_STATE_LATE;
    }
    if (optionActive)
        return HYPER_STATE_PAY;
    if (FlagGet(FLAG_SQ_HYPER_DONE))
        return HYPER_STATE_DONE;
    if (FlagGet(FLAG_SQ_HYPER_ACCEPTED))
        return HYPER_STATE_ACTIVE;
    return HYPER_STATE_NEW;
}

void Hyper_GetScriptState(void)
{
    gSpecialVar_Result = Hyper_GetState();
}

void Hyper_Accept(void)
{
    FlagSet(FLAG_SQ_HYPER_ACCEPTED);
}

// The payment itself is the script's (checkmoney/removemoney).
void Hyper_MarkPaid(void)
{
    FlagSet(FLAG_SQ_HYPER_ACCEPTED);
    FlagSet(FLAG_SQ_HYPER_PAID);
}

// After ChoosePartyMon, paid, PLAYER IVs normal, IVs still locked: a Lv. 100
// Pokémon unlocks them for good. No Gold Bottle Cap (D6).
void Hyper_TryUnlockIvs(void)
{
    gSpecialVar_Result = FALSE;
    if (Hyper_GetState() != HYPER_STATE_LATE)
        return;
    Hyper_IsLevel100Chosen();
    if (gSpecialVar_Result)
        FlagSet(FLAG_SQ_HYPER_IV_UNLOCKED);
}

// PLAYER EVs = NO blocks EVs from battles and items until Red is beaten
// (pokemon.c, party_menu.c): the editor obeys it too (user, 21/12).
bool32 Hyper_EvsLocked(void)
{
    return gSaveBlock3Ptr->challengeSettings.tx_Challenges_NoEVs && !FlagGet(FLAG_DEFEATED_RED);
}

void Hyper_AreEvsLocked(void)
{
    gSpecialVar_Result = Hyper_EvsLocked();
}

// FALSE when the editor could edit nothing at all: PLAYER IVs on (EVs only)
// and the EVs locked, paid (EDITOR_EV) or not (PAY: he does not sell it).
// The late Lv. 100 can still open the IVs, so HYPER_STATE_LATE is decided
// after the choice (Hyper_PrepareEditor).
void Hyper_CanEditAnything(void)
{
    u32 state = Hyper_GetState();

    gSpecialVar_Result = !((state == HYPER_STATE_EDITOR_EV || state == HYPER_STATE_PAY) && Hyper_EvsLocked());
}

// After ChoosePartyMon: VAR_RESULT = HYPER_EDITOR_EGG for an Egg or an empty
// slot, HYPER_EDITOR_LOCKED when both columns are locked, else HYPER_EDITOR_OK
// with VAR_0x8005 = the STAT_EDITOR_LOCK_* bits OpenStatEditor reads.
void Hyper_PrepareEditor(void)
{
    u32 locks = 0;

    if (Hyper_GetState() != HYPER_STATE_EDITOR)
        locks |= STAT_EDITOR_LOCK_IVS;
    if (Hyper_EvsLocked())
        locks |= STAT_EDITOR_LOCK_EVS;
    gSpecialVar_0x8005 = locks;

    if (gSpecialVar_0x8004 >= PARTY_SIZE || GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_IS_EGG))
        gSpecialVar_Result = HYPER_EDITOR_EGG;
    else if (locks == (STAT_EDITOR_LOCK_IVS | STAT_EDITOR_LOCK_EVS))
        gSpecialVar_Result = HYPER_EDITOR_LOCKED;
    else
        gSpecialVar_Result = HYPER_EDITOR_OK;
}

// After ChoosePartyMon: VAR_0x8004 is the slot. Hyper Training is for
// Pokémon at the top level, as in the games.
void Hyper_IsLevel100Chosen(void)
{
    gSpecialVar_Result = gSpecialVar_0x8004 < PARTY_SIZE
                      && !GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_IS_EGG)
                      && GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_LEVEL) == MAX_LEVEL;
}

void Hyper_MarkDone(void)
{
    FlagSet(FLAG_SQ_HYPER_DONE);
}

static bool32 CanHyperTrainStat(struct Pokemon *mon, u32 stat)
{
    return !GetMonData(mon, MON_DATA_HYPER_TRAINED_HP + stat)
        && GetMonData(mon, MON_DATA_HP_IV + stat) < MAX_PER_STAT_IVS;
}

// After ChoosePartyMon: VAR_RESULT = whether any stat of VAR_0x8004 can
// still be Hyper Trained, so a cap is never taken for nothing.
void Hyper_CanTrainAny(void)
{
    gSpecialVar_Result = FALSE;
    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return;
    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        if (CanHyperTrainStat(&gPlayerParty[gSpecialVar_0x8004], stat))
            gSpecialVar_Result = TRUE;
    }
}

// Hyper Trains every stat of VAR_0x8004 that can be: the free first time and
// the Gold Bottle Cap.
void Hyper_TrainAll(void)
{
    struct Pokemon *mon;
    bool32 trained = TRUE;

    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return;
    mon = &gPlayerParty[gSpecialVar_0x8004];
    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        if (CanHyperTrainStat(mon, stat))
            SetMonData(mon, MON_DATA_HYPER_TRAINED_HP + stat, &trained);
    }
    CalculateMonStats(mon);
}

// ---- F: The Johto Pokédex (layout in constants/side_quests.h) ----

#define JD_STEPS_GIVEN_MASK 0x7

STATIC_ASSERT(JOHTO_DEX_STEP_COUNT <= JD_STEPS_GIVEN_MASK, JohtoDexStepsFit);

static const struct {
    u16 caught;
    u16 item;
    u8 count;
} sJohtoDexSteps[JOHTO_DEX_STEP_COUNT] =
{
    {  50, ITEM_ULTRA_BALL,    10 },
    { 100, ITEM_BOTTLE_CAP,     1 },
    { 150, ITEM_EXP_CANDY_XL,   2 },
    { 200, ITEM_BOTTLE_CAP,     2 },
    { 250, ITEM_RARE_CANDY,     3 },
    // The whole Johto Pokédex, Celebi included (JOHTO_DEX_COUNT - 1 entries).
    { JOHTO_DEX_COUNT - 1, ITEM_SHINY_CHARM, 1 },
};

// Some states are worked out from the whole Pokédex, and take longer than a
// frame. A script or a menu can wait; the companion app's copy is made while
// the player walks (hasep_app.c), so for it the answers are prepared a piece a
// frame, and used only while a quest is copied. Every change to what they are
// made from starts the copy over (HasepQuests_SetDirty).
#define TYPE_COLLECTOR_PIECE 48 // Pokédex entries a frame
#define CENSUS_PIECE         12 // wild slots a frame, or one table
#define CENSUS_HEADER_PIECE  8  // wild headers a frame, once per boot

static EWRAM_DATA struct
{
    bool8 inUse;
    u8 typeCounts[TYPE_COLLECTOR_TYPE_COUNT];
    u16 johtoCaught;
} sPrepared = {0};

u32 JohtoDex_GetCaught(void)
{
    if (sPrepared.inUse)
        return sPrepared.johtoCaught;
    return GetJohtoPokedexCount(FLAG_GET_CAUGHT);
}

u32 JohtoDex_GetStepsGiven(void)
{
    return VarGet(VAR_SQ_JOHTO_DEX) & JD_STEPS_GIVEN_MASK;
}

// The caught count the next prize needs; the last step's once every prize is given.
u32 JohtoDex_GetGoal(void)
{
    u32 step = JohtoDex_GetStepsGiven();

    return sJohtoDexSteps[step < JOHTO_DEX_STEP_COUNT ? step : JOHTO_DEX_STEP_COUNT - 1].caught;
}

u32 JohtoDex_GetState(void)
{
    u32 step = JohtoDex_GetStepsGiven();

    if (!FlagGet(FLAG_SYS_POKEDEX_GET) || VarGet(VAR_NEWBARKTOWN_LABSTATE) < JOHTO_DEX_LAB_STATE)
        return JOHTO_DEX_STATE_NOT_READY;
    if (step >= JOHTO_DEX_STEP_COUNT)
        return JOHTO_DEX_STATE_DONE;
    if (JohtoDex_GetCaught() < sJohtoDexSteps[step].caught)
        return JOHTO_DEX_STATE_ACTIVE;
    return step == JOHTO_DEX_STEP_COUNT - 1 ? JOHTO_DEX_STATE_CHARM : JOHTO_DEX_STATE_REWARD;
}

// Specials for Elm (data/maps/NewBarkTown_Lab_hns/scripts.inc).
void JohtoDex_GetScriptState(void)
{
    u32 step = JohtoDex_GetStepsGiven();

    gSpecialVar_Result = JohtoDex_GetState();
    if (step < JOHTO_DEX_STEP_COUNT)
    {
        gSpecialVar_0x8004 = step;
        gSpecialVar_0x8005 = sJohtoDexSteps[step].item;
        gSpecialVar_0x8006 = sJohtoDexSteps[step].count;
    }
}

// VAR_0x8004: the step just handed over. Steps are given in order, so this
// is a check, not a choice: a stale 0x8004 can never skip or repeat one.
void JohtoDex_MarkStepGiven(void)
{
    u32 step = JohtoDex_GetStepsGiven();

    if (gSpecialVar_0x8004 == step && step < JOHTO_DEX_STEP_COUNT)
        VarSet(VAR_SQ_JOHTO_DEX, (VarGet(VAR_SQ_JOHTO_DEX) & ~JD_STEPS_GIVEN_MASK) | (step + 1));
}

// ---- G: Type Collector (layout in constants/side_quests.h) ----

static void CountCaughtPerType(u8 *counts);
static void AddCaughtPerType(u8 *counts, u32 first, u32 last);

// The order of the prize bits, and of the quest book's subquests.
static const u8 sTypeCollectorTypes[TYPE_COLLECTOR_TYPE_COUNT] =
{
    TYPE_NORMAL, TYPE_FIGHTING, TYPE_FLYING, TYPE_POISON, TYPE_GROUND, TYPE_ROCK,
    TYPE_BUG, TYPE_GHOST, TYPE_STEEL, TYPE_FIRE, TYPE_WATER, TYPE_GRASS,
    TYPE_ELECTRIC, TYPE_PSYCHIC, TYPE_ICE, TYPE_DRAGON, TYPE_DARK, TYPE_FAIRY,
};

#define TYPE_COLLECTOR_VAR_BITS 16
STATIC_ASSERT(TYPE_COLLECTOR_TYPE_COUNT == TYPE_COLLECTOR_VAR_BITS + 2, TypeCollectorPrizeBitsFit);

#define TYPE_COLLECTOR_PRIZE       ITEM_BOTTLE_CAP
#define TYPE_COLLECTOR_FINAL_PRIZE ITEM_GOLD_BOTTLE_CAP
#define TYPE_COLLECTOR_FINAL_COUNT 4

u32 TypeCollector_GetType(u32 index)
{
    return index < TYPE_COLLECTOR_TYPE_COUNT ? sTypeCollectorTypes[index] : TYPE_NONE;
}

// Caught species per type, in sTypeCollectorTypes order. Every national entry
// counts once for each of its types; with P_SEPARATE_REGIONAL_FORMS a regional
// form has its own entry, so an Alolan Marowak is Fire and Ghost.
// The quest book asks once per subquest row, 18 times a redraw, and each
// count is a scan of more than 1000 Pokédex entries: the last scan is kept
// for the frame it was made in (caught flags never change mid-frame).
static u8 sTypeCollectorCounts[TYPE_COLLECTOR_TYPE_COUNT];
static u32 sTypeCollectorCountFrame;
static bool8 sTypeCollectorCountValid;

void TypeCollector_CountCaught(u8 *counts)
{
    if (sPrepared.inUse)
    {
        memcpy(counts, sPrepared.typeCounts, sizeof(sPrepared.typeCounts));
        return;
    }
    if (!sTypeCollectorCountValid || sTypeCollectorCountFrame != gMain.vblankCounter1)
    {
        CountCaughtPerType(sTypeCollectorCounts);
        sTypeCollectorCountFrame = gMain.vblankCounter1;
        sTypeCollectorCountValid = TRUE;
    }
    for (u32 i = 0; i < TYPE_COLLECTOR_TYPE_COUNT; i++)
        counts[i] = sTypeCollectorCounts[i];
}

static void CountCaughtPerType(u8 *counts)
{
    for (u32 i = 0; i < TYPE_COLLECTOR_TYPE_COUNT; i++)
        counts[i] = 0;
    AddCaughtPerType(counts, 1, NATIONAL_DEX_COUNT);
}

static void AddCaughtPerType(u8 *counts, u32 first, u32 last)
{
    for (u32 dexNum = first; dexNum <= last; dexNum++)
    {
        u32 species, type1, type2;

        if (!GetSetPokedexFlag(dexNum, FLAG_GET_CAUGHT))
            continue;
        species = NationalPokedexNumToSpecies(dexNum);
        type1 = gSpeciesInfo[species].types[0];
        type2 = gSpeciesInfo[species].types[1];
        for (u32 i = 0; i < TYPE_COLLECTOR_TYPE_COUNT; i++)
        {
            if ((sTypeCollectorTypes[i] == type1 || sTypeCollectorTypes[i] == type2) && counts[i] < 0xFF)
                counts[i]++;
        }
    }
}

static bool32 IsTypePrizeGiven(u32 index)
{
    if (index < TYPE_COLLECTOR_VAR_BITS)
        return (VarGet(VAR_SQ_TYPE_COLLECTOR) >> index) & 1;
    return FlagGet(index == TYPE_COLLECTOR_VAR_BITS ? FLAG_SQ_TYPES_PRIZE_16 : FLAG_SQ_TYPES_PRIZE_17);
}

u32 TypeCollector_CountTypesDone(void)
{
    u8 counts[TYPE_COLLECTOR_TYPE_COUNT];
    u32 done = 0;

    TypeCollector_CountCaught(counts);
    for (u32 i = 0; i < TYPE_COLLECTOR_TYPE_COUNT; i++)
        done += counts[i] >= TYPE_COLLECTOR_GOAL;
    return done;
}

// The first type at the goal whose prize is still to hand over,
// TYPE_COLLECTOR_TYPE_COUNT if none.
static u32 GetTypePrizeDue(void)
{
    u8 counts[TYPE_COLLECTOR_TYPE_COUNT];
    u32 i;

    TypeCollector_CountCaught(counts);
    for (i = 0; i < TYPE_COLLECTOR_TYPE_COUNT; i++)
    {
        if (counts[i] >= TYPE_COLLECTOR_GOAL && !IsTypePrizeGiven(i))
            break;
    }
    return i;
}

static bool32 AreAllTypePrizesGiven(void)
{
    for (u32 i = 0; i < TYPE_COLLECTOR_TYPE_COUNT; i++)
    {
        if (!IsTypePrizeGiven(i))
            return FALSE;
    }
    return TRUE;
}

u32 TypeCollector_GetState(void)
{
    if (!FlagGet(FLAG_SYS_POKEDEX_GET))
        return TYPE_COLLECTOR_STATE_NO_DEX;
    if (!FlagGet(FLAG_SQ_TYPES_TOLD))
        return TYPE_COLLECTOR_STATE_NEW;
    if (FlagGet(FLAG_SQ_TYPES_DONE))
        return TYPE_COLLECTOR_STATE_DONE;
    if (GetTypePrizeDue() < TYPE_COLLECTOR_TYPE_COUNT)
        return TYPE_COLLECTOR_STATE_REWARD;
    if (AreAllTypePrizesGiven())
        return TYPE_COLLECTOR_STATE_FINAL;
    return TYPE_COLLECTOR_STATE_ACTIVE;
}

// Specials for the aide (data/maps/NewBarkTown_Lab_hns/scripts.inc).
void TypeCollector_GetScriptState(void)
{
    gSpecialVar_Result = TypeCollector_GetState();
    if (gSpecialVar_Result == TYPE_COLLECTOR_STATE_REWARD)
    {
        gSpecialVar_0x8004 = GetTypePrizeDue();
        gSpecialVar_0x8005 = TYPE_COLLECTOR_PRIZE;
        gSpecialVar_0x8006 = 1;
        StringCopy(gStringVar1, gTypesInfo[sTypeCollectorTypes[gSpecialVar_0x8004]].name);
    }
    else if (gSpecialVar_Result == TYPE_COLLECTOR_STATE_FINAL)
    {
        gSpecialVar_0x8005 = TYPE_COLLECTOR_FINAL_PRIZE;
        gSpecialVar_0x8006 = TYPE_COLLECTOR_FINAL_COUNT;
    }
}

void TypeCollector_MarkTold(void)
{
    FlagSet(FLAG_SQ_TYPES_TOLD);
}

// VAR_0x8004: the type's index just rewarded.
void TypeCollector_MarkTypeGiven(void)
{
    u32 index = gSpecialVar_0x8004;

    if (index < TYPE_COLLECTOR_VAR_BITS)
        VarSet(VAR_SQ_TYPE_COLLECTOR, VarGet(VAR_SQ_TYPE_COLLECTOR) | (1u << index));
    else if (index == TYPE_COLLECTOR_VAR_BITS)
        FlagSet(FLAG_SQ_TYPES_PRIZE_16);
    else if (index == TYPE_COLLECTOR_VAR_BITS + 1)
        FlagSet(FLAG_SQ_TYPES_PRIZE_17);
}

void TypeCollector_MarkDone(void)
{
    FlagSet(FLAG_SQ_TYPES_DONE);
}

// ---- E: Kurt's Balls (layout in constants/side_quests.h) ----

#define KB_ACCEPTED    (1 << 7)
#define KB_STEPS_SHIFT 8
#define KB_STEPS_MASK  0x7

STATIC_ASSERT(KURT_BALL_COUNT <= KB_STEPS_MASK, KurtBallStepsFit);

// The seven Balls of Kurt's shop (sKurtBallShopItems, shop.c), in the order of
// the quest book's subquests (quests.h): tools/check_quest_prizes.py checks it.
static const u16 sKurtBalls[KURT_BALL_COUNT] =
{
    ITEM_LOVE_BALL, ITEM_LURE_BALL, ITEM_FRIEND_BALL, ITEM_HEAVY_BALL,
    ITEM_MOON_BALL, ITEM_FAST_BALL, ITEM_LEVEL_BALL,
};

// The N-th prize is due at N Balls caught (user, 29/11).
static const struct {
    u16 item;
    u8 count;
} sKurtBallPrizes[KURT_BALL_COUNT] =
{
    { ITEM_BOTTLE_CAP,   1 },
    { ITEM_QUICK_BALL,   5 },
    { ITEM_BOTTLE_CAP,   1 },
    { ITEM_BOTTLE_CAP,   1 },
    { ITEM_PREMIER_BALL, 5 },
    { ITEM_BOTTLE_CAP,   1 },
    { ITEM_DREAM_BALL,   5 }, // the last: Kurt's final prize
};

static bool32 KurtBalls_IsAccepted(void)
{
    return (VarGet(VAR_SQ_KURT_BALLS) & KB_ACCEPTED) != 0;
}

bool32 KurtBalls_IsBallDone(u32 index)
{
    return index < KURT_BALL_COUNT && (VarGet(VAR_SQ_KURT_BALLS) >> index) & 1;
}

u32 KurtBalls_CountDone(void)
{
    u32 count = 0;

    for (u32 i = 0; i < KURT_BALL_COUNT; i++)
        count += KurtBalls_IsBallDone(i);
    return count;
}

u32 KurtBalls_GetStepsGiven(void)
{
    return (VarGet(VAR_SQ_KURT_BALLS) >> KB_STEPS_SHIFT) & KB_STEPS_MASK;
}

u32 KurtBalls_GetState(void)
{
    u32 steps = KurtBalls_GetStepsGiven();
    u32 done = KurtBalls_CountDone();

    if (VarGet(VAR_AZALEA_TOWN_STATE) < KURT_AZALEA_STATE_OPEN)
        return KURT_BALLS_STATE_NOT_READY;
    if (!KurtBalls_IsAccepted())
        return KURT_BALLS_STATE_NEW;
    if (steps >= KURT_BALL_COUNT)
        return KURT_BALLS_STATE_DONE;
    if (done <= steps)
        return KURT_BALLS_STATE_ACTIVE;
    return steps == KURT_BALL_COUNT - 1 ? KURT_BALLS_STATE_FINAL : KURT_BALLS_STATE_REWARD;
}

// From Kurt's yes on: the catches before it were never saved.
static void KurtBalls_OnCatch(const struct SideQuestCatch *caught)
{
    if (!KurtBalls_IsAccepted() || KurtBalls_GetStepsGiven() >= KURT_BALL_COUNT)
        return;
    for (u32 i = 0; i < KURT_BALL_COUNT; i++)
    {
        if (caught->ball == sKurtBalls[i])
            VarSet(VAR_SQ_KURT_BALLS, VarGet(VAR_SQ_KURT_BALLS) | (1 << i));
    }
}

// Specials for Kurt (data/maps/AzaleaTown_KurtsHouse_hns/scripts.inc).
void KurtBalls_GetScriptState(void)
{
    u32 steps = KurtBalls_GetStepsGiven();

    gSpecialVar_Result = KurtBalls_GetState();
    if (steps < KURT_BALL_COUNT)
    {
        gSpecialVar_0x8004 = steps;
        gSpecialVar_0x8005 = sKurtBallPrizes[steps].item;
        gSpecialVar_0x8006 = sKurtBallPrizes[steps].count;
    }
}

void KurtBalls_Accept(void)
{
    VarSet(VAR_SQ_KURT_BALLS, VarGet(VAR_SQ_KURT_BALLS) | KB_ACCEPTED);
}

// VAR_0x8004: the step just handed over. Steps go in order, so this is a
// check, not a choice: a stale 0x8004 can never skip or repeat one.
void KurtBalls_MarkStepGiven(void)
{
    u32 steps = KurtBalls_GetStepsGiven();

    if (gSpecialVar_0x8004 == steps && steps < KURT_BALL_COUNT)
        VarSet(VAR_SQ_KURT_BALLS, (VarGet(VAR_SQ_KURT_BALLS) & ~(KB_STEPS_MASK << KB_STEPS_SHIFT)) | ((steps + 1) << KB_STEPS_SHIFT));
}

// gStringVar1 = the Balls still to use, two to a line and two lines to a page
// ("LOVE BALL, LURE BALL,\nFRIEND BALL, ..."); VAR_RESULT = how many are done.
void KurtBalls_BufferMissing(void)
{
    u8 *str = gStringVar1;
    u32 missing = 0;

    *str = EOS;
    for (u32 i = 0; i < KURT_BALL_COUNT; i++)
    {
        if (KurtBalls_IsBallDone(i))
            continue;
        if (missing > 0)
        {
            *str++ = CHAR_COMMA;
            if (missing % 4 == 0)
            {
                *str++ = CHAR_PROMPT_CLEAR;
            }
            else if (missing % 2 == 0)
            {
                *str++ = CHAR_NEWLINE;
            }
            else
            {
                *str++ = CHAR_SPACE;
            }
        }
        str = StringCopy(str, GetItemName(sKurtBalls[i]));
        missing++;
    }
    *str++ = CHAR_PERIOD;
    *str = EOS;
    gSpecialVar_Result = KurtBalls_CountDone();
}

// ---- H: Unown Report (layout in constants/side_quests.h) ----

#define UR_STEPS_MASK 0x7
#define UR_TOLD       (1 << 3)
#define UR_FINAL_CAP  (1 << 4)

STATIC_ASSERT(UNOWN_REPORT_STEP_COUNT <= UR_STEPS_MASK, UnownReportStepsFit);
STATIC_ASSERT(UNOWN_REPORT_STEP_COUNT * UNOWN_REPORT_STEP_LETTERS == NUM_UNOWN_FORMS, UnownReportStepsCoverAllLetters);

static const struct {
    u16 item;
    u8 count;
} sUnownReportPrizes[UNOWN_REPORT_STEP_COUNT] =
{
    { ITEM_BOTTLE_CAP,      1 },
    { ITEM_BOTTLE_CAP,      1 },
    { ITEM_BOTTLE_CAP,      1 },
    { ITEM_GOLD_BOTTLE_CAP, 1 }, // and the Choice Scarf, in the script
};

u32 UnownReport_GetStepsGiven(void)
{
    return VarGet(VAR_SQ_UNOWN_REPORT) & UR_STEPS_MASK;
}

// The letters the next prize needs; the last step's once every prize is given.
u32 UnownReport_GetGoal(void)
{
    u32 steps = UnownReport_GetStepsGiven();

    if (steps >= UNOWN_REPORT_STEP_COUNT)
        steps = UNOWN_REPORT_STEP_COUNT - 1;
    return (steps + 1) * UNOWN_REPORT_STEP_LETTERS;
}

u32 UnownReport_GetState(void)
{
    u32 steps = UnownReport_GetStepsGiven();

    if (!FlagGet(FLAG_BADGE01_GET))
        return UNOWN_REPORT_STATE_NOT_READY;
    if (!(VarGet(VAR_SQ_UNOWN_REPORT) & UR_TOLD))
        return UNOWN_REPORT_STATE_NEW;
    if (steps >= UNOWN_REPORT_STEP_COUNT)
        return UNOWN_REPORT_STATE_DONE;
    if (SideQuests_CountUnownLetters() < UnownReport_GetGoal())
        return UNOWN_REPORT_STATE_ACTIVE;
    return steps == UNOWN_REPORT_STEP_COUNT - 1 ? UNOWN_REPORT_STATE_FINAL : UNOWN_REPORT_STATE_REWARD;
}

// Specials for the scientist (data/maps/RuinsOfAlph_Lab_hns/scripts.inc).
void UnownReport_GetScriptState(void)
{
    u32 steps = UnownReport_GetStepsGiven();

    gSpecialVar_Result = UnownReport_GetState();
    if (steps < UNOWN_REPORT_STEP_COUNT)
    {
        gSpecialVar_0x8004 = steps;
        gSpecialVar_0x8005 = sUnownReportPrizes[steps].item;
        gSpecialVar_0x8006 = sUnownReportPrizes[steps].count;
    }
    ConvertIntToDecimalStringN(gStringVar1, SideQuests_CountUnownLetters(), STR_CONV_MODE_LEFT_ALIGN, 2);
}

// The last step hands over two items; the first is marked here so that a
// bag full at the second does not give the first twice.
void UnownReport_IsFinalCapGiven(void)
{
    gSpecialVar_Result = (VarGet(VAR_SQ_UNOWN_REPORT) & UR_FINAL_CAP) != 0;
}

void UnownReport_MarkFinalCapGiven(void)
{
    VarSet(VAR_SQ_UNOWN_REPORT, VarGet(VAR_SQ_UNOWN_REPORT) | UR_FINAL_CAP);
}

void UnownReport_MarkTold(void)
{
    VarSet(VAR_SQ_UNOWN_REPORT, VarGet(VAR_SQ_UNOWN_REPORT) | UR_TOLD);
}

// VAR_0x8004: the step just handed over (a check, as in KurtBalls_MarkStepGiven).
void UnownReport_MarkStepGiven(void)
{
    u32 steps = UnownReport_GetStepsGiven();

    if (gSpecialVar_0x8004 == steps && steps < UNOWN_REPORT_STEP_COUNT)
        VarSet(VAR_SQ_UNOWN_REPORT, (VarGet(VAR_SQ_UNOWN_REPORT) & ~UR_STEPS_MASK) | (steps + 1));
}

// ---- I: Egg Survey (layout in constants/side_quests.h) ----

#define ES_COUNT_MASK   0xF
#define ES_STEPS_SHIFT  4
#define ES_STEPS_MASK   0x7
#define ES_ACCEPTED     (1 << 7)

static const struct {
    u8 eggs;
    u16 item;
    u8 count;
} sEggSurveyPrizes[EGG_SURVEY_STEP_COUNT] =
{
    {  1, ITEM_BOTTLE_CAP, 1 },
    {  3, ITEM_BOTTLE_CAP, 1 },
    {  5, ITEM_BOTTLE_CAP, 1 },
    {  7, ITEM_BOTTLE_CAP, 1 },
    { EGG_SURVEY_GOAL, ITEM_OVAL_CHARM, 1 }, // the last: the final prize
};

STATIC_ASSERT(EGG_SURVEY_STEP_COUNT <= ES_STEPS_MASK, EggSurveyStepsFit);
STATIC_ASSERT(EGG_SURVEY_GOAL <= ES_COUNT_MASK, EggSurveyCountFits);

u32 EggSurvey_GetCount(void)
{
    return VarGet(VAR_SQ_EGG_SURVEY) & ES_COUNT_MASK;
}

u32 EggSurvey_GetStepsGiven(void)
{
    return (VarGet(VAR_SQ_EGG_SURVEY) >> ES_STEPS_SHIFT) & ES_STEPS_MASK;
}

// The ShouldEggHatch site of field_control_avatar.c, next to the game stat.
void SideQuests_OnEggHatched(void)
{
    u32 var = VarGet(VAR_SQ_EGG_SURVEY);
    u32 count = var & ES_COUNT_MASK;

    SideQuestMarks_SetDirty();
    if (!(var & ES_ACCEPTED) || count >= EGG_SURVEY_GOAL)
        return;
    VarSet(VAR_SQ_EGG_SURVEY, (var & ~ES_COUNT_MASK) | (count + 1));
}

u32 EggSurvey_GetState(void)
{
    u32 steps = EggSurvey_GetStepsGiven();

    if (!(VarGet(VAR_SQ_EGG_SURVEY) & ES_ACCEPTED))
        return EGG_SURVEY_STATE_NEW;
    if (steps >= EGG_SURVEY_STEP_COUNT)
        return EGG_SURVEY_STATE_DONE;
    if (EggSurvey_GetCount() < sEggSurveyPrizes[steps].eggs)
        return EGG_SURVEY_STATE_ACTIVE;
    return steps == EGG_SURVEY_STEP_COUNT - 1 ? EGG_SURVEY_STATE_FINAL : EGG_SURVEY_STATE_REWARD;
}

// Specials for the grandson (data/maps/Route34_DayCare_hns/scripts.inc).
void EggSurvey_GetScriptState(void)
{
    u32 steps = EggSurvey_GetStepsGiven();

    gSpecialVar_Result = EggSurvey_GetState();
    if (steps < EGG_SURVEY_STEP_COUNT)
    {
        gSpecialVar_0x8004 = steps;
        gSpecialVar_0x8005 = sEggSurveyPrizes[steps].item;
        gSpecialVar_0x8006 = sEggSurveyPrizes[steps].count;
    }
    ConvertIntToDecimalStringN(gStringVar1, EGG_SURVEY_GOAL - EggSurvey_GetCount(), STR_CONV_MODE_LEFT_ALIGN, 2);
}

void EggSurvey_Accept(void)
{
    VarSet(VAR_SQ_EGG_SURVEY, VarGet(VAR_SQ_EGG_SURVEY) | ES_ACCEPTED);
}

// VAR_0x8004: the step just handed over (a check, as in KurtBalls_MarkStepGiven).
void EggSurvey_MarkStepGiven(void)
{
    u32 steps = EggSurvey_GetStepsGiven();

    if (gSpecialVar_0x8004 == steps && steps < EGG_SURVEY_STEP_COUNT)
        VarSet(VAR_SQ_EGG_SURVEY, (VarGet(VAR_SQ_EGG_SURVEY) & ~(ES_STEPS_MASK << ES_STEPS_SHIFT)) | ((steps + 1) << ES_STEPS_SHIFT));
}

// ---- M: Safari Challenge (layout in constants/side_quests.h) ----

#define SW_TARGETS_MASK 0xF
#define SW_ACCEPTED     (1 << 4)
#define SW_PRIZE_GIVEN  (1 << 5)

// One Pokémon per area, the user's pick (29/11) from the area's land slots.
static const struct {
    u16 species;
    u16 map;
} sSafariTargets[SAFARI_TARGET_COUNT] =
{
    { SPECIES_BELDUM,   MAP_FUCHSIA_CITY_SAFARI_ZONE_BEACH_HNS },
    { SPECIES_CASTFORM, MAP_FUCHSIA_CITY_SAFARI_ZONE_BRUSH_HNS },
    { SPECIES_BAGON,    MAP_FUCHSIA_CITY_SAFARI_ZONE_CAVE_HNS },
    { SPECIES_ABSOL,    MAP_FUCHSIA_CITY_SAFARI_ZONE_MOUNTAIN_HNS },
};

u16 SafariWarden_GetTargetSpecies(u32 index)
{
    return index < SAFARI_TARGET_COUNT ? sSafariTargets[index].species : SPECIES_NONE;
}

bool32 SafariWarden_IsTargetDone(u32 index)
{
    return index < SAFARI_TARGET_COUNT && (VarGet(VAR_SQ_SAFARI_WARDEN) >> index) & 1;
}

u32 SafariWarden_CountDone(void)
{
    u32 count = 0;

    for (u32 i = 0; i < SAFARI_TARGET_COUNT; i++)
        count += SafariWarden_IsTargetDone(i);
    return count;
}

u32 SafariWarden_GetState(void)
{
    u32 var = VarGet(VAR_SQ_SAFARI_WARDEN);

    if (!FlagGet(FLAG_DEFEATED_FUCHSIA_GYM))
        return SAFARI_STATE_NOT_READY;
    if (!(var & SW_ACCEPTED))
        return SAFARI_STATE_NEW;
    if (var & SW_PRIZE_GIVEN)
        return SAFARI_STATE_DONE;
    return SafariWarden_CountDone() >= SAFARI_TARGET_COUNT ? SAFARI_STATE_FINAL : SAFARI_STATE_ACTIVE;
}

// From the warden's yes on; the area is where the player stands when the Ball
// closes (a Safari battle starts and ends on the map it began on).
static void SafariWarden_OnCatch(const struct SideQuestCatch *caught)
{
    if (!(VarGet(VAR_SQ_SAFARI_WARDEN) & SW_ACCEPTED))
        return;
    for (u32 i = 0; i < SAFARI_TARGET_COUNT; i++)
    {
        if (caught->species == sSafariTargets[i].species
         && gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(sSafariTargets[i].map)
         && gSaveBlock1Ptr->location.mapNum == MAP_NUM(sSafariTargets[i].map))
            VarSet(VAR_SQ_SAFARI_WARDEN, VarGet(VAR_SQ_SAFARI_WARDEN) | (1 << i));
    }
}

// Specials for the warden (data/maps/FuchsiaCity_SafariZoneEntrance_hns/scripts.inc).
void SafariWarden_GetScriptState(void)
{
    gSpecialVar_Result = SafariWarden_GetState();
    ConvertIntToDecimalStringN(gStringVar1, SafariWarden_CountDone(), STR_CONV_MODE_LEFT_ALIGN, 1);
}

void SafariWarden_Accept(void)
{
    VarSet(VAR_SQ_SAFARI_WARDEN, VarGet(VAR_SQ_SAFARI_WARDEN) | SW_ACCEPTED);
}

void SafariWarden_MarkPrizeGiven(void)
{
    VarSet(VAR_SQ_SAFARI_WARDEN, VarGet(VAR_SQ_SAFARI_WARDEN) | SW_PRIZE_GIVEN);
}

// ---- L: DexNav Census (layout in constants/side_quests.h) ----

#include "data/census_areas.h"

struct CensusArea
{
    const u8 *name;
    u16 candy;
    u8 prize;    // saved bit of "prize collected" (census_areas.h)
    u8 mapCount; // its maps follow those of the areas before it in sCensusMaps
};

#define CENSUS_AREA(name_, size_, prize_, ...) \
    { .name = COMPOUND_STRING(name_), .candy = ITEM_EXP_CANDY_##size_, .prize = prize_, .mapCount = ARRAY_COUNT(((const u16[]){__VA_ARGS__})) },
#define CENSUS_AREA_MAPS(name_, size_, prize_, ...) __VA_ARGS__,

// The areas of both regions, Johto's first.
static const struct CensusArea sCensusAreas[CENSUS_AREA_COUNT] =
{
    CENSUS_JOHTO_AREAS(CENSUS_AREA)
    CENSUS_KANTO_AREAS(CENSUS_AREA)
};

static const u16 sCensusMaps[] =
{
    CENSUS_JOHTO_AREAS(CENSUS_AREA_MAPS)
    CENSUS_KANTO_AREAS(CENSUS_AREA_MAPS)
};

static const struct CensusRegion
{
    u8 first; // in sCensusAreas
    u8 count;
    u16 acceptedFlag;
    u16 doneFlag; // the final prize given
} sCensusRegions[CENSUS_REGION_COUNT] =
{
    [CENSUS_JOHTO] = { 0, CENSUS_JOHTO_COUNT, FLAG_SQ_CENSUS_ACCEPTED, FLAG_SQ_CENSUS_DONE },
    [CENSUS_KANTO] = { CENSUS_JOHTO_COUNT, CENSUS_KANTO_COUNT, FLAG_SQ_CENSUS_KANTO_ACCEPTED, FLAG_SQ_CENSUS_KANTO_DONE },
};

#define CENSUS_NO_HEADER   0xFFFF
#define CENSUS_MASK_WORDS  ((CENSUS_AREA_COUNT + 31) / 32)

// The prize bits past the first census's 18 live in SaveBlock2.
STATIC_ASSERT(CENSUS_AREA_COUNT - CENSUS_FIRST_SAVED_PRIZE <= CENSUS_PRIZE_BYTES * 8, CensusPrizeBitsFit);
STATIC_ASSERT(ARRAY_COUNT(sCensusMaps) <= 0xFF, CensusFirstMapFitsU8);

static EWRAM_DATA u16 sCensusHeaderIds[ARRAY_COUNT(sCensusMaps)] = {0};
static EWRAM_DATA u8 sCensusFirstMap[CENSUS_AREA_COUNT] = {0};
static EWRAM_DATA bool8 sCensusHeadersFound = FALSE;
static EWRAM_DATA u16 sCensusNextHeader = 0;

// The wild header of every map, found once. The species are read from it
// every time, so the census follows the encounter tables, not a list kept here.
// `count`: how many headers to look at, for whoever cannot take a few frames.
static void FindSomeCensusHeaders(u32 count)
{
    u32 first = 0, h;

    if (sCensusHeadersFound)
        return;
    if (sCensusNextHeader == 0)
    {
        for (u32 i = 0; i < CENSUS_AREA_COUNT; i++)
        {
            sCensusFirstMap[i] = first;
            first += sCensusAreas[i].mapCount;
        }
        for (u32 i = 0; i < ARRAY_COUNT(sCensusMaps); i++)
            sCensusHeaderIds[i] = CENSUS_NO_HEADER;
    }
    for (h = sCensusNextHeader; gWildMonHeaders[h].mapGroup != MAP_GROUP(MAP_UNDEFINED); h++)
    {
        if (count-- == 0)
        {
            sCensusNextHeader = h;
            return;
        }
        for (u32 i = 0; i < ARRAY_COUNT(sCensusMaps); i++)
        {
            if (gWildMonHeaders[h].mapGroup == MAP_GROUP(sCensusMaps[i]) && gWildMonHeaders[h].mapNum == MAP_NUM(sCensusMaps[i]))
                sCensusHeaderIds[i] = h;
        }
    }
    sCensusHeadersFound = TRUE;
}

static void FindCensusHeaders(void)
{
    FindSomeCensusHeaders(0xFFFF);
}

// The wild randomizer (an option) changes what each slot gives. MAP BASED
// keeps it fixed per map, area and slot (RandomizeWildEncounter's seed), so
// the census lists what the player really meets there, as wild_encounter.c
// makes it; without MAP BASED every encounter is drawn anew and there is no
// list to complete (Census_IsBlockedByRandomizer, user 29/11, option A).
// The seed takes the floor's map, not the area.
static u32 GetCensusWildSpecies(u32 species, u32 map, enum WildPokemonArea area, u32 slot)
{
#if RANDOMIZER_AVAILABLE
    species = RandomizeWildEncounter(species, MAP_NUM(map), MAP_GROUP(map), area, slot);
#endif
    return species;
}

static bool32 Census_IsBlockedByRandomizer(void)
{
#if RANDOMIZER_AVAILABLE
    return IsWildRandomizerUnseeded();
#else
    return FALSE;
#endif
}

// Looks through every wild species of one of a map's tables that the DexNav lists (grass and
// water, all times of day; fishing, Rock Smash and the hidden ones left out)
// and stops at the first that answers: with `dexNum` the one with that number,
// without it (NATIONAL_DEX_NONE) one that is not caught yet. Dex numbers, as
// completion counts them: a first catch of another form of a listed species
// still finishes the area. `any` is set if the table lists something.
#define CENSUS_TABLES_PER_MAP (TIMES_OF_DAY_COUNT * 2) // grass, then water, of each time of day

static bool32 CensusFindInTable(u32 mapIndex, u32 table, u32 dexNum, bool32 *any)
{
    const struct WildPokemonHeader *header;
    const struct WildPokemonInfo *info;
    bool32 land = table % 2 == 0;
    u32 count = land ? LAND_WILD_COUNT : WATER_WILD_COUNT;

    if (sCensusHeaderIds[mapIndex] == CENSUS_NO_HEADER)
        return FALSE;
    header = &gWildMonHeaders[sCensusHeaderIds[mapIndex]];
    info = land ? header->encounterTypes[table / 2].landMonsInfo : header->encounterTypes[table / 2].waterMonsInfo;
    if (info == NULL)
        return FALSE;
    for (u32 i = 0; i < count; i++)
    {
        u32 mon = GetCensusWildSpecies(info->wildPokemon[i].species, sCensusMaps[mapIndex], land ? WILD_AREA_LAND : WILD_AREA_WATER, i);
        u32 monDexNum;

        if (mon == SPECIES_NONE)
            continue;
        *any = TRUE;
        monDexNum = SpeciesToNationalPokedexNum(mon);
        if (dexNum != NATIONAL_DEX_NONE ? monDexNum == dexNum : !GetSetPokedexFlag(monDexNum, FLAG_GET_CAUGHT))
            return TRUE;
    }
    return FALSE;
}

static bool32 CensusFindInMap(u32 mapIndex, u32 dexNum, bool32 *any)
{
    for (u32 table = 0; table < CENSUS_TABLES_PER_MAP; table++)
    {
        if (CensusFindInTable(mapIndex, table, dexNum, any))
            return TRUE;
    }
    return FALSE;
}

// area: in sCensusAreas (not in its region), here and below.
static bool32 IsSpeciesInCensusArea(u32 area, u32 species)
{
    u32 dexNum = SpeciesToNationalPokedexNum(species);
    bool32 any = FALSE;

    FindCensusHeaders();
    for (u32 i = 0; i < sCensusAreas[area].mapCount; i++)
    {
        if (CensusFindInMap(sCensusFirstMap[area] + i, dexNum, &any))
            return TRUE;
    }
    return FALSE;
}

// Every species of every map caught. FALSE for an area with no species.
static bool32 IsCensusAreaCaught(u32 area)
{
    bool32 any = FALSE;

    FindCensusHeaders();
    for (u32 i = 0; i < sCensusAreas[area].mapCount; i++)
    {
        if (CensusFindInMap(sCensusFirstMap[area] + i, NATIONAL_DEX_NONE, &any))
            return FALSE;
    }
    return any;
}

// Areas done, one bit each. The quest book asks once per subquest row on every
// redraw, and a scan can take longer than a frame: the last one is kept for as
// long as what it was made from is the same - the caught flags, and with the
// randomizer the options and the seed that decide the species. Comparing them
// is cheap, and needs no call from the places that change them (a catch, a
// gift, another save). While the caught flags only grow, an area that was done
// still is: only the others are scanned again, and those stop at the first
// species missing.
struct CensusScanKey
{
    u8 dexCaught[NUM_DEX_FLAG_BYTES];
    struct ChallengeSettings settings;
    u32 randomizerSeed;
    bool8 randomized;
};

static EWRAM_DATA struct CensusScanKey sCensusScanKey = {0};
static EWRAM_DATA u32 sCensusDoneMask[CENSUS_MASK_WORDS] = {0};
static EWRAM_DATA u8 sCensusScanned = 0; // regions whose bits are up to date

// How far ScanCensusPiece is with a region.
static EWRAM_DATA struct
{
    u8 region;
    u8 area; // in the region
    u8 map;  // in the area
    u8 table;
    bool8 any;
} sCensusCursor = {0};

static void UpdateCensusScanKey(void)
{
    struct CensusScanKey *key = &sCensusScanKey;
    const u8 *caught = gSaveBlock1Ptr->dexCaught;
    bool32 randomized = FALSE, sameSpecies;
    u32 seed = 0;

#if RANDOMIZER_AVAILABLE
    if (RandomizerFeatureEnabled(RANDOMIZE_WILD_MON))
    {
        randomized = TRUE;
        seed = GetRandomizerSeed();
    }
#endif
    sameSpecies = key->randomized == randomized && key->randomizerSeed == seed
               && (!randomized || memcmp(&key->settings, &gSaveBlock3Ptr->challengeSettings, sizeof(key->settings)) == 0);
    if (sameSpecies && memcmp(key->dexCaught, caught, sizeof(key->dexCaught)) == 0)
        return;

    for (u32 i = 0; i < NUM_DEX_FLAG_BYTES && sameSpecies; i++)
        sameSpecies = (key->dexCaught[i] & ~caught[i]) == 0;
    if (!sameSpecies)
        memset(sCensusDoneMask, 0, sizeof(sCensusDoneMask));
    sCensusScanned = 0;
    memset(&sCensusCursor, 0, sizeof(sCensusCursor));
    key->randomized = randomized;
    key->randomizerSeed = seed;
    key->settings = gSaveBlock3Ptr->challengeSettings;
    memcpy(key->dexCaught, caught, sizeof(key->dexCaught));
}

// After RefreshCensusDone of the area's region.
static bool32 IsCensusAreaDone(u32 area)
{
    return (sCensusDoneMask[area / 32] >> (area % 32)) & 1;
}

static void RefreshCensusDone(u32 region)
{
    const struct CensusRegion *info = &sCensusRegions[region];

    // Just scanned: comparing the key again for each row adds up to a frame.
    if (sPrepared.inUse && (sCensusScanned & (1 << region)))
        return;
    UpdateCensusScanKey();
    if (sCensusScanned & (1 << region))
        return;
    for (u32 area = info->first; area < info->first + info->count; area++)
    {
        if (!IsCensusAreaDone(area) && IsCensusAreaCaught(area))
            sCensusDoneMask[area / 32] |= 1u << (area % 32);
    }
    sCensusScanned |= 1 << region;
}

// RefreshCensusDone a few tables at a time. TRUE while the region is not done.
static bool32 ScanCensusPiece(u32 region)
{
    const struct CensusRegion *info = &sCensusRegions[region];
    s32 left = CENSUS_PIECE;

    if (!sCensusHeadersFound)
    {
        FindSomeCensusHeaders(CENSUS_HEADER_PIECE);
        return TRUE;
    }
    UpdateCensusScanKey();
    if (sCensusScanned & (1 << region))
        return FALSE;
    if (sCensusCursor.region != region)
    {
        memset(&sCensusCursor, 0, sizeof(sCensusCursor));
        sCensusCursor.region = region;
    }
    while (left > 0)
    {
        u32 area = info->first + sCensusCursor.area;
        bool32 any = sCensusCursor.any, areaOver = TRUE;

        if (sCensusCursor.area >= info->count)
        {
            sCensusScanned |= 1 << region;
            memset(&sCensusCursor, 0, sizeof(sCensusCursor));
            break;
        }
        if (IsCensusAreaDone(area))
        {
            left--;
        }
        else if (sCensusCursor.map >= sCensusAreas[area].mapCount)
        {
            if (any)
                sCensusDoneMask[area / 32] |= 1u << (area % 32);
        }
        else
        {
            left -= sCensusCursor.table % 2 == 0 ? LAND_WILD_COUNT : WATER_WILD_COUNT;
            areaOver = CensusFindInTable(sCensusFirstMap[area] + sCensusCursor.map, sCensusCursor.table, NATIONAL_DEX_NONE, &any);
            sCensusCursor.any = any;
            if (++sCensusCursor.table == CENSUS_TABLES_PER_MAP)
            {
                sCensusCursor.table = 0;
                sCensusCursor.map++;
            }
        }
        if (areaOver)
        {
            sCensusCursor.area++;
            sCensusCursor.map = sCensusCursor.table = 0;
            sCensusCursor.any = FALSE;
        }
    }
    return TRUE;
}

static bool32 IsCensusAreaCollected(u32 area)
{
    u32 prize = sCensusAreas[area].prize;

    if (prize < CENSUS_VAR_BITS)
        return (VarGet(VAR_SQ_DEXNAV_CENSUS) >> prize) & 1;
    if (prize < CENSUS_FIRST_SAVED_PRIZE)
        return FlagGet(prize == CENSUS_VAR_BITS ? FLAG_SQ_CENSUS_PRIZE_16 : FLAG_SQ_CENSUS_PRIZE_17);
    prize -= CENSUS_FIRST_SAVED_PRIZE;
    return (gSaveBlock2Ptr->pokedex.censusPrizes[prize / 8] >> (prize % 8)) & 1;
}

static void SetCensusAreaCollected(u32 area)
{
    u32 prize = sCensusAreas[area].prize;

    if (prize < CENSUS_VAR_BITS)
    {
        VarSet(VAR_SQ_DEXNAV_CENSUS, VarGet(VAR_SQ_DEXNAV_CENSUS) | (1 << prize));
    }
    else if (prize < CENSUS_FIRST_SAVED_PRIZE)
    {
        FlagSet(prize == CENSUS_VAR_BITS ? FLAG_SQ_CENSUS_PRIZE_16 : FLAG_SQ_CENSUS_PRIZE_17);
    }
    else
    {
        prize -= CENSUS_FIRST_SAVED_PRIZE;
        gSaveBlock2Ptr->pokedex.censusPrizes[prize / 8] |= 1 << (prize % 8);
    }
}

// The functions below take a region and an index inside it: the row of the
// region's list in census_areas.h, and of the quest book's subquests.
u32 Census_GetAreaCount(u32 region)
{
    return sCensusRegions[region].count;
}

bool32 Census_IsAreaDone(u32 region, u32 index)
{
    if (index >= sCensusRegions[region].count)
        return FALSE;
    // Without MAP BASED there is no fixed list: every scan would draw new
    // species and a lucky one would tick an area. Only the collected ones stay.
    if (Census_IsBlockedByRandomizer())
        return Census_IsAreaCollected(region, index);
    RefreshCensusDone(region);
    return IsCensusAreaDone(sCensusRegions[region].first + index);
}

bool32 Census_IsAreaCollected(u32 region, u32 index)
{
    return index < sCensusRegions[region].count && IsCensusAreaCollected(sCensusRegions[region].first + index);
}

u32 Census_CountCollected(u32 region)
{
    u32 count = 0;

    for (u32 i = 0; i < sCensusRegions[region].count; i++)
        count += Census_IsAreaCollected(region, i);
    return count;
}

// Complete and not collected yet: what Al owes the player.
static bool32 IsCensusAreaPending(u32 area)
{
    return IsCensusAreaDone(area) && !IsCensusAreaCollected(area);
}

u32 Census_CountPending(u32 region)
{
    const struct CensusRegion *info = &sCensusRegions[region];
    u32 count = 0;

    RefreshCensusDone(region);
    for (u32 area = info->first; area < info->first + info->count; area++)
        count += IsCensusAreaPending(area);
    return count;
}

static bool32 IsCensusRegionOpen(u32 region)
{
    if (region == CENSUS_KANTO && !FlagGet(FLAG_IS_CHAMPION))
        return FALSE;
    return FlagGet(FLAG_SYS_POKEDEX_GET) && VarGet(VAR_NEWBARKTOWN_LABSTATE) >= JOHTO_DEX_LAB_STATE;
}

u32 Census_GetState(u32 region)
{
    const struct CensusRegion *info = &sCensusRegions[region];
    bool32 finished;

    if (!IsCensusRegionOpen(region))
        return CENSUS_STATE_NOT_READY;
    finished = FlagGet(info->doneFlag);
    // Before the offer too: Al explains instead of giving a task that cannot end.
    if (Census_IsBlockedByRandomizer())
        return finished ? CENSUS_STATE_DONE : CENSUS_STATE_RANDOM;
    if (!FlagGet(info->acceptedFlag))
        return CENSUS_STATE_NEW;
    switch (Census_CountPending(region))
    {
    case 0:
        break;
    case 1:
        return CENSUS_STATE_REWARD;
    default:
        return CENSUS_STATE_REWARDS;
    }
    if (Census_CountCollected(region) < info->count)
        return CENSUS_STATE_ACTIVE;
    // Whoever closed the census of 18 routes has the final prize already: the
    // areas added since pay their own prizes, not that one again (user 22/12).
    return finished ? CENSUS_STATE_DONE : CENSUS_STATE_FINAL;
}

// The next piece of what a quest's state takes, from 0 on (see sPrepared).
// FALSE when there is none left: the quest can be read.
bool32 SideQuests_PreparePiece(u32 quest, u32 piece)
{
    u32 region = CENSUS_JOHTO, first;

    switch (quest)
    {
    case QUEST_JOHTO_DEX:
        if (piece != 0)
            return FALSE;
        sPrepared.johtoCaught = JohtoDex_GetCaught();
        return TRUE;
    case QUEST_TYPE_COLLECTOR:
        first = 1 + piece * TYPE_COLLECTOR_PIECE;
        if (first > NATIONAL_DEX_COUNT)
            return FALSE;
        if (piece == 0)
            memset(sPrepared.typeCounts, 0, sizeof(sPrepared.typeCounts));
        AddCaughtPerType(sPrepared.typeCounts, first, min(first + TYPE_COLLECTOR_PIECE - 1, NATIONAL_DEX_COUNT));
        return TRUE;
    case QUEST_DEXNAV_KANTO:
        region = CENSUS_KANTO;
        // fallthrough
    case QUEST_DEXNAV_CENSUS:
        // Where Census_GetState reads the areas too.
        if (!IsCensusRegionOpen(region) || Census_IsBlockedByRandomizer() || !FlagGet(sCensusRegions[region].acceptedFlag))
        {
            UpdateCensusScanKey(); // RefreshCensusDone skips this while the quest is copied
            return FALSE;
        }
        return ScanCensusPiece(region);
    }
    return FALSE;
}

void SideQuests_UsePrepared(bool32 use)
{
    sPrepared.inUse = use;
}

// The census Al's script is about. Zero is Johto.
static EWRAM_DATA u8 sCensusScriptRegion = CENSUS_JOHTO;

// How much Al has to say about a census: the higher one is talked about.
static u32 GetCensusStateRank(u32 state)
{
    switch (state)
    {
    case CENSUS_STATE_REWARD:
    case CENSUS_STATE_REWARDS:
    case CENSUS_STATE_FINAL:
        return 4;
    case CENSUS_STATE_NEW:
        return 3;
    case CENSUS_STATE_ACTIVE:
    case CENSUS_STATE_RANDOM:
        return 2;
    case CENSUS_STATE_DONE:
        return 1;
    default: // CENSUS_STATE_NOT_READY
        return 0;
    }
}

// At the start of every talk, and again after a region's prizes are all
// handed over. Johto wins a tie, so its offer always comes before Kanto's,
// except with both closed: Kanto's last line is about the two of them.
void Census_SelectRegion(void)
{
    u32 johto = Census_GetState(CENSUS_JOHTO);
    u32 kanto = Census_GetState(CENSUS_KANTO);
    bool32 pickKanto = GetCensusStateRank(kanto) > GetCensusStateRank(johto)
                    || (kanto == CENSUS_STATE_DONE && johto == CENSUS_STATE_DONE);

    sCensusScriptRegion = pickKanto ? CENSUS_KANTO : CENSUS_JOHTO;
}

// Once Johto's offer is answered or its prizes are handed over, the same talk
// goes on to Kanto if it has something: its offer does not wait on Johto's
// census (user 22/12). VAR_RESULT = Kanto's state, or NOT_READY to stop.
void Census_SelectKanto(void)
{
    u32 state = CENSUS_STATE_NOT_READY;

    if (sCensusScriptRegion == CENSUS_JOHTO)
        state = Census_GetState(CENSUS_KANTO);
    if (state == CENSUS_STATE_NEW || state == CENSUS_STATE_REWARD
     || state == CENSUS_STATE_REWARDS || state == CENSUS_STATE_FINAL)
        sCensusScriptRegion = CENSUS_KANTO;
    else
        state = CENSUS_STATE_NOT_READY;
    gSpecialVar_Result = state;
    gSpecialVar_0x8006 = sCensusScriptRegion;
}

// VAR_0x8006 = the region, for the lines that differ.
void Census_GetScriptState(void)
{
    gSpecialVar_Result = Census_GetState(sCensusScriptRegion);
    gSpecialVar_0x8006 = sCensusScriptRegion;
    gSpecialVar_0x8004 = Census_CountPending(sCensusScriptRegion);
    ConvertIntToDecimalStringN(gStringVar1, Census_CountCollected(sCensusScriptRegion), STR_CONV_MODE_LEFT_ALIGN, 2);
}

void Census_Accept(void)
{
    FlagSet(sCensusRegions[sCensusScriptRegion].acceptedFlag);
}

// ---- Prizes handed out together (Al, Cody and Cara; #298) ----
//
// Everything waiting is given in one go, here and not by the script, and the
// script only tells it: one message per item (Al) or one for all (Cody and
// Cara), instead of a giveitem per area. An area or a route is the unit: the bag
// takes all of its prize or none of it, and what does not fit stays waiting.

#define CLAIMED_ITEMS_MAX 24 // different items told at once: Cody's 20 routes and their caps
#define CLAIM_ITEMS_PER_PRIZE 3

static EWRAM_DATA struct ItemSlot sClaimedItems[CLAIMED_ITEMS_MAX] = {0};
static EWRAM_DATA u8 sClaimedCount = 0;
static EWRAM_DATA u8 sClaimedTold = 0;

static void ClearClaimedItems(void)
{
    sClaimedCount = 0;
    sClaimedTold = 0;
}

static void NoteClaimedItem(u16 item)
{
    for (u32 i = 0; i < sClaimedCount; i++)
    {
        if (sClaimedItems[i].itemId == item)
        {
            sClaimedItems[i].quantity++;
            return;
        }
    }
    sClaimedItems[sClaimedCount].itemId = item;
    sClaimedItems[sClaimedCount].quantity = 1;
    sClaimedCount++;
}

// giveitem turns a prize into another item with the field item randomizer
// (Std_ObtainItem), and so does this: PeekObtainedItem says which one before
// anything is spent, TakeObtainedItem spends the CHAOS roll it left.
static u16 GetGivenPrize(u16 item)
{
#if RANDOMIZER_AVAILABLE
    return PeekObtainedItem(item);
#else
    return item;
#endif
}

// One area's or route's prize, all or nothing: the items are added one after
// the other, so two that need a slot each in a pocket with one left are seen
// (CheckBagHasSpace checks one item at a time), and taken out again if one
// does not fit. The items added are kept, not asked for again: what comes out
// has to be what went in.
static bool32 GivePrizeTogether(const u16 *items, u32 count)
{
    u16 given[CLAIM_ITEMS_PER_PRIZE];
    u32 added;

    for (added = 0; added < count; added++)
    {
        given[added] = GetGivenPrize(items[added]);
        if (!AddBagItem(given[added], 1))
        {
            while (added > 0)
                RemoveBagItem(given[--added], 1);
            return FALSE;
        }
    }
    for (u32 i = 0; i < count; i++)
    {
#if RANDOMIZER_AVAILABLE
        TakeObtainedItem(items[i]);
#endif
        NoteClaimedItem(given[i]);
    }
    return TRUE;
}

// Room in the list for one more prize, whatever the randomizer makes of it.
// Without it the script tells what is there and claims again.
static bool32 CanNoteAnotherPrize(void)
{
    return sClaimedCount + CLAIM_ITEMS_PER_PRIZE <= CLAIMED_ITEMS_MAX;
}

// Al's messages: the next item given, in VAR_0x8000 and VAR_0x8001, for
// EventScript_ObtainItemMessage, which is told it fit (VAR_0x8007).
// VAR_RESULT = FALSE when they are all told.
void SideQuests_NextClaimedItem(void)
{
    gSpecialVar_Result = sClaimedTold < sClaimedCount;
    if (!gSpecialVar_Result)
        return;
    gSpecialVar_0x8000 = sClaimedItems[sClaimedTold].itemId;
    gSpecialVar_0x8001 = sClaimedItems[sClaimedTold].quantity;
    gSpecialVar_0x8006 = gSpecialVar_0x8000; // showitemdescription, as in Std_ObtainItem
    gSpecialVar_0x8007 = TRUE;
    sClaimedTold++;
}

#define CLAIMED_LINE_WIDTH 208

// Cody's and Cara's message, in STR_VAR_4: "Obtained X, 2 Ys and Z!". An item
// is never split between two lines, and every two lines the box is cleared.
void SideQuests_BufferClaimedItems(void)
{
    u8 word[ITEM_NAME_PLURAL_LENGTH + 16];
    u8 *dest = StringCopy(gStringVar4, COMPOUND_STRING("Obtained"));
    u32 width = GetStringWidth(FONT_NORMAL, gStringVar4, 0);
    u32 lines = 1;

    for (u32 i = 0; i < sClaimedCount; i++)
    {
        u32 quantity = sClaimedItems[i].quantity, wordWidth;
        bool32 isLast = i + 1 == sClaimedCount;
        u8 *end = word;

        if (isLast && i > 0)
            end = StringCopy(end, COMPOUND_STRING("and "));
        if (quantity > 1)
        {
            end = ConvertIntToDecimalStringN(end, quantity, STR_CONV_MODE_LEFT_ALIGN, 3);
            *end++ = CHAR_SPACE;
        }
        end = CopyItemNameHandlePlural(sClaimedItems[i].itemId, end, quantity);
        if (isLast)
            StringCopy(end, COMPOUND_STRING("!"));
        else if (i + 2 < sClaimedCount)
            StringCopy(end, COMPOUND_STRING(","));

        wordWidth = GetStringWidth(FONT_NORMAL, word, 0);
        if (width + GetGlyphWidth(CHAR_SPACE, FALSE, FONT_NORMAL) + wordWidth > CLAIMED_LINE_WIDTH)
        {
            *dest++ = lines % 2 == 0 ? CHAR_PROMPT_CLEAR : CHAR_NEWLINE;
            lines++;
            width = wordWidth;
        }
        else
        {
            *dest++ = CHAR_SPACE;
            width += GetGlyphWidth(CHAR_SPACE, FALSE, FONT_NORMAL) + wordWidth;
        }
        dest = StringCopy(dest, word);
    }
}

// Every area waiting, lowest first, so the Gold Bottle Cap of every sixth
// prize stays tied to the count of prizes collected in the region: a candy and
// a Bottle Cap each. An area is marked as its prize enters the bag.
// VAR_RESULT = CENSUS_CLAIM_*.
void Census_Claim(void)
{
    const struct CensusRegion *info = &sCensusRegions[sCensusScriptRegion];

    ClearClaimedItems();
    gSpecialVar_Result = CENSUS_CLAIM_NONE;
    RefreshCensusDone(sCensusScriptRegion);
    for (u32 area = info->first; area < info->first + info->count && CanNoteAnotherPrize(); area++)
    {
        u16 items[CLAIM_ITEMS_PER_PRIZE];
        u32 count = 0;

        if (!IsCensusAreaPending(area))
            continue;
        items[count++] = sCensusAreas[area].candy;
        items[count++] = ITEM_BOTTLE_CAP;
        if ((Census_CountCollected(sCensusScriptRegion) + 1) % CENSUS_GOLD_EVERY == 0)
            items[count++] = ITEM_GOLD_BOTTLE_CAP;
        if (!GivePrizeTogether(items, count))
        {
            if (gSpecialVar_Result == CENSUS_CLAIM_NONE)
                gSpecialVar_Result = CENSUS_CLAIM_NO_ROOM;
            return;
        }
        SetCensusAreaCollected(area);
        gSpecialVar_Result = CENSUS_CLAIM_OK;
    }
}

// The starter that stayed on Elm's table: Silver takes the one after the
// player's (NewBarkTown_Lab_EventScript_PoliceEpisode hides its ball), so it is
// the one before. VAR_STARTER_MON 0/1/2 = Chikorita/Cyndaquil/Totodile.
static const u16 sCensusStarters[3] = { SPECIES_CHIKORITA, SPECIES_CYNDAQUIL, SPECIES_TOTODILE };

static u32 GetCensusStarterIndex(void)
{
    return (VarGet(VAR_STARTER_MON) + 2) % 3;
}

// A Gold Bottle Cap goes with the Pokémon, and the script gives it after: the
// room for it is checked here, before anything is handed over. The Ace
// Trainers' final uses it too.
void Census_CanGiveFinal(void)
{
    gSpecialVar_Result = CheckBagHasSpace(GetGivenPrize(ITEM_GOLD_BOTTLE_CAP), 1);
}

// Johto: the third starter, from the ball Elm kept. Kanto: the partner
// Pikachu (user, dexnav-census phase 2). Lv. 5, with a chance of being shiny
// like any Pokémon. Randomized like every gift Pokémon.
// VAR_RESULT = MON_GIVEN_TO_PARTY / _TO_PC / MON_CANT_GIVE; STR_VAR_1 and
// VAR_TEMP_TRANSFERRED_SPECIES for Common_EventScript_GiftMon.
void Census_GiveFinal(void)
{
    struct Pokemon mon;
    bool32 johto = sCensusScriptRegion == CENSUS_JOHTO;
    u32 starter = GetCensusStarterIndex();
    u16 species = johto ? sCensusStarters[starter] : SPECIES_PIKACHU_STARTER;

#if RANDOMIZER_AVAILABLE
    if (RandomizerFeatureEnabled(RANDOMIZE_FIXED_MON))
        species = RandomizeMon(RANDOMIZER_REASON_FIXED_ENCOUNTER, GetRandomizerOption(RANDOMIZER_OPTION_SPECIES_MODE), Random32(), species);
#endif
    VarSet(VAR_TEMP_TRANSFERRED_SPECIES, species);
    StringCopy(gStringVar1, GetSpeciesName(species));
    CreateRandomMon(&mon, species, 5);
    gSpecialVar_Result = GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
    if (gSpecialVar_Result == MON_CANT_GIVE)
        return;
    FlagSet(sCensusRegions[sCensusScriptRegion].doneFlag);
    if (!johto)
        return;
    // The ball leaves Elm's table for good (the lab reads the flag on entry).
    switch (starter)
    {
    case 0:
        FlagSet(FLAG_HIDE_CHIKORITABALL);
        break;
    case 1:
        FlagSet(FLAG_HIDE_CYNDAQUILBALL);
        break;
    default:
        FlagSet(FLAG_HIDE_TOTODILEBALL);
        break;
    }
}

// The call comes at the next step after a catch (a battle cannot be
// interrupted): the species was kept by the catch, and the areas it completed
// are the ones that have it, are complete now and are not collected. Species
// caught before do not count: only a new Pokédex entry can finish an area.
// Returns how many, with the first `max` in `areas`.
static u32 GetCensusCalledAreas(u8 *areas, u32 max)
{
    u32 species = VarGet(VAR_SQ_DEXNAV_CALL), count = 0;

    if (species == SPECIES_NONE)
        return 0;
    for (u32 region = 0; region < CENSUS_REGION_COUNT; region++)
    {
        const struct CensusRegion *info = &sCensusRegions[region];

        if (!FlagGet(info->acceptedFlag))
            continue;
        RefreshCensusDone(region);
        for (u32 area = info->first; area < info->first + info->count; area++)
        {
            if (!IsCensusAreaPending(area) || !IsSpeciesInCensusArea(area, species))
                continue;
            if (count < max)
                areas[count] = area;
            count++;
        }
    }
    return count;
}

// The step stops only for a call that has areas to tell: a species caught in
// an area still incomplete is forgotten here, so it does not take the step's
// Safari count, contest timer or match call.
bool32 Census_ShouldCall(void)
{
    if (VarGet(VAR_SQ_DEXNAV_CALL) == SPECIES_NONE)
        return FALSE;
    if (!Census_IsBlockedByRandomizer() && GetCensusCalledAreas(NULL, 0) != 0)
        return TRUE;
    VarSet(VAR_SQ_DEXNAV_CALL, SPECIES_NONE);
    return FALSE;
}

#define CENSUS_CALL_NAMES 3
// The call's window is 224 px and its text starts at x = 32 (match_call.c):
// 192 px, less the "!" after the names (4) and the arrow after it (8).
#define CENSUS_CALL_WIDTH 180

// For the call: STR_VAR_1 = "Route 30", "Route 30 and Union Cave", "Route 30,
// Route 31 and Route 32", or "4 areas" past three or past the line's width.
// VAR_RESULT = how many the call is about; the species is forgotten.
void Census_BufferCalledRoutes(void)
{
    u8 areas[CENSUS_CALL_NAMES];
    u32 count = GetCensusCalledAreas(areas, CENSUS_CALL_NAMES);

    VarSet(VAR_SQ_DEXNAV_CALL, SPECIES_NONE);
    gSpecialVar_Result = count;
    gStringVar1[0] = EOS; // still holds the prize count from Census_GetScriptState
    for (u32 n = 0; n < count && count <= CENSUS_CALL_NAMES; n++)
    {
        if (n > 0)
            StringAppend(gStringVar1, n == count - 1 ? COMPOUND_STRING(" and ") : COMPOUND_STRING(", "));
        StringAppend(gStringVar1, sCensusAreas[areas[n]].name);
    }
    if (count > CENSUS_CALL_NAMES || GetStringWidth(FONT_NORMAL, gStringVar1, 0) > CENSUS_CALL_WIDTH)
    {
        ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 2);
        StringAppend(gStringVar1, COMPOUND_STRING(" areas"));
    }
}

// The Pokégear picks Al's message by flag (pokenav_match_call_data.c): the
// flag is made to say whether prizes are waiting right before it reads it.
void Census_RefreshDueFlag(void)
{
    bool32 due = FALSE, allDone = TRUE, any = FALSE;

    for (u32 region = 0; region < CENSUS_REGION_COUNT && !Census_IsBlockedByRandomizer(); region++)
    {
        u32 state;

        if (!FlagGet(sCensusRegions[region].acceptedFlag))
            continue;
        state = Census_GetState(region);
        any = TRUE;
        due |= state == CENSUS_STATE_FINAL || Census_CountPending(region) > 0;
        allDone &= state == CENSUS_STATE_DONE;
    }
    if (due)
        FlagSet(FLAG_SQ_CENSUS_DUE);
    else
        FlagClear(FLAG_SQ_CENSUS_DUE);
    if (any && allDone)
        FlagSet(FLAG_SQ_CENSUS_ALL_DONE);
    else
        FlagClear(FLAG_SQ_CENSUS_ALL_DONE);
}

static void Census_OnCatch(const struct SideQuestCatch *caught)
{
    if (!caught->newDexEntry)
        return;
    // Only a species that is in an area's list can have finished it.
    for (u32 region = 0; region < CENSUS_REGION_COUNT; region++)
    {
        const struct CensusRegion *info = &sCensusRegions[region];

        if (!FlagGet(info->acceptedFlag))
            continue;
        for (u32 area = info->first; area < info->first + info->count; area++)
        {
            if (IsSpeciesInCensusArea(area, caught->species))
            {
                VarSet(VAR_SQ_DEXNAV_CALL, caught->species);
                return;
            }
        }
    }
}

// ---- K: Ace Trainers (layout in constants/side_quests.h) ----

#include "data/ace_trainer_routes.h"

STATIC_ASSERT(ARRAY_COUNT(sAceRouteTrainers) < 256, AceRouteFirstFitsU8);
STATIC_ASSERT(FLAG_SQ_ACE_PRIZE_START + ACE_ROUTE_COUNT - 1 <= ACE_TRAINER_FLAGS_END, AcePrizeFlagsFit);
STATIC_ASSERT(ACE_ROUTE_COUNT < 63, AceCallRouteFitsSixBits);
STATIC_ASSERT(ACE_JOHTO_COUNT % ACE_JOHTO_CAP_EVERY == 0 && (ACE_ROUTE_COUNT - ACE_JOHTO_COUNT) % ACE_KANTO_CAP_EVERY == 0, AceCapsDivideTheRoutes);
STATIC_ASSERT(ACE_JOHTO_COUNT == 20, AceJohtoRoutesMatchTheTable); // tools/gen_ace_trainer_routes.py

#define ACE_CALL_BITS 6
#define ACE_CALL_MASK ((1 << ACE_CALL_BITS) - 1)

// One prize per route, in sAceRouteNumbers order (user 30/11): the items the
// game does not give anywhere else, then second copies of useful ones.
static const u16 sAcePrizes[ACE_ROUTE_COUNT] =
{
    // Johto: 26, 27, 30-47
    ITEM_TERRAIN_EXTENDER, ITEM_PUNCHING_GLOVE, ITEM_MUSCLE_BAND, ITEM_WIDE_LENS,
    ITEM_METRONOME, ITEM_BINDING_BAND, ITEM_SHED_SHELL, ITEM_POWER_HERB,
    ITEM_FLAME_ORB, ITEM_TOXIC_ORB, ITEM_AIR_BALLOON, ITEM_RED_CARD,
    ITEM_EJECT_BUTTON, ITEM_EJECT_PACK, ITEM_SAFETY_GOGGLES, ITEM_PROTECTIVE_PADS,
    ITEM_UTILITY_UMBRELLA, ITEM_THROAT_SPRAY, ITEM_BLUNDER_POLICY, ITEM_ROOM_SERVICE,
    // Kanto: 1, 3, 4, 6, 8-15, 17-21, 25
    ITEM_COVERT_CLOAK, ITEM_ABILITY_SHIELD, ITEM_BOOSTER_ENERGY, ITEM_HEAVY_DUTY_BOOTS,
    ITEM_ROCKY_HELMET, ITEM_WEAKNESS_POLICY, ITEM_LEFTOVERS, ITEM_LIFE_ORB,
    ITEM_CHOICE_SPECS, ITEM_CHOICE_SCARF, ITEM_FOCUS_SASH, ITEM_EXPERT_BELT,
    ITEM_LIGHT_CLAY, ITEM_BLACK_SLUDGE, ITEM_ASSAULT_VEST, ITEM_EVIOLITE,
    ITEM_CHOICE_BAND, ITEM_LOADED_DICE,
};

// The route a trainer stands on, or ACE_ROUTE_COUNT. Rematch ids are not in
// the table: only the first win against a trainer counts (its base flag).
static u32 GetAceRouteOfTrainer(u32 trainerId)
{
    for (u32 i = 0; i < ACE_ROUTE_COUNT; i++)
    {
        for (u32 t = sAceRouteFirst[i]; t < sAceRouteFirst[i + 1]; t++)
        {
            if (sAceRouteTrainers[t] == trainerId)
                return i;
        }
    }
    return ACE_ROUTE_COUNT;
}

static u32 CountAceRouteLeft(u32 index)
{
    u32 left = 0;

    for (u32 t = sAceRouteFirst[index]; t < sAceRouteFirst[index + 1]; t++)
        left += !HasTrainerBeenFought(sAceRouteTrainers[t]);
    return left;
}

bool32 AceTrainers_IsRouteDone(u32 index)
{
    return index < ACE_ROUTE_COUNT && CountAceRouteLeft(index) == 0;
}

bool32 AceTrainers_IsRouteCollected(u32 index)
{
    return index < ACE_ROUTE_COUNT && FlagGet(FLAG_SQ_ACE_PRIZE_START + index);
}

static bool32 IsAceRoutePending(u32 index)
{
    return AceTrainers_IsRouteDone(index) && !AceTrainers_IsRouteCollected(index);
}

static const struct AceRegion
{
    u8 first; // route index
    u8 count;
    u8 capEvery;
    u16 acceptedFlag;
    u16 finalFlag; // the final Pokemon given
    u16 dueFlag;
    u16 species;
} sAceRegions[ACE_REGION_COUNT] =
{
    [ACE_JOHTO] = { 0, ACE_JOHTO_COUNT, ACE_JOHTO_CAP_EVERY, FLAG_SQ_ACE_ACCEPTED, FLAG_SQ_ACE_JOHTO_FINAL, FLAG_SQ_ACE_DUE, SPECIES_LARVITAR },
    [ACE_KANTO] = { ACE_JOHTO_COUNT, ACE_ROUTE_COUNT - ACE_JOHTO_COUNT, ACE_KANTO_CAP_EVERY, FLAG_SQ_ACE_KANTO_ACCEPTED, FLAG_SQ_ACE_KANTO_FINAL, FLAG_SQ_ACE_KANTO_DUE, SPECIES_DRATINI },
};

static u32 GetAceRouteRegion(u32 index)
{
    return index < ACE_JOHTO_COUNT ? ACE_JOHTO : ACE_KANTO;
}

u32 AceTrainers_CountTrainersLeft(u32 region)
{
    const struct AceRegion *info = &sAceRegions[region];
    u32 left = 0;

    for (u32 i = info->first; i < info->first + info->count; i++)
        left += CountAceRouteLeft(i);
    return left;
}

u32 AceTrainers_CountCollected(u32 region)
{
    const struct AceRegion *info = &sAceRegions[region];
    u32 count = 0;

    for (u32 i = info->first; i < info->first + info->count; i++)
        count += AceTrainers_IsRouteCollected(i);
    return count;
}

u32 AceTrainers_CountPending(u32 region)
{
    const struct AceRegion *info = &sAceRegions[region];
    u32 count = 0;

    for (u32 i = info->first; i < info->first + info->count; i++)
        count += IsAceRoutePending(i);
    return count;
}

u32 AceTrainers_GetState(u32 region)
{
    const struct AceRegion *info = &sAceRegions[region];

    if (!FlagGet(FLAG_SYS_POKENAV_GET))
        return ACE_STATE_NOT_READY;
    if (!FlagGet(info->acceptedFlag))
        return ACE_STATE_NEW;
    if (AceTrainers_CountCollected(region) >= info->count)
        return FlagGet(info->finalFlag) ? ACE_STATE_DONE : ACE_STATE_FINAL;
    return AceTrainers_CountPending(region) > 0 ? ACE_STATE_REWARD : ACE_STATE_ACTIVE;
}

// The specials below take the region from VAR_0x800A, set by the Ace
// Trainer's script.
void AceTrainers_GetScriptState(void)
{
    u32 region = gSpecialVar_0x800A;
    u32 left = AceTrainers_CountTrainersLeft(region);

    gSpecialVar_Result = AceTrainers_GetState(region);
    gSpecialVar_0x8004 = AceTrainers_CountPending(region);
    gSpecialVar_0x8005 = left; // "1 TRAINER" has its own line
    ConvertIntToDecimalStringN(gStringVar1, left, STR_CONV_MODE_LEFT_ALIGN, 3);
}

void AceTrainers_Accept(void)
{
    FlagSet(sAceRegions[gSpecialVar_0x800A].acceptedFlag);
    // Trainers beaten before do count (retroactive), but the call is only for
    // a route finished from now on.
    VarSet(VAR_SQ_ACE_CALL, 0);
}

// The region's last Pokemon: Lv. 5 and always shiny (user, dexnav-census
// phase 3), randomized like every gift Pokemon. VAR_RESULT, STR_VAR_1 and
// VAR_TEMP_TRANSFERRED_SPECIES as Census_GiveFinal.
void AceTrainers_GiveFinal(void)
{
    const struct AceRegion *info = &sAceRegions[gSpecialVar_0x800A];
    struct Pokemon mon;
    bool32 isShiny = TRUE;
    u16 species = info->species;

#if RANDOMIZER_AVAILABLE
    if (RandomizerFeatureEnabled(RANDOMIZE_FIXED_MON))
        species = RandomizeMon(RANDOMIZER_REASON_FIXED_ENCOUNTER, GetRandomizerOption(RANDOMIZER_OPTION_SPECIES_MODE), Random32(), species);
#endif
    VarSet(VAR_TEMP_TRANSFERRED_SPECIES, species);
    StringCopy(gStringVar1, GetSpeciesName(species));
    CreateRandomMon(&mon, species, 5);
    SetMonData(&mon, MON_DATA_IS_SHINY, &isShiny);
    gSpecialVar_Result = GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
    if (gSpecialVar_Result != MON_CANT_GIVE)
        FlagSet(info->finalFlag);
}

static void BufferAceRoute(u8 *dest, u32 index)
{
    dest = StringCopy(dest, COMPOUND_STRING("Route "));
    ConvertIntToDecimalStringN(dest, sAceRouteNumbers[index], STR_CONV_MODE_LEFT_ALIGN, 2);
}

// Every route waiting in the region of VAR_0x800A, in order: its item, and a
// Bottle Cap every few prizes. VAR_RESULT = ACE_CLAIM_*, as Census_Claim.
void AceTrainers_Claim(void)
{
    u32 region = gSpecialVar_0x800A;
    const struct AceRegion *info = &sAceRegions[region];

    ClearClaimedItems();
    gSpecialVar_Result = ACE_CLAIM_NONE;
    for (u32 route = info->first; route < info->first + info->count && CanNoteAnotherPrize(); route++)
    {
        u16 items[CLAIM_ITEMS_PER_PRIZE];
        u32 count = 0;

        if (!IsAceRoutePending(route))
            continue;
        items[count++] = sAcePrizes[route];
        if ((AceTrainers_CountCollected(region) + 1) % info->capEvery == 0)
            items[count++] = ITEM_BOTTLE_CAP;
        if (!GivePrizeTogether(items, count))
        {
            if (gSpecialVar_Result == ACE_CLAIM_NONE)
                gSpecialVar_Result = ACE_CLAIM_NO_ROOM;
            return;
        }
        FlagSet(FLAG_SQ_ACE_PRIZE_START + route);
        gSpecialVar_Result = ACE_CLAIM_OK;
    }
}

#define ACE_CALL_SLOTS 2 // 6-bit slots in the 16-bit var

// Adds a route to the pending call, lowest slot first, once. A call still
// waiting is kept: a trainer can spot the player on the step that would have
// made it (CheckForTrainersWantingBattle runs before the step scripts), and
// that second battle must not erase the first route. Past two routes the
// extra one gets no call (its prize stays in the book and the Pokégear).
static void AddAceCallRoute(u32 index)
{
    u32 packed = VarGet(VAR_SQ_ACE_CALL);

    for (u32 slot = 0; slot < ACE_CALL_SLOTS; slot++)
    {
        u32 shift = slot * ACE_CALL_BITS, value = (packed >> shift) & ACE_CALL_MASK;

        if (value == index + 1)
            return;
        if (value == 0)
        {
            VarSet(VAR_SQ_ACE_CALL, packed | ((index + 1) << shift));
            return;
        }
    }
}

// A route worth a call: waiting, and in a challenge that was taken on.
static bool32 IsAceRouteCallable(u32 index)
{
    return index < ACE_ROUTE_COUNT && FlagGet(sAceRegions[GetAceRouteRegion(index)].acceptedFlag) && IsAceRoutePending(index);
}

// From SetBattledTrainersFlags (battle_setup.c), after a won trainer battle:
// the routes of the two opponents are kept for the call at the next step
// (a battle cannot be interrupted).
void SideQuests_OnTrainerDefeated(u16 trainerA, u16 trainerB)
{
    u32 route = GetAceRouteOfTrainer(trainerA);

    if (IsAceRouteCallable(route))
        AddAceCallRoute(route);
    route = trainerB != TRAINER_NONE ? GetAceRouteOfTrainer(trainerB) : ACE_ROUTE_COUNT;
    if (IsAceRouteCallable(route))
        AddAceCallRoute(route);
}

// The step stops only when there is a route to tell (the battle already
// checked it, a stale value from a reload is checked again).
bool32 AceTrainers_ShouldCall(void)
{
    u32 packed = VarGet(VAR_SQ_ACE_CALL);

    if (packed == 0)
        return FALSE;
    for (; packed != 0; packed >>= ACE_CALL_BITS)
    {
        if (IsAceRouteCallable((packed & ACE_CALL_MASK) - 1))
            return TRUE;
    }
    VarSet(VAR_SQ_ACE_CALL, 0);
    return FALSE;
}

// For the call: STR_VAR_1 = "Route 30" or "Route 30 and Route 31", in the
// order they were finished. VAR_RESULT = how many, VAR_0x8004 = the region,
// that is who calls (both opponents of a battle stand on the same route map,
// so one call never has two). The var is cleared.
void AceTrainers_BufferCalledRoutes(void)
{
    u32 packed = VarGet(VAR_SQ_ACE_CALL), count = 0;
    u8 *dest = gStringVar1;

    VarSet(VAR_SQ_ACE_CALL, 0);
    *dest = EOS;
    for (; packed != 0; packed >>= ACE_CALL_BITS)
    {
        u32 index = (packed & ACE_CALL_MASK) - 1;

        if (!IsAceRouteCallable(index) || (count != 0 && GetAceRouteRegion(index) != gSpecialVar_0x8004))
            continue;
        gSpecialVar_0x8004 = GetAceRouteRegion(index);
        if (count++ > 0)
            StringAppend(dest, COMPOUND_STRING(" and "));
        BufferAceRoute(gStringVar2, index);
        StringAppend(dest, gStringVar2);
    }
    gSpecialVar_Result = count;
}

// The Pokégear picks the message by flag (pokenav_match_call_data.c).
void AceTrainers_RefreshDueFlag(u32 region)
{
    u32 state = AceTrainers_GetState(region);

    if (state == ACE_STATE_REWARD || state == ACE_STATE_FINAL)
        FlagSet(sAceRegions[region].dueFlag);
    else
        FlagClear(sAceRegions[region].dueFlag);
}

// The SAVE_VERSION 17 step: K's flags and its call var, never written before.
void SideQuests_ClearAceTrainerState(void)
{
#if IS_HNS
    for (u32 flag = FLAG_SQ_ACE_ACCEPTED; flag <= ACE_TRAINER_FLAGS_END; flag++)
        FlagClear(flag);
    VarSet(VAR_SQ_ACE_CALL, 0);
#endif
}

// ---- N: Alpha Hunter (layout in constants/side_quests.h) ----

#define AH_COUNT_MASK  0x3F
#define AH_STEPS_SHIFT 6
#define AH_STEPS_MASK  0x7
#define AH_MET         (1 << 9)

// Plan overworld-catch P17, with the user's picks of 07/12: the Shiny Charm
// planned for 10 is already quest F's final prize, so Big Nuggets instead.
static const struct {
    u8 alphas;
    u16 item;
    u8 count;
} sAlphaHuntPrizes[ALPHA_HUNT_STEP_COUNT] =
{
    {  1, ITEM_ULTRA_BALL,      10 },
    {  5, ITEM_GOLD_BOTTLE_CAP,  1 },
    { 10, ITEM_BIG_NUGGET,       2 },
    { ALPHA_HUNT_GOAL, ITEM_MASTER_BALL, 1 }, // the last: the final prize
};

STATIC_ASSERT(ALPHA_HUNT_STEP_COUNT <= AH_STEPS_MASK, AlphaHuntStepsFit);
STATIC_ASSERT(ALPHA_HUNT_GOAL <= ALPHA_HUNT_COUNT_MAX && ALPHA_HUNT_COUNT_MAX == AH_COUNT_MASK, AlphaHuntCountFits);

u32 AlphaHunt_GetCount(void)
{
    return VarGet(VAR_SQ_ALPHA_HUNT) & AH_COUNT_MASK;
}

u32 AlphaHunt_GetStepsGiven(void)
{
    return (VarGet(VAR_SQ_ALPHA_HUNT) >> AH_STEPS_SHIFT) & AH_STEPS_MASK;
}

// Alphas for the next prize; the last goal once every prize is given.
u32 AlphaHunt_GetNextGoal(void)
{
    u32 steps = AlphaHunt_GetStepsGiven();

    return sAlphaHuntPrizes[min(steps, ALPHA_HUNT_STEP_COUNT - 1)].alphas;
}

// Every alpha caught counts, met or not: alphas roam from Route 29 on and
// the camper is only in Violet City.
static void AlphaHunt_OnCatch(const struct SideQuestCatch *caught)
{
    u32 var = VarGet(VAR_SQ_ALPHA_HUNT);
    u32 count = var & AH_COUNT_MASK;

    if (!caught->alpha || count >= ALPHA_HUNT_COUNT_MAX)
        return;
    VarSet(VAR_SQ_ALPHA_HUNT, (var & ~AH_COUNT_MASK) | (count + 1));
}

u32 AlphaHunt_GetState(void)
{
    u32 steps = AlphaHunt_GetStepsGiven();

    if (!(VarGet(VAR_SQ_ALPHA_HUNT) & AH_MET))
        return ALPHA_HUNT_STATE_NEW;
    if (steps >= ALPHA_HUNT_STEP_COUNT)
        return ALPHA_HUNT_STATE_DONE;
    if (AlphaHunt_GetCount() < sAlphaHuntPrizes[steps].alphas)
        return ALPHA_HUNT_STATE_ACTIVE;
    return steps == ALPHA_HUNT_STEP_COUNT - 1 ? ALPHA_HUNT_STATE_FINAL : ALPHA_HUNT_STATE_REWARD;
}

// Specials for the camper (data/maps/VioletCity_hns/scripts.inc).
void AlphaHunt_GetScriptState(void)
{
    u32 steps = AlphaHunt_GetStepsGiven();

    gSpecialVar_Result = AlphaHunt_GetState();
    if (steps < ALPHA_HUNT_STEP_COUNT)
    {
        gSpecialVar_0x8004 = steps;
        gSpecialVar_0x8005 = sAlphaHuntPrizes[steps].item;
        gSpecialVar_0x8006 = sAlphaHuntPrizes[steps].count;
    }
    ConvertIntToDecimalStringN(gStringVar1, AlphaHunt_GetCount(), STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, AlphaHunt_GetNextGoal(), STR_CONV_MODE_LEFT_ALIGN, 2);
    // Alphas appear only with OVERWORLD CATCH on (plan D20).
    gSpecialVar_0x8007 = IsOverworldCatchEnabled();
}

void AlphaHunt_Meet(void)
{
    VarSet(VAR_SQ_ALPHA_HUNT, VarGet(VAR_SQ_ALPHA_HUNT) | AH_MET);
}

// VAR_0x8004: the step just handed over (a check, as in KurtBalls_MarkStepGiven).
void AlphaHunt_MarkStepGiven(void)
{
    u32 steps = AlphaHunt_GetStepsGiven();

    if (gSpecialVar_0x8004 == steps && steps < ALPHA_HUNT_STEP_COUNT)
        VarSet(VAR_SQ_ALPHA_HUNT, (VarGet(VAR_SQ_ALPHA_HUNT) & ~(AH_STEPS_MASK << AH_STEPS_SHIFT)) | ((steps + 1) << AH_STEPS_SHIFT));
}

void SideQuests_OnCatch(const struct SideQuestCatch *caught)
{
    SideQuestMarks_SetDirty();
    RecordUnownLetter(caught->species, caught->personality);
    ThrowMaster_OnCatch(caught);
    KurtBalls_OnCatch(caught);
    SafariWarden_OnCatch(caught);
    Census_OnCatch(caught);
    AlphaHunt_OnCatch(caught);
}
