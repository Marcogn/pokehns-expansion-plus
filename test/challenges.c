#include "global.h"
#include "battle_script_commands.h"
#include "caps.h"
#include "challenge_menu.h"
#include "event_data.h"
#include "item.h"
#include "ow_synchronize.h"
#include "pokemon.h"
#include "randomizer.h"
#include "test/test.h"
#include "constants/abilities.h"
#include "constants/items.h"
#include "constants/moves.h"

// The challenge menu's rows that have no file of their own (Nuzlocke, level
// scaling and the modes off do).

#define NOT_SHINY 0x12345678 // as a personality, with Original Trainer 0

TEST("Challenges: BASE STAT EQUALIZER gives every species the same stats")
{
    struct Pokemon mon;
    u32 setting = 0, hp = 0, speed = 0;
    // Rattata, Lv. 50, no IVs or EVs, a nature that leaves Speed alone:
    // Speed is base + 5, HP base + 60.
    PARAMETRIZE { setting = 0; hp = 90; speed = 77; }
    PARAMETRIZE { setting = 1; hp = 160; speed = 105; }
    PARAMETRIZE { setting = 2; hp = 315; speed = 260; }
    PARAMETRIZE { setting = 3; hp = 560; speed = 505; }

    FlagClear(FLAG_REDS_PATH_BATTLE);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_BaseStatEqualizer = setting;
    CreateMonWithIVs(&mon, SPECIES_RATTATA, 50, NOT_SHINY, OTID_STRUCT_PRESET(0), 0);
    CalculateMonStats(&mon);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_MAX_HP), hp);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPEED), speed);
    FlagSet(FLAG_REDS_PATH_BATTLE); // fought as it was
    EXPECT_EQ(GetBaseStatEqualizerValue(), 0);
    FlagClear(FLAG_REDS_PATH_BATTLE);
}

TEST("Challenges: the Trainers' IVs and EVs grow with the badges")
{
    static const u8 sIvs[] = { 7, 10, 13, 16, 19, 22, 25, 28, 31 };
    static const u8 sEvs[] = { 12, 24, 36, 48, 60, 72, 80, 100, 128 };
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;

    cs->tx_Challenges_TrainerScalingIVs = 1;
    cs->tx_Challenges_TrainerScalingEVs = 1;
    for (u32 badges = 0; badges <= 8; badges++)
    {
        if (badges != 0)
            FlagSet(FLAG_BADGE01_GET + badges - 1);
        EXPECT_EQ(GetCurrentTrainerIVs(), sIvs[badges]);
        EXPECT_EQ(GetCurrentTrainerEVs(), sEvs[badges]);
    }
    FlagSet(FLAG_BADGE01_GET + 8); // Kanto's: no more
    EXPECT_EQ(GetCurrentTrainerIVs(), 31);
    cs->tx_Challenges_TrainerScalingIVs = 2;
    EXPECT_EQ(GetCurrentTrainerIVs(), 31);
    cs->tx_Challenges_TrainerScalingEVs = 2;
    EXPECT_EQ(GetCurrentTrainerEVs(), 128);
    cs->tx_Challenges_TrainerScalingEVs = 3;
    EXPECT_EQ(GetCurrentTrainerEVs(), 252);
    cs->tx_Challenges_TrainerScalingEVs = 0;
    EXPECT_EQ(GetCurrentTrainerEVs(), 0);
}

TEST("Challenges: PARTY LIMIT, and the ones that let the HMs be forgotten")
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;

    EXPECT(!HMsOverwriteOptionActive());
    EXPECT_EQ(GetMaxPartySize(), PARTY_SIZE);
    EXPECT(!IsPartyLimitChallengeActive());
    cs->tx_Challenges_PartyLimit = 2;
    EXPECT_EQ(GetMaxPartySize(), PARTY_SIZE - 2);
    EXPECT(IsPartyLimitChallengeActive());
    EXPECT(HMsOverwriteOptionActive());
    cs->tx_Challenges_PartyLimit = 0;
    cs->tx_Challenges_OneTypeChallenge = TYPE_WATER;
    EXPECT(IsOneTypeChallengeActive());
    EXPECT(HMsOverwriteOptionActive());
}

TEST("Challenges: LEVEL CAP gives the experience up to the cap and none beyond")
{
    const u32 *table = gExperienceTables[gSpeciesInfo[SPECIES_RATTATA].growthRate];
    struct Pokemon mon;
    u32 cap, exp;

    gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap = 1;
    cap = GetCurrentLevelCap();
    EXPECT_LT(cap, MAX_LEVEL);
    CreateMonWithIVs(&mon, SPECIES_RATTATA, cap - 1, NOT_SHINY, OTID_STRUCT_PRESET(0), 0);
    exp = table[cap] - table[cap - 1];
    EXPECT_EQ(LimitExpToLevelCap(&mon, 1), 1);
    EXPECT_EQ(LimitExpToLevelCap(&mon, exp + 1000), exp);
    SetMonData(&mon, MON_DATA_EXP, &table[cap]);
    EXPECT(TryIncrementMonLevel(&mon));
    EXPECT_EQ(LimitExpToLevelCap(&mon, 1000), 0);
    SetMonData(&mon, MON_DATA_EXP, &table[cap + 1]);
    EXPECT(!TryIncrementMonLevel(&mon));
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap = 0;
    EXPECT(TryIncrementMonLevel(&mon));
}

