#include "global.h"
#include "dexnav.h"
#include "event_data.h"
#include "test/test.h"

extern u16 gDexNavSpecies;

TEST("DexNav: the chain grows on the registered species, stops at 100 and breaks on another")
{
    VarSet(DN_VAR_SPECIES, SPECIES_RATTATA);
    gDexNavSpecies = SPECIES_RATTATA;
    gSaveBlock3Ptr->dexNavChain = 0;
    for (u32 i = 1; i <= DEXNAV_CHAIN_MAX + 1; i++)
    {
        IncrementDexNavChain();
        EXPECT_EQ(gSaveBlock3Ptr->dexNavChain, min(i, DEXNAV_CHAIN_MAX));
    }
    gDexNavSpecies = SPECIES_PIDGEY;
    IncrementDexNavChain();
    EXPECT_EQ(gSaveBlock3Ptr->dexNavChain, 0);
}

TEST("DexNav: the search level is the registered species' and stops at 255")
{
    VarSet(DN_VAR_SPECIES, SPECIES_RATTATA);
    VarSet(DN_VAR_SEARCH_LEVEL, 253);
    gDexNavSpecies = SPECIES_PIDGEY;
    TryIncrementSpeciesSearchLevel();
    EXPECT_EQ(VarGet(DN_VAR_SEARCH_LEVEL), 253);
    gDexNavSpecies = SPECIES_RATTATA;
    for (u32 i = 0; i < 4; i++)
        TryIncrementSpeciesSearchLevel();
    EXPECT_EQ(VarGet(DN_VAR_SEARCH_LEVEL), 255);
}

TEST("DexNav: more shiny rolls at a chain of 50 and 100")
{
    u32 chain = 0, rolls = 0;
    PARAMETRIZE { chain = 0;   rolls = 0; }
    PARAMETRIZE { chain = 49;  rolls = 0; }
    PARAMETRIZE { chain = 50;  rolls = 5; }
    PARAMETRIZE { chain = 99;  rolls = 5; }
    PARAMETRIZE { chain = 100; rolls = 10; }

    gSaveBlock3Ptr->dexNavChain = chain;
    for (u32 i = 0; i < 50; i++)
    {
        u32 got = CalculateDexNavShinyRolls();
        EXPECT(got == rolls || got == rolls + 4); // + 4 is a 4% chance
    }
}

TEST("DexNav: another map breaks the chain")
{
    gSaveBlock3Ptr->dexNavChain = 40;
    VarSet(DN_VAR_STEP_COUNTER, 12);
    ResetDexNavSearch();
    EXPECT_EQ(gSaveBlock3Ptr->dexNavChain, 0);
    EXPECT_EQ(VarGet(DN_VAR_STEP_COUNTER), 0);
}
