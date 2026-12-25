#include "global.h"
#include "candy_jar.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_name_box.h"
#include "field_poison.h"
#include "load_save.h"
#include "move_relearner.h"
#include "option_menu.h"
#include "pokemon.h"
#include "pokeride.h"
#include "randomizer.h"
#include "string_util.h"
#include "task.h"
#include "wild_encounter.h"
#include "wild_encounter_ow.h"
#include "script.h"
#include "test/test.h"
#include "constants/event_objects.h"
#include "constants/field_poison.h"

// Smaller features of Plus, one or two tests each. A feature that grows past
// that gets a file of its own.

#define NOT_SHINY 0x12345678 // as a personality, with Original Trainer 0

static void MakeMon(struct Pokemon *mon, u32 species, u32 level)
{
    CreateMonWithIVs(mon, species, level, NOT_SHINY, OTID_STRUCT_PRESET(0), 0);
}

TEST("Options of Plus: an old save, all zeroes, reads the default of each")
{
    memset(&gSaveBlock3Ptr->challengeSettings, 0, sizeof(gSaveBlock3Ptr->challengeSettings));
    memset(&gSaveBlock3Ptr->extraOptions, 0, sizeof(gSaveBlock3Ptr->extraOptions));
    EXPECT(IsOverworldCatchEnabled());
    EXPECT(!IsGuaranteedCatchEnabled());
    EXPECT(!ShouldSkipNicknamePrompt());
    EXPECT(!IsFastWeatherEnabled());
    EXPECT(!IsDynamicWeatherEnabled());
    EXPECT(!IsDarkUiEnabled());
    gSaveBlock3Ptr->challengeSettings.noOverworldCatch = TRUE;
    EXPECT(!IsOverworldCatchEnabled());
}

TEST("Candy Jar: gives and takes EXP, up to 99,999,999")
{
    SetCandyJarExp(&gSaveBlock3Ptr->candyJarExp, 0);
    EXPECT(GiveCandyJarExp(3000));
    EXPECT(!TakeCandyJarExp(3001));
    EXPECT_EQ(GetCandyJarExp(), 3000);
    EXPECT(TakeCandyJarExp(1000));
    EXPECT_EQ(GetCandyJarExp(), 2000);
    EXPECT(!GiveCandyJarExp(99999999));
    EXPECT_EQ(GetCandyJarExp(), 99999999);
}

TEST("Candy Jar: a new encryption key keeps the balance")
{
    u32 oldKey = gSaveBlock2Ptr->encryptionKey, newKey = 0xDEADBEEF;

    SetCandyJarExp(&gSaveBlock3Ptr->candyJarExp, 123456);
    ApplyNewEncryptionKeyToCandyJarExp(newKey);
    gSaveBlock2Ptr->encryptionKey = newKey;
    EXPECT_EQ(GetCandyJarExp(), 123456);
    gSaveBlock2Ptr->encryptionKey = oldKey;
}

TEST("Alphas: caught ones have the mark, the Hidden Ability and an Egg move in the free slot")
{
    struct Pokemon mon;
    u16 eggMoves[MAX_RELEARNER_MOVES];
    u32 count, move, before[2];
    bool32 isEggMove = FALSE;

    MakeMon(&mon, SPECIES_EEVEE, 5);
    before[0] = MOVE_TACKLE;
    before[1] = MOVE_NONE;
    SetMonData(&mon, MON_DATA_MOVE1, &before[0]);
    for (u32 slot = 1; slot < MAX_MON_MOVES; slot++)
        SetMonData(&mon, MON_DATA_MOVE1 + slot, &before[1]);
    count = GetBoxMonEggMoves(&mon.box, eggMoves);
    EXPECT_GT(count, 0);
    MakeMonAlpha(&mon);
    EXPECT(GetMonData(&mon, MON_DATA_IS_ALPHA));
    EXPECT_EQ(GetMonAbility(&mon), gSpeciesInfo[SPECIES_EEVEE].abilities[2]);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_MOVE1), MOVE_TACKLE);
    move = GetMonData(&mon, MON_DATA_MOVE2);
    for (u32 i = 0; i < count; i++)
        isEggMove |= eggMoves[i] == move;
    EXPECT(isEggMove);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_MOVE3), MOVE_NONE);
}

