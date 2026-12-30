#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "tcloner.h"
#include "test/test.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/tcloner.h"

#define ORDINARY_TRAINER 100

TEST("TcloneR: each Trainer counts once, the ones that cannot be caught never")
{
    TClonerRecordCatch(ORDINARY_TRAINER);
    TClonerRecordCatch(ORDINARY_TRAINER);
    EXPECT_EQ(VarGet(VAR_TCLONER_COUNT), 1);
    TClonerRecordCatch(ORDINARY_TRAINER + 1);
    EXPECT_EQ(VarGet(VAR_TCLONER_COUNT), 2);
    TClonerRecordCatch(TRAINER_NONE);
    TClonerRecordCatch(TRAINER_LANCE_QUEST_HNS); // past the bitfield
    EXPECT_EQ(VarGet(VAR_TCLONER_COUNT), 2);
}

TEST("TcloneR: the prizes, in order")
{
    static const u16 sPrizes[TCLONER_REWARD_STEPS][3] = // clones, item, quantity
    {
        { 10, ITEM_QUICK_BALL, 20 }, { 20, ITEM_NUGGET, 10 },     { 30, ITEM_ULTRA_BALL, 20 },
        { 40, ITEM_MAX_REPEL, 15 },  { 50, ITEM_RARE_CANDY, 10 }, { 60, ITEM_BIG_NUGGET, 10 },
        { 70 }, { 80 }, { 90 }, { 100 }, { 100 }, { 100 },
    };
    static const u16 sMons[] = { SPECIES_TOTODILE, SPECIES_CHIKORITA, SPECIES_CYNDAQUIL, SPECIES_WEEZING, SPECIES_ARBOK, SPECIES_MEOWTH };
    u32 mons = 0;

    ResetPokemonStorageSystem();
    for (u32 step = 0; step < TCLONER_REWARD_STEPS; step++)
    {
        EXPECT_EQ(TClonerGetNextRewardClones(), sPrizes[step][0]);
        VarSet(VAR_TCLONER_COUNT, sPrizes[step][0] - 1);
        EXPECT(!TClonerIsRewardDue());
        TClonerGetNextReward();
        EXPECT_EQ(gSpecialVar_Result, TCLONER_REWARD_NOT_YET);

        VarSet(VAR_TCLONER_COUNT, sPrizes[step][0]);
        EXPECT(TClonerIsRewardDue());
        TClonerGetNextReward();
        if (sPrizes[step][1] != ITEM_NONE)
        {
            EXPECT_EQ(gSpecialVar_Result, TCLONER_REWARD_ITEM);
            EXPECT_EQ(gSpecialVar_0x8000, sPrizes[step][1]);
            EXPECT_EQ(gSpecialVar_0x8001, sPrizes[step][2]);
            TClonerClaimItemReward();
        }
        else
        {
            struct BoxPokemon *boxMon = GetBoxedMonPtr(0, mons);

            EXPECT_EQ(gSpecialVar_Result, TCLONER_REWARD_MON);
            TClonerClaimItemReward(); // not an item: must not skip the Pokémon
            TClonerGiveRewardMon();
            EXPECT_EQ(gSpecialVar_Result, TCLONER_MON_SENT_TO_PC);
            EXPECT_EQ(GetBoxMonData(boxMon, MON_DATA_SPECIES), sMons[mons]);
            EXPECT(GetBoxMonData(boxMon, MON_DATA_IS_SHINY));
            mons++;
        }
    }
    EXPECT(TClonerAllRewardsClaimed());
    EXPECT_EQ(TClonerGetNextRewardClones(), 0);
    TClonerGetNextReward();
    EXPECT_EQ(gSpecialVar_Result, TCLONER_REWARD_ALL_CLAIMED);
}

TEST("TcloneR: with the Boxes full the prize waits")
{
    struct Pokemon mon;

    CreateMonWithIVs(&mon, SPECIES_RATTATA, 5, 0, OTID_STRUCT_PRESET(0), 0);
    for (u32 box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (u32 pos = 0; pos < IN_BOX_COUNT; pos++)
            SetBoxMonAt(box, pos, &mon.box);
    }
    VarSet(VAR_TCLONER_COUNT, 100);
    VarSet(VAR_TCLONER_REWARDS, 6);
    TClonerGiveRewardMon();
    EXPECT_EQ(gSpecialVar_Result, TCLONER_MON_BOXES_FULL);
    EXPECT_EQ(VarGet(VAR_TCLONER_REWARDS), 6);
    ZeroBoxMonAt(3, 7);
    TClonerGiveRewardMon();
    EXPECT_EQ(gSpecialVar_Result, TCLONER_MON_SENT_TO_PC);
    EXPECT_EQ(GetBoxMonData(GetBoxedMonPtr(3, 7), MON_DATA_SPECIES), SPECIES_TOTODILE);
}

TEST("TcloneR: whose Pokémon can be caught")
{
    u32 trainer = ORDINARY_TRAINER, flags = BATTLE_TYPE_TRAINER;
    bool32 hasTcloner = TRUE, mirror = FALSE, allowed = FALSE, result;

    PARAMETRIZE { allowed = TRUE; }
    PARAMETRIZE { hasTcloner = FALSE; }
    PARAMETRIZE { flags = 0; }
    PARAMETRIZE { flags |= BATTLE_TYPE_FRONTIER; }
    PARAMETRIZE { flags |= BATTLE_TYPE_INGAME_PARTNER; }
    PARAMETRIZE { mirror = TRUE; }
    PARAMETRIZE { trainer = TRAINER_ROCKET_INFILTRATOR_1_HNS; }
    PARAMETRIZE { trainer = TRAINER_LANCE_QUEST_HNS; }
    PARAMETRIZE { trainer = TRAINER_POND_GRUNT_HNS; }
    PARAMETRIZE { trainer = TRAINER_CAT_BURGLAR_2_HNS; }

    if (hasTcloner)
        AddBagItem(ITEM_TCLONER, 1);
    else
        RemoveBagItem(ITEM_TCLONER, 1);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Mirror = mirror;
    gBattleTypeFlags = flags;
    TRAINER_BATTLE_PARAM.opponentA = trainer;
    result = CanCatchTrainerMon();
    gBattleTypeFlags = 0;
    TRAINER_BATTLE_PARAM.opponentA = TRAINER_NONE;
    EXPECT_EQ(result, allowed);
}

TEST("TcloneR: a caught Pokémon follows the rules on EVs")
{
    u32 ev = 252;
    bool32 noEvs = FALSE;
    struct Pokemon mon;
    PARAMETRIZE { noEvs = FALSE; }
    PARAMETRIZE { noEvs = TRUE; }

    gSaveBlock3Ptr->challengeSettings.tx_Challenges_NoEVs = noEvs;
    CreateMonWithIVs(&mon, SPECIES_RATTATA, 50, 0, OTID_STRUCT_PRESET(0), 0);
    for (u32 i = 0; i < NUM_STATS; i++) // a Trainer's Pokémon may have more than 510
        SetMonData(&mon, MON_DATA_HP_EV + i, &ev);
    ApplyPlayerRulesToTrainerMon(&mon);
    EXPECT_EQ(GetMonEVCount(&mon), noEvs ? 0 : MAX_TOTAL_EVS);
}
