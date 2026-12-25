#include "global.h"
#include "agb_flash.h"
#include "gba/flash_internal.h"
#include "fieldmap.h"
#include "save.h"
#include "candy_jar.h"
#include "item.h"
#include "constants/items.h"
#include "task.h"
#include "decompress.h"
#include "load_save.h"
#include "overworld.h"
#include "hall_of_fame.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "trainer_hill.h"
#include "link.h"
#include "constants/game_stat.h"
#include "constants/rematches.h"
#include "event_data.h"
#include "side_quests.h"

static u16 CalculateChecksum(void *, u16);
static bool8 ReadFlashSector(u8, struct SaveSector *);
static u8 GetSaveValidStatus(const struct SaveSectorLocation *);
static u8 CopySaveSlotData(u16, struct SaveSectorLocation *);
static u8 TryWriteSector(u8, u8 *);
static u8 HandleWriteSector(u16, const struct SaveSectorLocation *);
static u8 HandleReplaceSector(u16, const struct SaveSectorLocation *);
static void CopyToSaveBlock3(u32, struct SaveSector *);
static void CopyFromSaveBlock3(u32, struct SaveSector *);

// Divide save blocks into individual chunks to be written to flash sectors

/*
 * Sector Layout:
 *
 * Sectors 0 - 13:      Save Slot 1
 * Sectors 14 - 27:     Save Slot 2
 * Sectors 28 - 29:     Hall of Fame
 * Sector 30:           Trainer Hill
 * Sector 31:           Recorded Battle
 *
 * There are two save slots for saving the player's game data. We alternate between
 * them each time the game is saved, so that if the current save slot is corrupt,
 * we can load the previous one. We also rotate the sectors in each save slot
 * so that the same data is not always being written to the same sector. This
 * might be done to reduce wear on the flash memory, but I'm not sure, since all
 * 14 sectors get written anyway.
 *
 * See SECTOR_ID_* constants in save.h
 */

#define SAVEBLOCK_CHUNK(structure, chunkNum)                                   \
{                                                                              \
    chunkNum * SECTOR_DATA_SIZE,                                               \
    sizeof(structure) >= chunkNum * SECTOR_DATA_SIZE ?                         \
    min(sizeof(structure) - chunkNum * SECTOR_DATA_SIZE, SECTOR_DATA_SIZE) : 0 \
}

struct
{
    u16 offset;
    u16 size;
} static const sSaveSlotLayout[NUM_SECTORS_PER_SLOT] =
{
    SAVEBLOCK_CHUNK(struct SaveBlock2, 0), // SECTOR_ID_SAVEBLOCK2

    SAVEBLOCK_CHUNK(struct SaveBlock1, 0), // SECTOR_ID_SAVEBLOCK1_START
    SAVEBLOCK_CHUNK(struct SaveBlock1, 1),
    SAVEBLOCK_CHUNK(struct SaveBlock1, 2),
    SAVEBLOCK_CHUNK(struct SaveBlock1, 3), // SECTOR_ID_SAVEBLOCK1_END

    SAVEBLOCK_CHUNK(struct PokemonStorage, 0), // SECTOR_ID_PKMN_STORAGE_START
    SAVEBLOCK_CHUNK(struct PokemonStorage, 1),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 2),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 3),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 4),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 5),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 6),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 7),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 8), // SECTOR_ID_PKMN_STORAGE_END
};

// These will produce an error if a save struct is larger than the space
// alloted for it in the flash.
STATIC_ASSERT(sizeof(struct SaveBlock3) <= SAVE_BLOCK_3_CHUNK_SIZE * NUM_SECTORS_PER_SLOT, SaveBlock3FreeSpace);

// ChallengeSettings is a packed bitfield block living in SaveBlock3 ahead of
// registeredItemHold, so growing it shifts that member and silently corrupts
// existing saves. The size is pinned here to turn that into a build error.
// Note the ABI: CFLAGS uses -mabi=apcs-gnu, which rounds every struct up to a
// multiple of 4 bytes, so the 31 bytes of fields occupy 32 and the last byte is
// trailing padding. Headroom before the size actually moves (to 36, not 33):
// 12 spare bits scattered through the field bytes, wherever a wide bitfield had
// to skip the tail of a partly-filled byte, plus the 8 bits of trailing padding.
// If this fires, that headroom is gone and the new setting needs a save
// migration rather than another field.
STATIC_ASSERT(sizeof(struct ChallengeSettings) == 32, ChallengeSettingsLayoutPinned);

