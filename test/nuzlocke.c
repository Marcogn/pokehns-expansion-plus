#include "global.h"
#include "challenge_menu.h"
#include "event_data.h"
#include "item.h"
#include "nuzlocke.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "test/test.h"
#include "constants/items.h"
#include "constants/region_map_sections.h"

#define NOT_SHINY 0x12345678 // as a personality, with Original Trainer 0

static void StartNuzlocke(void)
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;

    cs->tx_Challenges_Nuzlocke = 1;
    cs->tx_Nuzlocke_SpeciesClause = 1;
    cs->tx_Nuzlocke_ShinyClause = 1;
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_START_NUZLOCKE);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE29_HNS);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE29_HNS);
}

static void SetCaught(u32 species)
{
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_CAUGHT);
}

TEST("NUZLOCKE: when it is on")
{
    EXPECT(!IsNuzlockeActive());
    StartNuzlocke();
    EXPECT(IsNuzlockeActive());
    EXPECT(!IsNuzlockeEasyActive());
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke = 0;
    gSaveBlock3Ptr->challengeSettings.tx_Nuzlocke_EasyMode = 1;
    EXPECT(!IsNuzlockeActive());
    EXPECT(IsNuzlockeEasyActive());
    FlagSet(FLAG_END_NUZLOCKE);
    EXPECT(!IsNuzlockeEasyActive());
}

TEST("NUZLOCKE: one encounter per area, shiny and event Pokémon aside")
{
    struct CaptureChallengeChecks checks;

    StartNuzlocke();
    ASSUME(NuzlockeGetCurrentRegionMapSectionId() == MAPSEC_ROUTE_29);
    GetCaptureChallengeChecks(SPECIES_SENTRET, FALSE, FALSE, &checks);
    EXPECT(!checks.zoneBlocked);
    NuzlockeUseZone(&checks, MAPSEC_ROUTE_29);
    GetCaptureChallengeChecks(SPECIES_SENTRET, FALSE, FALSE, &checks);
    EXPECT(checks.zoneBlocked);
    EXPECT(!NuzlockeFlagGet(MAPSEC_ROUTE_30));

    GetCaptureChallengeChecks(SPECIES_SENTRET, TRUE, FALSE, &checks);
    EXPECT(!checks.zoneBlocked);
    GetCaptureChallengeChecks(SPECIES_SENTRET, FALSE, TRUE, &checks);
    EXPECT(!checks.zoneBlocked);
    gSaveBlock3Ptr->challengeSettings.tx_Nuzlocke_ShinyClause = 0;
    GetCaptureChallengeChecks(SPECIES_SENTRET, TRUE, FALSE, &checks);
    EXPECT(checks.zoneBlocked);
}

TEST("NUZLOCKE: the Species Clause covers the whole line and does not use up the area")
{
    struct CaptureChallengeChecks checks;

    StartNuzlocke();
    SetCaught(SPECIES_PIDGEOTTO);
    EXPECT_EQ(NuzlockeIsCaptureBlockedBySpeciesClause(SPECIES_PIDGEOTTO), 2);
    EXPECT_EQ(NuzlockeIsCaptureBlockedBySpeciesClause(SPECIES_PIDGEY), 1);
    EXPECT_EQ(NuzlockeIsCaptureBlockedBySpeciesClause(SPECIES_PIDGEOT), 1);
    EXPECT_EQ(NuzlockeIsCaptureBlockedBySpeciesClause(SPECIES_SENTRET), 0);

    GetCaptureChallengeChecks(SPECIES_PIDGEY, FALSE, FALSE, &checks);
    NuzlockeUseZone(&checks, MAPSEC_ROUTE_29);
    EXPECT(!NuzlockeFlagGet(MAPSEC_ROUTE_29));

    gSaveBlock3Ptr->challengeSettings.tx_Nuzlocke_SpeciesClause = 0;
    EXPECT_EQ(NuzlockeIsCaptureBlockedBySpeciesClause(SPECIES_PIDGEOTTO), 0);
}

TEST("NUZLOCKE: the Safari Zone neither blocks nor uses up an encounter")
{
    struct CaptureChallengeChecks checks;

    StartNuzlocke();
    NuzlockeFlagSet(MAPSEC_ROUTE_29);
    FlagSet(FLAG_SYS_SAFARI_MODE);
    GetCaptureChallengeChecks(SPECIES_SENTRET, FALSE, FALSE, &checks);
    EXPECT(!checks.zoneBlocked);
    NuzlockeUseZone(&checks, MAPSEC_ROUTE_30);
    EXPECT(!NuzlockeFlagGet(MAPSEC_ROUTE_30));
}

