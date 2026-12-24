#include "global.h"
#include "test/battle.h"

// The modes of the challenge menu that act in battle, on and off. The runner
// plays with the recommended ones, all on. The others: test/game_modes.c.

SINGLE_BATTLE_TEST("FAIRY TYPES off makes a Fairy Pokémon weak to what its old type is")
{
    bool32 fairy;
    PARAMETRIZE { fairy = FALSE; }
    PARAMETRIZE { fairy = TRUE; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_DRAGON_CLAW) == TYPE_DRAGON);
        gSaveBlock3Ptr->challengeSettings.tx_Mode_Fairy_Types = fairy;
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_CLEFABLE) { Ability(ABILITY_MAGIC_GUARD); }
    } WHEN {
        TURN { MOVE(player, MOVE_DRAGON_CLAW); }
    } SCENE {
        if (fairy) {
            MESSAGE("It doesn't affect the opposing Clefable…");
            NOT HP_BAR(opponent);
        } else {
            HP_BAR(opponent);
        }
    }
}

// Moonblast is Dark without the Fairy type: super effective on a Psychic type.
SINGLE_BATTLE_TEST("FAIRY TYPES off gives Fairy moves another type")
{
    bool32 fairy;
    PARAMETRIZE { fairy = FALSE; }
    PARAMETRIZE { fairy = TRUE; }
    GIVEN {
        gSaveBlock3Ptr->challengeSettings.tx_Mode_Fairy_Types = fairy;
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_MOONBLAST, WITH_RNG(RNG_SECONDARY_EFFECT, FALSE)); }
    } SCENE {
        HP_BAR(opponent);
        if (fairy)
            NOT MESSAGE("It's super effective!");
        else
            MESSAGE("It's super effective!");
    }
}

SINGLE_BATTLE_TEST("STURDY off does not save a Pokémon at full health")
{
    bool32 sturdy;
    PARAMETRIZE { sturdy = FALSE; }
    PARAMETRIZE { sturdy = TRUE; }
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_SEISMIC_TOSS) == EFFECT_LEVEL_DAMAGE);
        gSaveBlock3Ptr->challengeSettings.tx_Mode_Sturdy = sturdy;
        PLAYER(SPECIES_WOBBUFFET) { Level(100); }
        OPPONENT(SPECIES_GEODUDE) { Ability(ABILITY_STURDY); MaxHP(100); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {
            MOVE(player, MOVE_SEISMIC_TOSS);
            if (!sturdy)
                SEND_OUT(opponent, 1);
        }
    } SCENE {
        if (sturdy) {
            HP_BAR(opponent, hp: 1);
            ABILITY_POPUP(opponent, ABILITY_STURDY);
        } else {
            NOT ABILITY_POPUP(opponent, ABILITY_STURDY);
            HP_BAR(opponent, hp: 0);
        }
    }
}

SINGLE_BATTLE_TEST("NEW SITRUS off heals 30 HP when held, on a quarter of the maximum")
{
    bool32 newSitrus;
    s16 heal;
    PARAMETRIZE { newSitrus = FALSE; heal = 30; }
    PARAMETRIZE { newSitrus = TRUE;  heal = 100; }
    GIVEN {
        gSaveBlock3Ptr->challengeSettings.tx_Mode_New_Citrus = newSitrus;
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(400); HP(200); Item(ITEM_SITRUS_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_HELD_ITEM_EFFECT, player);
        HP_BAR(player, damage: -heal);
    }
}

SINGLE_BATTLE_TEST("NEW SITRUS off heals 30 HP when used in battle, on a quarter of the maximum")
{
    bool32 newSitrus;
    s16 heal;
    PARAMETRIZE { newSitrus = FALSE; heal = 30; }
    PARAMETRIZE { newSitrus = TRUE;  heal = 100; }
    GIVEN {
        gSaveBlock3Ptr->challengeSettings.tx_Mode_New_Citrus = newSitrus;
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(400); HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { USE_ITEM(player, ITEM_SITRUS_BERRY, partyIndex: 0); }
    } SCENE {
        HP_BAR(player, damage: -heal);
    }
}
