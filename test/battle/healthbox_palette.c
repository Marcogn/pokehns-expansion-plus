#include "global.h"
#include "battle.h"
#include "battle_interface.h"
#include "sprite.h"
#include "test/battle.h"

// They draw with the HP boxes' palette: the row must not free it on its way out.
SINGLE_BATTLE_TEST("HP boxes keep their palette after the party's Balls")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } THEN {
        EXPECT_NE(IndexOfSpritePaletteTag(TAG_HEALTHBOX_PAL), 0xFF);
        EXPECT_EQ(gSprites[gHealthboxSpriteIds[B_BATTLER_0]].oam.paletteNum + 0, IndexOfSpritePaletteTag(TAG_HEALTHBOX_PAL));
    }
}
