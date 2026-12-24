#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "test/test.h"
#include "constants/items.h"

// ARCEUS FORMULAS outside battles: stats, HP kept across a switch, potions.
// Damage is in test/battle/arceus_formulas.c.

// Mew: 100 in every base stat, so one number checks all five.
static void CreateMew(struct Pokemon *mon, u32 level, u32 iv, u32 ev, u32 nature)
{
    CreateMonWithIVs(mon, SPECIES_MEW, level, 0, OTID_STRUCT_PRESET(0), iv);
    SetMonData(mon, MON_DATA_HIDDEN_NATURE, &nature);
    for (u32 i = 0; i < NUM_STATS; i++)
        SetMonData(mon, MON_DATA_HP_EV + i, &ev);
    CalculateMonStats(mon);
}

static void SetArceusFormulas(bool32 enabled)
{
    gSaveBlock3Ptr->extraOptions.arceusFormulas = enabled;
}

// Expected values: PKHeX's PA8.cs (GetStatHp, GetStat, GetGanbaruStat) redone
// in single precision outside this code base. With exact maths the level 58
// stats would be 167 and the level 59 HP 242.
TEST("ARCEUS FORMULAS: stats match Legends: Arceus")
{
    u32 level = 50, iv = 0, ev = 0, hp = 0, stat = 0;
    struct Pokemon mon;

    PARAMETRIZE { level = 58; hp = 239; stat = 166; }
    PARAMETRIZE { level = 59; hp = 241; stat = 169; }
    // Effort level from the IV: 1 from 20, 2 from 26, 3 at 31.
    PARAMETRIZE { iv = 19; hp = 220; stat = 153; }
    PARAMETRIZE { iv = 20; hp = 228; stat = 161; }
    PARAMETRIZE { iv = 25; hp = 228; stat = 161; }
    PARAMETRIZE { iv = 26; hp = 232; stat = 165; }
    PARAMETRIZE { iv = 30; hp = 232; stat = 165; }
    PARAMETRIZE { iv = 31; hp = 236; stat = 169; }
    // Up to 7 more from the EVs, 10 with both.
    PARAMETRIZE { ev = 252; hp = 276; stat = 209; }
    PARAMETRIZE { iv = 31; ev = 128; hp = 256; stat = 189; }
    PARAMETRIZE { iv = 31; ev = 252; hp = 320; stat = 253; }

    ASSUME(GetSpeciesBaseHP(SPECIES_MEW) == 100);
    for (u32 i = STAT_ATK; i < NUM_STATS; i++)
        ASSUME(GetSpeciesBaseStat(SPECIES_MEW, i) == 100);

    SetArceusFormulas(TRUE);
    CreateMew(&mon, level, iv, ev, NATURE_HARDY);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_MAX_HP), hp);
    for (u32 i = STAT_ATK; i < NUM_STATS; i++)
        EXPECT_EQ(GetMonData(&mon, MON_DATA_MAX_HP + i), stat);
}

// 153 of base term and 100 of effort bonus: a nature on the total would give
// 278 and 227.
TEST("ARCEUS FORMULAS: the nature does not touch the effort bonus")
{
    struct Pokemon mon;

    SetArceusFormulas(TRUE);
    CreateMew(&mon, 50, 31, 252, NATURE_ADAMANT);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ATK), 266);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPATK), 239);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_DEF), 253);
}

