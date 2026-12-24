#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "test/test.h"

// Sorting moves every stored Pokémon: a mistake here loses some.

static void PutInBox(u32 slot, u32 species, u32 level, u32 personality, bool32 isEgg)
{
    struct Pokemon mon;

    CreateMonWithIVs(&mon, species, level, personality, OTID_STRUCT_PRESET(0), 0);
    SetMonData(&mon, MON_DATA_IS_EGG, &isEgg);
    gPokemonStoragePtr->boxes[slot / IN_BOX_COUNT][slot % IN_BOX_COUNT] = mon.box;
}

static u32 SpeciesAt(u32 slot)
{
    return GetBoxMonData(&gPokemonStoragePtr->boxes[slot / IN_BOX_COUNT][slot % IN_BOX_COUNT], MON_DATA_SPECIES);
}

static u32 PersonalityAt(u32 slot)
{
    return GetBoxMonData(&gPokemonStoragePtr->boxes[slot / IN_BOX_COUNT][slot % IN_BOX_COUNT], MON_DATA_PERSONALITY);
}

TEST("Box sort: by Pokédex or name, the highest level first, then Eggs, then the free slots")
{
    bool32 byName = FALSE;
    PARAMETRIZE { byName = FALSE; }
    PARAMETRIZE { byName = TRUE; }

    ResetPokemonStorageSystem();
    EnableNationalPokedex();
    PutInBox(2, SPECIES_RATTATA, 5, 100, TRUE);
    PutInBox(5, SPECIES_ABRA, 10, 101, FALSE);
    PutInBox(9, SPECIES_BULBASAUR, 10, 102, FALSE);
    PutInBox(20, SPECIES_BULBASAUR, 30, 103, FALSE);
    PutInBox(IN_BOX_COUNT, SPECIES_MEW, 5, 104, FALSE); // the next box stays as it is
    SortBoxSlots(0, IN_BOX_COUNT, byName);

    // By number: Bulbasaur 1, Abra 63. By name: Abra, Bulbasaur.
    EXPECT_EQ(PersonalityAt(0), byName ? 101 : 103);
    EXPECT_EQ(PersonalityAt(1), byName ? 103 : 102);
    EXPECT_EQ(PersonalityAt(2), byName ? 102 : 101);
    EXPECT_EQ(PersonalityAt(3), 100); // the Egg
    for (u32 slot = 4; slot < IN_BOX_COUNT; slot++)
        EXPECT_EQ(SpeciesAt(slot), SPECIES_NONE);
    EXPECT_EQ(PersonalityAt(IN_BOX_COUNT), 104);
}

TEST("Box sort: every Pokémon of full Boxes is still there, once")
{
    const u32 count = TOTAL_BOXES_COUNT * IN_BOX_COUNT;
    u8 seen[TOTAL_BOXES_COUNT * IN_BOX_COUNT] = {0};

    ResetPokemonStorageSystem();
    EnableNationalPokedex();
    for (u32 slot = 0; slot < count; slot++)
        PutInBox(slot, 1 + (slot * 97) % 251, 1 + slot % 100, 0x10000 + slot, FALSE);
    SortBoxSlots(0, count, FALSE);
    for (u32 slot = 0; slot < count; slot++)
    {
        u32 id = PersonalityAt(slot) - 0x10000;

        EXPECT_LT(id, count);
        EXPECT(!seen[id]);
        seen[id] = TRUE;
        EXPECT_EQ(SpeciesAt(slot), 1 + (id * 97) % 251);
        if (slot != 0)
            EXPECT_GE(SpeciesAt(slot), SpeciesAt(slot - 1)); // 1-251: the National order
    }
}
