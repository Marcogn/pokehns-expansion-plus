#include "global.h"
#include "bike.h"
#include "field_control_avatar.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "item.h"
#include "script.h"
#include "test/test.h"
#include "constants/items.h"
#include "constants/metatile_behaviors.h"

// The four items on SELECT (src/item.c) and what a press of SELECT means
// (FieldGetPlayerInput). The wheel on the screen: docs/claude/emulator.md.

TEST("Item wheel: a tap uses the last item, or the first there is if its slot was emptied")
{
    ClearRegisteredItems();
    EXPECT_EQ(GetLastRegisteredItemSlot(), REGISTERED_ITEM_SLOTS);

    SetRegisteredItem(1, ITEM_GOOD_ROD);
    SetRegisteredItem(3, ITEM_TOWN_MAP);
    SetLastRegisteredItemSlot(3);
    EXPECT_EQ(GetLastRegisteredItemSlot(), 3);
    SetRegisteredItem(3, ITEM_NONE);
    EXPECT_EQ(GetLastRegisteredItemSlot(), 1);

    // Junk in the save, and nothing out of the four slots.
    SetLastRegisteredItemSlot(200);
    EXPECT_EQ(GetLastRegisteredItemSlot(), 1);
    EXPECT_EQ(GetRegisteredItem(REGISTERED_ITEM_SLOTS), ITEM_NONE);
}

TEST("Item wheel: each direction has its own item, and an item is found by its slot")
{
    static const u16 sItems[REGISTERED_ITEM_SLOTS] = {ITEM_GOOD_ROD, ITEM_TOWN_MAP, ITEM_BICYCLE, ITEM_CANDY_JAR};
    u32 slot;

    ClearRegisteredItems();
    for (slot = 0; slot < REGISTERED_ITEM_SLOTS; slot++)
        SetRegisteredItem(slot, sItems[slot]);
    for (slot = 0; slot < REGISTERED_ITEM_SLOTS; slot++)
    {
        EXPECT_EQ(GetRegisteredItem(slot), sItems[slot]);
        EXPECT_EQ(FindRegisteredItemSlot(sItems[slot]), slot);
    }
    EXPECT_EQ(FindRegisteredItemSlot(ITEM_POTION), REGISTERED_ITEM_SLOTS);

    // An empty slot is not where "no item" is registered.
    SetRegisteredItem(2, ITEM_NONE);
    EXPECT_EQ(FindRegisteredItemSlot(ITEM_NONE), REGISTERED_ITEM_SLOTS);
}

TEST("Item wheel: swapping the Bikes follows the item in any direction")
{
    u32 slot = 0;

    for (u32 i = 0; i < REGISTERED_ITEM_SLOTS; i++)
        PARAMETRIZE { slot = i; }

    ClearRegisteredItems();
    SetRegisteredItem(slot, ITEM_MACH_BIKE);
    SwapRegisteredBike();
    EXPECT_EQ(GetRegisteredItem(slot), ITEM_ACRO_BIKE);
    SwapRegisteredBike();
    EXPECT_EQ(GetRegisteredItem(slot), ITEM_MACH_BIKE);
}

static u32 sTaps, sHolds;

// The game asks the map what the player stands on: a map of two tiles, the
// second of ice.
static void StandOn(s32 x)
{
    static const u16 sBehaviors[] = {MB_NORMAL, MB_ICE};
    static const struct Tileset sTileset = {.metatileAttributes = sBehaviors};
    static const struct MapLayout sLayout = {.width = 2, .height = 1, .primaryTileset = &sTileset, .secondaryTileset = &sTileset};
    static u16 sMap[2];

    sMap[0] = 0;
    sMap[1] = 1;
    gMapHeader.mapLayout = &sLayout;
    gBackupMapLayout.width = 2;
    gBackupMapLayout.height = 1;
    gBackupMapLayout.map = sMap;
    gObjectEvents[0].currentCoords.x = x;
    gObjectEvents[0].currentCoords.y = 0;
}

static void Press(u32 held, u32 frames, u32 tileState)
{
    static u32 sPrevious;

    for (u32 i = 0; i < frames; i++)
    {
        struct FieldInput input;

        gPlayerAvatar.tileTransitionState = tileState;
        FieldClearPlayerInput(&input);
        FieldGetPlayerInput(&input, held & ~sPrevious, held);
        sTaps += input.tappedSelectButton;
        sHolds += input.heldSelectButton;
        sPrevious = held;
    }
}

static void StandStill(void)
{
    memset(&gPlayerAvatar, 0, sizeof(gPlayerAvatar));
    StandOn(0);
    UnlockPlayerFieldControls();
    Press(0, 2, T_NOT_MOVING);
    sTaps = sHolds = 0;
}

TEST("Item wheel: SELECT under 20 frames is a tap, from 20 on it opens the wheel once")
{
    u32 frames = 0, taps = 0, holds = 0;

    PARAMETRIZE { frames = 1;   taps = 1; holds = 0; }
    PARAMETRIZE { frames = 19;  taps = 1; holds = 0; }
    PARAMETRIZE { frames = 20;  taps = 0; holds = 1; }
    PARAMETRIZE { frames = 200; taps = 0; holds = 1; }

    StandStill();
    Press(SELECT_BUTTON, frames, T_NOT_MOVING);
    Press(0, 5, T_NOT_MOVING);
    EXPECT_EQ(sTaps, taps);
    EXPECT_EQ(sHolds, holds);
}

TEST("Item wheel: a press in the middle of a step counts at the end of it")
{
    u32 held = 0, taps = 0;

    PARAMETRIZE { held = 5;  taps = 1; }
    PARAMETRIZE { held = 30; taps = 0; } // too long for a tap, let go too early for the wheel

    StandStill();
    Press(SELECT_BUTTON, held, T_TILE_TRANSITION);
    Press(0, 3, T_TILE_TRANSITION);
    EXPECT_EQ(sTaps, 0);
    Press(0, 1, T_TILE_CENTER);
    EXPECT_EQ(sTaps, taps);
    EXPECT_EQ(sHolds, 0);
}

TEST("Item wheel: SELECT let go at the Mach Bike's top speed is forgotten")
{
    StandStill();
    gPlayerAvatar.flags = PLAYER_AVATAR_FLAG_MACH_BIKE;
    gPlayerAvatar.bikeFrameCounter = 1; // speeding up
    Press(SELECT_BUTTON, 5, T_TILE_TRANSITION);
    gPlayerAvatar.bikeFrameCounter = 2; // top speed
    Press(0, 30, T_TILE_TRANSITION);
    gPlayerAvatar.bikeFrameCounter = 0; // the brakes
    Press(0, 5, T_NOT_MOVING);
    EXPECT_EQ(sTaps, 0);
    gPlayerAvatar.flags = 0;
}

TEST("Item wheel: SELECT let go while being carried is forgotten")
{
    StandStill();
    Press(SELECT_BUTTON, 5, T_TILE_TRANSITION);
    StandOn(1);
    Press(0, 30, T_TILE_TRANSITION);
    StandOn(0);
    Press(0, 5, T_NOT_MOVING);
    EXPECT_EQ(sTaps, 0);
}