TEST("Randomizer: each row turns on its own part only")
{
    static const u8 sFeatures[] =
    {
        RANDOMIZE_WILD_MON, RANDOMIZE_FIELD_ITEMS, RANDOMIZE_TRAINER_MON, RANDOMIZE_FIXED_MON,
        RANDOMIZE_STARTER_AND_GIFT_MON, RANDOMIZE_ABILITIES, RANDOMIZE_MON_TYPES, RANDOMIZE_LEARNSET,
        RANDOMIZE_EVOLUTIONS, RANDOMIZE_EVO_METHODS, RANDOMIZE_TYPE_EFFECTIVENESS,
    };
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;
    u32 on = 0;

    PARAMETRIZE { on = RANDOMIZE_WILD_MON; }
    PARAMETRIZE { on = RANDOMIZE_FIELD_ITEMS; }
    PARAMETRIZE { on = RANDOMIZE_TRAINER_MON; }
    PARAMETRIZE { on = RANDOMIZE_FIXED_MON; }
    PARAMETRIZE { on = RANDOMIZE_STARTER_AND_GIFT_MON; }
    PARAMETRIZE { on = RANDOMIZE_ABILITIES; }
    PARAMETRIZE { on = RANDOMIZE_MON_TYPES; }
    PARAMETRIZE { on = RANDOMIZE_LEARNSET; }
    PARAMETRIZE { on = RANDOMIZE_EVOLUTIONS; }
    PARAMETRIZE { on = RANDOMIZE_EVO_METHODS; }
    PARAMETRIZE { on = RANDOMIZE_TYPE_EFFECTIVENESS; }

    FlagSet(FLAG_RECEIVED_FIRST_BALLS); // the items wait for the first Balls
    cs->tx_Random_WildPokemon = on == RANDOMIZE_WILD_MON;
    cs->tx_Random_Items = on == RANDOMIZE_FIELD_ITEMS;
    cs->tx_Random_Trainer = on == RANDOMIZE_TRAINER_MON;
    cs->tx_Random_Static = on == RANDOMIZE_FIXED_MON;
    cs->tx_Random_Starter = on == RANDOMIZE_STARTER_AND_GIFT_MON;
    cs->tx_Random_Abilities = on == RANDOMIZE_ABILITIES;
    cs->tx_Random_Type = on == RANDOMIZE_MON_TYPES;
    cs->tx_Random_Moves = on == RANDOMIZE_LEARNSET;
    cs->tx_Random_Evolutions = on == RANDOMIZE_EVOLUTIONS;
    cs->tx_Random_EvolutionMethods = on == RANDOMIZE_EVO_METHODS;
    cs->tx_Random_TypeEffectiveness = on == RANDOMIZE_TYPE_EFFECTIVENESS;
    for (u32 i = 0; i < ARRAY_COUNT(sFeatures); i++)
        EXPECT_EQ(RandomizerFeatureEnabled(sFeatures[i]) != 0, sFeatures[i] == on);
    EXPECT_EQ(IsRandomMovesActivated(), on == RANDOMIZE_LEARNSET);

    FlagClear(FLAG_RECEIVED_FIRST_BALLS);
    EXPECT(!RandomizerFeatureEnabled(RANDOMIZE_FIELD_ITEMS));
}

TEST("Randomizer: every type keeps a place of its own, and the special ones stay")
{
    u32 seen = 0;

    EXPECT_EQ(RandomizeType(TYPE_MYSTERY), TYPE_MYSTERY);
    EXPECT_EQ(RandomizeType(TYPE_STELLAR), TYPE_STELLAR);
    for (u32 type = TYPE_NORMAL; type <= TYPE_FAIRY; type++)
    {
        u32 result;

        if (type == TYPE_MYSTERY)
            continue;
        result = RandomizeType(type);
        EXPECT_EQ(RandomizeType(type), result);
        EXPECT(!(seen & (1u << result))); // a shuffle: no two on the same type
        seen |= 1u << result;
    }
}