// Where ChallengeSettings sits matters as much as how big it is: anything added
// to SaveBlock3 ahead of it moves every option in every existing save. The
// DexNav's per-species search levels are exactly that trap - switching
// USE_DEXNAV_SEARCH_LEVELS to DEXNAV_SEARCH_LEVELS_PER_SPECIES inserts
// NUM_SPECIES bytes right here - which is why this repo uses the
// registered-species mode instead. Soulgold pins dexNavChain the same way.
STATIC_ASSERT(offsetof(struct SaveBlock3, dexNavChain) == 12, SaveBlock3DexNavChainOffset);
STATIC_ASSERT(offsetof(struct SaveBlock3, challengeSettings) == 16, SaveBlock3ChallengeSettingsOffset);
// The Candy Jar's balance is appended after everything else for the same
// reason, and the SAVE_VERSION 6 migration that zeroes it in old saves is only
// correct while it stays at the end: if something is ever inserted before it,
// old saves would read a field that has moved and the migration would clear the
// wrong bytes.
STATIC_ASSERT(offsetof(struct SaveBlock3, candyJarExp) == 52, SaveBlock3CandyJarOffset);
// Same rule for the sound/field options byte (SAVE_VERSION 8): the migration
// that zeroes it is only correct while it stays at the end.
STATIC_ASSERT(offsetof(struct SaveBlock3, soundAndFieldOptions) == 56, SaveBlock3SoundAndFieldOptionsOffset);
// And for the quest book (SAVE_VERSION 12).
STATIC_ASSERT(offsetof(struct SaveBlock3, questLog) == 60, SaveBlock3QuestLogOffset);
// seenHigh (SAVE_VERSION 13) was appended to it: the first 24 bytes keep
// their place. 30 bytes, rounded up to a word by -mabi=apcs-gnu.
STATIC_ASSERT(offsetof(struct QuestLogSaveData, seenHigh) == 24, QuestLogSeenHighOffset);
STATIC_ASSERT(sizeof(struct QuestLogSaveData) == 32, QuestLogSaveDataSize);
// And for the strip menu's icon order (SAVE_VERSION 14).
STATIC_ASSERT(offsetof(struct SaveBlock3, stripMenuOrder) == 92, SaveBlock3StripMenuOrderOffset);
// And for the extra options (SAVE_VERSION 15).
STATIC_ASSERT(offsetof(struct SaveBlock3, extraOptions) == 96, SaveBlock3ExtraOptionsOffset);
// And for the Unown letters caught (SAVE_VERSION 16).
STATIC_ASSERT(offsetof(struct SaveBlock3, unownLettersCaught) == 100, SaveBlock3UnownLettersOffset);
// And for the PokeRide state (SAVE_VERSION 18): 6 bytes, padded to 8.
STATIC_ASSERT(offsetof(struct SaveBlock3, pokeRide) == 104, SaveBlock3PokeRideOffset);
// (sizeof(struct SoundAndFieldOptions) is 4, not 1: -mabi=apcs-gnu rounds every
// struct up to a word. Harmless, but it is why this is not asserted.) Appending
// must not push SaveBlock3 out of sector 0's 116-byte tail.
STATIC_ASSERT(sizeof(struct SaveBlock3) <= SAVE_BLOCK_3_CHUNK_SIZE, SaveBlock3FitsFirstChunk);
STATIC_ASSERT(sizeof(struct SaveBlock2) <= SECTOR_DATA_SIZE, SaveBlock2FreeSpace);
// The TcloneR's per-Trainer flags live in what was Emerald's dex flag filler
// inside struct Pokedex. Carving them out must not move anything after it: the
// struct keeps its 0x78 bytes and the flags their offset, which the SAVE_VERSION
// 9 migration zeroes.
STATIC_ASSERT(sizeof(struct Pokedex) == 0x78, PokedexLayoutPinned);
STATIC_ASSERT(offsetof(struct SaveBlock2, pokedex) == 0x18, SaveBlock2PokedexOffset);
STATIC_ASSERT(offsetof(struct Pokedex, tclonerTrainerFlags) == 0x10, PokedexTClonerFlagsOffset);
// Growing the flags takes bytes that old saves never cleared: each growth needs
// its own migration step (82 -> 83 is SAVE_VERSION 10, for Red's Path).
STATIC_ASSERT(sizeof(((struct Pokedex *)0)->tclonerTrainerFlags) == 83, PokedexTClonerFlagsSize);
STATIC_ASSERT(offsetof(struct Pokedex, censusPrizes) == 0x63, PokedexCensusPrizesOffset);
// The quest book past 48 quests and 16 own slots took the last 12 bytes, all
// zeroed by SAVE_VERSION 19 while they were still filler: no step of their own.
STATIC_ASSERT(offsetof(struct Pokedex, questLogMore) == 0x6C, PokedexQuestLogMoreOffset);
STATIC_ASSERT(sizeof(struct QuestLogMoreSaveData) == 12, QuestLogMoreSaveDataSize);
#if FREE_MATCH_CALL == FALSE
// The item wheel took the end of what trainerRematches reserved. The 10 bytes
// the SAVE_VERSION 20 step zeroes have to stay exactly these, and objectEvents
// where it was. (The offsets in global.h's comments are Emerald's.)
STATIC_ASSERT(REMATCH_TABLE_ENTRIES <= MAX_REMATCH_ENTRIES, RematchTableFitsSave);
STATIC_ASSERT(offsetof(struct SaveBlock1, trainerRematches) == 0x10E8, SaveBlock1TrainerRematchesOffset);
STATIC_ASSERT(offsetof(struct SaveBlock1, registeredItemsMore) == 0x1142, SaveBlock1RegisteredItemsMoreOffset);
STATIC_ASSERT(offsetof(struct SaveBlock1, lastRegisteredSlot) == 0x1146, SaveBlock1LastRegisteredSlotOffset);
STATIC_ASSERT(offsetof(struct SaveBlock1, objectEvents) == 0x114C, SaveBlock1ObjectEventsOffset);
#endif
STATIC_ASSERT(sizeof(struct SaveBlock1) <= SECTOR_DATA_SIZE * (SECTOR_ID_SAVEBLOCK1_END - SECTOR_ID_SAVEBLOCK1_START + 1), SaveBlock1FreeSpace);
STATIC_ASSERT(sizeof(struct PokemonStorage) <= SECTOR_DATA_SIZE * (SECTOR_ID_PKMN_STORAGE_END - SECTOR_ID_PKMN_STORAGE_START + 1), PokemonStorageFreeSpace);

COMMON_DATA u16 gLastWrittenSector = 0;
COMMON_DATA u32 gLastSaveCounter = 0;
COMMON_DATA u16 gLastKnownGoodSector = 0;
COMMON_DATA u32 gDamagedSaveSectors = 0;
COMMON_DATA u32 gSaveCounter = 0;
COMMON_DATA struct SaveSector *gReadWriteSector = NULL; // Pointer to a buffer for reading/writing a sector
COMMON_DATA u16 gIncrementalSectorId = 0;
COMMON_DATA u16 gSaveUnusedVar = 0;
COMMON_DATA u16 gSaveFileStatus = 0;
COMMON_DATA MainCallback gGameContinueCallback = NULL;
COMMON_DATA struct SaveSectorLocation gRamSaveSectorLocations[NUM_SECTORS_PER_SLOT] = {0};
COMMON_DATA u16 gSaveUnusedVar2 = 0;
COMMON_DATA u16 gSaveAttemptStatus = 0;

EWRAM_DATA struct SaveSector gSaveDataBuffer = {0}; // Buffer used for reading/writing sectors

void ClearSaveData(void)
{
    u16 i;

    // Clear the full save two sectors at a time
    for (i = 0; i < SECTORS_COUNT / 2; i++)
    {
        EraseFlashSector(i);
        EraseFlashSector(i + SECTORS_COUNT / 2);
    }
}

void Save_ResetSaveCounters(void)
{
    gSaveCounter = 0;
    gLastWrittenSector = 0;
    gDamagedSaveSectors = 0;
}

static bool32 SetDamagedSectorBits(u8 op, u8 sectorId)
{
    bool32 retVal = FALSE;

    switch (op)
    {
    case ENABLE:
        gDamagedSaveSectors |= (1 << sectorId);
        break;
    case DISABLE:
        gDamagedSaveSectors &= ~(1 << sectorId);
        break;
    case CHECK: // unused
        if (gDamagedSaveSectors & (1 << sectorId))
            retVal = TRUE;
        break;
    }

    return retVal;
}

static u8 WriteSaveSectorOrSlot(u16 sectorId, const struct SaveSectorLocation *locations)
{
    u32 status;
    u16 i;

    gReadWriteSector = &gSaveDataBuffer;

    if (sectorId != FULL_SAVE_SLOT)
    {
        // A sector was specified, just write that sector.
        // This is never reached, FULL_SAVE_SLOT is always used instead.
        status = HandleWriteSector(sectorId, locations);
    }
    else
    {
        // No sector was specified, write full save slot.
        gLastKnownGoodSector = gLastWrittenSector; // backup the current written sector before attempting to write.
        gLastSaveCounter = gSaveCounter;
        gLastWrittenSector++;
        gLastWrittenSector = gLastWrittenSector % NUM_SECTORS_PER_SLOT;
        gSaveCounter++;
        status = SAVE_STATUS_OK;

        for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
            HandleWriteSector(i, locations);

        if (gDamagedSaveSectors)
        {
            // At least one sector save failed
            status = SAVE_STATUS_ERROR;
            gLastWrittenSector = gLastKnownGoodSector;
            gSaveCounter = gLastSaveCounter;
        }
    }

    return status;
}

static u8 HandleWriteSector(u16 sectorId, const struct SaveSectorLocation *locations)
{
    u16 i;
    u16 sector;
    u8 *data;
    u16 size;

    // Adjust sector id for current save slot
    sector = sectorId + gLastWrittenSector;
    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);

    // Get current save data
    data = locations[sectorId].data;
    size = locations[sectorId].size;

    // Clear temp save sector
    for (i = 0; i < SECTOR_SIZE; i++)
        ((u8 *)gReadWriteSector)[i] = 0;

    // Set footer data
    gReadWriteSector->id = sectorId;
    gReadWriteSector->signature = SECTOR_SIGNATURE;
    gReadWriteSector->counter = gSaveCounter;

    // Copy current data to temp buffer for writing
    for (i = 0; i < size; i++)
        gReadWriteSector->data[i] = data[i];

    CopyFromSaveBlock3(sectorId, gReadWriteSector);

    gReadWriteSector->checksum = CalculateChecksum(data, size);

    return TryWriteSector(sector, gReadWriteSector->data);
}

