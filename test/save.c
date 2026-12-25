#include "global.h"
#include "candy_jar.h"
#include "event_data.h"
#include "item.h"
#include "load_save.h"
#include "new_game.h"
#include "pokemon_storage_system.h"
#include "save.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "test/test.h"

// The offsets of the fields are pinned by the STATIC_ASSERTs in src/save.c. A
// size that changes here means that saves already out there need a migration
// step (.claude/rules/save.md): add it, then update the number.
#define T_SAVEBLOCK1_SIZE 15760
#define T_SAVEBLOCK2_SIZE 3892
#define T_SAVEBLOCK3_SIZE 112
#define T_POKEMONSTORAGE_SIZE 34144

TEST("SaveBlock1 is backwards compatible")
{
    EXPECT_EQ(sizeof(struct SaveBlock1), T_SAVEBLOCK1_SIZE);
}

TEST("SaveBlock2 is backwards compatible")
{
    EXPECT_EQ(sizeof(struct SaveBlock2), T_SAVEBLOCK2_SIZE);
}

TEST("SaveBlock3 is backwards compatible")
{
    EXPECT_EQ(sizeof(struct SaveBlock3), T_SAVEBLOCK3_SIZE);
}

TEST("PokemonStorage is backwards compatible")
{
    EXPECT_EQ(sizeof(struct PokemonStorage), T_POKEMONSTORAGE_SIZE);
}

static bool32 IsFilledWith(const void *data, u32 size, u8 value)
{
    const u8 *bytes = data;
    u32 i;

    for (i = 0; i < size; i++)
    {
        if (bytes[i] != value)
            return FALSE;
    }
    return TRUE;
}

#define EXPECT_FIELD(field, value) EXPECT(IsFilledWith(&(field), sizeof(field), value))

// A save that says it is of the given version, written to the flash and read
// back the way "Continue" does. Every field added since is full of 0xFF: in a
// real old save those bytes held whatever was in the sector buffer.
static void SaveAsVersionAndReload(u32 version)
{
    CheckForFlashMemory();
    ASSUME(gFlashMemoryPresent == TRUE);
    ClearSaveData();
    Sav2_ClearSetDefault();
    NewGameInitData();

    memset(&gSaveBlock3Ptr->candyJarExp, 0xFF, sizeof(struct SaveBlock3) - offsetof(struct SaveBlock3, candyJarExp));
    memset(gSaveBlock2Ptr->pokedex.tclonerTrainerFlags, 0xFF, sizeof(gSaveBlock2Ptr->pokedex.tclonerTrainerFlags));
    memset(gSaveBlock2Ptr->pokedex.censusPrizes, 0xFF, sizeof(gSaveBlock2Ptr->pokedex.censusPrizes));
    memset(&gSaveBlock2Ptr->pokedex.questLogMore, 0xFF, sizeof(gSaveBlock2Ptr->pokedex.questLogMore));
    memset(gSaveBlock1Ptr->registeredItemsMore, 0xFF, sizeof(gSaveBlock1Ptr->registeredItemsMore));
    gSaveBlock1Ptr->lastRegisteredSlot = 1; // a slot with an item: junk out of the four is ignored anyway
    // What was on a tap and on a hold of SELECT: in every version.
    gSaveBlock1Ptr->registeredItem = ITEM_GOOD_ROD;
    gSaveBlock3Ptr->registeredItemHold = ITEM_BICYCLE;
    gSaveBlock3Ptr->challengeSettings.noOverworldCatch = TRUE;
    gSaveBlock3Ptr->challengeSettings.overworldSpeed = 2;
    // The GS Ball was in the Balls pocket up to version 20.
    BagPocket_SetSlotData(&gBagPockets[POCKET_POKE_BALLS], 0, (struct ItemSlot) {ITEM_GS_BALL, 1});
    BagPocket_SetSlotData(&gBagPockets[POCKET_POKE_BALLS], 1, (struct ItemSlot) {ITEM_GREAT_BALL, 5});
    gSaveBlock1Ptr->saveVersion = version;

    ASSUME(TrySavingData(SAVE_NORMAL) == SAVE_STATUS_OK);
    ClearSav1();
    ClearSav2();
    ClearSav3();
    EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);
    EXPECT_EQ(gSaveBlock1Ptr->saveVersion, SAVE_VERSION);
}

