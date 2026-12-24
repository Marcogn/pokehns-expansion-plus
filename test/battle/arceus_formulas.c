#include "global.h"
#include "event_data.h"
#include "test/battle.h"

// ARCEUS FORMULAS in battle. Every expected value is worked out by hand from
// ((100 + A + 15 L) * P / (D + 50)) / 5, the Legends: Arceus base damage
// (Bulbapedia, Damage). Level 50, 100 in every stat, power 40:
// 950 * 40 / 150 = 253, 253 / 5 = 50 (classic formula: 19). The runner rolls
// the lowest damage (85%) unless told otherwise.
// Stats and potions out of battle are in test/arceus_formulas.c.

#define ARCEUS_FORMULAS(enabled) (gSaveBlock3Ptr->extraOptions.arceusFormulas = (enabled))
#define HIGHEST_ROLL WITH_RNG(RNG_DAMAGE_MODIFIER, 0)
#define EVEN_STATS Level(50); MaxHP(400); HP(400); Attack(100); Defense(100); SpAttack(100); SpDefense(100)

ASSUMPTIONS
{
    ASSUME(GetMovePower(MOVE_SCRATCH) == 40);
    ASSUME(GetMoveCategory(MOVE_SCRATCH) == DAMAGE_CATEGORY_PHYSICAL);
    ASSUME(GetMovePower(MOVE_POWDER_SNOW) == 40);
    ASSUME(GetMovePower(MOVE_WATER_GUN) == 40);
}

SINGLE_BATTLE_TEST("ARCEUS FORMULAS: base damage")
{
    bool32 arceus;
    s16 damage, expected;
    PARAMETRIZE { arceus = FALSE; expected = 19; }
    PARAMETRIZE { arceus = TRUE;  expected = 50; }
    GIVEN {
        ARCEUS_FORMULAS(arceus);
        PLAYER(SPECIES_WOBBUFFET) { EVEN_STATS; }
        OPPONENT(SPECIES_WOBBUFFET) { EVEN_STATS; }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, HIGHEST_ROLL); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &damage);
    } THEN {
        EXPECT_EQ(damage, expected);
    }
}

// The formula adds the Attack, so doubling it there would only give 56.
SINGLE_BATTLE_TEST("ARCEUS FORMULAS: stat stages keep their full weight")
{
    enum Move playerMove, opponentMove;
    s16 damage, expected;
    PARAMETRIZE { playerMove = MOVE_SWORDS_DANCE; opponentMove = MOVE_CELEBRATE;    expected = 101; } // 506 / 5
    PARAMETRIZE { playerMove = MOVE_CELEBRATE;    opponentMove = MOVE_IRON_DEFENSE; expected = 25; }  // 126 / 5
    GIVEN {
        ARCEUS_FORMULAS(TRUE);
        PLAYER(SPECIES_WOBBUFFET) { EVEN_STATS; }
        OPPONENT(SPECIES_WOBBUFFET) { EVEN_STATS; }
    } WHEN {
        TURN { MOVE(player, playerMove); MOVE(opponent, opponentMove); }
        TURN { MOVE(player, MOVE_SCRATCH, HIGHEST_ROLL); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &damage);
    } THEN {
        EXPECT_EQ(damage, expected);
    }
}

SINGLE_BATTLE_TEST("ARCEUS FORMULAS: the same-type bonus is 1.25")
{
    s16 damage;
    GIVEN {
        ARCEUS_FORMULAS(TRUE);
        PLAYER(SPECIES_RATTATA) { EVEN_STATS; Ability(ABILITY_RUN_AWAY); }
        OPPONENT(SPECIES_WOBBUFFET) { EVEN_STATS; }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, HIGHEST_ROLL); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &damage);
    } THEN {
        EXPECT_EQ(damage, 62);
    }
}

SINGLE_BATTLE_TEST("ARCEUS FORMULAS: double weaknesses are x2.5 and double resistances x0.4")
{
    u32 species;
    enum Ability ability;
    enum Move move;
    s16 damage, expected;
    PARAMETRIZE { species = SPECIES_DRAGONITE;  ability = ABILITY_INNER_FOCUS; move = MOVE_POWDER_SNOW; expected = 125; } // was x4
    PARAMETRIZE { species = SPECIES_CHARMANDER; ability = ABILITY_BLAZE;       move = MOVE_WATER_GUN;   expected = 100; }
    PARAMETRIZE { species = SPECIES_SQUIRTLE;   ability = ABILITY_TORRENT;     move = MOVE_WATER_GUN;   expected = 25; }
    PARAMETRIZE { species = SPECIES_KINGDRA;    ability = ABILITY_SWIFT_SWIM;  move = MOVE_WATER_GUN;   expected = 20; }  // was x0.25
    GIVEN {
        ARCEUS_FORMULAS(TRUE);
        PLAYER(SPECIES_WOBBUFFET) { EVEN_STATS; }
        OPPONENT(species) { EVEN_STATS; Ability(ability); }
    } WHEN {
        TURN { MOVE(player, move, HIGHEST_ROLL); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &damage);
    } THEN {
        EXPECT_EQ(damage, expected);
    }
}