static u8 HandleWriteSectorNBytes(u8 sectorId, u8 *data, u16 size)
{
    u16 i;
    struct SaveSector *sector = &gSaveDataBuffer;

    // Clear temp save sector
    for (i = 0; i < SECTOR_SIZE; i++)
        ((u8 *)sector)[i] = 0;

    sector->signature = SECTOR_SIGNATURE;

    // Copy data to temp buffer for writing
    for (i = 0; i < size; i++)
        sector->data[i] = data[i];

    sector->id = CalculateChecksum(data, size); // though this appears to be incorrect, it might be some sector checksum instead of a whole save checksum and only appears to be relevent to HOF data, if used.
    return TryWriteSector(sectorId, sector->data);
}

static u8 TryWriteSector(u8 sector, u8 *data)
{
    if (ProgramFlashSectorAndVerify(sector, data)) // is damaged?
    {
        // Failed
        SetDamagedSectorBits(ENABLE, sector);
        return SAVE_STATUS_ERROR;
    }
    else
    {
        // Succeeded
        SetDamagedSectorBits(DISABLE, sector);
        return SAVE_STATUS_OK;
    }
}

static u32 RestoreSaveBackupVarsAndIncrement(const struct SaveSectorLocation *locations)
{
    gReadWriteSector = &gSaveDataBuffer;
    gLastKnownGoodSector = gLastWrittenSector;
    gLastSaveCounter = gSaveCounter;
    gLastWrittenSector++;
    gLastWrittenSector %= NUM_SECTORS_PER_SLOT;
    gSaveCounter++;
    gIncrementalSectorId = 0;
    gDamagedSaveSectors = 0;
    return 0;
}

static u32 RestoreSaveBackupVars(const struct SaveSectorLocation *locations)
{
    gReadWriteSector = &gSaveDataBuffer;
    gLastKnownGoodSector = gLastWrittenSector;
    gLastSaveCounter = gSaveCounter;
    gIncrementalSectorId = 0;
    gDamagedSaveSectors = 0;
    return 0;
}

static u8 HandleWriteIncrementalSector(u16 numSectors, const struct SaveSectorLocation *locations)
{
    u8 status;

    if (gIncrementalSectorId < numSectors - 1)
    {
        status = SAVE_STATUS_OK;
        HandleWriteSector(gIncrementalSectorId, locations);
        gIncrementalSectorId++;
        if (gDamagedSaveSectors)
        {
            status = SAVE_STATUS_ERROR;
            gLastWrittenSector = gLastKnownGoodSector;
            gSaveCounter = gLastSaveCounter;
        }
    }
    else
    {
        // Exceeded max sector, finished
        status = SAVE_STATUS_ERROR;
    }

    return status;
}

static u8 HandleReplaceSectorAndVerify(u16 sectorId, const struct SaveSectorLocation *locations)
{
    u8 status = SAVE_STATUS_OK;

    HandleReplaceSector(sectorId - 1, locations);

    if (gDamagedSaveSectors)
    {
        status = SAVE_STATUS_ERROR;
        gLastWrittenSector = gLastKnownGoodSector;
        gSaveCounter = gLastSaveCounter;
    }
    return status;
}

// Similar to HandleWriteSector, but fully erases the sector first, and skips writing the first signature byte
static u8 HandleReplaceSector(u16 sectorId, const struct SaveSectorLocation *locations)
{
    u16 i;
    u16 sector;
    u8 *data;
    u16 size;
    u8 status;

    // Adjust sector id for current save slot
    sector = sectorId + gLastWrittenSector;
    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);

    // Get current save data
    data = locations[sectorId].data;
    size = locations[sectorId].size;

    // Clear temp save sector.
    for (i = 0; i < SECTOR_SIZE; i++)
        ((u8 *)gReadWriteSector)[i] = 0;

    // Set footer data
    gReadWriteSector->id = sectorId;
    gReadWriteSector->signature = SECTOR_SIGNATURE;
    gReadWriteSector->counter = gSaveCounter;

    // Copy current data to temp buffer for writing
    for (i = 0; i < size; i++)
        gReadWriteSector->data[i] = data[i];

    CopyFromSaveBlock3(sectorId, gReadWriteSector);

    gReadWriteSector->checksum = CalculateChecksum(data, size);

    // Erase old save data
    EraseFlashSector(sector);

    status = SAVE_STATUS_OK;

    // Write new save data up to signature field
    for (i = 0; i < SECTOR_SIGNATURE_OFFSET; i++)
    {
        if (ProgramFlashByte(sector, i, ((u8 *)gReadWriteSector)[i]))
        {
            status = SAVE_STATUS_ERROR;
            break;
        }
    }

    if (status == SAVE_STATUS_ERROR)
    {
        // Writing save data failed
        SetDamagedSectorBits(ENABLE, sector);
        return SAVE_STATUS_ERROR;
    }
    else
    {
        // Writing save data succeeded, write signature and counter
        status = SAVE_STATUS_OK;

        // Write signature (skipping the first byte) and counter fields.
        // The byte of signature that is skipped is instead written by WriteSectorSignatureByte or WriteSectorSignatureByte_NoOffset
        for (i = 0; i < SECTOR_SIZE - (SECTOR_SIGNATURE_OFFSET + 1); i++)
        {
            if (ProgramFlashByte(sector, SECTOR_SIGNATURE_OFFSET + 1 + i, ((u8 *)gReadWriteSector)[SECTOR_SIGNATURE_OFFSET + 1 + i]))
            {
                status = SAVE_STATUS_ERROR;
                break;
            }
        }

        if (status == SAVE_STATUS_ERROR)
        {
            // Writing signature/counter failed
            SetDamagedSectorBits(ENABLE, sector);
            return SAVE_STATUS_ERROR;
        }
        else
        {
            // Succeeded
            SetDamagedSectorBits(DISABLE, sector);
            return SAVE_STATUS_OK;
        }
    }
}

static u8 WriteSectorSignatureByte_NoOffset(u16 sectorId, const struct SaveSectorLocation *locations)
{
    // Adjust sector id for current save slot
    // This first line lacking -1 is the only difference from WriteSectorSignatureByte
    u16 sector = sectorId + gLastWrittenSector;
    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);

    // Write just the first byte of the signature field, which was skipped by HandleReplaceSector
    if (ProgramFlashByte(sector, SECTOR_SIGNATURE_OFFSET, SECTOR_SIGNATURE & 0xFF))
    {
        // Sector is damaged, so enable the bit in gDamagedSaveSectors and restore the last written sector and save counter.
        SetDamagedSectorBits(ENABLE, sector);
        gLastWrittenSector = gLastKnownGoodSector;
        gSaveCounter = gLastSaveCounter;
        return SAVE_STATUS_ERROR;
    }
    else
    {
        // Succeeded
        SetDamagedSectorBits(DISABLE, sector);
        return SAVE_STATUS_OK;
    }
}

