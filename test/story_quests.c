#include "global.h"
#include "battle_partner.h"
#include "battle_setup.h"
#include "elite_four_quests.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "rocket_infiltrators.h"
#include "string_util.h"
#include "test/test.h"
#include "constants/elite_four_quests.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/reds_path.h"

// Specials: only the scripts call them.
u16 RedsPath_GetAideState(void);
void RedsPath_GivePrize(void);
void EliteFour_GiveEgg(void);
void EliteFour_UpdateNpc(void);
void RocketInfiltrator_IsPrizeOwed(void);

static u32 GetAideState(u32 challenge)
{
    gSpecialVar_0x8004 = challenge;
    return RedsPath_GetAideState();
}

TEST("Red's Path: the eight challenges in order, and each Leader's ace as a prize")
{
    static const u16 sPrizes[] = { SPECIES_ONIX, SPECIES_STARMIE, SPECIES_RAICHU, SPECIES_VILEPLUME, SPECIES_WEEZING, SPECIES_ALAKAZAM, SPECIES_ARCANINE, SPECIES_RHYDON };

    for (u32 i = 0; i < ARRAY_COUNT(sPrizes); i++)
    {
        EXPECT_EQ(RedsPath_GetNextChallenge(), i);
        EXPECT_EQ(GetAideState(i), REDS_PATH_AIDE_OFFER);
        if (i < 7)
            EXPECT_EQ(GetAideState(i + 1), REDS_PATH_AIDE_OUT_OF_ORDER);
        SetTrainerFlag(TRAINER_REDS_PATH_BROCK_HNS + i);
        EXPECT(RedsPath_IsChallengeWon(i));
        EXPECT_EQ(RedsPath_GetPrizeWaiting(), i);
        EXPECT_EQ(GetAideState(i), REDS_PATH_AIDE_PRIZE);

        ZeroPlayerPartyMons();
        gSpecialVar_0x8004 = i;
        RedsPath_GivePrize();
        EXPECT_EQ(gSpecialVar_Result, MON_GIVEN_TO_PARTY);
        EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), sPrizes[i]);
        EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_LEVEL), 70);
        for (u32 stat = 0; stat < NUM_STATS; stat++)
            EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HP_IV + stat), 31);
        EXPECT_NE(GetMonData(&gPlayerParty[0], MON_DATA_MOVE1), MOVE_NONE);
        EXPECT_EQ(GetAideState(i), i < 7 ? REDS_PATH_AIDE_DONE_HERE : REDS_PATH_AIDE_ALL_DONE);
    }
}

TEST("Red's Path: with a full party the prize waits, it never goes to the PC")
{
    SetTrainerFlag(TRAINER_REDS_PATH_BROCK_HNS);
    for (u32 i = 0; i < PARTY_SIZE; i++)
        CreateMonWithIVs(&gPlayerParty[i], SPECIES_RATTATA, 5, 0, OTID_STRUCT_PRESET(0), 0);
    gSpecialVar_0x8004 = 0;
    RedsPath_GivePrize();
    EXPECT_EQ(gSpecialVar_Result, MON_CANT_GIVE);
    EXPECT_EQ(GetAideState(0), REDS_PATH_AIDE_PRIZE);
}

