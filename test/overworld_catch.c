#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "item.h"
#include "overworld_catch.h"
#include "pokemon.h"
#include "test/test.h"
#include "constants/items.h"

static void SetJohtoBadges(u32 count)
{
    for (u32 i = 0; i < 8; i++)
    {
        if (i < count)
            FlagSet(FLAG_BADGE01_GET + i);
        else
            FlagClear(FLAG_BADGE01_GET + i);
    }
}

// A level 5 Rattata at full HP: rank 1, no rank malus even without badges.
static struct CaptureParams RattataParams(enum Item ball)
{
    struct CaptureParams params = {
        .species = SPECIES_RATTATA,
        .hp = 100,
        .maxHP = 100,
        .level = 5,
        .types = { TYPE_NORMAL, TYPE_NORMAL, TYPE_MYSTERY },
        .playerSpecies = SPECIES_WOBBUFFET,
        .playerLevel = 5,
        .ballItem = ball,
    };
    return params;
}

// Worked out by hand from Bulbapedia's formula, rate 135:
// 0.75 * 135 + 30 * (rank + 1/3 at full HP * ball * status * behavior * back)
// = 101.25 + 10 * ball * status * behavior * back.
TEST("ARCEUS FORMULAS catch: Ball, status, behavior, a hit from behind and HP")
{
    enum Item ball = ITEM_POKE_BALL;
    u32 status = STATUS1_NONE, hp = 100, expected = 0;
    bool32 noticed = TRUE, back = FALSE;
    struct CaptureParams params;

    PARAMETRIZE { expected = 108; }                                         // + 7.5
    PARAMETRIZE { ball = ITEM_GREAT_BALL; expected = 116; }                 // + 15
    PARAMETRIZE { ball = ITEM_ULTRA_BALL; expected = 123; }                 // + 22.5
    PARAMETRIZE { ball = ITEM_PREMIER_BALL; expected = 108; }               // its own x1, times 0.75
    PARAMETRIZE { noticed = FALSE; expected = 116; }                        // x2
    PARAMETRIZE { back = TRUE; expected = 114; }                            // x1.75: + 13.125
    PARAMETRIZE { noticed = FALSE; back = TRUE; expected = 127; }           // + 26.25
    PARAMETRIZE { status = STATUS1_SLEEP; expected = 116; }                 // x2
    PARAMETRIZE { status = STATUS1_PARALYSIS; expected = 116; }             // x2 too
    PARAMETRIZE { hp = 1; expected = 123; }                                 // 298/300: + 22.35
    PARAMETRIZE { ball = ITEM_ULTRA_BALL; status = STATUS1_SLEEP; hp = 1; noticed = FALSE; back = TRUE; expected = 255; }

    params = RattataParams(ball);
    params.hp = hp;
    params.status1 = status;
    EXPECT_EQ(ComputeArceusCaptureOddsFromParams(&params, noticed, back), expected);
}

TEST("ARCEUS FORMULAS catch: a Ball's own effect counts, times 0.75")
{
    struct CaptureParams params = RattataParams(ITEM_NET_BALL);

    EXPECT_EQ(ComputeArceusCaptureOddsFromParams(&params, TRUE, FALSE), 108);
    params.types[0] = params.types[1] = TYPE_WATER;
    EXPECT_EQ(ComputeArceusCaptureOddsFromParams(&params, TRUE, FALSE), 127); // 3.5 * 0.75: + 26.25
}

// -30 for each rank the player is behind, 5 at most; below 0 no catch.
TEST("ARCEUS FORMULAS catch: rank of the player against the Pokémon's")
{
    u32 badges = 0, level = 5, expected = 0;
    bool32 champion = FALSE, alpha = FALSE;
    struct CaptureParams params;

    PARAMETRIZE { level = 10; expected = 108; }
    PARAMETRIZE { level = 11; expected = 78; }                  // rank 2
    PARAMETRIZE { level = 35; expected = 18; }                  // rank 4: 108.75 - 90
    PARAMETRIZE { level = 35; badges = 3; expected = 108; }
    PARAMETRIZE { level = 35; badges = 2; champion = TRUE; expected = 108; }
    PARAMETRIZE { level = 100; expected = 0; }
    PARAMETRIZE { level = 100; badges = 8; champion = TRUE; expected = 108; }
    PARAMETRIZE { alpha = TRUE; expected = 0; }                 // rank 1 + 4: 108.75 - 120
    PARAMETRIZE { alpha = TRUE; badges = 3; expected = 78; }

    SetJohtoBadges(badges);
    if (champion)
        FlagSet(FLAG_IS_CHAMPION);
    else
        FlagClear(FLAG_IS_CHAMPION);
    params = RattataParams(ITEM_POKE_BALL);
    params.level = level;
    params.isAlpha = alpha;
    EXPECT_EQ(ComputeArceusCaptureOddsFromParams(&params, TRUE, FALSE), expected);
}