static u8 CopySectorSignatureByte(u16 sectorId, const struct SaveSectorLocation *locations)
{
    // Adjust sector id for current save slot
    u16 sector = sectorId + gLastWrittenSector - 1;
    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);

    // Copy just the first byte of the signature field from the read/write buffer
    if (ProgramFlashByte(sector, SECTOR_SIGNATURE_OFFSET, ((u8 *)gReadWriteSector)[SECTOR_SIGNATURE_OFFSET]))
    {
        // Sector is damaged, so enable the bit in gDamagedSaveSectors and restore the last written sector and save counter.
        SetDamagedSectorBits(ENABLE, sector);
        gLastWrittenSector = gLastKnownGoodSector;
        gSaveCounter = gLastSaveCounter;
        return SAVE_STATUS_ERROR;
    }
    else
    {
        // Succeeded
        SetDamagedSectorBits(DISABLE, sector);
        return SAVE_STATUS_OK;
    }
}

static u8 WriteSectorSignatureByte(u16 sectorId, const struct SaveSectorLocation *locations)
{
    // Adjust sector id for current save slot
    u16 sector = sectorId + gLastWrittenSector - 1;
    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);

    // Write just the first byte of the signature field, which was skipped by HandleReplaceSector
    if (ProgramFlashByte(sector, SECTOR_SIGNATURE_OFFSET, SECTOR_SIGNATURE & 0xFF))
    {
        // Sector is damaged, so enable the bit in gDamagedSaveSectors and restore the last written sector and save counter.
        SetDamagedSectorBits(ENABLE, sector);
        gLastWrittenSector = gLastKnownGoodSector;
        gSaveCounter = gLastSaveCounter;
        return SAVE_STATUS_ERROR;
    }
    else
    {
        // Succeeded
        SetDamagedSectorBits(DISABLE, sector);
        return SAVE_STATUS_OK;
    }
}

static u8 TryLoadSaveSlot(u16 sectorId, struct SaveSectorLocation *locations)
{
    u8 status;
    gReadWriteSector = &gSaveDataBuffer;
    if (sectorId != FULL_SAVE_SLOT)
    {
        // This function may not be used with a specific sector id
        status = SAVE_STATUS_ERROR;
    }
    else
    {
        status = GetSaveValidStatus(locations);
        CopySaveSlotData(FULL_SAVE_SLOT, locations);
    }

    return status;
}

// sectorId arg is ignored, this always reads the full save slot
static u8 CopySaveSlotData(u16 sectorId, struct SaveSectorLocation *locations)
{
    u16 i;
    u16 checksum;
    u16 slotOffset = NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);
    u16 id;

    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(i + slotOffset, gReadWriteSector);

        id = gReadWriteSector->id;
        if (id == 0)
            gLastWrittenSector = i;

        checksum = CalculateChecksum(gReadWriteSector->data, locations[id].size);

        // Only copy data for sectors whose signature and checksum fields are correct
        if (gReadWriteSector->signature == SECTOR_SIGNATURE && gReadWriteSector->checksum == checksum)
        {
            u16 j;
            for (j = 0; j < locations[id].size; j++)
                ((u8 *)locations[id].data)[j] = gReadWriteSector->data[j];
            CopyToSaveBlock3(id, gReadWriteSector);
        }
    }

    return SAVE_STATUS_OK;
}

static u8 GetSaveValidStatus(const struct SaveSectorLocation *locations)
{
    u16 i;
    u16 checksum;
    u32 saveSlot1Counter = 0;
    u32 saveSlot2Counter = 0;
    u32 validSectorFlags = 0;
    bool8 signatureValid = FALSE;
    u8 saveSlot1Status;
    u8 saveSlot2Status;

    // Check save slot 1
    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(i, gReadWriteSector);
        if (gReadWriteSector->signature == SECTOR_SIGNATURE)
        {
            signatureValid = TRUE;
            checksum = CalculateChecksum(gReadWriteSector->data, locations[gReadWriteSector->id].size);
            if (gReadWriteSector->checksum == checksum)
            {
                saveSlot1Counter = gReadWriteSector->counter;
                validSectorFlags |= 1 << gReadWriteSector->id;
            }
        }
    }

    if (signatureValid)
    {
        if (validSectorFlags == (1 << NUM_SECTORS_PER_SLOT) - 1)
            saveSlot1Status = SAVE_STATUS_OK;
        else
            saveSlot1Status = SAVE_STATUS_ERROR;
    }
    else
    {
        // No sectors in slot 1 have the correct signature, treat it as empty
        saveSlot1Status = SAVE_STATUS_EMPTY;
    }

    validSectorFlags = 0;
    signatureValid = FALSE;

    // Check save slot 2
    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(i + NUM_SECTORS_PER_SLOT, gReadWriteSector);
        if (gReadWriteSector->signature == SECTOR_SIGNATURE)
        {
            signatureValid = TRUE;
            checksum = CalculateChecksum(gReadWriteSector->data, locations[gReadWriteSector->id].size);
            if (gReadWriteSector->checksum == checksum)
            {
                saveSlot2Counter = gReadWriteSector->counter;
                validSectorFlags |= 1 << gReadWriteSector->id;
            }
        }
    }

    if (signatureValid)
    {
        if (validSectorFlags == (1 << NUM_SECTORS_PER_SLOT) - 1)
            saveSlot2Status = SAVE_STATUS_OK;
        else
            saveSlot2Status = SAVE_STATUS_ERROR;
    }
    else
    {
        // No sectors in slot 2 have the correct signature, treat it as empty.
        saveSlot2Status = SAVE_STATUS_EMPTY;
    }

    if (saveSlot1Status == SAVE_STATUS_OK && saveSlot2Status == SAVE_STATUS_OK)
    {
        if ((saveSlot1Counter == -1 && saveSlot2Counter ==  0)
         || (saveSlot1Counter ==  0 && saveSlot2Counter == -1))
        {
            if ((unsigned)(saveSlot1Counter + 1) < (unsigned)(saveSlot2Counter + 1))
                gSaveCounter = saveSlot2Counter;
            else
                gSaveCounter = saveSlot1Counter;
        }
        else
        {
            if (saveSlot1Counter < saveSlot2Counter)
                gSaveCounter = saveSlot2Counter;
            else
                gSaveCounter = saveSlot1Counter;
        }
        return SAVE_STATUS_OK;
    }

    // One or both save slots are not OK

    if (saveSlot1Status == SAVE_STATUS_OK)
    {
        gSaveCounter = saveSlot1Counter;
        if (saveSlot2Status == SAVE_STATUS_ERROR)
            return SAVE_STATUS_ERROR; // Slot 2 errored
        return SAVE_STATUS_OK; // Slot 1 is OK, slot 2 is empty
    }

    if (saveSlot2Status == SAVE_STATUS_OK)
    {
        gSaveCounter = saveSlot2Counter;
        if (saveSlot1Status == SAVE_STATUS_ERROR)
            return SAVE_STATUS_ERROR; // Slot 1 errored
        return SAVE_STATUS_OK; // Slot 2 is OK, slot 1 is empty
    }

    // Neither slot is OK, check if both are empty
    if (saveSlot1Status == SAVE_STATUS_EMPTY
     && saveSlot2Status == SAVE_STATUS_EMPTY)
    {
        gSaveCounter = 0;
        gLastWrittenSector = 0;
        return SAVE_STATUS_EMPTY;
    }

    // Both slots errored
    gSaveCounter = 0;
    gLastWrittenSector = 0;
    return SAVE_STATUS_CORRUPT;
}