TEST("Elite Four quests: every state, up to the Egg")
{
    static const u16 sEggs[E4_COUNT] = { SPECIES_LAPRAS, SPECIES_GASTLY, SPECIES_MACHOP, SPECIES_DRATINI };

    EXPECT_EQ(EliteFour_GetState(E4_LORELEI), E4_STATE_LOCKED);
    FlagSet(FLAG_BADGE16_GET);
    for (u32 quest = 0; quest < E4_COUNT; quest++)
    {
        EXPECT_EQ(EliteFour_GetState(quest), E4_STATE_NEW);
        FlagSet(FLAG_E4_STARTED(quest));
        EXPECT_EQ(EliteFour_GetState(quest), E4_STATE_STARTED);
        if (quest == E4_AGATHA)
        {
            FlagSet(FLAG_E4_AGATHA_ASKED);
            EXPECT_EQ(EliteFour_GetState(quest), E4_STATE_ASKED);
        }
        FlagSet(FLAG_E4_ITEM(quest));
        EXPECT_EQ(EliteFour_GetState(quest), E4_STATE_ITEM);
        FlagSet(FLAG_E4_DELIVERED(quest));
        EXPECT_EQ(EliteFour_GetState(quest), E4_STATE_DELIVERED);
        SetTrainerFlag(TRAINER_LORELEI_QUEST_HNS + quest);
        EXPECT_EQ(EliteFour_GetState(quest), E4_STATE_WON);

        ZeroPlayerPartyMons();
        CalculatePlayerPartyCount();
        gSpecialVar_0x8004 = quest;
        EliteFour_GiveEgg();
        EXPECT_EQ(gSpecialVar_Result, MON_GIVEN_TO_PARTY);
        EXPECT(GetMonData(&gPlayerParty[0], MON_DATA_IS_EGG));
        EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), sEggs[quest]);
        EXPECT(GetMonData(&gPlayerParty[0], MON_DATA_IS_SHINY));
        EXPECT_EQ(EliteFour_GetState(quest), E4_STATE_DONE);
    }
}

TEST("Elite Four quests: Bruno and Lance go back to the League at the end, Lorelei stays")
{
    static const u8 sQuests[] = { E4_LORELEI, E4_BRUNO, E4_LANCE };

    for (u32 i = 0; i < ARRAY_COUNT(sQuests); i++)
    {
        u32 quest = sQuests[i];

        gSpecialVar_0x8004 = quest;
        EliteFour_UpdateNpc();
        EXPECT(FlagGet(FLAG_TEMP_ELITE_FOUR_QUEST));
        FlagSet(FLAG_E4_ITEM(quest));
        EliteFour_UpdateNpc();
        EXPECT(!FlagGet(FLAG_TEMP_ELITE_FOUR_QUEST));
        FlagSet(FLAG_E4_EGG(quest));
        EliteFour_UpdateNpc();
        EXPECT_EQ(FlagGet(FLAG_TEMP_ELITE_FOUR_QUEST), quest != E4_LORELEI);
    }
}

TEST("Rocket infiltrators: fifty agents, and the prizes at 5, 10 and 15")
{
    static const u8 sLooker[] = { 8, 10, 12, 14, 17, 19, 21, 23, 25, 27, 29, 31, 33, 34, 35, 35 };

    FlagSet(FLAG_ROCKET_INFILTRATORS_ACCEPTED);
    for (u32 beaten = 0; beaten <= 15; beaten++)
    {
        EXPECT_EQ(RocketInfiltrator_GetBeaten(), beaten);
        EXPECT_EQ(RocketInfiltrator_GetLookerCaught(), sLooker[beaten]);
        RocketInfiltrator_IsPrizeOwed();
        EXPECT_EQ(gSpecialVar_Result, beaten != 0 && beaten % 5 == 0);
        EXPECT_EQ(RocketInfiltrator_IsPrizeWaiting(), beaten != 0 && beaten % 5 == 0);
        if (beaten == 5)
            FlagSet(FLAG_ROCKET_INFILTRATORS_PRIZE_5);
        else if (beaten == 10)
            FlagSet(FLAG_ROCKET_INFILTRATORS_PRIZE_10);
        if (beaten < 15)
        {
            EXPECT(!RocketInfiltrator_IsBeaten(beaten));
            SetTrainerFlag(TRAINER_ROCKET_INFILTRATOR_1_HNS + beaten);
        }
    }
    EXPECT_EQ(RocketInfiltrator_GetBeaten() + RocketInfiltrator_GetLookerCaught(), 50);
}