// Once its user has left the field, Future Sight is worked out apart from every
// other move, from the user's stats in the party and with its own same-type
// bonus. 950 * 120 / 150 = 760, 760 / 5 = 152, 129 at the lowest roll: it lands
// two turns after the move, too late for HIGHEST_ROLL.
SINGLE_BATTLE_TEST("ARCEUS FORMULAS: Future Sight uses them after its user has switched out")
{
    u32 species;
    s16 damage, expected;
    PARAMETRIZE { species = SPECIES_SNORLAX;   expected = 129; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; expected = 161; } // x1.25
    GIVEN {
        ASSUME(GetMovePower(MOVE_FUTURE_SIGHT) == 120);
        ARCEUS_FORMULAS(TRUE);
        PLAYER(species) { EVEN_STATS; }
        PLAYER(SPECIES_WYNAUT) { Level(50); SpAttack(10); }
        OPPONENT(SPECIES_SNORLAX) { EVEN_STATS; }
    } WHEN {
        TURN { MOVE(player, MOVE_FUTURE_SIGHT); }
        TURN { SWITCH(player, 1); }
        TURN {}
    } SCENE {
        MESSAGE("The opposing Snorlax took the Future Sight attack!");
        HP_BAR(opponent, captureDamage: &damage);
    } THEN {
        EXPECT_EQ(damage, expected);
    }
}

// x0.6, x0.75 and x0.9 with 0, 1 and 2 Johto badges. None of these badges
// raises the player's Defense.
WILD_BATTLE_TEST("ARCEUS FORMULAS: wild Pokémon hit softer until the third badge")
{
    u32 badges;
    s16 damage, expected;
    PARAMETRIZE { badges = 0; expected = 30; }
    PARAMETRIZE { badges = 1; expected = 37; }
    PARAMETRIZE { badges = 2; expected = 45; }
    PARAMETRIZE { badges = 3; expected = 50; }
    GIVEN {
        ARCEUS_FORMULAS(TRUE);
        for (u32 j = 0; j < 3; j++)
        {
            if (j < badges)
                FlagSet(FLAG_BADGE01_GET + j);
            else
                FlagClear(FLAG_BADGE01_GET + j);
        }
        PLAYER(SPECIES_WOBBUFFET) { EVEN_STATS; }
        OPPONENT(SPECIES_WOBBUFFET) { EVEN_STATS; }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH, HIGHEST_ROLL); }
    } SCENE {
        HP_BAR(player, captureDamage: &damage);
    } THEN {
        EXPECT_EQ(damage, expected);
    }
}

WILD_BATTLE_TEST("ARCEUS FORMULAS: the player's hits on a wild Pokémon are not reduced")
{
    s16 damage;
    GIVEN {
        ARCEUS_FORMULAS(TRUE);
        PLAYER(SPECIES_WOBBUFFET) { EVEN_STATS; }
        OPPONENT(SPECIES_WOBBUFFET) { EVEN_STATS; }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, HIGHEST_ROLL); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &damage);
    } THEN {
        EXPECT_EQ(damage, 50);
    }
}

SINGLE_BATTLE_TEST("ARCEUS FORMULAS: a trainer's hits are not reduced without badges")
{
    s16 damage;
    GIVEN {
        ARCEUS_FORMULAS(TRUE);
        PLAYER(SPECIES_WOBBUFFET) { EVEN_STATS; }
        OPPONENT(SPECIES_WOBBUFFET) { EVEN_STATS; }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH, HIGHEST_ROLL); }
    } SCENE {
        HP_BAR(player, captureDamage: &damage);
    } THEN {
        EXPECT_EQ(damage, 50);
    }
}

SINGLE_BATTLE_TEST("ARCEUS FORMULAS: potions used in battle heal what they heal in Arceus")
{
    enum Item item;
    s16 heal;
    PARAMETRIZE { item = ITEM_POTION;       heal = 60; }
    PARAMETRIZE { item = ITEM_SUPER_POTION; heal = 100; }
    PARAMETRIZE { item = ITEM_HYPER_POTION; heal = 150; }
    PARAMETRIZE { item = ITEM_LEMONADE;     heal = 70; } // not in Arceus
    GIVEN {
        ARCEUS_FORMULAS(TRUE);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); MaxHP(400); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { USE_ITEM(player, item, partyIndex: 0); }
    } SCENE {
        HP_BAR(player, damage: -heal);
    }
}
