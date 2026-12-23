#include "global.h"
#include "battle_setup.h"
#include "elite_four_quests.h"
#include "event_data.h"
#include "rtc.h"
#include "script_pokemon_util.h"
#include "constants/flags.h"
#include "constants/pokemon.h"
#include "constants/species.h"

// The quests of the old Elite Four (docs/plans/elite-four-quests.md). The state
// is all in flags: four per quest, one more for Agatha, and the Trainer flag of
// the battle. Scripts and texts: data/scripts/elite_four_quests.inc.

STATIC_ASSERT(TRAINER_LANCE_QUEST_HNS - TRAINER_LORELEI_QUEST_HNS + 1 == E4_COUNT, EliteFourQuestTrainersContiguous);

// The base form of each one's strongest Pokemon.
static const u16 sEggSpecies[E4_COUNT] =
{
    [E4_LORELEI] = SPECIES_LAPRAS,
    [E4_AGATHA]  = SPECIES_GASTLY,
    [E4_BRUNO]   = SPECIES_MACHOP,
    [E4_LANCE]   = SPECIES_DRATINI,
};

u32 EliteFour_GetState(u32 quest)
{
    if (FlagGet(FLAG_E4_EGG(quest)))
        return E4_STATE_DONE;
    if (FlagGet(FLAG_E4_DELIVERED(quest)))
        return HasTrainerBeenFought(TRAINER_LORELEI_QUEST_HNS + quest) ? E4_STATE_WON : E4_STATE_DELIVERED;
    if (FlagGet(FLAG_E4_ITEM(quest)))
        return E4_STATE_ITEM;
    if (quest == E4_AGATHA && FlagGet(FLAG_E4_AGATHA_ASKED))
        return E4_STATE_ASKED;
    if (FlagGet(FLAG_E4_STARTED(quest)))
        return E4_STATE_STARTED;
    return FlagGet(FLAG_BADGE16_GET) ? E4_STATE_NEW : E4_STATE_LOCKED;
}

// VAR_0x8004: the quest. VAR_RESULT: its state.
void EliteFour_GetScriptState(void)
{
    gSpecialVar_Result = EliteFour_GetState(gSpecialVar_0x8004);
}

static bool32 IsWaiting(u32 quest)
{
    u32 state = EliteFour_GetState(quest);
    enum TimeOfDay time;

    if (state < E4_STATE_ITEM)
        return FALSE;
    switch (quest)
    {
    case E4_AGATHA:
        time = GetTimeOfDay();
        return time == TIME_EVENING || time == TIME_NIGHT;
    case E4_BRUNO:
    case E4_LANCE:
        // Back to the League once the quest is over.
        return state != E4_STATE_DONE;
    }
    return TRUE;
}

// From the OnTransition of the map where the battle is. VAR_0x8004: the quest.
void EliteFour_UpdateNpc(void)
{
    if (IsWaiting(gSpecialVar_0x8004))
        FlagClear(FLAG_TEMP_ELITE_FOUR_QUEST);
    else
        FlagSet(FLAG_TEMP_ELITE_FOUR_QUEST);
}

// VAR_0x8004: the quest. VAR_RESULT: MON_GIVEN_TO_PARTY, _TO_PC or MON_CANT_GIVE,
// in which case the quest stays open and the Egg is offered again.
void EliteFour_GiveEgg(void)
{
    u32 quest = gSpecialVar_0x8004;

    gSpecialVar_Result = ScriptGiveStoryEgg(sEggSpecies[quest]);
    if (gSpecialVar_Result != MON_CANT_GIVE)
        FlagSet(FLAG_E4_EGG(quest));
}