static u8 TryLoadSaveSector(u8 sectorId, u8 *data, u16 size)
{
    u16 i;
    struct SaveSector *sector = &gSaveDataBuffer;
    ReadFlashSector(sectorId, sector);
    if (sector->signature == SECTOR_SIGNATURE)
    {
        u16 checksum = CalculateChecksum(sector->data, size);
        if (sector->id == checksum)
        {
            // Signature and checksum are correct, copy data
            for (i = 0; i < size; i++)
                data[i] = sector->data[i];
            return SAVE_STATUS_OK;
        }
        else
        {
            // Incorrect checksum
            return SAVE_STATUS_CORRUPT;
        }
    }
    else
    {
        // Incorrect signature value
        return SAVE_STATUS_EMPTY;
    }
}

// Return value always ignored
static bool8 ReadFlashSector(u8 sectorId, struct SaveSector *sector)
{
    ReadFlash(sectorId, 0, sector->data, SECTOR_SIZE);
    return TRUE;
}

static u16 CalculateChecksum(void *data, u16 size)
{
    u16 i;
    u32 checksum = 0;

    for (i = 0; i < (size / 4); i++)
    {
        checksum += *((u32 *)data);
        data += sizeof(u32);
    }

    return ((checksum >> 16) + checksum);
}

static void UpdateSaveAddresses(void)
{
    int i = SECTOR_ID_SAVEBLOCK2;
    gRamSaveSectorLocations[i].data = (void *)(gSaveBlock2Ptr) + sSaveSlotLayout[i].offset;
    gRamSaveSectorLocations[i].size = sSaveSlotLayout[i].size;

    for (i = SECTOR_ID_SAVEBLOCK1_START; i <= SECTOR_ID_SAVEBLOCK1_END; i++)
    {
        gRamSaveSectorLocations[i].data = (void *)(gSaveBlock1Ptr) + sSaveSlotLayout[i].offset;
        gRamSaveSectorLocations[i].size = sSaveSlotLayout[i].size;
    }

    for (; i <= SECTOR_ID_PKMN_STORAGE_END; i++) //setting i to SECTOR_ID_PKMN_STORAGE_START does not match
    {
        gRamSaveSectorLocations[i].data = (void *)(gPokemonStoragePtr) + sSaveSlotLayout[i].offset;
        gRamSaveSectorLocations[i].size = sSaveSlotLayout[i].size;
    }
}

u8 HandleSavingData(u8 saveType)
{
    u8 i;
    u32 *backupVar = gTrainerHillVBlankCounter;

    gTrainerHillVBlankCounter = NULL;
    UpdateSaveAddresses();
    switch (saveType)
    {
    case SAVE_HALL_OF_FAME_ERASE_BEFORE:
        // Unused. Erases the special save sectors (HOF, Trainer Hill, Recorded Battle)
        // before overwriting HOF.
        for (i = SECTOR_ID_HOF_1; i < SECTORS_COUNT; i++)
            EraseFlashSector(i);
        // fallthrough
    case SAVE_HALL_OF_FAME:
        if (GetGameStat(GAME_STAT_ENTERED_HOF) < 999)
            IncrementGameStat(GAME_STAT_ENTERED_HOF);

        // Write the full save slot first
        CopyPartyAndObjectsToSave();
        WriteSaveSectorOrSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);

        // Save the Hall of Fame
        if (gHoFSaveBuffer != NULL)
        {
            u8 *tempAddr = (void *) gHoFSaveBuffer;
            HandleWriteSectorNBytes(SECTOR_ID_HOF_1, tempAddr, SECTOR_DATA_SIZE);
            HandleWriteSectorNBytes(SECTOR_ID_HOF_2, tempAddr + SECTOR_DATA_SIZE, SECTOR_DATA_SIZE);
        }
        break;
    case SAVE_NORMAL:
    default:
        CopyPartyAndObjectsToSave();
        WriteSaveSectorOrSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);
        break;
    case SAVE_LINK:
    case SAVE_EREADER: // Dummied, now duplicate of SAVE_LINK
        // Used by link / Battle Frontier
        // Write only SaveBlocks 1 and 2 (skips the PC)
        CopyPartyAndObjectsToSave();
        for (i = SECTOR_ID_SAVEBLOCK2; i <= SECTOR_ID_SAVEBLOCK1_END; i++)
            HandleReplaceSector(i, gRamSaveSectorLocations);
        for (i = SECTOR_ID_SAVEBLOCK2; i <= SECTOR_ID_SAVEBLOCK1_END; i++)
            WriteSectorSignatureByte_NoOffset(i, gRamSaveSectorLocations);
        break;
    case SAVE_OVERWRITE_DIFFERENT_FILE:
        // Erase Hall of Fame
        for (i = SECTOR_ID_HOF_1; i < SECTORS_COUNT; i++)
            EraseFlashSector(i);

        // Overwrite save slot
        CopyPartyAndObjectsToSave();
        WriteSaveSectorOrSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);
        break;
    }
    gTrainerHillVBlankCounter = backupVar;
    return 0;
}

u8 TrySavingData(u8 saveType)
{
    if (gFlashMemoryPresent != TRUE)
    {
        gSaveAttemptStatus = SAVE_STATUS_ERROR;
        return SAVE_STATUS_ERROR;
    }

    HandleSavingData(saveType);
    if (!gDamagedSaveSectors)
    {
        gSaveAttemptStatus = SAVE_STATUS_OK;
        return SAVE_STATUS_OK;
    }
    else
    {
        DoSaveFailedScreen(saveType);
        gSaveAttemptStatus = SAVE_STATUS_ERROR;
        return SAVE_STATUS_ERROR;
    }
}

bool8 LinkFullSave_Init(void)
{
    if (gFlashMemoryPresent != TRUE)
        return TRUE;
    UpdateSaveAddresses();
    CopyPartyAndObjectsToSave();
    RestoreSaveBackupVarsAndIncrement(gRamSaveSectorLocations);
    return FALSE;
}

bool8 LinkFullSave_WriteSector(void)
{
    u8 status = HandleWriteIncrementalSector(NUM_SECTORS_PER_SLOT, gRamSaveSectorLocations);
    if (gDamagedSaveSectors)
        DoSaveFailedScreen(SAVE_NORMAL);

    // In this case "error" either means that an actual error was encountered
    // or that the given max sector has been reached (meaning it has finished successfully).
    // If there was an actual error the save failed screen above will also be shown.
    if (status == SAVE_STATUS_ERROR)
        return TRUE;
    else
        return FALSE;
}

bool8 LinkFullSave_ReplaceLastSector(void)
{
    HandleReplaceSectorAndVerify(NUM_SECTORS_PER_SLOT, gRamSaveSectorLocations);
    if (gDamagedSaveSectors)
        DoSaveFailedScreen(SAVE_NORMAL);
    return FALSE;
}

bool8 LinkFullSave_SetLastSectorSignature(void)
{
    CopySectorSignatureByte(NUM_SECTORS_PER_SLOT, gRamSaveSectorLocations);
    if (gDamagedSaveSectors)
        DoSaveFailedScreen(SAVE_NORMAL);
    return FALSE;
}

bool8 WriteSaveBlock2(void)
{
    if (gFlashMemoryPresent != TRUE)
        return TRUE;

    UpdateSaveAddresses();
    CopyPartyAndObjectsToSave();
    RestoreSaveBackupVars(gRamSaveSectorLocations);

    // Because RestoreSaveBackupVars is called immediately prior, gIncrementalSectorId will always be 0 below,
    // so this function only saves the first sector (SECTOR_ID_SAVEBLOCK2)
    HandleReplaceSectorAndVerify(gIncrementalSectorId + 1, gRamSaveSectorLocations);
    return FALSE;
}