// Level 50 Mew without IVs and EVs: 160 HP classic, 220 Arceus.
TEST("ARCEUS FORMULAS: a switch keeps each party Pokémon's share of HP")
{
    u32 hp = 0, arceusHp = 0;

    PARAMETRIZE { hp = 160; arceusHp = 220; }
    PARAMETRIZE { hp = 159; arceusHp = 219; } // hurt stays hurt
    PARAMETRIZE { hp = 51;  arceusHp = 70; }  // 50 on the way back if truncated
    PARAMETRIZE { hp = 1;   arceusHp = 1; }
    PARAMETRIZE { hp = 0;   arceusHp = 0; }   // fainted stays fainted

    SetArceusFormulas(FALSE);
    CreateMew(&gPlayerParty[0], 50, 0, 0, NATURE_HARDY);
    ASSUME(GetMonData(&gPlayerParty[0], MON_DATA_MAX_HP) == 160);
    SetMonData(&gPlayerParty[0], MON_DATA_HP, &hp);

    SetArceusFormulas(TRUE);
    RecalculatePartyStats();
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_MAX_HP), 220);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HP), arceusHp);

    SetArceusFormulas(FALSE);
    RecalculatePartyStats();
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_MAX_HP), 160);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HP), hp);
}

// The PC and the Day Care store the HP lost, not the HP left.
TEST("ARCEUS FORMULAS: a switch keeps the share of HP of stored Pokémon")
{
    u32 hp = 70;
    struct Pokemon mon;

    SetArceusFormulas(TRUE);
    CreateMew(&mon, 50, 0, 0, NATURE_HARDY);
    ASSUME(GetMonData(&mon, MON_DATA_MAX_HP) == 220);
    SetMonData(&mon, MON_DATA_HP, &hp);
    SetBoxMonAt(0, 0, &mon.box);
    SetBoxMonAt(TOTAL_BOXES_COUNT - 1, IN_BOX_COUNT - 1, &mon.box);
    gSaveBlock1Ptr->daycare.mons[DAYCARE_MON_COUNT - 1].mon = mon.box;

    SetArceusFormulas(FALSE);
    ConvertStoredMonsHPForStatFormulaSwitch();
    BoxMonToMon(GetBoxedMonPtr(0, 0), &mon);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP), 51);
    BoxMonToMon(GetBoxedMonPtr(TOTAL_BOXES_COUNT - 1, IN_BOX_COUNT - 1), &mon);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP), 51);
    BoxMonToMon(&gSaveBlock1Ptr->daycare.mons[DAYCARE_MON_COUNT - 1].mon, &mon);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP), 51);
}

// 210 HP lost with 160 at most used to come out of the PC as 65,000-odd HP.
TEST("ARCEUS FORMULAS: more HP lost than the classic maximum withdraws at 0")
{
    u32 hp = 10;
    struct Pokemon mon, withdrawn;

    SetArceusFormulas(TRUE);
    CreateMew(&mon, 50, 0, 0, NATURE_HARDY);
    SetMonData(&mon, MON_DATA_HP, &hp);

    SetArceusFormulas(FALSE);
    BoxMonToMon(&mon.box, &withdrawn);
    EXPECT_EQ(GetMonData(&withdrawn, MON_DATA_MAX_HP), 160);
    EXPECT_EQ(GetMonData(&withdrawn, MON_DATA_HP), 0);
}

TEST("ARCEUS FORMULAS: potions used from the menu heal what they heal in Arceus")
{
    enum Item item = ITEM_NONE;
    bool32 arceus = FALSE;
    u32 heal = 0, hp = 1;

    PARAMETRIZE { item = ITEM_POTION;       arceus = FALSE; heal = 20; }
    PARAMETRIZE { item = ITEM_POTION;       arceus = TRUE;  heal = 60; }
    PARAMETRIZE { item = ITEM_SUPER_POTION; arceus = TRUE;  heal = 100; }
    PARAMETRIZE { item = ITEM_HYPER_POTION; arceus = TRUE;  heal = 150; }
    PARAMETRIZE { item = ITEM_LEMONADE;     arceus = TRUE;  heal = 70; }

    SetArceusFormulas(arceus);
    CreateMew(&gPlayerParty[0], 100, 31, 0, NATURE_HARDY);
    SetMonData(&gPlayerParty[0], MON_DATA_HP, &hp);
    EXPECT(!ExecuteTableBasedItemEffect(&gPlayerParty[0], item, 0, 0, TRUE, 1));
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HP), 1 + heal);
}