TEST("Saves of every version load with the fields added since at zero")
{
    u32 version = 0, i;

    for (i = 5; i < SAVE_VERSION; i++)
        PARAMETRIZE { version = i; }

    SaveAsVersionAndReload(version);

    // In every version: a field no step touches comes back as it was saved.
    EXPECT_EQ((u32)gSaveBlock3Ptr->challengeSettings.overworldSpeed, 2);

    if (version < 6)
        EXPECT_EQ(GetCandyJarExp(), 0);
    EXPECT_FIELD(gSaveBlock3Ptr->soundAndFieldOptions, version < 8 ? 0 : 0xFF);
    // All of it in version 9, the 83rd byte alone in version 10.
    if (version < 9)
        EXPECT_FIELD(gSaveBlock2Ptr->pokedex.tclonerTrainerFlags, 0);
    EXPECT_EQ(gSaveBlock2Ptr->pokedex.tclonerTrainerFlags[82], version < 10 ? 0 : 0xFF);
    EXPECT_FIELD(gSaveBlock3Ptr->questLog.favorite, version < 12 ? 0 : 0xFF);
    EXPECT_FIELD(gSaveBlock3Ptr->questLog.seenHigh, version < 13 ? 0 : 0xFF);
    EXPECT_FIELD(gSaveBlock3Ptr->stripMenuOrder, version < 14 ? 0 : 0xFF);
    EXPECT_FIELD(gSaveBlock3Ptr->extraOptions, version < 15 ? 0 : 0xFF);
    EXPECT_EQ((u32)gSaveBlock3Ptr->challengeSettings.noOverworldCatch, version < 15 ? FALSE : TRUE);
    EXPECT_EQ(gSaveBlock3Ptr->unownLettersCaught, version < 16 ? 0 : 0xFFFFFFFF);
    EXPECT_FIELD(gSaveBlock3Ptr->pokeRide, version < 18 ? 0 : 0xFF);
    EXPECT_FIELD(gSaveBlock2Ptr->pokedex.censusPrizes, version < 19 ? 0 : 0xFF);
    EXPECT_FIELD(gSaveBlock2Ptr->pokedex.questLogMore, version < 19 ? 0 : 0xFF);
    // The item wheel: the two items of before are up and right, the rest is empty.
    EXPECT_EQ(CheckBagHasItem(ITEM_GS_BALL, 1), version < 21);
    EXPECT_EQ(GetBagItemId(POCKET_POKE_BALLS, 0), version < 21 ? ITEM_GREAT_BALL : ITEM_GS_BALL);
    EXPECT(CheckBagHasItem(ITEM_GREAT_BALL, 5));
    EXPECT_FIELD(gSaveBlock1Ptr->registeredItemsMore, version < 20 ? 0 : 0xFF);
    EXPECT_EQ(GetRegisteredItem(0), ITEM_GOOD_ROD);
    EXPECT_EQ(GetRegisteredItem(1), ITEM_BICYCLE);
    EXPECT_EQ(GetLastRegisteredItemSlot(), version < 20 ? 0 : 1);
}

TEST("A save of the current version loads unchanged")
{
    SaveAsVersionAndReload(SAVE_VERSION);

    EXPECT(IsFilledWith(&gSaveBlock3Ptr->candyJarExp, sizeof(struct SaveBlock3) - offsetof(struct SaveBlock3, candyJarExp), 0xFF));
    EXPECT_FIELD(gSaveBlock2Ptr->pokedex.tclonerTrainerFlags, 0xFF);
    EXPECT_FIELD(gSaveBlock2Ptr->pokedex.censusPrizes, 0xFF);
    EXPECT_FIELD(gSaveBlock2Ptr->pokedex.questLogMore, 0xFF);
    EXPECT_FIELD(gSaveBlock1Ptr->registeredItemsMore, 0xFF);
    EXPECT_EQ(GetLastRegisteredItemSlot(), 1);
    EXPECT_EQ((u32)gSaveBlock3Ptr->challengeSettings.noOverworldCatch, TRUE);
}

TEST("A new game after a save leaves nothing of it behind")
{
    // NewGameInitData clears SaveBlock1 and 3, not SaveBlock2: a game field
    // there has to be cleared by hand (ResetPokedex).
    SaveAsVersionAndReload(SAVE_VERSION);
    NewGameInitData();

    EXPECT_FIELD(gSaveBlock2Ptr->pokedex.tclonerTrainerFlags, 0);
    EXPECT_FIELD(gSaveBlock2Ptr->pokedex.censusPrizes, 0);
    EXPECT_FIELD(gSaveBlock2Ptr->pokedex.questLogMore, 0);
    EXPECT_FIELD(gSaveBlock3Ptr->questLog, 0);
    EXPECT_EQ(gSaveBlock3Ptr->unownLettersCaught, 0);
    EXPECT_FIELD(gSaveBlock3Ptr->pokeRide, 0);
    for (u32 slot = 0; slot < REGISTERED_ITEM_SLOTS; slot++)
        EXPECT_EQ(GetRegisteredItem(slot), ITEM_NONE);
}