TEST("Alphas: with four moves only the last is replaced")
{
    static const u16 sMoves[] = { MOVE_TACKLE, MOVE_GROWL, MOVE_SAND_ATTACK, MOVE_QUICK_ATTACK };
    struct Pokemon mon;

    MakeMon(&mon, SPECIES_EEVEE, 30);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        SetMonData(&mon, MON_DATA_MOVE1 + i, &sMoves[i]);
    MakeMonAlpha(&mon);
    for (u32 i = 0; i < MAX_MON_MOVES - 1; i++)
        EXPECT_EQ(GetMonData(&mon, MON_DATA_MOVE1 + i), sMoves[i]);
    EXPECT_NE(GetMonData(&mon, MON_DATA_MOVE4), MOVE_QUICK_ATTACK);
}

// The cap of the badges, plus 0 up to 3 badges, 8 up to 6, 12 beyond.
TEST("Alphas: the level one can be caught at")
{
    static const u8 sLimits[] = { 11, 16, 21, 25, 31 + 8, 36 + 8, 38 + 8, 45 + 12, 56 + 12 };

    gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap = 0;
    for (u32 badges = 0; badges <= 8; badges++)
    {
        if (badges != 0)
            FlagSet(FLAG_BADGE01_GET + badges - 1);
        EXPECT(IsAlphaCatchable(sLimits[badges]));
        EXPECT(!IsAlphaCatchable(sLimits[badges] + 1));
    }
    FlagSet(FLAG_IS_CHAMPION);
    EXPECT(IsAlphaCatchable(MAX_LEVEL));
}

TEST("Relearner: Egg and tutor moves only once paid for, and none for an Egg")
{
    struct Pokemon mon;
    bool32 isEgg = TRUE;

    MakeMon(&mon, SPECIES_EEVEE, 5);
    EXPECT(!CanBoxMonRelearnMoves(&mon.box, MOVE_RELEARNER_EGG_MOVES));
    EXPECT(!CanBoxMonRelearnMoves(&mon.box, MOVE_RELEARNER_TUTOR_MOVES));
    FlagSet(FLAG_EGG_MOVES_UNLOCKED);
    EXPECT(CanBoxMonRelearnMoves(&mon.box, MOVE_RELEARNER_EGG_MOVES));
    EXPECT(!CanBoxMonRelearnMoves(&mon.box, MOVE_RELEARNER_TUTOR_MOVES));
    FlagSet(FLAG_TUTOR_MOVES_UNLOCKED);
    EXPECT(CanBoxMonRelearnMoves(&mon.box, MOVE_RELEARNER_TUTOR_MOVES));
    SetMonData(&mon, MON_DATA_IS_EGG, &isEgg);
    EXPECT(!CanBoxMonRelearnMoves(&mon.box, MOVE_RELEARNER_EGG_MOVES));
    EXPECT(!CanBoxMonRelearnMoves(&mon.box, MOVE_RELEARNER_TUTOR_MOVES));
}

TEST("Relearner: an evolved Pokémon lists its first stage's Egg moves, less the known ones, once each")
{
    struct Pokemon mon;
    u16 base[MAX_RELEARNER_MOVES], evolved[MAX_RELEARNER_MOVES];
    u32 baseCount, count, known;

    MakeMon(&mon, SPECIES_BULBASAUR, 5);
    baseCount = GetBoxMonEggMoves(&mon.box, base);
    EXPECT_GT(baseCount, 1);
    MakeMon(&mon, SPECIES_VENUSAUR, 50);
    known = base[0];
    SetMonData(&mon, MON_DATA_MOVE1, &known);
    count = GetBoxMonEggMoves(&mon.box, evolved);
    EXPECT_EQ(count, baseCount - 1);
    for (u32 i = 0; i < count; i++)
    {
        EXPECT_NE(evolved[i], known);
        for (u32 j = 0; j < i; j++)
            EXPECT_NE(evolved[i], evolved[j]);
    }
}