TEST("Randomizer: a TM on the ground becomes a TM, a key item stays, the rest is no TM")
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;

    cs->tx_Random_Chaos = FALSE;
    FlagSet(FLAG_RECEIVED_FIRST_BALLS);
    cs->tx_Random_Items = FALSE;
    EXPECT_EQ(PeekObtainedItem(ITEM_POTION), ITEM_POTION);
    cs->tx_Random_Items = TRUE;
    EXPECT_EQ(RandomizeFoundItem(ITEM_BICYCLE, 1, 2, 3), ITEM_BICYCLE);
    EXPECT_EQ(RandomizeFoundItem(ITEM_GS_BALL, 1, 2, 3), ITEM_GS_BALL); // the Celebi story needs it
    for (u32 localId = 0; localId < 20; localId++)
    {
        u32 item = RandomizeFoundItem(ITEM_POTION, 1, 2, localId);
        u32 tm = RandomizeFoundItem(ITEM_TM01, 1, 2, localId);

        EXPECT_NE(item, ITEM_NONE);
        EXPECT(GetItemPocket(item) != POCKET_TM_HM);
        EXPECT(GetItemPocket(item) != POCKET_KEY_ITEMS);
        EXPECT_EQ(GetItemPocket(tm), POCKET_TM_HM);
        EXPECT_EQ(RandomizeFoundItem(ITEM_POTION, 1, 2, localId), item);
    }
}

TEST("Randomizer: species, moves and abilities are the same each time for the same seed")
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;

    cs->tx_Random_Chaos = FALSE;
    EXPECT_EQ(RandomizeTrainerMon(10, 0, 3, SPECIES_RATTATA), SPECIES_RATTATA);
    EXPECT_EQ(RandomizeFixedEncounterMon(SPECIES_SNORLAX, 1, 2, 3), SPECIES_SNORLAX);
    EXPECT_EQ(RandomizeAbility(SPECIES_RATTATA, 0, ABILITY_RUN_AWAY), ABILITY_RUN_AWAY);
    cs->tx_Random_Trainer = TRUE;
    cs->tx_Random_Static = TRUE;
    cs->tx_Random_Abilities = TRUE;
    EXPECT_EQ(RandomizeMove(MOVE_NONE, SPECIES_RATTATA), MOVE_NONE);
    EXPECT_EQ(RandomizeAbility(SPECIES_RATTATA, 0, ABILITY_NONE), ABILITY_NONE);
    for (u32 slot = 0; slot < 6; slot++)
    {
        u32 species = RandomizeTrainerMon(10, slot, 6, SPECIES_RATTATA);
        u32 fixed = RandomizeFixedEncounterMon(SPECIES_SNORLAX, 1, 2, slot);
        u32 move = RandomizeMove(MOVE_TACKLE + slot, SPECIES_RATTATA);

        EXPECT(IsSpeciesEnabled(species));
        EXPECT_EQ(RandomizeTrainerMon(10, slot, 6, SPECIES_RATTATA), species);
        EXPECT(IsSpeciesEnabled(fixed));
        EXPECT_EQ(RandomizeFixedEncounterMon(SPECIES_SNORLAX, 1, 2, slot), fixed);
        EXPECT(move != MOVE_NONE && move < MOVES_COUNT);
        EXPECT_EQ(RandomizeMove(MOVE_TACKLE + slot, SPECIES_RATTATA), move);
    }
    EXPECT_EQ(RandomizeAbility(SPECIES_RATTATA, 0, ABILITY_RUN_AWAY), RandomizeAbility(SPECIES_RATTATA, 0, ABILITY_RUN_AWAY));
}

TEST("CUTE CHARM: asks for the other gender, and never of a species without one")
{
    static const u16 sNoChoice[] = { SPECIES_MAGNEMITE, SPECIES_CHANSEY, SPECIES_TAUROS };
    struct Pokemon *lead = &gPlayerParty[0];
    u32 other, asked = 0, abilityNum;

    ZeroPlayerPartyMons();
    CreateMonWithIVs(lead, SPECIES_CLEFAIRY, 20, NOT_SHINY, OTID_STRUCT_PRESET(0), 0);
    for (abilityNum = 0; abilityNum < NUM_ABILITY_SLOTS; abilityNum++)
    {
        if (gSpeciesInfo[SPECIES_CLEFAIRY].abilities[abilityNum] == ABILITY_CUTE_CHARM)
            break;
    }
    SetMonData(lead, MON_DATA_ABILITY_NUM, &abilityNum);
    EXPECT_EQ(GetMonAbility(lead), ABILITY_CUTE_CHARM);
    other = GetMonGender(lead) == MON_FEMALE ? MON_MALE : MON_FEMALE;
    for (u32 i = 0; i < 100; i++)
    {
        u32 gender = GetSynchronizedGender(WILDMON_ORIGIN, SPECIES_RATTATA);

        EXPECT(gender == other || gender == MON_GENDER_RANDOM);
        asked += gender == other;
        for (u32 j = 0; j < ARRAY_COUNT(sNoChoice); j++) // a gender it cannot have would hang the game
            EXPECT_EQ(GetSynchronizedGender(WILDMON_ORIGIN, sNoChoice[j]), MON_GENDER_RANDOM);
    }
    EXPECT_GT(asked, 0);
}