// They used to read Route 1's bit.
TEST("NUZLOCKE: a place without encounters is no area")
{
    NuzlockeFlagSet(MAPSEC_TRAINER_HILL);
    EXPECT(!NuzlockeFlagGet(MAPSEC_TRAINER_HILL));
    EXPECT(!NuzlockeFlagGet(MAPSEC_ROUTE_1));
    NuzlockeFlagSet(MAPSEC_ROUTE_1);
    EXPECT(NuzlockeFlagGet(MAPSEC_ROUTE_1));
    EXPECT(!NuzlockeFlagGet(MAPSEC_TRAINER_HILL));
    NuzlockeFlagClear(MAPSEC_ROUTE_1);
    EXPECT(!NuzlockeFlagGet(MAPSEC_ROUTE_1));
}

TEST("NUZLOCKE: in a double battle each wild Pokémon has its own area and answer")
{
    StartNuzlocke();
    CreateMonWithIVs(&gEnemyParty[0], SPECIES_SENTRET, 5, NOT_SHINY, OTID_STRUCT_PRESET(0), 0);
    CreateMonWithIVs(&gEnemyParty[1], SPECIES_PIDGEY, 5, NOT_SHINY, OTID_STRUCT_PRESET(0), 0);
    SetCaught(SPECIES_PIDGEOTTO);
    SetNuzlockeChecksForDouble(MAPSEC_ROUTE_30);
    EXPECT(!NuzlockeIsSpeciesClauseActive);
    NuzlockeSelectDoubleOpponent(1);
    EXPECT(NuzlockeIsSpeciesClauseActive);
    NuzlockeEndDouble();
    EXPECT(NuzlockeFlagGet(MAPSEC_ROUTE_29));
    EXPECT(!NuzlockeFlagGet(MAPSEC_ROUTE_30)); // the clause Pokémon did not count
}

TEST("NUZLOCKE: a fainted Pokémon leaves the party and its item goes to the Bag")
{
    u32 hp = 0, item = ITEM_NUGGET, isEgg = TRUE;
    bool32 deletion = FALSE;
    PARAMETRIZE { deletion = FALSE; }
    PARAMETRIZE { deletion = TRUE; }

    StartNuzlocke();
    gSaveBlock3Ptr->challengeSettings.tx_Nuzlocke_Deletion = deletion;
    ZeroPlayerPartyMons(); // the test before may have left some
    ResetPokemonStorageSystem();
    CreateMonWithIVs(&gPlayerParty[0], SPECIES_SENTRET, 5, 0, OTID_STRUCT_PRESET(0), 0);
    SetMonData(&gPlayerParty[0], MON_DATA_HP, &hp);
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &item);
    CreateMonWithIVs(&gPlayerParty[1], SPECIES_PIDGEY, 5, 0, OTID_STRUCT_PRESET(0), 0);
    CreateMonWithIVs(&gPlayerParty[2], SPECIES_TOGEPI, 5, 0, OTID_STRUCT_PRESET(0), 0);
    SetMonData(&gPlayerParty[2], MON_DATA_HP, &hp);
    SetMonData(&gPlayerParty[2], MON_DATA_IS_EGG, &isEgg);

    NuzlockeDeleteFaintedPartyPokemon();
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_PIDGEY);
    EXPECT(GetMonData(&gPlayerParty[1], MON_DATA_IS_EGG));
    EXPECT_EQ(GetMonData(&gPlayerParty[2], MON_DATA_SPECIES), SPECIES_NONE);
    EXPECT(CheckBagHasItem(ITEM_NUGGET, 1));
    EXPECT_EQ(GetBoxMonData(GetBoxedMonPtr(0, 0), MON_DATA_SPECIES), deletion ? SPECIES_NONE : SPECIES_SENTRET);
}

TEST("ONE TYPE CHALLENGE: a line that has the type at some stage passes")
{
    struct CaptureChallengeChecks checks;

    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = TYPE_FLYING;
    EXPECT(DoesSpeciesPassOneTypeChallenge(SPECIES_PIDGEY));
    EXPECT(DoesSpeciesPassOneTypeChallenge(SPECIES_CHARMANDER)); // Charizard
    EXPECT(!DoesSpeciesPassOneTypeChallenge(SPECIES_RATTATA));
    GetCaptureChallengeChecks(SPECIES_RATTATA, FALSE, FALSE, &checks);
    EXPECT(checks.oneTypeBlocked);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = ONE_TYPE_OFF;
    EXPECT(DoesSpeciesPassOneTypeChallenge(SPECIES_RATTATA));
}