// Used in conjunction with WriteSaveBlock2 to write both for certain link saves.
// This will be called repeatedly in a task, writing each sector of SaveBlock1 incrementally.
// It returns TRUE when finished.
bool8 WriteSaveBlock1Sector(void)
{
    bool32 finished = FALSE;
    u16 sectorId = ++gIncrementalSectorId; // Because WriteSaveBlock2 will have been called prior, this will be SECTOR_ID_SAVEBLOCK1_START
    if (sectorId <= SECTOR_ID_SAVEBLOCK1_END)
    {
        // Write a single sector of SaveBlock1
        HandleReplaceSectorAndVerify(gIncrementalSectorId + 1, gRamSaveSectorLocations);
        WriteSectorSignatureByte(sectorId, gRamSaveSectorLocations);
    }
    else
    {
        // Beyond SaveBlock1, don't write the sector.
        // Does write 1 byte of the next sector's signature field, but as these
        // are the same for all valid sectors it doesn't matter.
        WriteSectorSignatureByte(sectorId, gRamSaveSectorLocations);
        finished = TRUE;
    }

    if (gDamagedSaveSectors)
        DoSaveFailedScreen(SAVE_LINK);

    return finished;
}

u8 LoadGameSave(u8 saveType)
{
    u8 status;

    if (gFlashMemoryPresent != TRUE)
    {
        gSaveFileStatus = SAVE_STATUS_NO_FLASH;
        return SAVE_STATUS_ERROR;
    }

    UpdateSaveAddresses();
    switch (saveType)
    {
    case SAVE_NORMAL:
    default:
        status = TryLoadSaveSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);
        CopyPartyAndObjectsFromSave();
        gSaveFileStatus = status;
        gGameContinueCallback = NULL;
        break;
    case SAVE_HALL_OF_FAME:
        if (gHoFSaveBuffer != NULL)
        {
            u8 *hofData = (u8 *) gHoFSaveBuffer;
            status = TryLoadSaveSector(SECTOR_ID_HOF_1, hofData, SECTOR_DATA_SIZE);
            if (status == SAVE_STATUS_OK)
                status = TryLoadSaveSector(SECTOR_ID_HOF_2, &hofData[SECTOR_DATA_SIZE], SECTOR_DATA_SIZE);
        }
        else
        {
            status = SAVE_STATUS_ERROR;
        }
        break;
    }

    // Save version migration: detect pre-versioned saves and run upgrades
    if (gSaveBlock1Ptr->saveVersionMagic != SAVE_VERSION_MAGIC)
    {
        gSaveBlock1Ptr->saveVersion = 0;
        gSaveBlock1Ptr->saveVersionMagic = SAVE_VERSION_MAGIC;
    }
    if (gSaveBlock1Ptr->saveVersion < 1)
    {
        FlagSet(FLAG_ENABLE_CONDITION);
        gSaveBlock1Ptr->saveVersion = 1;
    }
    if (gSaveBlock1Ptr->saveVersion < 2)
    {
        FlagClear(FLAG_ITEM_ICEPATH4_TM_AVALANCHE);
        FlagClear(FLAG_ITEM_VICTORYROAD1_TM_EARTHQUAKE);
        gSaveBlock1Ptr->saveVersion = 2;
    }

    if (gSaveBlock1Ptr->saveVersion < 4)
    {
#if FREE_MATCH_CALL == FALSE
        // Irwin, Derek and Beverly used to fill all five rematch slots with their
        // first-battle trainer ID, so SetRematchIdForTrainer counted every slot as
        // already beaten and stored REMATCHES_COUNT. Now that they have real tiers,
        // knock any pending rematch back to the first one so it lines up with the
        // tier the player will actually be handed. Harmless on non-HnS builds, where
        // these slots are Brooke/Jessica/John & Jay and the value is only ever
        // tested against zero.
        static const u8 sRematchIdsToReset[] = {
            REMATCH_BROOKE,       // Irwin
            REMATCH_JESSICA,      // Derek
            REMATCH_JOHN_AND_JAY, // Beverly
        };
        u32 i;

        for (i = 0; i < ARRAY_COUNT(sRematchIdsToReset); i++)
        {
            if (gSaveBlock1Ptr->trainerRematches[sRematchIdsToReset[i]] != 0)
                gSaveBlock1Ptr->trainerRematches[sRematchIdsToReset[i]] = 1;
        }
#endif //FREE_MATCH_CALL
        gSaveBlock1Ptr->saveVersion = 4;
    }
    if (gSaveBlock1Ptr->saveVersion < 5)
    {
        FlagSet(FLAG_HIDE_VERMILION_CITY_SAMSON);
        FlagSet(FLAG_HIDE_ROUTE28_SCIENTIST);
        VarSet(VAR_VERMILION_CITY_SAMSON, 0);
        VarSet(VAR_ROUTE28_SCIENTIST, 0);
        gSaveBlock1Ptr->saveVersion = 5;
    }
    if (gSaveBlock1Ptr->saveVersion < 6)
    {
        // candyJarExp was appended to SaveBlock3, so in a save written before
        // it existed those four bytes hold whatever was in the sector buffer.
        // They are read XOR'd with the encryption key, so even a clean zero
        // decrypts to the key itself - a nine-digit balance that would hand out
        // 999 of every Exp Candy on the jar's first use. Start every existing
        // save with an empty jar.
        SetCandyJarExp(&gSaveBlock3Ptr->candyJarExp, 0);

        // The jar is handed out by Elm's Aide in the Violet City Pokémon
        // Center, together with the Togepi Egg, the way Soulgold does it. A
        // save already past that scene would never be offered it again, so
        // hand it over here instead.
        if (FlagGet(FLAG_RECEIVED_TOGEPI_EGG) && !CheckBagHasItem(ITEM_CANDY_JAR, 1))
            AddBagItem(ITEM_CANDY_JAR, 1);

        gSaveBlock1Ptr->saveVersion = 6;
    }
    if (gSaveBlock1Ptr->saveVersion < 7)
    {
        // This bit held DEXNAV SOULGOLD before it was merged into ENHANCED
        // DEXNAV; then it was TRAINER CATCH, and since SAVE_VERSION 15 it is
        // noOverworldCatch (stored inverted). Zero was "Trainer catching off"
        // then and is "overworld catching ON", the default, now.
        gSaveBlock3Ptr->challengeSettings.noOverworldCatch = FALSE;
        // FLAG_FORCE_SHINY is the old FLAG_UNUSED_3. Upstream's history is a
        // single squashed commit, so there is no proving an older HnS never
        // wrote it; if it did, every wild Pokemon would come out shiny.
        FlagClear(FLAG_FORCE_SHINY);
        gSaveBlock1Ptr->saveVersion = 7;
    }
    if (gSaveBlock1Ptr->saveVersion < 8)
    {
        // soundAndFieldOptions was appended to SaveBlock3, so in a save written
        // before it existed that byte holds whatever was in the sector buffer.
        // Zero is every option's default.
        memset(&gSaveBlock3Ptr->soundAndFieldOptions, 0, sizeof(gSaveBlock3Ptr->soundAndFieldOptions));
        // FLAG_FAST_HMS mirrors fastHms, which is 0 now. The bit has never had
        // another meaning, but clearing it keeps the two from disagreeing.
        FlagClear(FLAG_FAST_HMS);
        gSaveBlock1Ptr->saveVersion = 8;
    }
    if (gSaveBlock1Ptr->saveVersion < 9)
    {
        // TRAINER CATCH was replaced by the TcloneR key item. Its bit is
        // noOverworldCatch now: zero is OVERWORLD CATCH ON, the default.
        // Whoever had it on gets the item from the scientist like everyone
        // else: the clone count starts with the item.
        gSaveBlock3Ptr->challengeSettings.noOverworldCatch = FALSE;
        // The per-Trainer flags took over Emerald's old dex flag filler, which
        // no build wrote but which is not provably zero in every save.
        memset(gSaveBlock2Ptr->pokedex.tclonerTrainerFlags, 0, sizeof(gSaveBlock2Ptr->pokedex.tclonerTrainerFlags));
        VarSet(VAR_TCLONER_COUNT, 0);
        VarSet(VAR_TCLONER_REWARDS, 0);
        VarSet(VAR_TCLONER_STAGE, 0);
        gSaveBlock1Ptr->saveVersion = 9;
    }
    if (gSaveBlock1Ptr->saveVersion < 10)
    {
        // Red's Path added Trainers 653-660, and the TcloneR flags grew from
        // 82 to 83 bytes to cover them. The new byte is more of the old dex
        // flag filler: the version 9 step only cleared the first 82, so this
        // one is not provably zero either. The first 82 are left alone, so
        // the Trainers already cloned stay counted.
        gSaveBlock2Ptr->pokedex.tclonerTrainerFlags[82] = 0;
#if IS_HNS
        // Red's Path's in-battle flag took FLAG_UNUSED_EXTENDED_86, which is
        // not provably clear in every save. Left set, it would switch the
        // randomizer and the challenges off outside the battle.
        FlagClear(FLAG_REDS_PATH_BATTLE);
#endif
        gSaveBlock1Ptr->saveVersion = 10;
    }
    if (gSaveBlock1Ptr->saveVersion < 11)
    {
#if IS_HNS
        // Red's Path's introduction and prize flags took
        // FLAG_UNUSED_EXTENDED_87..95, as unprovably clear as 86 was. A stray
        // prize flag would swallow a prize that was never handed out.
        u32 flag;

        for (flag = FLAG_REDS_PATH_INTRO_SEEN; flag <= FLAG_REDS_PATH_PRIZE_GIOVANNI; flag++)
            FlagClear(flag);
#endif
        gSaveBlock1Ptr->saveVersion = 11;
    }
    if (gSaveBlock1Ptr->saveVersion < 12)
    {
        // The quest book's state was appended to SaveBlock3, so in a save
        // written before it existed those bytes hold whatever was in the
        // sector buffer: random favourites, own quests in random states.
        // Zero is every field's default. The quests that read the game's own
        // state pick up where the save is without any help.
        memset(&gSaveBlock3Ptr->questLog, 0, sizeof(gSaveBlock3Ptr->questLog));
        gSaveBlock1Ptr->saveVersion = 12;
    }
    if (gSaveBlock1Ptr->saveVersion < 13)
    {
        // seenHigh was appended to the quest book's state: same reason as
        // above, the bytes after it held whatever was in the sector buffer.
        // Zero leaves a quest seen in a version 12 save at the lowest seen
        // level, so a quest already at Reward or Completed shows NEW once.
        memset(gSaveBlock3Ptr->questLog.seenHigh, 0, sizeof(gSaveBlock3Ptr->questLog.seenHigh));
        gSaveBlock1Ptr->saveVersion = 13;
    }
    if (gSaveBlock1Ptr->saveVersion < 14)
    {
        // The strip menu's icon order was appended to SaveBlock3, after the
        // quest book. Zero is the default order; garbage would also fall back
        // to it (it is checked on every read), but a stray byte that happened
        // to be a valid order would silently shuffle the menu.
        memset(gSaveBlock3Ptr->stripMenuOrder, 0, sizeof(gSaveBlock3Ptr->stripMenuOrder));
        gSaveBlock1Ptr->saveVersion = 14;
    }
    if (gSaveBlock1Ptr->saveVersion < 15)
    {
        // OVERWORLD CATCH reuses the old TRAINER CATCH bit, and 1 would switch
        // the overworld catching off. The version 9 step already clears it and
        // no build since has written it, but a save that had TRAINER CATCH on
        // reads 1 there (one did, written by a version 8 build), so this does
        // not lean on that. Zero is ON, the default.
        gSaveBlock3Ptr->challengeSettings.noOverworldCatch = FALSE;
        // extraOptions was appended to SaveBlock3, after the strip menu's
        // order: in an older save it holds whatever was in the sector buffer.
        memset(&gSaveBlock3Ptr->extraOptions, 0, sizeof(gSaveBlock3Ptr->extraOptions));
#if IS_HNS
        // The move relearner's paid-for flags took FLAG_UNUSED_36/37, which no
        // released build wrote but which are not provably clear in every save:
        // a stray one would give away a Move Master's service for free.
        FlagClear(FLAG_EGG_MOVES_UNLOCKED);
        FlagClear(FLAG_TUTOR_MOVES_UNLOCKED);
#endif
        gSaveBlock1Ptr->saveVersion = 15;
    }
    if (gSaveBlock1Ptr->saveVersion < 16)
    {
        // The Unown letters were appended to SaveBlock3, after extraOptions:
        // in an older save they hold whatever was in the sector buffer. The
        // letters the player has in the party and the PC are counted as
        // caught, so a save that already went to the Ruins of Alph keeps them.
        gSaveBlock3Ptr->unownLettersCaught = 0;
        SideQuests_SeedUnownLetters();
        // The side quests' vars and flags are old Emerald ones that no HnS
        // build writes, but that are not provably zero in every save: a stray
        // value would be a quest half done.
        SideQuests_ClearVarsAndFlags();
        gSaveBlock1Ptr->saveVersion = 16;
    }
    if (gSaveBlock1Ptr->saveVersion < 17)
    {
        // Side quest K took flags past the 16 above (0x4A8-0x4CE) and a var:
        // old Emerald ones no HnS build writes, not provably zero. The whole
        // window up to 0x4FF is cleared, so the next quest finds it clean too.
        SideQuests_ClearAceTrainerState();
        gSaveBlock1Ptr->saveVersion = 17;
    }
    if (gSaveBlock1Ptr->saveVersion < 18)
    {
        // The PokeRide state was appended to SaveBlock3, after
        // unownLettersCaught: in an older save it is sector-buffer junk, and a
        // non-zero mount would be drawn under a player who is on foot.
        memset(&gSaveBlock3Ptr->pokeRide, 0, sizeof(gSaveBlock3Ptr->pokeRide));
        gSaveBlock1Ptr->saveVersion = 18;
    }
    if (gSaveBlock1Ptr->saveVersion < 19)
    {
        // The DexNav Census prizes past the first 18 routes took more of
        // Emerald's old dex flag filler, not provably zero in every save: a
        // stray bit would swallow a prize never handed out. The first 18 are
        // elsewhere (VAR_SQ_DEXNAV_CENSUS and two flags) and are left alone.
        // What was left of the filler was cleared too, for the next field: the
        // quest book took it, so a version 19 save already has it at zero.
        memset(gSaveBlock2Ptr->pokedex.censusPrizes, 0, sizeof(gSaveBlock2Ptr->pokedex.censusPrizes));
        memset(&gSaveBlock2Ptr->pokedex.questLogMore, 0, sizeof(gSaveBlock2Ptr->pokedex.questLogMore));
        gSaveBlock1Ptr->saveVersion = 19;
    }
    if (gSaveBlock1Ptr->saveVersion < 20)
    {
        // The SELECT wheel took the bytes trainerRematches reserved past its
        // last entry. The VS Seeker's reset cleared them along with the rest,
        // but nothing proves it ran in every save, and junk here would be an
        // item registered by nobody. The items registered on "tap" and "hold"
        // are the wheel's first two and stay; last used = the first, so a tap
        // on SELECT does what it did.
        memset(gSaveBlock1Ptr->registeredItemsMore, 0, sizeof(gSaveBlock1Ptr->registeredItemsMore));
        gSaveBlock1Ptr->lastRegisteredSlot = 0;
        memset(gSaveBlock1Ptr->unusedRematchTail, 0, sizeof(gSaveBlock1Ptr->unusedRematchTail));
        gSaveBlock1Ptr->saveVersion = 20;
    }
    if (gSaveBlock1Ptr->saveVersion < 21)
    {
        // The GS Ball was a Ball, thrown and lost by mistake; now it is a Key
        // Item. One in the PC or held by a Pokémon goes to the right pocket
        // when it is taken back.
        MoveBagItemFromOldPocket(ITEM_GS_BALL, POCKET_POKE_BALLS);
        gSaveBlock1Ptr->saveVersion = 21;
    }

    // Add version migration steps here:
    // if (gSaveBlock1Ptr->saveVersion < 1)
    // {
    //     /* migration code */
    //     gSaveBlock1Ptr->saveVersion = 1;
    // }

    // Not a migration: the party's stats follow ARCEUS FORMULAS as stored,
    // whatever formula the build that saved them used (a no-op when they
    // already agree).
    // SAVE_STATUS_ERROR still loads the good slot.
    if (saveType != SAVE_HALL_OF_FAME && (status == SAVE_STATUS_OK || status == SAVE_STATUS_ERROR))
        RecalculatePartyStats();
    return status;
}