// FLAG_BADGE09_GET is the first of the eight right after Johto's.
TEST("ARCEUS FORMULAS catch: Kanto badges do not raise the player's rank")
{
    struct CaptureParams params = RattataParams(ITEM_POKE_BALL);

    params.level = 35;
    FlagSet(FLAG_BADGE09_GET);
    FlagSet(FLAG_BADGE10_GET);
    FlagSet(FLAG_BADGE11_GET);
    EXPECT_EQ(ComputeArceusCaptureOddsFromParams(&params, TRUE, FALSE), 18);
}

TEST("ARCEUS FORMULAS catch: legendary Pokémon keep their own catch rate")
{
    struct CaptureParams params = RattataParams(ITEM_POKE_BALL);

    ASSUME(gSpeciesInfo[SPECIES_ZAPDOS].isSubLegendary);
    ASSUME(gSpeciesInfo[SPECIES_ZAPDOS].catchRate == 3);
    params.species = SPECIES_ZAPDOS;
    EXPECT_EQ(ComputeArceusCaptureOddsFromParams(&params, TRUE, FALSE), 9); // 2.25 + 7.5
}

TEST("EASY CATCH and the Master Ball always catch, with either formula")
{
    enum Item ball = ITEM_POKE_BALL;
    bool32 easyCatch = FALSE, guaranteed = FALSE;
    struct CaptureParams params;

    PARAMETRIZE { guaranteed = FALSE; }
    PARAMETRIZE { easyCatch = TRUE; guaranteed = TRUE; }
    PARAMETRIZE { ball = ITEM_MASTER_BALL; guaranteed = TRUE; }

    gSaveBlock3Ptr->challengeSettings.guaranteedCatch = easyCatch;
    params = RattataParams(ball);
    params.level = 100;
    params.species = SPECIES_ZAPDOS;
    EXPECT_EQ(ComputeArceusCaptureOddsFromParams(&params, TRUE, FALSE) == (u32)CAPTURE_GUARANTEED, guaranteed);
    EXPECT_EQ(ComputeCaptureOddsFromParams(&params) == (u32)CAPTURE_GUARANTEED, guaranteed);
}

// The field has no turns: "first turn" there is a Pokémon that has not noticed
// the player. Level 22 keeps clear of the low level and missing badge rules.
TEST("Overworld catch: a Quick Ball loses its bonus on a Pokémon that noticed the player")
{
    struct CaptureParams params = RattataParams(ITEM_POKE_BALL);
    u32 plain;

    params.level = 22;
    params.maxHP = params.hp = 90;
    plain = ComputeCaptureOddsFromParams(&params);
    params.ballItem = ITEM_QUICK_BALL;
    EXPECT_EQ(ComputeCaptureOddsFromParams(&params), plain * 4);
    params.quickBallSpent = TRUE;
    EXPECT_EQ(ComputeCaptureOddsFromParams(&params), plain);
}

TEST("Overworld catch: which heights a Ball can cross")
{
    EXPECT(!OverworldCatch_AreLevelsApart(3, 3));
    EXPECT(OverworldCatch_AreLevelsApart(3, 4));
    EXPECT(!OverworldCatch_AreLevelsApart(1, 3)); // water and the shore
    EXPECT(OverworldCatch_AreLevelsApart(1, 4));
    EXPECT(!OverworldCatch_AreLevelsApart(0, 4)); // stairs
    EXPECT(!OverworldCatch_AreLevelsApart(4, 15)); // bridges
}

TEST("Overworld catch: the GS Ball is never the Ball picked by itself")
{
    ClearBag();
    gLastThrownBall = ITEM_NONE;
    AddBagItem(ITEM_GS_BALL, 1);
    ASSUME(GetItemPocket(ITEM_GS_BALL) == POCKET_POKE_BALLS);
    EXPECT_EQ(OverworldCatch_GetSelectedBall(), ITEM_NONE);
    AddBagItem(ITEM_GREAT_BALL, 1);
    EXPECT_EQ(OverworldCatch_GetSelectedBall(), ITEM_GREAT_BALL);
    gLastThrownBall = ITEM_GS_BALL; // scrolled to: the player's choice
    EXPECT_EQ(OverworldCatch_GetSelectedBall(), ITEM_GS_BALL);
}