TEST("Randomizer: MAP SEEDED gives the same Pokémon in the same place, by the player's seed")
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;
    u32 differentSlot = 0, differentSeed = 0;
    u16 first[12];

    cs->tx_Random_Chaos = FALSE;
    cs->tx_Random_WildPokemon = FALSE;
    EXPECT_EQ(RandomizeWildEncounter(SPECIES_RATTATA, 1, 2, WILD_AREA_LAND, 0), SPECIES_RATTATA);
    EXPECT(!IsWildRandomizerUnseeded());
    cs->tx_Random_WildPokemon = TRUE;
    cs->tx_Random_MapBased = FALSE;
    EXPECT(IsWildRandomizerUnseeded());
    cs->tx_Random_MapBased = TRUE;
    EXPECT(!IsWildRandomizerUnseeded());
    for (u32 slot = 0; slot < ARRAY_COUNT(first); slot++)
    {
        first[slot] = RandomizeWildEncounter(SPECIES_RATTATA, 1, 2, WILD_AREA_LAND, slot);
        EXPECT_EQ(RandomizeWildEncounter(SPECIES_RATTATA, 1, 2, WILD_AREA_LAND, slot), first[slot]);
        differentSlot += first[slot] != first[0];
    }
    EXPECT_GT(differentSlot, 0);
    gSaveBlock2Ptr->playerTrainerId[0] ^= 0xFF;
    for (u32 slot = 0; slot < ARRAY_COUNT(first); slot++)
        differentSeed += RandomizeWildEncounter(SPECIES_RATTATA, 1, 2, WILD_AREA_LAND, slot) != first[slot];
    EXPECT_GT(differentSeed, 0);
}

TEST("Randomizer: the Gen 1-3 scope keeps whole families and leaves the later ones out")
{
    gSaveBlock3Ptr->challengeSettings.tx_Random_GenScope = TRUE;
    EXPECT(IsSpeciesInGenScope(SPECIES_EEVEE));
    EXPECT(IsSpeciesInGenScope(SPECIES_SYLVEON));
    EXPECT(IsSpeciesInGenScope(SPECIES_MUNCHLAX));
    EXPECT(IsSpeciesInGenScope(SPECIES_ANNIHILAPE));
    EXPECT(!IsSpeciesInGenScope(SPECIES_BIDOOF));
    EXPECT(!IsSpeciesInGenScope(SPECIES_KINGAMBIT));
    gSaveBlock3Ptr->challengeSettings.tx_Random_GenScope = FALSE;
    EXPECT(IsSpeciesInGenScope(SPECIES_BIDOOF));
}

TEST("Randomizer: Red's Path is fought as it was")
{
    gSaveBlock3Ptr->challengeSettings.tx_Random_Trainer = TRUE;
    EXPECT(RandomizerFeatureEnabled(RANDOMIZE_TRAINER_MON));
    FlagSet(FLAG_REDS_PATH_BATTLE);
    EXPECT(!RandomizerFeatureEnabled(RANDOMIZE_TRAINER_MON));
    FlagClear(FLAG_REDS_PATH_BATTLE);
}

TEST("Riding Pokémon: who can carry the player, swim and fly")
{
    u32 species = SPECIES_NONE;
    bool32 ride = FALSE, swim = FALSE, fly = FALSE;
    PARAMETRIZE { species = SPECIES_TAUROS; ride = TRUE; }
    PARAMETRIZE { species = SPECIES_LAPRAS; ride = TRUE; swim = TRUE; }
    PARAMETRIZE { species = SPECIES_CHARIZARD; ride = TRUE; fly = TRUE; }
    PARAMETRIZE { species = SPECIES_LUGIA; ride = TRUE; swim = TRUE; fly = TRUE; }
    PARAMETRIZE { species = SPECIES_CATERPIE; }

    EXPECT_EQ(PokeRide_IsValidRideSpecies(species), ride);
    EXPECT_EQ(PokeRide_IsValidRideSwimSpecies(species), swim);
    EXPECT_EQ(PokeRide_IsValidRideFlySpecies(species), fly);
}

TEST("Riding Pokémon: an Egg or a fainted Pokémon is no mount")
{
    u32 hp = 0, isEgg = TRUE;

    ZeroPlayerPartyMons();
    MakeMon(&gPlayerParty[0], SPECIES_TAUROS, 20);
    MakeMon(&gPlayerParty[1], SPECIES_CATERPIE, 20);
    CalculatePlayerPartyCount();
    EXPECT(PokeRide_HasMountAvailable());
    SetMonData(&gPlayerParty[0], MON_DATA_HP, &hp);
    EXPECT(!PokeRide_HasMountAvailable());
    MakeMon(&gPlayerParty[0], SPECIES_TAUROS, 20);
    SetMonData(&gPlayerParty[0], MON_DATA_IS_EGG, &isEgg);
    EXPECT(!PokeRide_HasMountAvailable());
}