u16 GetSaveBlocksPointersBaseOffset(void)
{
    u16 i, slotOffset;
    struct SaveSector *sector;

    sector = gReadWriteSector = &gSaveDataBuffer;
    if (gFlashMemoryPresent != TRUE)
        return 0;
    UpdateSaveAddresses();
    GetSaveValidStatus(gRamSaveSectorLocations);
    slotOffset = NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);
    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(i + slotOffset, gReadWriteSector);

        // Base offset for SaveBlock2 is calculated using the trainer id
        if (gReadWriteSector->id == SECTOR_ID_SAVEBLOCK2)
            return sector->data[offsetof(struct SaveBlock2, playerTrainerId[0])] +
                   sector->data[offsetof(struct SaveBlock2, playerTrainerId[1])] +
                   sector->data[offsetof(struct SaveBlock2, playerTrainerId[2])] +
                   sector->data[offsetof(struct SaveBlock2, playerTrainerId[3])];
    }
    return 0;
}

u32 TryReadSpecialSaveSector(u8 sector, u8 *dst)
{
    s32 i;
    s32 size;
    u8 *savData;

    if (sector != SECTOR_ID_TRAINER_HILL && sector != SECTOR_ID_RECORDED_BATTLE)
        return SAVE_STATUS_ERROR;

    ReadFlash(sector, 0, (u8 *)&gSaveDataBuffer, SECTOR_SIZE);
    if (*(u32 *)(&gSaveDataBuffer.data[0]) != SPECIAL_SECTOR_SENTINEL)
        return SAVE_STATUS_ERROR;

    // Copies whole save sector except u32 counter
    i = 0;
    size = SECTOR_COUNTER_OFFSET - 1;
    savData = &gSaveDataBuffer.data[4]; // data[4] to skip past SPECIAL_SECTOR_SENTINEL
    for (; i <= size; i++)
        dst[i] = savData[i];
    return SAVE_STATUS_OK;
}

