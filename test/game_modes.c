#include "global.h"
#include "ow_synchronize.h"
#include "pokemon.h"
#include "random.h"
#include "test/test.h"
#include "constants/abilities.h"
#include "constants/items.h"
#include "constants/moves.h"

// The modes of the challenge menu, on and off. The runner plays with the
// recommended ones, all on, so nothing else covers a player who turns one off.
// The ones that act in battle are in test/battle/game_modes.c.

static bool32 LearnsByLevelUp(u32 species, enum Move move)
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);

    for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].move == move)
            return TRUE;
    }
    return FALSE;
}

static bool32 HasEggMove(u32 species, enum Move move)
{
    const u16 *learnset = GetSpeciesEggMoves(species);

    for (u32 i = 0; learnset[i] != MOVE_UNAVAILABLE; i++)
    {
        if (learnset[i] == move)
            return TRUE;
    }
    return FALSE;
}

TEST("MODERN MOVES off gives the Gen 3 level-up moves")
{
    bool32 modern = FALSE;
    PARAMETRIZE { modern = FALSE; }
    PARAMETRIZE { modern = TRUE; }

    gSaveBlock3Ptr->challengeSettings.tx_Mode_Modern_Moves = modern;
    EXPECT_EQ(LearnsByLevelUp(SPECIES_CHARMANDER, MOVE_RAGE), !modern);
    EXPECT_EQ(LearnsByLevelUp(SPECIES_CHARMANDER, MOVE_METAL_CLAW), modern);
    // Not in Gen 3: its own moves either way.
    EXPECT(LearnsByLevelUp(SPECIES_RIOLU, MOVE_FORCE_PALM));
}

TEST("MODERN MOVES off gives the Gen 3 egg moves")
{
    bool32 modern = FALSE;
    PARAMETRIZE { modern = FALSE; }
    PARAMETRIZE { modern = TRUE; }

    gSaveBlock3Ptr->challengeSettings.tx_Mode_Modern_Moves = modern;
    EXPECT_EQ(HasEggMove(SPECIES_CHARMANDER, MOVE_ROCK_SLIDE), !modern);
    EXPECT_EQ(HasEggMove(SPECIES_CHARMANDER, MOVE_METAL_CLAW), modern);
    EXPECT(HasEggMove(SPECIES_RIOLU, MOVE_BULLET_PUNCH));
}

TEST("LEGENDARY ABILITIES replaces only the first ability, and only when on")
{
    u32 species = SPECIES_NONE;
    enum Ability custom = ABILITY_NONE;
    PARAMETRIZE { species = SPECIES_ZAPDOS; custom = ABILITY_LIGHTNING_ROD; }
    PARAMETRIZE { species = SPECIES_MEWTWO; custom = ABILITY_SYNCHRONIZE; }
    PARAMETRIZE { species = SPECIES_HO_OH;  custom = ABILITY_SERENE_GRACE; }

    ASSUME(GetSpeciesAbility(species, 0) == ABILITY_PRESSURE);

    gSaveBlock3Ptr->challengeSettings.tx_Mode_Legendary_Abilities = 1;
    EXPECT_EQ(GetAbilityBySpecies(species, 0), custom);
    EXPECT_EQ(GetAbilityBySpecies(species, 2), GetSpeciesAbility(species, 2));

    gSaveBlock3Ptr->challengeSettings.tx_Mode_Legendary_Abilities = 0;
    EXPECT_EQ(GetAbilityBySpecies(species, 0), ABILITY_PRESSURE);
}

// On, the Gen 8 rule: always. Off, the Gen 3 one: half the time.
TEST("SYNCHRONIZE off gives the lead's nature to half of the wild Pokémon")
{
    enum GeneratedMonOrigin origin = WILDMON_ORIGIN;
    u32 matches = 0;
    PARAMETRIZE { origin = WILDMON_ORIGIN; }
    PARAMETRIZE { origin = STATIC_WILDMON_ORIGIN; }

    // The personality picks the nature.
    CreateMonWithIVs(&gPlayerParty[0], SPECIES_MEW, 50, NATURE_ADAMANT, OTID_STRUCT_PRESET(0), 0);
    ASSUME(GetMonAbility(&gPlayerParty[0]) == ABILITY_SYNCHRONIZE);

    SeedRng(0);
    gSaveBlock3Ptr->challengeSettings.tx_Mode_Synchronize = 1;
    for (u32 i = 0; i < 200; i++)
        matches += (GetSynchronizedNature(origin, SPECIES_RATTATA) == NATURE_ADAMANT);
    EXPECT_EQ(matches, 200);

    matches = 0;
    gSaveBlock3Ptr->challengeSettings.tx_Mode_Synchronize = 0;
    for (u32 i = 0; i < 200; i++)
        matches += (GetSynchronizedNature(origin, SPECIES_RATTATA) == NATURE_ADAMANT);
    EXPECT_GT(matches, 70);
    EXPECT_LT(matches, 130);

    EXPECT_EQ(GetSynchronizedNature(ROAMER_ORIGIN, SPECIES_RATTATA), NATURE_RANDOM);
}

TEST("NEW SITRUS off heals 30 HP from the menu, on a quarter of the maximum")
{
    bool32 newSitrus = FALSE;
    u32 maxHp, hp = 1;
    PARAMETRIZE { newSitrus = FALSE; }
    PARAMETRIZE { newSitrus = TRUE; }

    gSaveBlock3Ptr->challengeSettings.tx_Mode_New_Citrus = newSitrus;
    CreateMonWithIVs(&gPlayerParty[0], SPECIES_WOBBUFFET, 100, 0, OTID_STRUCT_PRESET(0), 0);
    maxHp = GetMonData(&gPlayerParty[0], MON_DATA_MAX_HP);
    ASSUME(maxHp / 4 > 30);
    SetMonData(&gPlayerParty[0], MON_DATA_HP, &hp);
    EXPECT(!ExecuteTableBasedItemEffect(&gPlayerParty[0], ITEM_SITRUS_BERRY, 0, 0, TRUE, 1));
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HP), 1 + (newSitrus ? maxHp / 4 : 30));
}