TEST("POISON SURVIVE: poison in the field stops at 1 HP, and leaves a fainted Pokémon alone")
{
    u32 status = STATUS1_POISON, hp = 2, survive = TRUE, hpLeft = 0, result = 0;
    PARAMETRIZE { survive = FALSE; hp = 3; hpLeft = 2; result = FLDPSN_PSN; }
    PARAMETRIZE { survive = FALSE; hp = 1; hpLeft = 0; result = FLDPSN_FNT; }
    PARAMETRIZE { survive = TRUE;  hp = 3; hpLeft = 2; result = FLDPSN_PSN; }
    PARAMETRIZE { survive = TRUE;  hp = 2; hpLeft = 1; result = FLDPSN_FNT; }
    PARAMETRIZE { survive = TRUE;  hp = 0; hpLeft = 0; result = FLDPSN_NONE; }

    ZeroPlayerPartyMons();
    MakeMon(&gPlayerParty[0], SPECIES_RATTATA, 20);
    SetMonData(&gPlayerParty[0], MON_DATA_STATUS, &status);
    SetMonData(&gPlayerParty[0], MON_DATA_HP, &hp);
    gSaveBlock3Ptr->challengeSettings.tx_Mode_PoisonSurvive = survive;
    EXPECT_EQ(DoPoisonFieldEffect(), result);
    ResetTasks(); // the flash of the screen
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HP), hpLeft);
}

TEST("PLAYER IVs: normal, all 31, or 30 and 31")
{
    static const u8 sLowest[] = { 0, 31, 30 };
    struct Pokemon mon;

    for (u32 setting = 0; setting < ARRAY_COUNT(sLowest); setting++)
    {
        gSaveBlock3Ptr->challengeSettings.tx_Challenges_MaxPartyIVs = setting;
        MakeMon(&mon, SPECIES_RATTATA, 20);
        SetBoxMonIVs(&mon.box, 5);
        for (u32 stat = 0; stat < NUM_STATS; stat++)
        {
            u32 iv = GetMonData(&mon, MON_DATA_HP_IV + stat);

            if (setting == 0)
                EXPECT_EQ(iv, 5);
            else
                EXPECT_GE(iv, sLowest[setting]);
        }
    }
}

TEST("PLAYER EVs = NO: no EVs from battles until Red is beaten")
{
    ZeroPlayerPartyMons();
    MakeMon(&gPlayerParty[0], SPECIES_RATTATA, 20);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_NoEVs = TRUE;
    MonGainEVs(&gPlayerParty[0], SPECIES_PIDGEY);
    EXPECT_EQ(GetMonEVCount(&gPlayerParty[0]), 0);
    FlagSet(FLAG_DEFEATED_RED);
    MonGainEVs(&gPlayerParty[0], SPECIES_PIDGEY);
    EXPECT_GT(GetMonEVCount(&gPlayerParty[0]), 0);
}

TEST("Name plates: a passer-by's role, and what a script says about it")
{
    gObjectEvents[1].graphicsId = OBJ_EVENT_GFX_BEAUTY_HNS;
    SpeakerName_ResetForScript();
    gSpeakerName = NULL;
    SpeakerName_ResolveForMessage();
    EXPECT(gSpeakerName == NULL); // nobody was talked to
    SpeakerName_SetFromObjectEvent(1);
    EXPECT(SpeakerName_ScriptTalksToObject());
    SpeakerName_ResolveForMessage();
    EXPECT_EQ(StringCompare(gSpeakerName, COMPOUND_STRING("BEAUTY")), 0);

    gSpeakerName = NULL;
    SpeakerName_SetScriptSpeaker(COMPOUND_STRING("ELM"));
    SpeakerName_ResolveForMessage();
    EXPECT_EQ(StringCompare(gSpeakerName, COMPOUND_STRING("ELM")), 0);

    gSpeakerName = NULL;
    gObjectEvents[1].graphicsId = OBJ_EVENT_GFX_ITEM_BALL;
    SpeakerName_SetFromObjectEvent(1);
    SpeakerName_ResolveForMessage();
    EXPECT(gSpeakerName == NULL);

    // A script that ends with a warp: the next map starts with no speaker.
    SpeakerName_SetScriptSpeaker(COMPOUND_STRING("SAILOR"));
    ScriptContext_Init();
    SpeakerName_ResolveForMessage();
    EXPECT(gSpeakerName == NULL);
}