u32 TryWriteSpecialSaveSector(u8 sector, u8 *src)
{
    s32 i;
    s32 size;
    u8 *savData;
    void *savDataBuffer;

    if (sector != SECTOR_ID_TRAINER_HILL && sector != SECTOR_ID_RECORDED_BATTLE)
        return SAVE_STATUS_ERROR;

    savDataBuffer = &gSaveDataBuffer;
    *(u32 *)(savDataBuffer) = SPECIAL_SECTOR_SENTINEL;

    // Copies whole save sector except u32 counter
    i = 0;
    size = SECTOR_COUNTER_OFFSET - 1;
    savData = &gSaveDataBuffer.data[4]; // data[4] to skip past SPECIAL_SECTOR_SENTINEL
    for (; i <= size; i++)
        savData[i] = src[i];
    if (ProgramFlashSectorAndVerify(sector, savDataBuffer) != 0)
        return SAVE_STATUS_ERROR;
    return SAVE_STATUS_OK;
}

#define tState         data[0]
#define tTimer         data[1]
#define tInBattleTower data[2]

// Note that this is very different from TrySavingData(SAVE_LINK).
// Most notably it does save the PC data.
void Task_LinkFullSave(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (tState)
    {
    case 0:
        gSoftResetDisabled = TRUE;
        tState = 1;
        break;
    case 1:
        SetLinkStandbyCallback();
        tState = 2;
        break;
    case 2:
        if (IsLinkTaskFinished())
        {
            if (!tInBattleTower)
                SaveMapView();
            tState = 3;
        }
        break;
    case 3:
        if (!tInBattleTower)
            SetContinueGameWarpStatusToDynamicWarp();
        LinkFullSave_Init();
        tState = 4;
        break;
    case 4:
        if (++tTimer == 5)
        {
            tTimer = 0;
            tState = 5;
        }
        break;
    case 5:
        if (LinkFullSave_WriteSector())
            tState = 6;
        else
            tState = 4; // Not finished, delay again
        break;
    case 6:
        LinkFullSave_ReplaceLastSector();
        tState = 7;
        break;
    case 7:
        if (!tInBattleTower)
            ClearContinueGameWarpStatus2();
        SetLinkStandbyCallback();
        tState = 8;
        break;
    case 8:
        if (IsLinkTaskFinished())
        {
            LinkFullSave_SetLastSectorSignature();
            tState = 9;
        }
        break;
    case 9:
        SetLinkStandbyCallback();
        tState = 10;
        break;
    case 10:
        if (IsLinkTaskFinished())
            tState++;
        break;
    case 11:
        if (++tTimer > 5)
        {
            gSoftResetDisabled = FALSE;
            DestroyTask(taskId);
        }
        break;
    }
}

static u32 SaveBlock3Size(u32 sectorId)
{
    s32 begin = sectorId * SAVE_BLOCK_3_CHUNK_SIZE;
    s32 end = (sectorId + 1) * SAVE_BLOCK_3_CHUNK_SIZE;
    return max(0, min(end, (s32)sizeof(gSaveblock3)) - begin);
}

static void CopyToSaveBlock3(u32 sectorId, struct SaveSector *sector)
{
    u32 size = SaveBlock3Size(sectorId);
    memcpy((u8 *)&gSaveblock3 + (sectorId * SAVE_BLOCK_3_CHUNK_SIZE), sector->saveBlock3Chunk, size);
}

static void CopyFromSaveBlock3(u32 sectorId, struct SaveSector *sector)
{
    u32 size = SaveBlock3Size(sectorId);
    memcpy(sector->saveBlock3Chunk, (u8 *)&gSaveblock3 + (sectorId * SAVE_BLOCK_3_CHUNK_SIZE), size);
}
