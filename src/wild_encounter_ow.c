#include "global.h"
#include "side_quests.h"
#include "wild_encounter_ow.h"
#include "overworld_auto_battle.h"
#include "overworld_catch.h"
#include "option_menu.h"
#include "battle.h"
#include "battle_setup.h"
#include "battle_main.h"
#include "battle_pike.h"
#include "battle_pyramid.h"
#include "bug_contest.h"
#include "caps.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "field_weather.h"
#include "follower_npc.h"
#include "metatile_behavior.h"
#include "move_relearner.h"
#include "overworld.h"
#include "random.h"
#include "randomizer.h"
#include "roamer.h"
#include "safari_zone.h"
#include "script.h"
#include "script_movement.h"
#include "side_deliveries.h"
#include "sprite.h"
#include "sound.h"
#include "surfable.h"
#include "task.h"
#include "trainer_hill.h"
#include "wild_encounter.h"
#include "constants/battle_frontier.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"
#include "constants/layouts.h"
#include "constants/maps.h"
#include "constants/item.h"
#include "constants/map_types.h"
#include "constants/trainer_types.h"
#include "constants/songs.h"
#include "constants/vars.h"
#include "constants/wild_encounter.h"
#include "data/pokemon/wild_encounter_ow_behavior.h"
#include "data/pokemon/owe_temperaments.h"

// Hasep: a cap above OWE_SPAWNS_MAX would let GetNextOWESpawnSlot return
// OWE_SPAWNS_MAX with every slot full, a localId outside the OWE range.
STATIC_ASSERT(OWE_SPAWNS_MAX_LAND <= OWE_SPAWNS_MAX, OWESpawnCapLandFits);
STATIC_ASSERT(OWE_SPAWNS_MAX_WATER <= OWE_SPAWNS_MAX, OWESpawnCapWaterFits);
STATIC_ASSERT(OWE_SPAWNS_MAX_CAVE <= OWE_SPAWNS_MAX, OWESpawnCapCaveFits);
STATIC_ASSERT(OWE_SPAWNS_MAX_SAFARI <= OWE_SPAWNS_MAX, OWESpawnCapSafariFits);
STATIC_ASSERT(OWE_SPAWNS_MAX_LAND_NO_CATCH <= OWE_SPAWNS_MAX, OWESpawnCapLandNoCatchFits);
STATIC_ASSERT(OWE_SPAWNS_MAX_WATER_NO_CATCH <= OWE_SPAWNS_MAX, OWESpawnCapWaterNoCatchFits);
STATIC_ASSERT(OWE_SPAWNS_MAX_CAVE_NO_CATCH <= OWE_SPAWNS_MAX, OWESpawnCapCaveNoCatchFits);
STATIC_ASSERT(OWE_SPAWNS_MAX_SAFARI_NO_CATCH <= OWE_SPAWNS_MAX, OWESpawnCapSafariNoCatchFits);


#define sOverworldEncounterLevel        trainerRange_berryTreeId
#define sOverworldEncounterAge          playerCopyableMovement
#define sOverworldEncounterCategory     warpArrowSpriteId
#define OWE_MAX_ROAMERS                 UINT8_MAX - 3

#define OWE_FLAG_BIT                    (1 << 7)
#define OWE_SAVED_MOVEMENT_STATE_FLAG   OWE_FLAG_BIT
#define OWE_NO_DESPAWN_FLAG             OWE_FLAG_BIT

#define OWE_SPAWN_DISTANCE_LAND         1   // A spawn cannot happen within this many tiles of the player position.
#define OWE_SPAWN_DISTANCE_WATER        3   // A spawn cannot happen within this many tiles of the player position (while surfing).
#define OWE_SPAWN_WIDTH_TOTAL           15  // Width of the on-screen spawn area in tiles.
#define OWE_SPAWN_HEIGHT_TOTAL          9   // Height of the on-screen spawn area in tiles.
#define OWE_SPAWN_WIDTH_RADIUS          (OWE_SPAWN_WIDTH_TOTAL - 1) / 2     // Distance from center to left/right edge (not including center).
#define OWE_SPAWN_HEIGHT_RADIUS         (OWE_SPAWN_HEIGHT_TOTAL - 1) / 2    // Distance from center to top/bottom edge (not including center).

#define OWE_SPAWN_TIME_REPLACEMENT_NO_CATCH 240 // Hasep: the time before the catch plan, while OVERWORLD CATCH is off (plan D20).
#define OWE_SPAWN_TIME_REPLACEMENT      360 // The number of frames before an existing spawn will be replaced with a new one (requires WE_OWE_SPAWN_REPLACEMENT). Hasep: 360 (issue #83, user 23/11: land cap 3, fewer Pokémon but a new one more often, each lives ~18 s); was 480 (catch plan D3), 240 upstream.
#define OWE_SPAWN_TIME_LURE             0
#define OWE_SPAWN_TIME_MINIMUM          30  // The minimum value the spawn wait time can be reset to. Prevents spawn attempts every frame.
#define OWE_SPAWN_TIME_PER_ACTIVE       30  // The number of frames that will be added to the countdown per currently active spawn.

#define OWE_DEFAULT_CHASE_RANGE         5
#define OWE_RESTORED_MOVEMENT_FUNC_ID   10

// Hasep: 0xFFFF, was 0xFF. The countdown is a u16 now: OWE_SPAWN_TIME_REPLACEMENT (360 frames, 480 before) does not fit a u8 and a u8 could only hold 254 next to this marker.
#define OWE_NO_ENCOUNTER_SET            0xFFFF
#define OWE_INVALID_SPAWN_SLOT          0xFF

enum __attribute__((packed)) CategoryOWE
{
    // If Roamers are used, they will exist as values, implicitly, within this enum.
    OWE_CATEGORY_MASS_OUTBREAK = ROAMER_COUNT,
    OWE_CATEGORY_FEEBAS,
    OWE_CATEGORY_WILD,
    OWE_CATEGORY_UNDEFINED
};

struct InfoOWE
{
    u32 speciesId;
    enum CategoryOWE category;
    u8 localId;
    u8 level;
    bool8 isShiny;
    bool8 isFemale;
    bool8 noDespawn;
    bool8 isAlpha;
};

// Hasep: alphas (overworld catch plan, phase 12; D23, P9-P12, P22-P24).
#define OWE_ALPHA_ROSTER_SIZE   3   // species per map, MAX_SPECIES in tools/alpha_roster.py
#define OWE_ALPHA_ODDS          20  // 1 in 20 generated Pokémon (P9)
#define OWE_ALPHA_LEVEL_BONUS   10  // over the rolled (already scaled) level, no cap but MAX_LEVEL (P10)

struct AlphaRosterOWE
{
    u16 map;
    u16 species[OWE_ALPHA_ROSTER_SIZE];
};

#include "data/pokemon/owe_alpha_roster.h"

// The debug menu's "Force Alpha": every eligible spawn rolls an alpha.
EWRAM_DATA bool8 gOWEDebugForceAlpha = FALSE;
// The map an alpha has come out on during this visit, + 1 (0 = none), [0]
// on land and [1] on water (P25: the two count apart). P24: no second alpha
// there until the player leaves it, whatever became of the first.
static EWRAM_DATA u16 sOWEAlphaVisitMap[2] = {0};


#if WE_OW_ENCOUNTERS == TRUE && ROAMER_COUNT > OWE_MAX_ROAMERS
#error "ROAMER_COUNT needs to be less than OWE_MAX_ROAMERS due to it being stored in the u8 field warpArrowSpriteId"
#endif

#if OW_POKEMON_OBJECT_EVENTS == FALSE && WE_OW_ENCOUNTERS == TRUE
#error "OW_POKEMON_OBJECT_EVENTS needs to be TRUE in order for WE_OW_ENCOUNTERS to work."
#endif

#if OWE_SPAWN_DISTANCE_LAND >= OWE_SPAWN_WIDTH_RADIUS || OWE_SPAWN_DISTANCE_WATER >= OWE_SPAWN_WIDTH_RADIUS
#error "OWE_SPAWN_DISTANCE_LAND and OWE_SPAWN_DISTANCE_WATER must both be less than OWE_SPAWN_WIDTH_RADIUS."
#endif


static inline u32 GetLocalIdByOWESpawnSlot(u32 spawnSlot)
{
    return LOCALID_OW_ENCOUNTER_END - spawnSlot;
}

static inline u32 GetSpawnSlotByOWELocalId(u32 localId)
{
    return LOCALID_OW_ENCOUNTER_END - localId;
}

// Hasep: upstream indexes gObjectEvents with GetObjectEventIdByLocalId() for
// every slot, and an empty slot yields OBJECT_EVENTS_COUNT: the loops below
// then read (SortOWEAges also writes) whatever follows the array in EWRAM.
static struct ObjectEvent *GetOWEBySpawnSlot(u32 spawnSlot)
{
    u32 objectEventId = GetObjectEventIdByLocalId(GetLocalIdByOWESpawnSlot(spawnSlot));

    if (objectEventId >= OBJECT_EVENTS_COUNT)
        return NULL;
    return &gObjectEvents[objectEventId];
}

static inline u32 GetOWECategory(const struct ObjectEvent *owe)
{
    return owe->sOverworldEncounterCategory & ~OWE_SAVED_MOVEMENT_STATE_FLAG;
}

static inline bool32 HasSavedOWEMovementState(const struct ObjectEvent *owe)
{
    return owe->sOverworldEncounterCategory & OWE_SAVED_MOVEMENT_STATE_FLAG;
}

static void ClearOWEForcedNotice(const struct ObjectEvent *owe);

void SetSavedOWEMovementState(struct ObjectEvent *owe)
{
    owe->sOverworldEncounterCategory |= OWE_SAVED_MOVEMENT_STATE_FLAG;
    ClearOWEForcedNotice(owe); // it has noticed now
}

void ClearSavedOWEMovementState(struct ObjectEvent *owe)
{
    owe->sOverworldEncounterCategory &= ~OWE_SAVED_MOVEMENT_STATE_FLAG;
}

static inline bool32 HasOWENoDespawnFlag(const struct ObjectEvent *owe)
{
    return owe->sOverworldEncounterLevel & OWE_NO_DESPAWN_FLAG;
}

static inline bool32 ShouldSpawnWaterOWE(void)
{
    return TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING | PLAYER_AVATAR_FLAG_UNDERWATER);
}

// Helper function for IsOverworldWildEncounter and GetOverworldWildEncounterType
static inline bool32 IsObjectActiveOWE(struct ObjectEvent *owe)
{
    return (owe->active && owe->trainerType == TRAINER_TYPE_OW_WILD_ENCOUNTER);
}

static bool32 CreateEnemyPartyOWE(struct InfoOWE *info, s32 x, s32 y);
static bool32 OWE_DoesOWERoamerExist(void);
static bool32 StartWildBattleWithOWE_CheckRoamer(enum CategoryOWE category);
static bool32 StartWildBattleWithOWE_CheckBattleFrontier(u32 headerId);
static bool32 StartWildBattleWithOWE_CheckMassOutbreak(enum CategoryOWE category, u32 speciesId);
static bool32 StartWildBattleWithOWE_CheckDoubleBattle(struct ObjectEvent *owe, u32 headerId);
static bool32 CheckCurrentWildMonHeaderForOWE(bool32 shouldSpawnWaterMons);
static u32 GetOldestActiveOWESlot(bool32 forceRemove);
static u32 GetNextOWESpawnSlot(void);
static u32 GetSpeciesByOWESpawnSlot(u32 spawnSlot);
static bool32 TrySelectTileForOWE(s32* outX, s32* outY);
static bool32 TrySelectTilesForOWE(s32 *outX, s32 *outY);
static void SetSpeciesInfoForOWE(struct InfoOWE *info, u32 x, u32 y);
static u32 GetGraphicsIdForOWE(const struct InfoOWE *info);
static bool32 CheckCanLoadOWE(u32 speciesId, bool32 isFemale, bool32 isShiny, s32 x, s32 y);
static bool32 CheckCanLoadOWE_Palette(u32 speciesId, bool32 isFemale, bool32 isShiny, s32 x, s32 y);
static bool32 CheckCanLoadOWE_Tiles(u32 speciesId, bool32 isFemale, bool32 isShiny, s32 x, s32 y);
static void SortOWEAges(void);
static bool32 ShouldDespawnGeneratedForNewOWE(struct ObjectEvent *owe);
static bool32 TryRemoveOWEAboveCap(void);
static bool32 IsAnyOWEFromOtherArea(void);
static void SetNewOWESpawnCountdown(void);
static void DoOWESpawnAnim(struct ObjectEvent *owe);
static void DoOWEDespawnAnim(struct ObjectEvent *owe);
static enum SpawnDespawnTypeOWE GetOWESpawnDespawnAnimType(u32 metatileBehavior);
static void PlayOWECry(struct ObjectEvent *owe);
static struct ObjectEvent *GetRandomOWEObjectEvent(void);
static bool32 OWE_ShouldPlayOWEFleeSound(struct ObjectEvent *owe);
static bool32 CheckRestrictedOWEMovementAtCoords(struct ObjectEvent *owe, s32 xNew, s32 yNew, enum Direction newDirection, enum Direction collisionDirection);
static bool32 CheckRestrictedOWEMovementMetatile(s32 xCurrent, s32 yCurrent, s32 xNew, s32 yNew);
static bool32 CheckRestrictedOWEMovementMap(struct ObjectEvent *owe, s32 xNew, s32 yNew);
static bool32 CanOWEReachPlayer(struct ObjectEvent *owe);
static bool32 IsOWENextToObject(struct ObjectEvent *owe, struct ObjectEvent *object);
static enum Direction CheckOWEPathToPlayerFromCollision(struct ObjectEvent *owe, enum Direction newDirection);
static void Task_OWEApproachForBattle(u8 taskId);
static bool32 CheckValidOWESpecies(u32 speciesId);
static u32 GetOWEAlphaMapKey(void);
static void TryMakeOWEAlpha(struct InfoOWE *info, s32 x, s32 y);
static struct Sprite *GetOWESwimSprite(u32 objectEventId);

static EWRAM_DATA u16 sOWESpawnCountdown = 0;
// Hasep: the OWE whose despawn animation is starting. Still active then
// (RemoveObjectEvent clears it after), so a palette request from that
// animation could free a slot by removing it again (LoadSpritePalette).
static EWRAM_DATA struct ObjectEvent *sOWEBeingDespawned = NULL;

struct AgeSort
{
    u8 slot:4;
    u8 age:4;
};

const struct FieldEffectInfoOWE gOverworldWildEncounterFieldEffectInfo[] =
{
    [OWE_SPAWN_ANIM_GRASS] =
    {
        .xOffset = 0,
        .yOffset = 8,
        .visual = FLDEFFOBJ_JUMP_TALL_GRASS,
    },

    [OWE_SPAWN_ANIM_LONG_GRASS] =
    {
        .xOffset = 0,
        .yOffset = 0,
        .visual = FLDEFFOBJ_JUMP_LONG_GRASS,
    },

    [OWE_SPAWN_ANIM_WATER] =
    {
        .xOffset = 0,
        .yOffset = 8,
        .visual = FLDEFFOBJ_JUMP_BIG_SPLASH,
    },

    [OWE_SPAWN_ANIM_UNDERWATER] =
    {
        .xOffset = 0,
        .yOffset = 0,
        .visual = FLDEFFOBJ_BUBBLES,
    },

    [OWE_SPAWN_ANIM_CAVE] =
    {
        .xOffset = 0,
        .yOffset = 12,
        .visual = FLDEFFOBJ_GROUND_IMPACT_DUST,
    },

    [OWE_SPAWN_ANIM_SHINY] =
    {
        .xOffset = 0,
        .yOffset = 0,
        .visual = FLDEFFOBJ_SHINY_SPARKLE,
    },
};


// Hasep: the behaviour of a generated OWE is rolled here, weighted by the
// temperament of its species (temperaments.json via tools/owe_temperaments.py),
// in place of upstream's fixed per-species behaviour. Model: the "Wilds of
// Kanto" mod's weighted roll (lib/behavior.lua).
static u32 OWE_RollMovementType(u32 speciesId)
{
    const u8 *weights = sOWETemperamentWeights[sOWESpeciesTemperament[SanitizeSpeciesId(speciesId)]];
    u32 i, total = 0, roll;

    for (i = 0; i < OWE_SPECIES_BEHAVIOR_COUNT; i++)
        total += weights[i];

    roll = Random() % total;
    for (i = 0; i < OWE_SPECIES_BEHAVIOR_COUNT; i++)
    {
        if (roll < weights[i])
            return gOWESpeciesBehavior[i].movementType;
        roll -= weights[i];
    }
    return gOWESpeciesBehavior[OWE_IGNORE_PLAYER].movementType;
}

// An alpha always chases (P12). How far it notices the player grows with the
// badges (user, 06/12: easy to run from early on, harder later): 2 tiles with
// 0-3 badges, 4 with 4-6, 7 (the edge of the screen sideways) from 7 on.
// viewDistance, activeDistance and so the hearing of a run (which uses the
// active distance) move together: hearing a run at 7 while seeing at 2 would
// make the limit moot with AUTORUN on. activeDistance >= viewDistance holds
// (see wild_encounter_ow_behavior.h); with 2 the chase also stops 3 tiles away.
#define OWE_ALPHA_BEHAVIOR(distance)                    \
{                                                       \
    .movementType = MOVEMENT_TYPE_CHASE_PLAYER_OWE,     \
    .viewDistance = distance,                           \
    .viewWidth = 5,                                     \
    .activeDistance = distance,                         \
    .idleSpeed = OWE_SPEED_SLOW,                        \
    .activeSpeed = OWE_SPEED_SLOW,                      \
    .returnToIdle = PLAYER_OUTSIDE_ACTIVE_RANGE,        \
}

static const struct BehaviorOWE sOWEAlphaBehaviors[] =
{
    OWE_ALPHA_BEHAVIOR(2), // 0-3 badges
    OWE_ALPHA_BEHAVIOR(4), // 4-6 badges
    OWE_ALPHA_BEHAVIOR(7), // 7 or more (Kanto included: NUM_BADGES is 16)
};

#undef OWE_ALPHA_BEHAVIOR

// All 16 badges, Kanto's too (NUM_BADGES): the alphas' sight (P12) and
// catch margin (P11) grow with them.
static u32 CountAlphaBadges(void)
{
    u32 i, badges = 0;

    for (i = FLAG_BADGE01_GET; i < FLAG_BADGE01_GET + NUM_BADGES; i++)
    {
        if (FlagGet(i))
            badges++;
    }
    return badges;
}

static const struct BehaviorOWE *GetOWEAlphaBehavior(void)
{
    u32 badges = CountAlphaBadges();

    if (badges <= 3)
        return &sOWEAlphaBehaviors[0];
    if (badges <= 6)
        return &sOWEAlphaBehaviors[1];
    return &sOWEAlphaBehaviors[2];
}

const struct BehaviorOWE *OWE_GetBehaviorInfo(const struct ObjectEvent *owe)
{
    if (owe->alpha && owe->movementType == MOVEMENT_TYPE_CHASE_PLAYER_OWE)
        return GetOWEAlphaBehavior();
    for (u32 i = 0; i < OWE_SPECIES_BEHAVIOR_COUNT; i++)
    {
        if (gOWESpeciesBehavior[i].movementType == owe->movementType)
            return &gOWESpeciesBehavior[i];
    }
    return &gOWESpeciesBehavior[OWE_IGNORE_PLAYER];
}

// Hasep (decision D3): fewer OWEs on water and in caves than in grass,
// "there is the DexNav for those". Indoor maps (Sprout Tower, ...) count as
// caves, as the user asked. The Safari Zone has its own, lower land cap.
static u32 GetOWESpawnCap(void)
{
    // OVERWORLD CATCH off (plan D20): the caps from before the plan. Turned
    // on with the map open, TryRemoveOWEAboveCap drops the extra ones.
    if (!IsOverworldCatchEnabled())
    {
        if (ShouldSpawnWaterOWE())
            return OWE_SPAWNS_MAX_WATER_NO_CATCH;
        if (gMapHeader.mapType == MAP_TYPE_UNDERGROUND || gMapHeader.mapType == MAP_TYPE_INDOOR)
            return OWE_SPAWNS_MAX_CAVE_NO_CATCH;
        if (GetSafariZoneFlag())
            return OWE_SPAWNS_MAX_SAFARI_NO_CATCH;
        return OWE_SPAWNS_MAX_LAND_NO_CATCH;
    }
    if (ShouldSpawnWaterOWE())
        return OWE_SPAWNS_MAX_WATER;
    if (gMapHeader.mapType == MAP_TYPE_UNDERGROUND || gMapHeader.mapType == MAP_TYPE_INDOOR)
        return OWE_SPAWNS_MAX_CAVE;
    if (GetSafariZoneFlag())
        return OWE_SPAWNS_MAX_SAFARI;
    return OWE_SPAWNS_MAX_LAND;
}

// Hasep: the single switch between visible wild Pokémon and step encounters.
// Always on since the user dropped the WILD POKéMON entry of the PC (it read
// soundAndFieldOptions.noOverworldMons, now unusedOverworldMonsBit). WILD
// BATTLES OFF (challenge settings) turns both off, or the visible Pokémon
// would still start battles.
bool32 AreOverworldMonsEnabled(void)
{
    if (!WE_OW_ENCOUNTERS || AreWildEncountersDisabledByOption())
        return FALSE;
    // Bug-Catching Contest: the user chose to keep the classic step
    // encounters there; the gate attendant warns about it (Gate_NationalPark).
    if (GetBugContestFlag())
        return FALSE;
    return TRUE;
}

// Hasep: whether the player sees visible wild Pokémon outside the contest,
// for the contest notice (Gate_NationalPark).
void GetOverworldMonsOption(void)
{
    gSpecialVar_Result = WE_OW_ENCOUNTERS && !AreWildEncountersDisabledByOption();
}

// Hasep: a visible wild Pokémon on water is drawn with HnS's swim sprite (the
// one the player rides when surfing, src/surfable.c) instead of standing on
// the water, as the user asked. The object stays as it is (collision,
// battles, emotes all use it) and only its sprite is hidden; this sprite
// follows it and bobs like a surf mount. Species without a swim sprite
// (Golbat, Grimer, Muk, Magikarp among the wild water ones) keep their own.
#define sSwimObjectId   data[0]
#define sSwimLocalId    data[1]
#define sSwimTimer      data[2]
#define sSwimVelocity   data[3]
#define sSwimPalTag     data[4]
#define sSwimGraphicsId data[5]

static void DestroyOWESwimSprite(struct Sprite *sprite)
{
    u16 tag = sprite->sSwimPalTag;

    FreeSpriteOamMatrix(sprite); // a water alpha's (UpdateAlphaOWESprites)
    DestroySprite(sprite);
    FreeOWESwimSpritePaletteIfUnused(tag);
}

static void SpriteCB_OWESwim(struct Sprite *sprite)
{
    // Indexes into gSurfablePokemonAnimTable
    static const u8 directionAnims[] = {
        [DIR_NONE] = 0,
        [DIR_SOUTH] = 0,
        [DIR_NORTH] = 1,
        [DIR_WEST] = 2,
        [DIR_EAST] = 3,
        [DIR_SOUTHWEST] = 2,
        [DIR_SOUTHEAST] = 3,
        [DIR_NORTHWEST] = 2,
        [DIR_NORTHEAST] = 3,
    };
    struct ObjectEvent *owe = &gObjectEvents[sprite->sSwimObjectId];
    struct Sprite *oweSprite;

    // A replacement spawn reuses the slot and the localId: the graphics tell
    // the new Pokémon from the old one.
    if (!IsOverworldWildEncounter(owe, OWE_GENERATED) || owe->localId != sprite->sSwimLocalId
     || owe->graphicsId != (u16)sprite->sSwimGraphicsId
     || !MetatileBehavior_IsSurfableWaterOrUnderwater(owe->currentMetatileBehavior))
    {
        // Back on land, or gone: UpdateOWESwimSprites shows the object again.
        DestroyOWESwimSprite(sprite);
        return;
    }

    oweSprite = &gSprites[owe->spriteId];
    // An alpha's own sprite may hold a matrix (UpdateAlphaOWESprites):
    // overwriting the mode would lose it for good.
    FreeSpriteOamMatrix(oweSprite);
    oweSprite->oam.affineMode = ST_OAM_AFFINE_ERASE;
    StartSpriteAnimIfDifferent(sprite, directionAnims[owe->movementDirection]);

    // Same anchor as the surf mount under the player (UpdateBobbingEffect):
    // 8 pixels above the bottom of the object's sprite.
    sprite->x = oweSprite->x;
    sprite->y = oweSprite->y + GetObjectEventGraphicsInfo(owe->graphicsId)->height / 2 - 8;
    sprite->x2 = oweSprite->x2;
    // Same bob as the surf mount: a pixel every 4 frames, turning every 16.
    if ((++sprite->sSwimTimer & 3) == 0)
        sprite->y2 += sprite->sSwimVelocity;
    if ((sprite->sSwimTimer & 15) == 0)
        sprite->sSwimVelocity = -sprite->sSwimVelocity;
    sprite->oam.priority = oweSprite->oam.priority;
    sprite->subpriority = oweSprite->subpriority;
    // Hasep: also hidden while the Pokémon is inside a thrown Ball
    // (overworld_catch.c).
    sprite->invisible = owe->offScreen || owe->invisible;
}

// The swim sprite drawn for an object, NULL if it has none.
static struct Sprite *GetOWESwimSprite(u32 objectEventId)
{
    for (u32 i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_OWESwim
         && gSprites[i].sSwimObjectId == objectEventId)
            return &gSprites[i];
    }
    return NULL;
}

static void UpdateOWESwimSprites(void)
{
    u32 hasSwimSprite = 0;
    u32 i;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_OWESwim)
            hasSwimSprite |= 1 << gSprites[i].sSwimObjectId;
    }

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *owe = &gObjectEvents[i];
        struct Sprite *oweSprite;
        u8 spriteId;

        if (!IsOverworldWildEncounter(owe, OWE_GENERATED) || owe->spriteId >= MAX_SPRITES)
            continue;
        oweSprite = &gSprites[owe->spriteId];
        if (hasSwimSprite & (1 << i))
            continue;
        // No swim sprite (left the water, never had one, or the sprites were
        // rebuilt after a battle): show the object's own sprite. Only undo
        // the erase mode set by SpriteCB_OWESwim: an alpha's sprite is in
        // double-size mode with its own matrix (UpdateAlphaOWESprites), and
        // turning that off every frame made it take a new matrix every frame.
        if (oweSprite->oam.affineMode == ST_OAM_AFFINE_ERASE)
            oweSprite->oam.affineMode = ST_OAM_AFFINE_OFF;
        if (!MetatileBehavior_IsSurfableWaterOrUnderwater(owe->currentMetatileBehavior)
         || !HasSurfablePokemonSprite(OW_SPECIES(owe)))
            continue;
        spriteId = CreateSurfablePokemonSpriteForOWE(OW_SPECIES(owe), OW_SHINY(owe) ? TRUE : FALSE, SpriteCB_OWESwim);
        if (spriteId == MAX_SPRITES)
            continue;
        gSprites[spriteId].sSwimObjectId = i;
        gSprites[spriteId].sSwimLocalId = owe->localId;
        gSprites[spriteId].sSwimGraphicsId = owe->graphicsId;
        gSprites[spriteId].sSwimVelocity = -1;
        gSprites[spriteId].sSwimPalTag = GetSpritePaletteTagByPaletteNum(gSprites[spriteId].oam.paletteNum);
        SpriteCB_OWESwim(&gSprites[spriteId]);
    }
}

#undef sSwimObjectId
#undef sSwimLocalId
#undef sSwimTimer
#undef sSwimVelocity
#undef sSwimPalTag
#undef sSwimGraphicsId

void UpdateOverworldWildEncounter(void)
{
    UpdateOWESwimSprites();

    // P24: leaving the map (warp or connection) ends the visit.
    for (u32 water = 0; water < ARRAY_COUNT(sOWEAlphaVisitMap); water++)
    {
        if (sOWEAlphaVisitMap[water] != 0 && sOWEAlphaVisitMap[water] != GetOWEAlphaMapKey() + 1)
            sOWEAlphaVisitMap[water] = 0;
    }

    //Check if possible to spawn.

    bool32 shouldSpawnWaterMons = ShouldSpawnWaterOWE();
    
    if (ArePlayerFieldControlsLocked() || FlagGet(DN_FLAG_SEARCHING) || !CheckCurrentWildMonHeaderForOWE(shouldSpawnWaterMons))
        return;

    if (!WE_OW_ENCOUNTERS
     || !AreOverworldMonsEnabled()
     || FlagGet(WE_OWE_FLAG_DISABLED)
     || FlagGet(OW_FLAG_NO_ENCOUNTER)
     || FlagGet(DN_FLAG_SEARCHING)
     || (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PIKE_ROOM_WILD_MONS && !WE_OWE_BATTLE_PIKE)
     || (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR && !WE_OWE_BATTLE_PYRAMID)
     || InTrainerHillChallenge())
    {
        if (sOWESpawnCountdown != OWE_NO_ENCOUNTER_SET)
        {
            DespawnAllOverworldWildEncounters(OWE_GENERATED, 0);
            sOWESpawnCountdown = OWE_NO_ENCOUNTER_SET;
        }
        return;
    }
    else if (sOWESpawnCountdown == OWE_NO_ENCOUNTER_SET)
    {
        SetMinimumOWESpawnTimer();
    }

    if (sOWESpawnCountdown)
    {
        sOWESpawnCountdown--;
        return;
    }
    
    struct ObjectEvent* player = &gObjectEvents[gPlayerAvatar.objectEventId];
    // Don't spawn if player is mid step.
    if (player->currentCoords.x != player->previousCoords.x || player->currentCoords.y != player->previousCoords.y)
        return;

    // Hasep: more OWEs than this area's cap (a save made with the old caps,
    // or land Pokémon around a player who starts surfing, where the cap is
    // lower): the one-for-one replacement below would keep the excess for
    // as long as the player stays on the map, so drop the oldest instead.
    // Shiny ones are kept, as everywhere else.
    if (TryRemoveOWEAboveCap())
        return;

    // Check for a valid tile.

    u32 spawnSlot = GetNextOWESpawnSlot();
    s32 x, y;
    if (spawnSlot == OWE_INVALID_SPAWN_SLOT
     || (shouldSpawnWaterMons && AreLegendariesInSootopolisPreventingEncounters())
     || !TrySelectTilesForOWE(&x, &y))
    {
        SetMinimumOWESpawnTimer();
        return;
    }

    // Check for a valid Pokemon.

    struct InfoOWE infoOWE = {0};

    infoOWE.localId = GetLocalIdByOWESpawnSlot(spawnSlot);
    infoOWE.category = OWE_CATEGORY_UNDEFINED;
    SetSpeciesInfoForOWE(&infoOWE, x, y);
    TryMakeOWEAlpha(&infoOWE, x, y);

    if (infoOWE.speciesId == SPECIES_NONE
     || (WE_OWE_SPECIAL_ONLY && infoOWE.category >= OWE_CATEGORY_WILD)
     || !IsWildLevelAllowedByRepel(infoOWE.level)
     || !IsAbilityAllowingEncounter(infoOWE.level)
     || !CheckCanLoadOWE(infoOWE.speciesId, infoOWE.isFemale, infoOWE.isShiny, x, y))
    {
        SetMinimumOWESpawnTimer();
        return;
    }

    // Spawn the Pokemon.
    
    struct ObjectEventTemplate objectEventTemplate = {
        .localId = infoOWE.localId,
        .graphicsId = GetGraphicsIdForOWE(&infoOWE),
        .x = x - MAP_OFFSET,
        .y = y - MAP_OFFSET,
        .elevation = MapGridGetElevationAt(x, y),
        .movementType = infoOWE.isAlpha ? MOVEMENT_TYPE_CHASE_PLAYER_OWE : OWE_RollMovementType(infoOWE.speciesId),
        .trainerType = TRAINER_TYPE_OW_WILD_ENCOUNTER,
    };
    // Hasep: a free slot has no object, see GetOWEBySpawnSlot.
    struct ObjectEvent *owe = GetOWEBySpawnSlot(spawnSlot);
    if (owe != NULL && ShouldDespawnGeneratedForNewOWE(owe))
        RemoveObjectEvent(owe);
    u32 objectEventId = SpawnSpecialObjectEvent(&objectEventTemplate);

    // Hasep: no assertf here or in CheckCanLoadOWE. `make hns` is not a
    // RELEASE build, so a failed assertf shows the player a blue crash screen,
    // and these are game states, not programmer errors: a full object table,
    // or sprite VRAM/palettes taken by the map's own Pokémon objects (with
    // OW_GFX_COMPRESS on, which we keep for ROM space). Seen in the Johto
    // Safari Zone (Low Mid: 11 Pokémon objects + 3 OWEs + follower).
    if (objectEventId >= OBJECT_EVENTS_COUNT)
    {
        SetMinimumOWESpawnTimer();
        return;
    }

    owe = &gObjectEvents[objectEventId];
    owe->disableCoveringGroundEffects = TRUE;
    owe->sOverworldEncounterLevel = infoOWE.noDespawn ? (infoOWE.level | OWE_NO_DESPAWN_FLAG) : infoOWE.level;
    owe->sOverworldEncounterCategory = infoOWE.category;
    if (infoOWE.isAlpha)
    {
        owe->alpha = TRUE;
        sOWEAlphaVisitMap[ShouldSpawnWaterOWE() ? 1 : 0] = GetOWEAlphaMapKey() + 1;
    }

    ObjectEventTurn(owe, gStandardDirections[Random() & 3]);
    SetNewOWESpawnCountdown();
}

bool32 IsOverworldWildEncounter(struct ObjectEvent *owe, enum TypeOWE oweType)
{
    if (!IsObjectActiveOWE(owe))
        return FALSE;

    switch (oweType)
    {
    default:
    case OWE_ANY:
        return TRUE;
    
    case OWE_GENERATED:
        return IS_LOCALID_GENERATED_OWE(owe->localId);

    case OWE_MANUAL:
        return !IS_LOCALID_GENERATED_OWE(owe->localId);
    }
}

static enum TypeOWE GetOverworldWildEncounterType(struct ObjectEvent *owe)
{
    if (!IsObjectActiveOWE(owe))
        return OWE_NONE;

    if (IS_LOCALID_GENERATED_OWE(owe->localId))
        return OWE_GENERATED;

    return OWE_MANUAL;
}

u32 GetOWELevel(const struct ObjectEvent *owe)
{
    u32 level = owe->sOverworldEncounterLevel & ~OWE_NO_DESPAWN_FLAG;

    // Not an assertf: a blue screen for a level the object lost would be
    // worse than a level 1 Pokémon.
    if (level < MIN_LEVEL || level > MAX_LEVEL)
        level = MIN_LEVEL;
    return level;
}

// Hasep: the Pokémon an OWE stands for. The object only holds species, sex,
// shininess and level; the rest is rolled here, once, both when the player
// walks into it (StartWildBattleWithOWE) and when a thrown Ball catches it
// (overworld_catch.c), so the two can never drift apart.
// PickWildMonNature and TryApplyPokeblockBonus, as CreateWildMon does for
// step encounters, so Synchronize and a Safari Pokéblock feeder (nature,
// perfect IVs, Hidden Ability) still apply.
void CreateMonFromOWE(struct Pokemon *mon, const struct ObjectEvent *owe)
{
    u32 speciesId = OW_SPECIES(owe);
    bool32 shiny = OW_SHINY(owe) ? TRUE : FALSE;
    u32 gender = OW_FEMALE(owe) ? MON_FEMALE : MON_MALE;
    // The object holds an Unown's letter in its species (SetSpeciesInfoForOWE:
    // GetUnownSpeciesId), the form species for B to ? and plain SPECIES_UNOWN
    // for A. A random letter here turned every A into another letter.
    u32 unownLetter = (speciesId == SPECIES_UNOWN) ? 1 : RANDOM_UNOWN_LETTER; // 1 is A
    u32 personality = GetMonPersonality(speciesId, gender, PickWildMonNature(speciesId), unownLetter);

    CreateMonWithIVs(mon, speciesId, GetOWELevel(owe), personality, OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    TryApplyPokeblockBonus(mon, speciesId);
    GiveMonInitialMoveset(mon);
    SetMonData(mon, MON_DATA_IS_SHINY, &shiny);
    if (IsOWEAlpha(owe))
        MakeMonAlpha(mon);
}

// An alpha, in battle or caught (overworld catch plan, phase 13, D9): the
// bit for good, its Hidden Ability if the species has one, and one move it
// would not have by level (P14): an egg move, else a tutor move, else none,
// from the relearner's own lists so the two always agree. It goes in a free
// slot if there is one (nothing lost), else in place of the last move.
void MakeMonAlpha(struct Pokemon *mon)
{
    u16 moves[MAX_RELEARNER_MOVES];
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    u32 value = TRUE;
    u32 count, slot;

    SetMonData(mon, MON_DATA_IS_ALPHA, &value);

    if (GetSpeciesAbility(species, NUM_NORMAL_ABILITY_SLOTS) != ABILITY_NONE)
    {
        value = NUM_NORMAL_ABILITY_SLOTS;
        SetMonData(mon, MON_DATA_ABILITY_NUM, &value);
    }

    count = GetBoxMonEggMoves(&mon->box, moves);
    if (count == 0)
        count = GetBoxMonTutorMoves(&mon->box, moves);
    if (count == 0)
        return;
    for (slot = 0; slot < MAX_MON_MOVES - 1; slot++)
    {
        if (GetMonData(mon, MON_DATA_MOVE1 + slot) == MOVE_NONE)
            break;
    }
    SetMonMoveSlot(mon, moves[Random() % count], slot);
}

// The other half of an alpha (P13), just before its battle starts.
void QueueAlphaStatBoost(void)
{
    struct QueuedStatBoost *boost = &gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT];

    memset(boost, 0, sizeof(*boost));
    for (u32 stat = STAT_ATK; stat <= STAT_SPDEF; stat++)
    {
        boost->stats |= 1 << (stat - 1);
        boost->statChanges[stat - 1] = 1;
    }
    boost->stats |= 0x80;  // "...'s aura flared to life!" (BS_GetTotemBoost)
}

// P11: a level the player may catch an alpha at. The level scaling cap (the
// badges' one even with LEVEL CAP off, caps.c) plus a margin that grows with
// the badges; from Johto's Champion on, every alpha.
bool32 IsAlphaCatchable(u32 level)
{
    u32 badges, margin;

    if (FlagGet(FLAG_IS_CHAMPION))
        return TRUE;
    badges = CountAlphaBadges();
    if (badges <= 3)
        margin = 0;
    else if (badges <= 6)
        margin = 8;
    else
        margin = 12;
    return level <= GetLevelScalingCap() + margin;
}

// Roamers and mass outbreaks keep their Pokémon outside the object (the
// roamer's HP and status, the outbreak's moves): a battle builds them, a
// thrown Ball cannot.
bool32 IsOWEBattleOnly(const struct ObjectEvent *owe)
{
    enum CategoryOWE category = GetOWECategory(owe);

    return category < ROAMER_COUNT || category == OWE_CATEGORY_MASS_OUTBREAK;
}

// A Ball that failed: the Pokémon notices the player on its next idle frame
// (CanAwareOWESeePlayer) and then flees, chases... as its behaviour says.
// Generated OWEs only (the mask is indexed by spawn slot); the wanderers
// never notice anything and are left alone.
static EWRAM_DATA u8 sOWEForcedNoticeMask = 0;

void ForceOWEToNoticePlayer(struct ObjectEvent *owe)
{
    // Not one that already has: its bit would only be cleared by the next
    // notice, so it would notice again the moment it calmed down.
    if (IsOverworldWildEncounter(owe, OWE_GENERATED)
     && owe->movementType != MOVEMENT_TYPE_WANDER_AROUND_OWE
     && !HasSavedOWEMovementState(owe))
        sOWEForcedNoticeMask |= 1 << GetSpawnSlotByOWELocalId(owe->localId);
}

static void ClearOWEForcedNotice(const struct ObjectEvent *owe)
{
    if (IS_LOCALID_GENERATED_OWE(owe->localId))
        sOWEForcedNoticeMask &= ~(1 << GetSpawnSlotByOWELocalId(owe->localId));
}

// A Pokémon inside a thrown Ball (overworld_catch.c) must not be replaced
// by a new spawn or dropped above the cap while it shakes: a replacement of
// the same species reuses the slot and the localId, and would be taken for
// it. The no-despawn flag (the shinies' one) keeps it; returns whether the
// Pokémon had the flag already, for ReleaseOWEFromThrowHold.
bool32 HoldOWEForThrow(struct ObjectEvent *owe)
{
    bool32 hadFlag = HasOWENoDespawnFlag(owe) ? TRUE : FALSE;

    owe->sOverworldEncounterLevel |= OWE_NO_DESPAWN_FLAG;
    return hadFlag;
}

void ReleaseOWEFromThrowHold(struct ObjectEvent *owe, bool32 hadFlag)
{
    if (!hadFlag)
        owe->sOverworldEncounterLevel &= ~OWE_NO_DESPAWN_FLAG;
}

// A caught Pokémon leaves the map like one that started a battle: the object
// goes and the spawn countdown restarts.
void RemoveCaughtOWE(struct ObjectEvent *owe)
{
    RemoveObjectEvent(owe);
    SetNewOWESpawnCountdown();
}

void StartWildBattleWithOWE(struct ScriptContext *ctx)
{
    u32 localId = VarGet(ScriptReadHalfword(ctx));
    u32 objEventId = GetObjectEventIdByLocalId(localId);
    u32 headerId = GetCurrentMapWildMonHeaderId();
    struct ObjectEvent *owe = &gObjectEvents[objEventId];
    enum CategoryOWE category = GetOWECategory(owe);

    Script_RequestEffects(SCREFF_V1 | SCREFF_HARDWARE);

    assertf(objEventId < OBJECT_EVENTS_COUNT && IsOverworldWildEncounter(owe, OWE_ANY), "cannot start overworld wild enocunter as the selected object is invalid.\nlocalId: %d", localId)
    {
        UnlockPlayerFieldControls();
        UnfreezeObjectEvents();
        return;
    }

    // Side quest B: every branch below starts a battle.
    SideQuests_OnWildBattleStart();

    if (category < ROAMER_COUNT && StartWildBattleWithOWE_CheckRoamer(category))
        return;

    u32 speciesId = OW_SPECIES(owe);

    ZeroEnemyPartyMons();
    CreateMonFromOWE(&gEnemyParty[0], owe);

    // P13: an alpha starts the battle with +1 to its five stats, the way a
    // totem does (settotemboost; the queue is read on the first turn).
    if (IsOWEAlpha(owe))
        QueueAlphaStatBoost();

    if (StartWildBattleWithOWE_CheckBattleFrontier(headerId))
        return;
    
    if (StartWildBattleWithOWE_CheckMassOutbreak(category, speciesId))
        return;

    // Hasep: it joined the fight on the map (overworld_auto_battle_field.c).
    if (AutoBattle_TrySetUpDoubleBattle())
    {
        BattleSetup_StartDoubleWildBattle();
        return;
    }

    if (StartWildBattleWithOWE_CheckDoubleBattle(owe, headerId))
        return;

    BattleSetup_StartWildBattle();
}

void SetOverworldObjectSpecies(struct ScriptContext *ctx)
{
    u32 varId = ScriptReadHalfword(ctx);
    u32 localId = VarGet(ScriptReadHalfword(ctx));
    struct ObjectEvent *object = &gObjectEvents[GetObjectEventIdByLocalId(localId)];
    u32 speciesId = SPECIES_NONE;

    Script_RequestEffects(SCREFF_V1);
    Script_RequestWriteVar(varId);

    switch (object->graphicsId)
    {
    case OBJ_EVENT_GFX_RAYQUAZA_STILL:
    case OBJ_EVENT_GFX_RAYQUAZA:
        speciesId = SPECIES_RAYQUAZA;
        break;

    case OBJ_EVENT_GFX_UNUSED_NATU_DOLL:
        speciesId = SPECIES_NATU;
        break;

    case OBJ_EVENT_GFX_UNUSED_SQUIRTLE_DOLL:
        speciesId = SPECIES_SQUIRTLE;
        break;

    case OBJ_EVENT_GFX_UNUSED_WOOPER_DOLL:
        speciesId = SPECIES_WOOPER;
        break;

    case OBJ_EVENT_GFX_UNUSED_PIKACHU_DOLL:
    case OBJ_EVENT_GFX_PIKACHU_DOLL:
    case OBJ_EVENT_GFX_PIKACHU:
    case OBJ_EVENT_GFX_PIKACHU_FRLG:
        speciesId = SPECIES_PIKACHU;
        break;

    case OBJ_EVENT_GFX_UNUSED_MAGNEMITE_DOLL:
        speciesId = SPECIES_MAGNEMITE;
        break;

    case OBJ_EVENT_GFX_UNUSED_PORYGON2_DOLL:
        speciesId = SPECIES_PORYGON2;
        break;

    case OBJ_EVENT_GFX_VIGOROTH_CARRYING_BOX:
    case OBJ_EVENT_GFX_VIGOROTH_FACING_AWAY:
        speciesId = SPECIES_VIGOROTH;
        break;

    case OBJ_EVENT_GFX_ZIGZAGOON_1:
    case OBJ_EVENT_GFX_ZIGZAGOON_2:
        speciesId = SPECIES_ZIGZAGOON;
        break;

    case OBJ_EVENT_GFX_PICHU_DOLL:
        speciesId = SPECIES_PICHU;
        break;

    case OBJ_EVENT_GFX_MARILL_DOLL:
        speciesId = SPECIES_MARILL;
        break;

    case OBJ_EVENT_GFX_TOGEPI_DOLL:
        speciesId = SPECIES_TOGEPI;
        break;

    case OBJ_EVENT_GFX_CYNDAQUIL_DOLL:
        speciesId = SPECIES_CYNDAQUIL;
        break;

    case OBJ_EVENT_GFX_CHIKORITA_DOLL:
        speciesId = SPECIES_CHIKORITA;
        break;

    case OBJ_EVENT_GFX_TOTODILE_DOLL:
        speciesId = SPECIES_TOTODILE;
        break;

    case OBJ_EVENT_GFX_JIGGLYPUFF_DOLL:
    case OBJ_EVENT_GFX_JIGGLYPUFF:
        speciesId = SPECIES_JIGGLYPUFF;
        break;

    case OBJ_EVENT_GFX_MEOWTH_DOLL:
    case OBJ_EVENT_GFX_MEOWTH:
        speciesId = SPECIES_MEOWTH;
        break;

    case OBJ_EVENT_GFX_CLEFAIRY_DOLL:
    case OBJ_EVENT_GFX_CLEFAIRY:
        speciesId = SPECIES_CLEFAIRY;
        break;

    case OBJ_EVENT_GFX_DITTO_DOLL:
        speciesId = SPECIES_DITTO;
        break;

    case OBJ_EVENT_GFX_SMOOCHUM_DOLL:
        speciesId = SPECIES_SMOOCHUM;
        break;

    case OBJ_EVENT_GFX_TREECKO_DOLL:
        speciesId = SPECIES_TREECKO;
        break;

    case OBJ_EVENT_GFX_TORCHIC_DOLL:
        speciesId = SPECIES_TORCHIC;
        break;

    case OBJ_EVENT_GFX_MUDKIP_DOLL:
        speciesId = SPECIES_MUDKIP;
        break;

    case OBJ_EVENT_GFX_DUSKULL_DOLL:
        speciesId = SPECIES_DUSKULL;
        break;

    case OBJ_EVENT_GFX_WYNAUT_DOLL:
        speciesId = SPECIES_WYNAUT;
        break;

    case OBJ_EVENT_GFX_BALTOY_DOLL:
        speciesId = SPECIES_BALTOY;
        break;

    case OBJ_EVENT_GFX_KECLEON_DOLL:
    case OBJ_EVENT_GFX_KECLEON:
    case OBJ_EVENT_GFX_KECLEON_BRIDGE_SHADOW:
        speciesId = SPECIES_KECLEON;
        break;

    case OBJ_EVENT_GFX_AZURILL_DOLL:
    case OBJ_EVENT_GFX_AZURILL:
        speciesId = SPECIES_AZURILL;
        break;

    case OBJ_EVENT_GFX_SKITTY_DOLL:
    case OBJ_EVENT_GFX_SKITTY:
        speciesId = SPECIES_SKITTY;
        break;

    case OBJ_EVENT_GFX_SWABLU_DOLL:
        speciesId = SPECIES_SWABLU;
        break;

    case OBJ_EVENT_GFX_GULPIN_DOLL:
        speciesId = SPECIES_GULPIN;
        break;

    case OBJ_EVENT_GFX_LOTAD_DOLL:
        speciesId = SPECIES_LOTAD;
        break;

    case OBJ_EVENT_GFX_SEEDOT_DOLL:
        speciesId = SPECIES_SEEDOT;
        break;

    case OBJ_EVENT_GFX_BIG_SNORLAX_DOLL:
    case OBJ_EVENT_GFX_SNORLAX:
        speciesId = SPECIES_SNORLAX;
        break;

    case OBJ_EVENT_GFX_BIG_RHYDON_DOLL:
        speciesId = SPECIES_RHYDON;
        break;

    case OBJ_EVENT_GFX_BIG_LAPRAS_DOLL:
    case OBJ_EVENT_GFX_LAPRAS_DOLL:
    case OBJ_EVENT_GFX_LAPRAS:
        speciesId = SPECIES_LAPRAS;
        break;

    case OBJ_EVENT_GFX_BIG_VENUSAUR_DOLL:
        speciesId = SPECIES_VENUSAUR;
        break;

    case OBJ_EVENT_GFX_BIG_CHARIZARD_DOLL:
        speciesId = SPECIES_CHARIZARD;
        break;

    case OBJ_EVENT_GFX_BIG_BLASTOISE_DOLL:
        speciesId = SPECIES_BLASTOISE;
        break;

    case OBJ_EVENT_GFX_BIG_WAILMER_DOLL:
        speciesId = SPECIES_WAILMER;
        break;

    case OBJ_EVENT_GFX_BIG_REGIROCK_DOLL:
    case OBJ_EVENT_GFX_REGIROCK:
        speciesId = SPECIES_REGIROCK;
        break;

    case OBJ_EVENT_GFX_BIG_REGICE_DOLL:
    case OBJ_EVENT_GFX_REGICE:
        speciesId = SPECIES_REGICE;
        break;

    case OBJ_EVENT_GFX_BIG_REGISTEEL_DOLL:
    case OBJ_EVENT_GFX_REGISTEEL:
        speciesId = SPECIES_REGISTEEL;
        break;

    case OBJ_EVENT_GFX_LATIAS:
        speciesId = SPECIES_LATIAS;
        break;

    case OBJ_EVENT_GFX_LATIOS:
        speciesId = SPECIES_LATIOS;
        break;

    case OBJ_EVENT_GFX_KYOGRE_FRONT:
    case OBJ_EVENT_GFX_KYOGRE_ASLEEP:
    case OBJ_EVENT_GFX_KYOGRE_SIDE:
        speciesId = SPECIES_KYOGRE;
        break;

    case OBJ_EVENT_GFX_GROUDON_FRONT:
    case OBJ_EVENT_GFX_GROUDON_ASLEEP:
    case OBJ_EVENT_GFX_GROUDON_SIDE:
        speciesId = SPECIES_GROUDON;
        break;

    case OBJ_EVENT_GFX_AZUMARILL:
        speciesId = SPECIES_AZUMARILL;
        break;

    case OBJ_EVENT_GFX_WINGULL:
        speciesId = SPECIES_WINGULL;
        break;

    case OBJ_EVENT_GFX_POOCHYENA:
        speciesId = SPECIES_POOCHYENA;
        break;

    case OBJ_EVENT_GFX_KIRLIA:
        speciesId = SPECIES_KIRLIA;
        break;

    case OBJ_EVENT_GFX_DUSCLOPS:
        speciesId = SPECIES_DUSCLOPS;
        break;

    case OBJ_EVENT_GFX_SUDOWOODO:
        speciesId = SPECIES_SUDOWOODO;
        break;

    case OBJ_EVENT_GFX_MEW:
        speciesId = SPECIES_MEW;
        break;

    case OBJ_EVENT_GFX_DEOXYS:
    case OBJ_EVENT_GFX_DEOXYS_D:
    case OBJ_EVENT_GFX_DEOXYS_A:
    case OBJ_EVENT_GFX_DEOXYS_N:
        speciesId = SPECIES_DEOXYS;
        break;

    case OBJ_EVENT_GFX_LUGIA:
        speciesId = SPECIES_LUGIA;
        break;

    case OBJ_EVENT_GFX_HOOH:
        speciesId = SPECIES_HO_OH;
        break;

    case OBJ_EVENT_GFX_SPEAROW:
        speciesId = SPECIES_SPEAROW;
        break;

    case OBJ_EVENT_GFX_FEAROW:
        speciesId = SPECIES_FEAROW;
        break;

    case OBJ_EVENT_GFX_PIDGEY:
        speciesId = SPECIES_PIDGEY;
        break;

    case OBJ_EVENT_GFX_PIDGEOT:
        speciesId = SPECIES_PIDGEOT;
        break;

    case OBJ_EVENT_GFX_NIDORAN_F:
        speciesId = SPECIES_NIDORAN_F;
        break;

    case OBJ_EVENT_GFX_NIDORAN_M:
        speciesId = SPECIES_NIDORAN_M;
        break;

    case OBJ_EVENT_GFX_NIDORINO:
        speciesId = SPECIES_NIDORINO;
        break;

    case OBJ_EVENT_GFX_WIGGLYTUFF:
        speciesId = SPECIES_WIGGLYTUFF;
        break;

    case OBJ_EVENT_GFX_PSYDUCK:
        speciesId = SPECIES_PSYDUCK;
        break;

    case OBJ_EVENT_GFX_MACHOP:
        speciesId = SPECIES_MACHOP;
        break;

    case OBJ_EVENT_GFX_MACHOKE:
        speciesId = SPECIES_MACHOKE;
        break;

    case OBJ_EVENT_GFX_DODUO:
        speciesId = SPECIES_DODUO;
        break;

    case OBJ_EVENT_GFX_SEEL:
        speciesId = SPECIES_SEEL;
        break;

    case OBJ_EVENT_GFX_SLOWPOKE:
        speciesId = SPECIES_SLOWPOKE;
        break;

    case OBJ_EVENT_GFX_SLOWBRO:
        speciesId = SPECIES_SLOWBRO;
        break;

    case OBJ_EVENT_GFX_VOLTORB:
        speciesId = SPECIES_VOLTORB;
        break;

    case OBJ_EVENT_GFX_CUBONE:
        speciesId = SPECIES_CUBONE;
        break;

    case OBJ_EVENT_GFX_CHANSEY:
        speciesId = SPECIES_CHANSEY;
        break;

    case OBJ_EVENT_GFX_KANGASKHAN:
        speciesId = SPECIES_KANGASKHAN;
        break;

    case OBJ_EVENT_GFX_POLIWRATH:
        speciesId = SPECIES_POLIWRATH;
        break;

    case OBJ_EVENT_GFX_OMANYTE:
        speciesId = SPECIES_OMANYTE;
        break;

    case OBJ_EVENT_GFX_KABUTO:
        speciesId = SPECIES_KABUTO;
        break;

    case OBJ_EVENT_GFX_ZAPDOS:
        speciesId = SPECIES_ZAPDOS;
        break;

    case OBJ_EVENT_GFX_MOLTRES:
        speciesId = SPECIES_MOLTRES;
        break;

    case OBJ_EVENT_GFX_ARTICUNO:
        speciesId = SPECIES_ARTICUNO;
        break;

    case OBJ_EVENT_GFX_MEWTWO:
        speciesId = SPECIES_MEWTWO;
        break;

    case OBJ_EVENT_GFX_RAIKOU:
        speciesId = SPECIES_RAIKOU;
        break;

    case OBJ_EVENT_GFX_ENTEI:
        speciesId = SPECIES_ENTEI;
        break;

    case OBJ_EVENT_GFX_SUICUNE:
        speciesId = SPECIES_SUICUNE;
        break;

    case OBJ_EVENT_GFX_CELEBI:
        speciesId = SPECIES_CELEBI;
        break;

    default:
        if (IS_OW_MON_OBJ(object))
            speciesId = OW_SPECIES(object);
        break;
    }

    assertf(speciesId != SPECIES_NONE, "species was not found for specified object. localid: %d", localId);
    VarSet(varId, speciesId);
}

static bool32 CreateEnemyPartyOWE(struct InfoOWE *info, s32 x, s32 y)
{
    const struct WildPokemonInfo *wildMonInfo;
    enum WildPokemonArea wildArea;
    enum TimeOfDay timeOfDay;
    u32 headerId = GetCurrentMapWildMonHeaderId();
    u32 metatileBehavior = MapGridGetMetatileBehaviorAt(x, y);

    if (headerId == HEADER_NONE)
    {
        if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PIKE_ROOM_WILD_MONS)
        {
            headerId = GetBattlePikeWildMonHeaderId();
            timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_LAND);
            if (TryGenerateWildMon(gBattlePikeWildMonHeaders[headerId].encounterTypes[timeOfDay].landMonsInfo, WILD_AREA_LAND, 0) != TRUE)
                return FALSE;
            else if (!TryGenerateBattlePikeWildMon(TRUE))
                return FALSE;
            
            return TRUE;
        }
        if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR)
        {
            headerId = gSaveBlock2Ptr->frontier.curChallengeBattleNum;
            timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_LAND);
            if (TryGenerateWildMon(gBattlePyramidWildMonHeaders[headerId].encounterTypes[timeOfDay].landMonsInfo, WILD_AREA_LAND, 0) != TRUE)
                return FALSE;

            u32 id = GetMonData(&gEnemyParty[0], MON_DATA_SPECIES);
            GenerateBattlePyramidWildMon(SPECIES_NONE);
            SetMonData(&gEnemyParty[0], MON_DATA_LEVEL, &id);
            return TRUE;
        }

        return FALSE;
    }

    if (MetatileBehavior_IsWaterWildEncounter(metatileBehavior))
    {
        wildArea = WILD_AREA_WATER;
        timeOfDay = GetTimeOfDayForEncounters(headerId, wildArea);
        wildMonInfo = gWildMonHeaders[headerId].encounterTypes[timeOfDay].waterMonsInfo;
    }
    else
    {
        wildArea = WILD_AREA_LAND;
        timeOfDay = GetTimeOfDayForEncounters(headerId, wildArea);
        wildMonInfo = gWildMonHeaders[headerId].encounterTypes[timeOfDay].landMonsInfo;
    }

    if (wildMonInfo == NULL)
        return FALSE;

    /*
    These functions perform checks of various encounter types in the following order:
        1. Attempt to generate a Roamer Encounter
        2. Attempt to generate a Feebas Encounter
        3. Attempt to generate a Mass Outbreak Encounter
        4. Attempt to generate a Standard Wild Encounter
    
    The structure of this statement ensures that only one of these encounter types can succeed per call,
    with the resultant wild mon being created in gEnemyParty[0].
    If none of these checks succeed, speciesId is set to SPECIES_NONE and FALSE is returned.
    */

    if (info->category == OWE_CATEGORY_UNDEFINED)
    {
        if (TryStartRoamerEncounter() && !OWE_DoesOWERoamerExist())
        {
            info->category = gEncounteredRoamerIndex;
            return TRUE;
        }
        else if (WE_OWE_FEEBAS_SPOTS && MetatileBehavior_IsWaterWildEncounter(metatileBehavior) && CheckFeebasAtCoords(x, y))
        {
            CreateWildMon(gWildFeebas.species, ChooseWildMonLevel(&gWildFeebas, 0, WILD_AREA_FISHING));
            info->category = OWE_CATEGORY_FEEBAS;
            if (WE_OWE_PREVENT_FEEBAS_DESPAWN)
                info->noDespawn = TRUE;

            return TRUE;
        }
        else if (DoMassOutbreakEncounterTest() && MetatileBehavior_IsLandWildEncounter(metatileBehavior))
        {
            SetUpMassOutbreakEncounter(0);
            info->category = OWE_CATEGORY_MASS_OUTBREAK;
            return TRUE;
        }
        else
        {
            return TryGenerateWildMon(wildMonInfo, wildArea, 0);
        }
    }

    return TryGenerateWildMon(wildMonInfo, wildArea, 0);
}

static bool32 OWE_DoesOWERoamerExist(void)
{
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *owe = &gObjectEvents[i];
        if (IsOverworldWildEncounter(owe, OWE_ANY) && GetOWECategory(owe) == gEncounteredRoamerIndex)
            return TRUE;
    }

    return FALSE;
}

static bool32 StartWildBattleWithOWE_CheckRoamer(enum CategoryOWE category)
{
    if (category < ROAMER_COUNT
     && IsRoamerAt(category, gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum))
    {
        CreateRoamerMonInstance(category);
        gEncounteredRoamerIndex = category;
        BattleSetup_StartRoamerBattle();
        return TRUE;
    }

    return FALSE;
}

static bool32 StartWildBattleWithOWE_CheckBattleFrontier(u32 headerId)
{
    if (headerId == HEADER_NONE)
    {
        if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PIKE_ROOM_WILD_MONS)
        {
            TryGenerateBattlePikeWildMon(FALSE);
            BattleSetup_StartBattlePikeWildBattle();
            return TRUE;
        }
        if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR)
        {
            u32 id = GetMonData(&gEnemyParty[0], MON_DATA_LEVEL);
            u32 species = GetMonData(&gEnemyParty[0], MON_DATA_SPECIES);
            SetMonData(&gEnemyParty[0], MON_DATA_SPECIES, &id);
            if (!BATTLE_PYRAMID_RANDOM_ENCOUNTERS)
                species = SPECIES_NONE;
            GenerateBattlePyramidWildMon(species);
            BattleSetup_StartWildBattle();
            return TRUE;
        }
    }

    return FALSE;
}

static bool32 StartWildBattleWithOWE_CheckMassOutbreak(enum CategoryOWE category, u32 speciesId)
{
    if (category == OWE_CATEGORY_MASS_OUTBREAK
     && gSaveBlock1Ptr->outbreakPokemonSpecies == speciesId)
    {
        ZeroEnemyPartyMons();
        SetUpMassOutbreakEncounter(0);
        BattleSetup_StartWildBattle();
        return TRUE;
    }

    return FALSE;
}

static bool32 StartWildBattleWithOWE_CheckDoubleBattle(struct ObjectEvent *owe, u32 headerId)
{
    enum WildPokemonArea wildArea;
    enum TimeOfDay timeOfDay;
    const struct WildPokemonInfo *wildMonInfo;
    u32 metatileBehavior = MapGridGetMetatileBehaviorAt(owe->currentCoords.x, owe->currentCoords.y);

    if (TryDoDoubleWildBattle())
    {
        struct Pokemon mon1 = gEnemyParty[0];

        if (MetatileBehavior_IsWaterWildEncounter(metatileBehavior))
        {
            wildArea = WILD_AREA_WATER;
            timeOfDay = GetTimeOfDayForEncounters(headerId, wildArea);
            wildMonInfo = gWildMonHeaders[headerId].encounterTypes[timeOfDay].waterMonsInfo;
        }
        else
        {
            wildArea = WILD_AREA_LAND;
            timeOfDay = GetTimeOfDayForEncounters(headerId, wildArea);
            wildMonInfo = gWildMonHeaders[headerId].encounterTypes[timeOfDay].landMonsInfo;
        }

        if (TryGenerateWildMon(wildMonInfo, wildArea, WILD_CHECK_REPEL | WILD_CHECK_KEEN_EYE))
        {
            gEnemyParty[1] = mon1;
            BattleSetup_StartDoubleWildBattle();
            return TRUE;
        }
    }

    return FALSE;
}

void SetInstantOWESpawnTimer(void)
{
    if (!WE_OW_ENCOUNTERS)
        return;

    sOWESpawnCountdown = 0;
}

void SetMinimumOWESpawnTimer(void)
{
    if (!WE_OW_ENCOUNTERS)
        return;

    sOWESpawnCountdown = OWE_SPAWN_TIME_MINIMUM;
    if (LURE_STEP_COUNT && GetNumberOfActiveOWEs(OWE_GENERATED) < GetOWESpawnCap())
        sOWESpawnCountdown = OWE_SPAWN_TIME_LURE;
}

void TryTriggerOverworldWildEncounter(struct ObjectEvent *obstacle, struct ObjectEvent *collider)
{
    if (WE_OWE_NO_REPEL_DEXNAV_COLLISION && (FlagGet(DN_FLAG_SEARCHING) || REPEL_STEP_COUNT))
        return;

    bool32 playerFollowerIsColliderOWE = ((collider->isPlayer || collider->localId == OBJ_EVENT_ID_FOLLOWER)
                                          && IsOverworldWildEncounter(obstacle, OWE_ANY));
    bool32 playerFollowerIsObstacleOWE = ((obstacle->isPlayer || obstacle->localId == OBJ_EVENT_ID_FOLLOWER)
                                          && IsOverworldWildEncounter(collider, OWE_ANY));

    if (!playerFollowerIsColliderOWE && !playerFollowerIsObstacleOWE)
        return;

    struct ObjectEvent *wildMon = playerFollowerIsColliderOWE ? obstacle : collider;
    // Hasep: a Pokémon inside a thrown Ball is not there to fight until it
    // breaks out (overworld_catch.c); bumping into the Ball does nothing.
    // Nor is the one the following Pokémon is fighting on the map: the player
    // bumps into it and nothing starts (overworld_auto_battle_field.c).
    if (OverworldCatch_IsOWEInBall(wildMon) || AutoBattle_IsFoe(wildMon))
        return;
    enum CategoryOWE category = GetOWECategory(wildMon);
    if (category < ROAMER_COUNT
     && !IsRoamerAt(category, gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum))
    {
        RemoveObjectEvent(wildMon);
        return;
    }

    AutoBattle_TryJoin(wildMon);
    gSpecialVar_LastTalked = wildMon->localId;
    gSelectedObjectEvent = GetObjectEventIdByLocalId(wildMon->localId);
    // Side quest B: the first argument is the one that moved. A wild
    // Pokémon walking into the player is not a sneak attack.
    SideQuests_NoteOWEMovedIntoPlayer(!playerFollowerIsObstacleOWE);

    // Stop the bobbing animation.
    if (wildMon->movementActionId >= MOVEMENT_ACTION_WALK_IN_PLACE_NORMAL_DOWN && wildMon->movementActionId <= MOVEMENT_ACTION_WALK_IN_PLACE_NORMAL_RIGHT)
        ClearObjectEventMovement(wildMon, &gSprites[wildMon->spriteId]);

    ScriptContext_SetupScript(InteractWithOverworldWildEncounter);
}

const u8 *GetOverworlWildEncounterScript(u32 objectEventId)
{
    const u8 *script;
    if (GetOverworldWildEncounterType(&gObjectEvents[objectEventId]) == OWE_MANUAL
     && (script = GetObjectEventScriptPointerByObjectEventId(objectEventId)) != NULL)
        return script;
    
    return InteractWithOverworldWildEncounter;
}

static bool32 CheckCurrentWildMonHeaderForOWE(bool32 shouldSpawnWaterMons)
{
    u32 headerId = GetCurrentMapWildMonHeaderId();
    enum TimeOfDay timeOfDay;

    if (headerId == HEADER_NONE)
    {
        if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PIKE_ROOM_WILD_MONS)
        {
            headerId = GetBattlePikeWildMonHeaderId();
            timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_LAND);
            return gBattlePikeWildMonHeaders[headerId].encounterTypes[timeOfDay].landMonsInfo != NULL;
        }
        if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR)
        {
            headerId = gSaveBlock2Ptr->frontier.curChallengeBattleNum;
            timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_LAND);
            return gBattlePyramidWildMonHeaders[headerId].encounterTypes[timeOfDay].landMonsInfo != NULL;
        }
        return FALSE;
    }

    if (shouldSpawnWaterMons)
    {
        timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_WATER);
        return gWildMonHeaders[headerId].encounterTypes[timeOfDay].waterMonsInfo != NULL;
    }

    timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_LAND);
    return gWildMonHeaders[headerId].encounterTypes[timeOfDay].landMonsInfo != NULL;
}

static u32 GetOldestActiveOWESlot(bool32 forceRemove)
{
    struct ObjectEvent *slotMon, *oldest = NULL;
    u32 spawnSlot;

    for (spawnSlot = 0; spawnSlot < OWE_SPAWNS_MAX; spawnSlot++)
    {
        slotMon = GetOWEBySpawnSlot(spawnSlot);
        if (slotMon != NULL && slotMon != sOWEBeingDespawned && OW_SPECIES(slotMon) != SPECIES_NONE && (!HasOWENoDespawnFlag(slotMon) || forceRemove == TRUE))
        {
            oldest = slotMon;
            break;
        }
    }

    if (spawnSlot >= OWE_SPAWNS_MAX)
        return OWE_INVALID_SPAWN_SLOT;

    for (u32 i = spawnSlot; i < OWE_SPAWNS_MAX; i++)
    {
        slotMon = GetOWEBySpawnSlot(i);
        if (slotMon != NULL && slotMon != sOWEBeingDespawned && OW_SPECIES(slotMon) != SPECIES_NONE && (!HasOWENoDespawnFlag(slotMon) || forceRemove == TRUE))
        {
            if (slotMon->sOverworldEncounterAge > oldest->sOverworldEncounterAge)
                oldest = slotMon;
        }
    }

    return GetSpawnSlotByOWELocalId(oldest->localId);
}

static u32 GetNextOWESpawnSlot(void)
{
    u32 spawnSlot;

    // All mon slots are in use (Hasep: up to this area's cap)
    if (GetNumberOfActiveOWEs(OWE_GENERATED) >= GetOWESpawnCap())
    {
        if (WE_OWE_SPAWN_REPLACEMENT)
        {
            // Cycle through so we remove the oldest mon first
            return GetOldestActiveOWESlot(FALSE); 
        }
        return OWE_INVALID_SPAWN_SLOT;
    }
    for (spawnSlot = 0; spawnSlot < OWE_SPAWNS_MAX; spawnSlot++)
    {
        if (GetSpeciesByOWESpawnSlot(spawnSlot) == SPECIES_NONE)
            break;
    }

    return spawnSlot;
}

static u32 GetSpeciesByOWESpawnSlot(u32 spawnSlot)
{
    u32 objEventId = GetObjectEventIdByLocalId(GetLocalIdByOWESpawnSlot(spawnSlot));
    struct ObjectEvent *owe = &gObjectEvents[objEventId];

    if (objEventId >= OBJECT_EVENTS_COUNT)
        return SPECIES_NONE;

    return OW_SPECIES(owe);
}

// Hasep: upstream tries one random on-screen tile per spawn attempt, and an
// attempt that misses waits OWE_SPAWN_TIME_MINIMUM frames: with little grass
// on screen most attempts missed and the user found them slow to appear.
// Several tiles per attempt change nothing where grass is plentiful (the
// first try hits) and the caps stay the same.
static bool32 TrySelectTilesForOWE(s32 *outX, s32 *outY)
{
    for (u32 i = 0; i < OWE_SPAWN_TILE_TRIES; i++)
    {
        if (TrySelectTileForOWE(outX, outY))
            return TRUE;
    }
    return FALSE;
}

// Hasep: GetObjectEventIdByPosition only looks at where objects are, so a
// Pokémon could appear on the tile another object is still walking off and
// overlap it for the rest of that step. Movement collision
// (GetObjectObjectCollidesWith) already counts that tile as taken.
static bool32 IsTileBeingLeftByObject(s32 x, s32 y)
{
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active
         && gObjectEvents[i].previousCoords.x == x && gObjectEvents[i].previousCoords.y == y)
            return TRUE;
    }
    return FALSE;
}

static bool32 TrySelectTileForOWE(s32* outX, s32* outY)
{
    u32 elevation;
    u32 tileBehavior;
    s16 playerX, playerY;
    s16 x, y;
    u32 closeDistance;
    bool32 isEncounterTile = FALSE;

    // Spawn further away when surfing
    if (ShouldSpawnWaterOWE())
        closeDistance = OWE_SPAWN_DISTANCE_WATER;
    else
        closeDistance = OWE_SPAWN_DISTANCE_LAND;

    // Select a random tile in [-OWE_SPAWN_WIDTH_RADIUS, -OWE_SPAWN_HEIGHT_RADIUS] [OWE_SPAWN_WIDTH_RADIUS, OWE_SPAWN_HEIGHT_RADIUS]
    // range while excluding tiles that are less than closeDistance away from the player.
    x = (s16)(Random() % (OWE_SPAWN_WIDTH_TOTAL - 2 * closeDistance) ) - (OWE_SPAWN_WIDTH_RADIUS - closeDistance);
    if (x < 0)
        x -= closeDistance;
    else
        x += closeDistance;

    y = (s16)(Random() % (OWE_SPAWN_HEIGHT_TOTAL - 2 * closeDistance) ) - (OWE_SPAWN_HEIGHT_RADIUS - closeDistance);
    if (y < 0)
        y -= closeDistance;
    else
        y += closeDistance;
    
    PlayerGetDestCoords(&playerX, &playerY);
    x += playerX;
    y += playerY;

    elevation = MapGridGetElevationAt(x, y);

    if (!AreCoordsInsidePlayerMap(x, y))
        return FALSE;

    // These elevations cause weird interactions, so spawns are prevented.
    if (elevation == ELEVATION_TRANSITION || elevation == ELEVATION_MULTI_LEVEL)
        return FALSE;

    tileBehavior = MapGridGetMetatileBehaviorAt(x, y);
    if (ShouldSpawnWaterOWE() && MetatileBehavior_IsWaterWildEncounter(tileBehavior))
        isEncounterTile = TRUE;

    if (!ShouldSpawnWaterOWE() && MetatileBehavior_IsLandWildEncounter(tileBehavior))
        isEncounterTile = TRUE;

    if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PIKE_ROOM_WILD_MONS
     || gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR)
        isEncounterTile = TRUE;

    if (isEncounterTile && !MapGridGetCollisionAt(x, y))
    {
        *outX = x;
        *outY = y;

        if (GetObjectEventIdByPosition(x, y, 0) == OBJECT_EVENTS_COUNT && !IsTileBeingLeftByObject(x, y))
            return TRUE;
    }

    return FALSE;
}

static void SetSpeciesInfoForOWE(struct InfoOWE *info, u32 x, u32 y)
{
    u32 personality;

    if (!CreateEnemyPartyOWE(info, x, y))
    {
        ZeroEnemyPartyMons();
        info->speciesId = SPECIES_NONE;
        return;
    }
 
    info->speciesId = GetMonData(&gEnemyParty[0], MON_DATA_SPECIES);
    info->level = GetMonData(&gEnemyParty[0], MON_DATA_LEVEL);
    personality = GetMonData(&gEnemyParty[0], MON_DATA_PERSONALITY);

    if (info->speciesId == SPECIES_UNOWN)
        info->speciesId = GetUnownSpeciesId(personality);

    info->isShiny = ComputePlayerShinyOdds(personality, READ_OTID_FROM_SAVE);
    if (GetGenderFromSpeciesAndPersonality(info->speciesId, personality) == MON_FEMALE)
        info->isFemale = TRUE;
    else
        info->isFemale = FALSE;

    if (WE_OWE_PREVENT_SHINY_DESPAWN && info->isShiny)
        info->noDespawn = TRUE;

    if (info->category == OWE_CATEGORY_UNDEFINED)
        info->category = OWE_CATEGORY_WILD;

    ZeroEnemyPartyMons();
}

static u32 GetGraphicsIdForOWE(const struct InfoOWE *info)
{
    assertf(CheckValidOWESpecies(info->speciesId), "invalid generated overworld encounter\nspecies: %d\ncheck if valid wild mon header exists", info->speciesId);
    return GetGraphicsIdForMon(info->speciesId, info->isShiny, info->isFemale);
}

static bool32 CheckCanLoadOWE(u32 speciesId, bool32 isFemale, bool32 isShiny, s32 x, s32 y)
{
    // Hasep: plain checks, not assertf (see UpdateOverworldWildEncounter):
    // running out of palettes or sprite tiles just skips this spawn.
    return CheckCanLoadOWE_Palette(speciesId, isFemale, isShiny, x, y)
        && CheckCanLoadOWE_Tiles(speciesId, isFemale, isShiny, x, y);
}

static bool32 CheckCanLoadOWE_Palette(u32 speciesId, bool32 isFemale, bool32 isShiny, s32 x, s32 y)
{
    u32 numFreePalSlots = CountFreePaletteSlots();
    u32 tag = speciesId + OBJ_EVENT_MON + (isShiny ? OBJ_EVENT_MON_SHINY : 0);

#if P_GENDER_DIFFERENCES
    if (isFemale && gSpeciesInfo[speciesId].overworldShinyPaletteFemale != NULL)
        tag += OBJ_EVENT_MON_FEMALE;
#endif

    // We need at least 2 pal slots open. One for the object and one for the spawn field effect.
    // Add this and tiles to seperate graphics check function
    if (numFreePalSlots == 1)
    {
        u32 metatileBehavior = MapGridGetMetatileBehaviorAt(x, y);
        struct SpritePalette palette = GetOWESpawnDespawnAnimFldEffPalette(GetOWESpawnDespawnAnimType(metatileBehavior));
        // If the mon's palette or field effect palette isn't already loaded, don't spawn.
        // Include check if female or shiny mon is loaded and use that tag if possible
        if (IndexOfSpritePaletteTag(tag) == 0xFF && IndexOfSpritePaletteTag(palette.tag) == 0xFF)
            return FALSE;
    }
    else if (numFreePalSlots == 0)
    {
        return FALSE;
    }

    return TRUE;
}

static u32 GetNumberOfSpawnAnimTiles(s32 x, s32 y)
{
    u32 metatileBehavior = MapGridGetMetatileBehaviorAt(x, y);
    enum SpawnDespawnTypeOWE spawnAnimType = GetOWESpawnDespawnAnimType(metatileBehavior);
    u32 visual = gOverworldWildEncounterFieldEffectInfo[spawnAnimType].visual;

    return gFieldEffectObjectTemplatePointers[visual]->images->size / TILE_SIZE_4BPP;
}

static bool32 CheckCanLoadOWE_Tiles(u32 speciesId, bool32 isFemale, bool32 isShiny, s32 x, s32 y)
{
    u32 graphicsId = GetGraphicsIdForMon(speciesId, isShiny, isFemale);
    const struct ObjectEventGraphicsInfo *graphicsInfo = GetObjectEventGraphicsInfo(graphicsId);
    u32 tileCount = graphicsInfo->size / TILE_SIZE_4BPP;
    if (OW_GFX_COMPRESS)
    {
        u32 tag = graphicsInfo->tileTag;
        u32 frames;
        if (graphicsInfo->tileTag == TAG_NONE)
            tag = COMP_OW_TILE_TAG_BASE + graphicsId;
        
        // The entire spritesheet is loaded when compressed, so if tiles exist, return early.
        if (IndexOfSpriteTileTag(tag) != 0xFF)
            return TRUE;
        
        // Custom Pokémon Object Anims will need to be accounted for.
        frames = graphicsInfo->anims == sAnimTable_Following_Asym ? 8 : 6;
        frames++; // Add an extra frame to equate offset of TILE_SIZE_4BPP << sheetSpan
        tileCount *= frames;
    }
    
    tileCount += GetNumberOfSpawnAnimTiles(x, y) + OWE_SPRITE_TILE_HEADROOM;
    // Hasep: room for the swim sprite too (one frame of 32x32 or 64x64, see
    // UpdateOWESwimSprites); 64 covers both.
    if (ShouldSpawnWaterOWE() && HasSurfablePokemonSprite(speciesId))
        tileCount += 64;
    if (!CanAllocSpriteTiles(tileCount))
        return FALSE;
    
    return TRUE;
}

static void SortOWEAges(void)
{
    struct ObjectEvent *slotMon;
    struct AgeSort array[OWE_SPAWNS_MAX];
    struct AgeSort current;
    u32 numActive = GetNumberOfActiveOWEs(OWE_GENERATED);
    u32 count = 0;
    s32 i, j;

    if (OWE_SPAWNS_MAX <= 1)
        return;

    for (i = 0; i < OWE_SPAWNS_MAX; i++)
    {
        slotMon = GetOWEBySpawnSlot(i);
        // OWE_ANY can be used here as localId is guarenteed to be in the OWE_GENERATED range by GetLocalIdByOWESpawnSlot.
        if (slotMon != NULL && IsOverworldWildEncounter(slotMon, OWE_ANY) && OW_SPECIES(slotMon) != SPECIES_NONE)
        {
            array[count].slot = i;
            array[count].age = slotMon->sOverworldEncounterAge;
            count++;
        }
        if (count == numActive)
            break;
    }

    for (i = 1; i < count; i++)
    {
        current = array[i];
        j = i - 1;

        while (j >= 0 && array[j].age < current.age)
        {
            array[j + 1] = array[j];
            j--;
        }

        array[j + 1] = current;
    }
    
    for (i = 0; i < count; i++)
    {
        slotMon = GetOWEBySpawnSlot(array[i].slot);
        slotMon->sOverworldEncounterAge = count - i;
    }
}

void OnOverworldWildEncounterSpawn(struct ObjectEvent *owe)
{
    enum TypeOWE type = GetOverworldWildEncounterType(owe);
    if (type == OWE_NONE)
        return;

    if (type == OWE_MANUAL)
        owe->sOverworldEncounterCategory = OWE_CATEGORY_WILD;
    
    if (type == OWE_GENERATED)
        SortOWEAges();

    ClearOWEForcedNotice(owe); // a new Pokémon in a reused slot
    DoOWESpawnAnim(owe);
}

void OnOverworldWildEncounterDespawn(struct ObjectEvent *owe)
{
    enum TypeOWE type = GetOverworldWildEncounterType(owe);
    if (type == OWE_NONE)
        return;

    if (owe->sOverworldEncounterCategory < ROAMER_COUNT)
        RoamerMove(owe->sOverworldEncounterCategory);

    owe->sOverworldEncounterLevel = 0;
    owe->sOverworldEncounterAge = 0;
    owe->sOverworldEncounterCategory = 0;
    owe->alpha = FALSE;

    // Its animation may ask for a palette with every slot taken: it must not
    // pick this OWE to free one (age 0 now, so it is chosen when it is the
    // only one), or it is removed inside its own removal and then again,
    // with category 0 moving roamer 0 (open-issues-2 phase 14).
    struct ObjectEvent *previous = sOWEBeingDespawned;
    sOWEBeingDespawned = owe;
    DoOWEDespawnAnim(owe);
    sOWEBeingDespawned = previous;
}

bool32 IsOWEDespawnExempt(struct ObjectEvent *owe)
{
    if (!IsOverworldWildEncounter(owe, OWE_ANY))
        return FALSE;

    if (HasOWENoDespawnFlag(owe) && AreCoordsInsidePlayerMap(owe->currentCoords.x, owe->currentCoords.y))
        return TRUE;

    return FALSE;
}

bool32 DespawnOWEDueToNPCCollision(struct ObjectEvent *obstacle, struct ObjectEvent *activeObject)
{
    if (activeObject->isPlayer)
        return FALSE;

    if (IsOverworldWildEncounter(activeObject, OWE_ANY))
        return FALSE;
    
    if (!IsOverworldWildEncounter(obstacle, OWE_GENERATED))
        return FALSE;

    RemoveObjectEvent(obstacle);
    return TRUE;
}

void DespawnAllOverworldWildEncounters(enum TypeOWE oweType, u32 flags)
{
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; ++i)
    {
        struct ObjectEvent *owe = &gObjectEvents[i];

        if (!owe->active)
            continue;

        if (!IsOverworldWildEncounter(owe, oweType))
            continue;

        if ((flags & WILD_KEEP_ALPHA) && IsOWEAlpha(owe))
            continue;

        if (flags & WILD_CHECK_REPEL)
        {
            if (!REPEL_STEP_COUNT)
                continue;

            if (HasOWENoDespawnFlag(owe))
                continue;

            if (IsWildLevelAllowedByRepel(owe->sOverworldEncounterLevel & ~OWE_NO_DESPAWN_FLAG))
                continue;
        }

        RemoveObjectEvent(owe);
    }
}

bool32 TryAndDespawnOldestGeneratedOWE_ToFreeObject(u8 *objectEventId)
{
    // TRUE means "no slot" to GetAvailableObjectEventId. The PR returned FALSE
    // here, so with OWEs off a full object table reported a free slot and left
    // *objectEventId unset; expansion 1.16.4 fixed it inside a larger refactor.
    if (!WE_OW_ENCOUNTERS)
        return TRUE;

    *objectEventId = RemoveOldestGeneratedOWE();
    if (*objectEventId == OBJECT_EVENTS_COUNT)
        return TRUE;
    
    return FALSE;
}

void DespawnOWEOnBattleStart(void)
{
    // Hasep: the second one of a double battle begun as a fight on the map.
    struct ObjectEvent *second = AutoBattle_OnBattleLoaded();
    if (second != NULL)
        ClearObjectEvent(second);

    // Hasep: this runs at the start of every battle, also with OWEs off, and
    // LastTalked need not name an active object. Upstream indexes gObjectEvents
    // with the OBJECT_EVENTS_COUNT "not found" result, reading (and possibly
    // clearing) whatever follows the array in EWRAM.
    u32 objectEventId = GetObjectEventIdByLocalId(gSpecialVar_LastTalked);
    if (objectEventId == OBJECT_EVENTS_COUNT)
        return;

    struct ObjectEvent *owe = &gObjectEvents[objectEventId];
    if (!IsOverworldWildEncounter(owe, OWE_ANY))
        return;

    if (IsOverworldWildEncounter(owe, OWE_MANUAL))
        FlagSet(GetObjectEventFlagIdByLocalIdAndMap(owe->localId, owe->mapNum, owe->mapGroup));

    ClearObjectEvent(owe);
    SetNewOWESpawnCountdown();
    gSpecialVar_LastTalked = LOCALID_NONE;
}

void TryDespawnOWEsCrossingMapConnection(void)
{
    if (!WE_OWE_DESPAWN_ON_ENTER_TOWN)
        return;

    if (gMapHeader.mapType != MAP_TYPE_CITY && gMapHeader.mapType != MAP_TYPE_TOWN)
        return;

    // Hasep: upstream despawns every OWE here, and this runs on every camera
    // step, not just when crossing a connection. Upstream towns have no wild
    // Pokémon; 15 HnS towns do (Lake of Rage, Violet, Cherrygrove...), so OWEs
    // spawned there vanished as soon as the player took a step and looked like
    // they fled from far away. Only the OWEs left behind on the previous map go.
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *owe = &gObjectEvents[i];

        if (!owe->active || !IsOverworldWildEncounter(owe, OWE_GENERATED))
            continue;

        if (owe->mapNum == gSaveBlock1Ptr->location.mapNum
         && owe->mapGroup == gSaveBlock1Ptr->location.mapGroup)
            continue;

        RemoveObjectEvent(owe);
    }
}

u32 RemoveOldestGeneratedOWE(void)
{
    u32 oldestSlot = GetOldestActiveOWESlot(TRUE);

    if (oldestSlot == OWE_INVALID_SPAWN_SLOT)
        return OBJECT_EVENTS_COUNT;

    u32 objectEventId = GetObjectEventIdByLocalId(GetLocalIdByOWESpawnSlot(oldestSlot));
    // Not found is OBJECT_EVENTS_COUNT: one past the end of gObjectEvents
    if (objectEventId >= OBJECT_EVENTS_COUNT)
        return OBJECT_EVENTS_COUNT;
    RemoveObjectEvent(&gObjectEvents[objectEventId]);
    return objectEventId;
}

static bool32 TryRemoveOWEAboveCap(void)
{
    if (GetNumberOfActiveOWEs(OWE_GENERATED) <= GetOWESpawnCap())
        return FALSE;

    // OWE_INVALID_SPAWN_SLOT (only shiny ones left) must not reach
    // GetOWEBySpawnSlot: 252 - 0xFF wraps to localId 253, the follower.
    u32 oldestSlot = GetOldestActiveOWESlot(FALSE);
    if (oldestSlot == OWE_INVALID_SPAWN_SLOT)
        return FALSE;
    struct ObjectEvent *oldest = GetOWEBySpawnSlot(oldestSlot);
    if (oldest == NULL)
        return FALSE;

    RemoveObjectEvent(oldest);
    sOWESpawnCountdown = OWE_SPAWN_TIME_MINIMUM;
    return TRUE;
}

// Hasep: TRUE if a generated OWE stands in water while the player is on land,
// or the other way round. It came from before the player started or stopped
// surfing, and the area's own Pokémon should replace it soon, not after the
// full OWE_SPAWN_TIME_REPLACEMENT.
static bool32 IsAnyOWEFromOtherArea(void)
{
    bool32 playerInWater = ShouldSpawnWaterOWE() ? TRUE : FALSE;

    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *owe = &gObjectEvents[i];
        // A shiny one is never replaced: counting it would churn the others
        // every OWE_SPAWN_TIME_MINIMUM frames for as long as it stays.
        if (!IsOverworldWildEncounter(owe, OWE_GENERATED) || HasOWENoDespawnFlag(owe))
            continue;
        // The tile from the map, not owe->currentMetatileBehavior: that field
        // is 0 (MB_NORMAL, land) until the object's first movement update,
        // and SetNewOWESpawnCountdown runs right after a spawn. With the
        // cached field every new water Pokémon read as a land one, so the
        // countdown dropped to OWE_SPAWN_TIME_MINIMUM and the next spawn
        // replaced a Pokémon every 30 frames for as long as the player surfed.
        u32 behavior = MapGridGetMetatileBehaviorAt(owe->currentCoords.x, owe->currentCoords.y);
        if ((MetatileBehavior_IsSurfableWaterOrUnderwater(behavior) ? TRUE : FALSE) != playerInWater)
            return TRUE;
    }
    return FALSE;
}

static bool32 ShouldDespawnGeneratedForNewOWE(struct ObjectEvent *owe)
{
    if (!IsOverworldWildEncounter(owe, OWE_GENERATED))
        return FALSE;

    return WE_OWE_SPAWN_REPLACEMENT && GetNumberOfActiveOWEs(OWE_GENERATED) >= GetOWESpawnCap();
}

static void SetNewOWESpawnCountdown(void)
{
    u32 numActive = GetNumberOfActiveOWEs(OWE_GENERATED);

    if (WE_OWE_SPAWN_REPLACEMENT && numActive >= GetOWESpawnCap())
        sOWESpawnCountdown = IsAnyOWEFromOtherArea() ? OWE_SPAWN_TIME_MINIMUM
                           : IsOverworldCatchEnabled() ? OWE_SPAWN_TIME_REPLACEMENT
                           : OWE_SPAWN_TIME_REPLACEMENT_NO_CATCH;
    else if (LURE_STEP_COUNT && numActive < GetOWESpawnCap())
        sOWESpawnCountdown = OWE_SPAWN_TIME_LURE;
    else
        sOWESpawnCountdown = OWE_SPAWN_TIME_MINIMUM + (OWE_SPAWN_TIME_PER_ACTIVE * numActive);
}

static void DoOWESpawnAnim(struct ObjectEvent *owe)
{
    bool32 isShiny = OW_SHINY(owe) ? TRUE : FALSE;
    enum SpawnDespawnTypeOWE spawnAnimType;

    if (WE_OWE_SHINY_SPARKLE && isShiny)
    {
        PlaySE(SE_SHINY);
        spawnAnimType = OWE_SPAWN_ANIM_SHINY;
    }
    else
    {
        PlayOWECry(owe);
        u32 metatileBehavior = MapGridGetMetatileBehaviorAt(owe->currentCoords.x, owe->currentCoords.y);
        spawnAnimType = GetOWESpawnDespawnAnimType(metatileBehavior);
    }

    MovementAction_OverworldEncounterSpawn(spawnAnimType, owe);
}

static void DoOWEDespawnAnim(struct ObjectEvent *owe)
{
    u32 metatileBehavior = MapGridGetMetatileBehaviorAt(owe->currentCoords.x, owe->currentCoords.y);
    enum SpawnDespawnTypeOWE spawnAnimType = GetOWESpawnDespawnAnimType(metatileBehavior);
    MovementAction_OverworldEncounterSpawn(spawnAnimType, owe);
    if (OWE_ShouldPlayOWEFleeSound(owe))
        PlaySE(SE_FLEE);
}

static enum SpawnDespawnTypeOWE GetOWESpawnDespawnAnimType(u32 metatileBehavior)
{
    if (MetatileBehavior_IsPokeGrass(metatileBehavior) || MetatileBehavior_IsAshGrass(metatileBehavior))
        return OWE_SPAWN_ANIM_GRASS;
    else if (MetatileBehavior_IsLongGrass(metatileBehavior))
        return OWE_SPAWN_ANIM_LONG_GRASS;
    else if (MetatileBehavior_IsSurfableFishableWater(metatileBehavior) && gMapHeader.mapType != MAP_TYPE_UNDERWATER)
        return OWE_SPAWN_ANIM_WATER;
    else if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_UNDERWATER))
        return OWE_SPAWN_ANIM_UNDERWATER;
    else
        return OWE_SPAWN_ANIM_CAVE;
}

static void PlayOWECry(struct ObjectEvent *owe)
{
    if (!IsOverworldWildEncounter(owe, OWE_ANY))
        return;
    
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    u32 speciesId = OW_SPECIES(owe);
    s32 distanceX = owe->currentCoords.x - player->currentCoords.x;
    s32 distanceY = owe->currentCoords.y - player->currentCoords.y;
    u32 distanceMax = OWE_SPAWN_WIDTH_RADIUS + OWE_SPAWN_HEIGHT_RADIUS;
    u32 distance;
    u32 volume;
    s32 pan;

    if (distanceX > OWE_SPAWN_WIDTH_RADIUS)
        distanceX = OWE_SPAWN_WIDTH_RADIUS;
    else if (distanceX < -OWE_SPAWN_WIDTH_RADIUS)
        distanceX = -OWE_SPAWN_WIDTH_RADIUS;

    distanceY = abs(distanceY);
    if (distanceY > OWE_SPAWN_HEIGHT_RADIUS)
        distanceY = OWE_SPAWN_HEIGHT_RADIUS;

    distance = abs(distanceX) + distanceY;
    if (distance > distanceMax)
        distance = distanceMax;

    volume = 80 - (distance * (80 - 50)) / distanceMax;
    pan = 212 + ((distanceX + OWE_SPAWN_WIDTH_RADIUS) * (300 - 212)) / (2 * OWE_SPAWN_WIDTH_RADIUS);
    
    PlayCry_NormalNoDucking(speciesId, pan, volume, CRY_PRIORITY_AMBIENT);
}

static struct ObjectEvent *GetRandomOWEObjectEvent(void)
{
    u32 counter = 0;
    struct ObjectEvent *owe;
    u32 tmpArray[OBJECT_EVENTS_COUNT] = {0};

    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        owe = &gObjectEvents[i];
        if (IsOverworldWildEncounter(owe, OWE_ANY))
        {
            tmpArray[counter] = i;
            counter++;
        }
    }
    if (counter > 0)
        return &gObjectEvents[tmpArray[(Random() % counter)]];
        
    return NULL;
}

static bool32 OWE_ShouldPlayOWEFleeSound(struct ObjectEvent *owe)
{
    if (!IsOverworldWildEncounter(owe, OWE_ANY) || OW_SPECIES(owe) == SPECIES_NONE)
        return FALSE;

    if (!AreCoordsInsidePlayerMap(owe->currentCoords.x, owe->currentCoords.y))
        return FALSE;

    if (ShouldDespawnGeneratedForNewOWE(owe))
        return FALSE;

    if (owe->offScreen)
        return FALSE;

    return WE_OWE_DESPAWN_SOUND;
}

#define sTypeFuncId data[1] // Same as in src/event_object_movement.c
#define sJumpTimer  sprite->data[7] // Same as in src/event_object_movement.c
void RestoreSavedOWEBehaviorState(struct ObjectEvent *owe, struct Sprite *sprite)
{
    if (IsOverworldWildEncounter(owe, OWE_ANY) && HasSavedOWEMovementState(owe))
    {
        sprite->sTypeFuncId = OWE_RESTORED_MOVEMENT_FUNC_ID;
        if (owe->movementType == MOVEMENT_TYPE_APPROACH_PLAYER_OWE)
            sJumpTimer = RandomUniform(RNG_NONE, OWE_APPROACH_JUMP_TIMER_MIN, OWE_APPROACH_JUMP_TIMER_MAX);
    }
}
#undef sTypeFuncId
#undef sJumpTimer

// Returns TRUE if movement is restricted.
bool32 CheckRestrictedOWEMovement(struct ObjectEvent *owe, enum Direction direction)
{
    if (GetCollisionInDirection(owe, direction))
        return TRUE;

    if (WE_OWE_UNRESTRICT_SIGHT
     && owe->movementType != MOVEMENT_TYPE_WANDER_AROUND_OWE
     && CanAwareOWESeePlayer(owe))
        return FALSE;

    s32 xCurrent = owe->currentCoords.x;
    s32 yCurrent = owe->currentCoords.y;
    s32 xNew = xCurrent + gDirectionToVectors[direction].x;
    s32 yNew = yCurrent + gDirectionToVectors[direction].y;

    if (CheckRestrictedOWEMovementMetatile(xCurrent, yCurrent, xNew, yNew))
        return TRUE;
    
    if (CheckRestrictedOWEMovementMap(owe, xNew, yNew))
        return TRUE;

    return FALSE;
}

static bool32 CheckRestrictedOWEMovementAtCoords(struct ObjectEvent *owe, s32 xNew, s32 yNew, enum Direction newDirection, enum Direction collisionDirection)
{
    if (CheckRestrictedOWEMovementMetatile(owe->currentCoords.x, owe->currentCoords.y, xNew, yNew))
        return FALSE;

    if (CheckRestrictedOWEMovementMap(owe, xNew, yNew))
        return FALSE;

    if (GetCollisionAtCoords(owe, xNew, yNew, collisionDirection))
        return FALSE;

    return TRUE;
}

static bool32 CheckRestrictedOWEMovementMetatile(s32 xCurrent, s32 yCurrent, s32 xNew, s32 yNew)
{
    if (!WE_OWE_RESTRICT_METATILE)
        return FALSE;

    u32 metatileBehaviourCurrent = MapGridGetMetatileBehaviorAt(xCurrent, yCurrent);
    u32 metatileBehaviourNew = MapGridGetMetatileBehaviorAt(xNew, yNew);

    if (MetatileBehavior_IsLandWildEncounter(metatileBehaviourCurrent)
     && MetatileBehavior_IsLandWildEncounter(metatileBehaviourNew))
        return FALSE;

    if (MetatileBehavior_IsWaterWildEncounter(metatileBehaviourCurrent)
     && MetatileBehavior_IsWaterWildEncounter(metatileBehaviourNew))
        return FALSE;

    if (!MetatileBehavior_IsLandWildEncounter(metatileBehaviourCurrent)
     && !MetatileBehavior_IsWaterWildEncounter(metatileBehaviourCurrent))
        return FALSE;

    return TRUE;
}

static bool32 CheckRestrictedOWEMovementMap(struct ObjectEvent *owe, s32 xNew, s32 yNew)
{
    if (!WE_OWE_RESTRICT_MAP)
        return FALSE;
    
    if (owe->mapGroup == gSaveBlock1Ptr->location.mapGroup
     && owe->mapNum == gSaveBlock1Ptr->location.mapNum)
        return !AreCoordsInsidePlayerMap(xNew, yNew);
    else
        return AreCoordsInsidePlayerMap(xNew, yNew);
}

// Hasep, overworld catch plan phase 2 (P22, P23). A Pokémon notices the
// player in two ways:
// - hearing, in every direction: running or cycling within its active
//   distance, a normal walk (AUTORUN off, or no Running Shoes) within
//   OWE_HEARING_WALK, a slow walk (B held, gPlayerAvatar.creeping) never.
//   Sound is not stopped by obstacles.
// - sight, in a cone in front of it: 1 tile wide at distance 1, 3 at 2-3,
//   5 from 4 on, never wider than viewWidth, up to viewDistance. A tile that
//   blocks movement, or an object that is not a wild Pokémon or a follower,
//   between the two stops it, and a player standing in tall grass is only
//   seen from the next tile.
#define OWE_HEARING_WALK    2

static bool32 IsPlayerWithinOWEDistance(struct ObjectEvent *owe, u32 distance)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    s32 absX = abs(player->currentCoords.x - owe->currentCoords.x);
    s32 absY = abs(player->currentCoords.y - owe->currentCoords.y);

    if (absX > distance || absY > distance)
        return FALSE;

    s32 diagonalDistance = (distance * 362) >> 8; // binary approximation of multiplying distance by sqrt(2)
    if ((absX + absY) > diagonalDistance)
        return FALSE;

    return TRUE;
}

static u32 GetPlayerNoiseDistance(struct ObjectEvent *owe)
{
    if (gPlayerAvatar.runningState != MOVING)
        return 0;
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_DASH | PLAYER_AVATAR_FLAG_BIKE))
        return OWE_GetViewActiveDistance(owe);
    if (gPlayerAvatar.creeping)
        return 0;
    return OWE_HEARING_WALK;
}

static bool32 IsPlayerInOWEViewCone(struct ObjectEvent *owe, struct ObjectEvent *player)
{
    s32 dx = player->currentCoords.x - owe->currentCoords.x;
    s32 dy = player->currentCoords.y - owe->currentCoords.y;
    s32 forward, side, halfWidth;

    switch (owe->facingDirection)
    {
    case DIR_NORTH:
        forward = -dy;
        side = dx;
        break;
    case DIR_SOUTH:
        forward = dy;
        side = dx;
        break;
    case DIR_EAST:
        forward = dx;
        side = dy;
        break;
    case DIR_WEST:
        forward = -dx;
        side = dy;
        break;
    default:
        return FALSE;
    }

    // One lookup: OWE_GetBehaviorInfo scans the table, and this runs every
    // frame for every waiting OWE.
    const struct BehaviorOWE *behavior = OWE_GetBehaviorInfo(owe);
    if (forward < 1 || forward > (s32)behavior->viewDistance)
        return FALSE;

    if (forward == 1)
        halfWidth = 0;
    else if (forward <= 3)
        halfWidth = 1;
    else
        halfWidth = 2;
    if (halfWidth > ((s32)behavior->viewWidth - 1) / 2)
        halfWidth = ((s32)behavior->viewWidth - 1) / 2;

    if (abs(side) > halfWidth)
        return FALSE;

    // Hidden in tall grass: only the tile right in front sees the player.
    // forward 1 has halfWidth 0, so this is every tile but the one in front.
    if (forward > 1
     && (MetatileBehavior_IsTallGrass(player->currentMetatileBehavior)
      || MetatileBehavior_IsLongGrass(player->currentMetatileBehavior)))
        return FALSE;

    return TRUE;
}

static bool32 IsOWESightBlockedAt(s32 x, s32 y)
{
    if (MapGridGetCollisionAt(x, y))
        return TRUE;

    u32 objectEventId = GetObjectEventIdByXY(x, y);
    if (objectEventId >= OBJECT_EVENTS_COUNT || objectEventId == gPlayerAvatar.objectEventId)
        return FALSE;

    // Invisible objects (script triggers, hidden followers) are not there to
    // the eye.
    struct ObjectEvent *object = &gObjectEvents[objectEventId];
    if (object->invisible
     || IsOverworldWildEncounter(object, OWE_ANY)
     || object->localId == LOCALID_FOLLOWING_POKEMON)
        return FALSE;

    return TRUE;
}

// Walks the tiles strictly between the Pokémon and the player along the
// nearest straight line (rounded half away from zero, so symmetric).
static bool32 IsOWESightBlocked(struct ObjectEvent *owe, struct ObjectEvent *player)
{
    s32 dx = player->currentCoords.x - owe->currentCoords.x;
    s32 dy = player->currentCoords.y - owe->currentCoords.y;
    s32 steps = max(abs(dx), abs(dy));

    for (s32 i = 1; i < steps; i++)
    {
        s32 x = owe->currentCoords.x + (2 * dx * i + (dx < 0 ? -steps : steps)) / (2 * steps);
        s32 y = owe->currentCoords.y + (2 * dy * i + (dy < 0 ? -steps : steps)) / (2 * steps);
        if (IsOWESightBlockedAt(x, y))
            return TRUE;
    }
    return FALSE;
}

// Hasep: how a Pokémon noticed the player before the overworld catch plan,
// kept for OVERWORLD CATCH off (plan D20). Running or cycling within the
// active distance, or standing in a 4x3 rectangle in front of it whatever the
// behaviour (the four widened in phase 2 were 4x3 too), with no hearing of a
// walk, no cone, and obstacles and tall grass not hiding the player.
#define OWE_VIEW_DISTANCE_NO_CATCH  4
#define OWE_VIEW_WIDTH_NO_CATCH     3

static bool32 CanAwareOWESeePlayer_NoCatch(struct ObjectEvent *owe)
{
    if (gPlayerAvatar.runningState == MOVING
     && TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_DASH | PLAYER_AVATAR_FLAG_BIKE)
     && IsPlayerInsideOWEActiveDistance(owe))
        return TRUE;

    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    s32 dx = player->currentCoords.x - owe->currentCoords.x;
    s32 dy = player->currentCoords.y - owe->currentCoords.y;
    s32 forward, side;

    switch (owe->facingDirection)
    {
    case DIR_NORTH:
        forward = -dy;
        side = dx;
        break;
    case DIR_SOUTH:
        forward = dy;
        side = dx;
        break;
    case DIR_EAST:
        forward = dx;
        side = dy;
        break;
    case DIR_WEST:
        forward = -dx;
        side = dy;
        break;
    default:
        return FALSE;
    }

    // The old test let forward be 0 (the player beside it on the same row).
    if (forward < 0 || forward > OWE_VIEW_DISTANCE_NO_CATCH
     || abs(side) > (OWE_VIEW_WIDTH_NO_CATCH - 1) / 2)
        return FALSE;

    return CanOWEReachPlayer(owe);
}

bool32 CanAwareOWESeePlayer(struct ObjectEvent *owe)
{
    if (owe->movementType == MOVEMENT_TYPE_WANDER_AROUND_OWE)
        return FALSE;

    // Hit by a Ball that did not hold (ForceOWEToNoticePlayer): no distance
    // or sight needed. The level is the throw's (overworld_catch.c), where
    // water and the shore are one: CanOWEReachPlayer would keep a Pokémon
    // in the water from ever noticing a player who threw from the shore,
    // and it would keep the unnoticed x2. On another level the bit is used
    // up (kept, it fired from across the map once the player came back);
    // a notice clears it in SetSavedOWEMovementState.
    if (IS_LOCALID_GENERATED_OWE(owe->localId)
     && (sOWEForcedNoticeMask & (1 << GetSpawnSlotByOWELocalId(owe->localId))))
    {
        struct ObjectEvent *thrower = &gObjectEvents[gPlayerAvatar.objectEventId];

        if (!OverworldCatch_AreLevelsApart(owe->currentElevation, thrower->currentElevation))
            return TRUE;
        ClearOWEForcedNotice(owe);
        return FALSE;
    }

    // OVERWORLD CATCH off (plan D20): the sight from before the plan.
    if (!IsOverworldCatchEnabled())
        return CanAwareOWESeePlayer_NoCatch(owe);

    u32 noiseDistance = GetPlayerNoiseDistance(owe);
    if (noiseDistance != 0 && IsPlayerWithinOWEDistance(owe, noiseDistance))
        return TRUE;

    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    if (!IsPlayerInOWEViewCone(owe, player))
        return FALSE;

    if (IsOWESightBlocked(owe, player))
        return FALSE;

    return CanOWEReachPlayer(owe);
}

// Whether this Pokémon has noticed the player and is reacting (chasing,
// fleeing, watching...). The flag is set when it notices and cleared when it
// goes back to idle, and it survives a map reload with the object.
bool32 IsOWEAwareOfPlayer(struct ObjectEvent *owe)
{
    return IsOverworldWildEncounter(owe, OWE_ANY) && HasSavedOWEMovementState(owe);
}

static bool32 CanOWEReachPlayer(struct ObjectEvent *owe)
{
    // In future, checks similar to trainer_see.c can be included.
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    return !IsElevationMismatchAt(owe->currentElevation, player->currentCoords.x, player->currentCoords.y);
}

bool32 IsPlayerInsideOWEActiveDistance(struct ObjectEvent *owe)
{
    u32 distance = OWE_DEFAULT_CHASE_RANGE;
    u32 speciesId = OW_SPECIES(owe);

    if (speciesId != SPECIES_NONE)
        distance = OWE_GetViewActiveDistance(owe);

    return IsPlayerWithinOWEDistance(owe, distance);
}

bool32 IsOWENextToPlayer(struct ObjectEvent *owe)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    return IsOWENextToObject(owe, player);
}

static bool32 IsOWENextToObject(struct ObjectEvent *owe, struct ObjectEvent *object)
{
    if ((owe->currentCoords.x != object->currentCoords.x && owe->currentCoords.y != object->currentCoords.y) || (owe->currentCoords.x < object->currentCoords.x - 1 || owe->currentCoords.x > object->currentCoords.x + 1 || owe->currentCoords.y < object->currentCoords.y - 1 || owe->currentCoords.y > object->currentCoords.y + 1))
        return FALSE;

    return TRUE;
}

enum Direction DirectionOfOWEToPlayerFromCollision(struct ObjectEvent *owe)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];

    switch (owe->movementDirection)
    {
    case DIR_NORTH:
    case DIR_SOUTH:
        if (player->currentCoords.x < owe->currentCoords.x)
            return DIR_WEST;
        else if (player->currentCoords.x == owe->currentCoords.x)
            return CheckOWEPathToPlayerFromCollision(owe, (Random() & 1)  ? DIR_EAST : DIR_WEST);
        else
            return DIR_EAST;
    case DIR_EAST:
    case DIR_WEST:
        if (player->currentCoords.y < owe->currentCoords.y)
            return DIR_NORTH;
        else if (player->currentCoords.y == owe->currentCoords.y)
            return CheckOWEPathToPlayerFromCollision(owe, (Random() & 1)  ? DIR_NORTH : DIR_SOUTH);
        else
            return DIR_SOUTH;
    }

    return owe->movementDirection;
}

u32 GetApproachingOWEDistanceToPlayer(struct ObjectEvent *owe, bool32 *equalDistances)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    s32 absX, absY;
    s32 distanceX = player->currentCoords.x - owe->currentCoords.x;
    s32 distanceY = player->currentCoords.y - owe->currentCoords.y;

    if (distanceX < 0)
        absX = distanceX * -1;
    else
        absX = distanceX;

    if (distanceY < 0)
        absY = distanceY * -1;
    else
        absY = distanceY;

    if (absY == absX)
        *equalDistances = TRUE;

    if (absY > absX)
        return absY;
    else
        return absX;
}

u32 GetOWEWalkMovementActionInDirectionWithSpeed(enum Direction direction, enum SpeedOWE speed)
{
    switch (speed)
    {
    case OWE_SPEED_SLOW:
        return GetWalkSlowMovementAction(direction);
    case OWE_SPEED_FAST:
        return GetWalkFastMovementAction(direction);
    case OWE_SPEED_FASTER:
        return GetWalkFasterMovementAction(direction);
    case OWE_SPEED_NORMAL:
    default:
        return GetWalkNormalMovementAction(direction);
    }
}

static enum Direction CheckOWEPathToPlayerFromCollision(struct ObjectEvent *owe, enum Direction newDirection)
{
    s16 x = owe->currentCoords.x;
    s16 y = owe->currentCoords.y;

    MoveCoords(newDirection, &x, &y);
    if (CheckRestrictedOWEMovementAtCoords(owe, x, y, newDirection, newDirection))
    {
        if (owe->movementType == MOVEMENT_TYPE_FLEE_PLAYER_OWE)
            return GetOppositeDirection(newDirection);

        MoveCoords(owe->movementDirection, &x, &y);
        if (CheckRestrictedOWEMovementAtCoords(owe, x, y, newDirection, owe->movementDirection))
            return newDirection;
    }

    x = owe->currentCoords.x;
    y = owe->currentCoords.y;
    MoveCoords(GetOppositeDirection(newDirection), &x, &y);
    if (CheckRestrictedOWEMovementAtCoords(owe, x, y, newDirection, newDirection))
    {
        if (owe->movementType == MOVEMENT_TYPE_FLEE_PLAYER_OWE)
            return newDirection;

        MoveCoords(owe->movementDirection, &x, &y);
        if (CheckRestrictedOWEMovementAtCoords(owe, x, y, newDirection, owe->movementDirection))
            return GetOppositeDirection(newDirection);
    }

    return owe->movementDirection;
}

#define tObjectId data[0]
void OWEApproachForBattle(struct ScriptContext *ctx)
{
    u32 localId = VarGet(ScriptReadHalfword(ctx));
    u32 objectEventId = GetObjectEventIdByLocalId(localId);
    struct ObjectEvent *owe = &gObjectEvents[objectEventId];

    Script_RequestEffects(SCREFF_V1 | SCREFF_HARDWARE);
    
    if (!WE_OWE_APPROACH_FOR_BATTLE || !IsOverworldWildEncounter(owe, OWE_ANY))
    {
        FreezeObjectEvent(owe);
        return;
    }
    
    u32 taskId = CreateTask(Task_OWEApproachForBattle, 2);
    if (FindTaskIdByFunc(Task_OWEApproachForBattle) == TASK_NONE)
    {
        FreezeObjectEvent(owe);
        return;
    }
    
    ScriptContext_Stop();
    gTasks[taskId].tObjectId = objectEventId;
}

static void Task_OWEApproachForBattle(u8 taskId)
{
    struct ObjectEvent *OWE = &gObjectEvents[gTasks[taskId].tObjectId];

    // Let the mon continue to take steps until right next to the player.
    if (ObjectEventClearHeldMovementIfFinished(OWE))
    {
        struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
        struct ObjectEvent *followerMon = GetFollowerObject();
        bool32 oweNextToPlayer = IsOWENextToPlayer(OWE);
        bool32 oweNextToFollowerMon = IsOWENextToObject(OWE, followerMon);

        if (oweNextToPlayer || oweNextToFollowerMon)
        {
            if (oweNextToPlayer)
            {
                ObjectEventsTurnToEachOther(player, OWE);
            }
            else
            {
                ObjectEventTurn(player, DetermineObjectEventDirectionFromObject(followerMon, player));
                ObjectEventsTurnToEachOther(followerMon, OWE);
            }
            ScriptContext_Enable();
            DestroyTask(taskId);
            return;
        }

        enum Direction direction = DetermineObjectEventDirectionFromObject(player, OWE);
        u32 movementActionId;
    
        SetObjectEventDirection(OWE, direction);
        movementActionId = GetOWEWalkMovementActionInDirectionWithSpeed(OWE->movementDirection, OWE_GetActiveSpeed(OWE));
        
        if (CheckRestrictedOWEMovement(OWE, OWE->movementDirection))
        {
            u32 idFollowerNPC = GetFollowerNPCObjectId();
            struct ObjectEvent *followerNPC = &gObjectEvents[idFollowerNPC];
            s16 x = OWE->currentCoords.x;
            s16 y = OWE->currentCoords.y;
            u32 collidingObject;

            MoveCoords(OWE->movementDirection, &x, &y);
            collidingObject = GetObjectObjectCollidesWith(OWE, x, y, FALSE);

            if (collidingObject == GetObjectEventIdByLocalId(followerMon->localId) && followerMon != NULL && !followerMon->invisible)
            {
                ClearObjectEventMovement(followerMon, &gSprites[followerMon->spriteId]);
                gSprites[followerMon->spriteId].animCmdIndex = 0;
                ObjectEventSetHeldMovement(followerMon, MOVEMENT_ACTION_ENTER_POKEBALL);
            }
            else if (collidingObject == idFollowerNPC && FNPC_ENABLE_NPC_FOLLOWERS && PlayerHasFollowerNPC() && !followerNPC->invisible)
            {
                enum Direction direction = DetermineFollowerNPCDirection(&gObjectEvents[gPlayerAvatar.objectEventId], followerNPC);
                ClearObjectEventMovement(followerNPC, &gSprites[followerNPC->spriteId]);
                gSprites[followerNPC->spriteId].animCmdIndex = 0;
                ObjectEventSetHeldMovement(followerNPC, GetWalkNormalMovementAction(direction));
                CreateTask(Task_HideNPCFollowerAfterMovementFinish, 2);
            }
            else if (collidingObject == gPlayerAvatar.objectEventId)
            {
                movementActionId = GetFaceDirectionMovementAction(OWE->facingDirection);
            }
            else
            {
                direction = DirectionOfOWEToPlayerFromCollision(OWE);
                SetObjectEventDirection(OWE, direction);
                movementActionId = GetOWEWalkMovementActionInDirectionWithSpeed(OWE->movementDirection, OWE_GetActiveSpeed(OWE));
            }
        }
        ObjectEventSetHeldMovement(OWE, movementActionId);
    }
    
}
#undef tObjectId

bool32 TryPlayAmbientCryOWE(void)
{
    struct ObjectEvent *owe = GetRandomOWEObjectEvent();
    if (owe == NULL)
        return FALSE;
    
    PlayOWECry(owe);
    return TRUE;
}

u32 GetNumberOfActiveOWEs(enum TypeOWE oweType)
{
    u32 numActive = 0;
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (IsOverworldWildEncounter(&gObjectEvents[i], oweType))
            numActive++;
    }
    return numActive;
}

const struct ObjectEventTemplate TryGetObjectEventTemplateForOWE(const struct ObjectEventTemplate *template)
{
    if (template->trainerType != TRAINER_TYPE_OW_WILD_ENCOUNTER
     || IS_LOCALID_GENERATED_OWE(template->localId))
        return *template;

    struct ObjectEventTemplate templateOWE = *template;
    struct InfoOWE info = {0};
    info.category = OWE_CATEGORY_WILD;
    
    u32 speciesTemplate = SanitizeSpeciesId(templateOWE.graphicsId & OBJ_EVENT_MON_SPECIES_MASK);
    bool32 isShinyTemplate = (templateOWE.graphicsId & OBJ_EVENT_MON_SHINY) ? TRUE : FALSE;
    u32 levelTemplate = templateOWE.sOverworldEncounterLevel;
    u32 x = template->x;
    u32 y = template->y;

    SetSpeciesInfoForOWE(&info, x, y);
    if (speciesTemplate)
        info.speciesId = speciesTemplate;

    if (levelTemplate)
        info.level = levelTemplate;

    assertf((CheckValidOWESpecies(info.speciesId)
        && info.level >= MIN_LEVEL
        && info.level <= MAX_LEVEL)
        || gObjectEvents[GetObjectEventIdByLocalId(template->localId)].active,
        "invalid manual overworld encounter template\nspecies: %d\nlevel: %d\ntemplate x: %d\ntemplate y: %d\ncheck if valid wild mon header exists", info.speciesId, info.level, x, y)
    {
        if (!CheckValidOWESpecies(info.speciesId))
        {
            templateOWE.graphicsId = OBJ_EVENT_GFX_BOY_1;
            templateOWE.trainerType = TRAINER_TYPE_NONE;
            templateOWE.sOverworldEncounterLevel = 0;
            templateOWE.movementType = MOVEMENT_TYPE_NONE;
            return templateOWE;
        }
        else if (!(info.level >= MIN_LEVEL && info.level <= MAX_LEVEL))
        {
            info.level = MIN_LEVEL;
        }
    }

    if (isShinyTemplate)
        info.isShiny = isShinyTemplate;

    if (templateOWE.graphicsId & OBJ_EVENT_MON && templateOWE.graphicsId & OBJ_EVENT_MON_FEMALE)
        info.isFemale = TRUE;
    else if (templateOWE.graphicsId & OBJ_EVENT_MON)
        info.isFemale = FALSE;
    else
        info.isFemale = GetGenderFromSpeciesAndPersonality(info.speciesId, Random32()) == MON_FEMALE;

    if (templateOWE.movementType == MOVEMENT_TYPE_NONE)
        templateOWE.movementType = OWE_RollMovementType(info.speciesId);

    templateOWE.graphicsId = GetGraphicsIdForOWE(&info);
    templateOWE.sOverworldEncounterLevel = info.level;
    
    return templateOWE;
}

struct SpritePalette GetOWESpawnDespawnAnimFldEffPalette(enum SpawnDespawnTypeOWE spawnAnim)
{
    struct SpritePalette palette = gSpritePalette_GeneralFieldEffect0;
    switch (spawnAnim)
    {
    case OWE_SPAWN_ANIM_GRASS:
    case OWE_SPAWN_ANIM_LONG_GRASS:
        palette = gSpritePalette_GeneralFieldEffect1;
        break;

    case OWE_SPAWN_ANIM_WATER:
    case OWE_SPAWN_ANIM_UNDERWATER:
    case OWE_SPAWN_ANIM_CAVE:
    case OWE_SPAWN_ANIM_SHINY:
    default:
        break;
    }

    return palette;
}

static bool32 CheckValidOWESpecies(u32 speciesId)
{
    if (speciesId == SPECIES_NONE)
        return FALSE;

    if (speciesId >= NUM_SPECIES)
        return FALSE;

    if (!IsSpeciesEnabled(speciesId))
        return FALSE;

    return TRUE;
}

bool32 CanRemoveObjectForOWEMovement(struct ObjectEvent *objectEvent)
{
    if (WE_OWE_PREVENT_SPECIAL_MOVEMENT_DESPAWN && IsObjectActiveOWE(objectEvent) && HasOWENoDespawnFlag(objectEvent))
        return FALSE;

    return TRUE;
}

#undef sOverworldEncounterLevel
#undef sOverworldEncounterAge
#undef sOverworldEncounterCategory

// ---------------------------------------------------------------------------
// Alphas (overworld catch plan, phase 12)
// ---------------------------------------------------------------------------

// The same value as the map's MAP_* constant (num | group << 8), the key of
// sOWEAlphaRoster.
static u32 GetOWEAlphaMapKey(void)
{
    return gSaveBlock1Ptr->location.mapNum | (gSaveBlock1Ptr->location.mapGroup << 8);
}

bool32 IsOWEAlpha(const struct ObjectEvent *owe)
{
    return owe->active && owe->trainerType == TRAINER_TYPE_OW_WILD_ENCOUNTER && owe->alpha;
}

// OWEs never cross between land and water (WE_OWE_RESTRICT_METATILE), so
// the tile an alpha stands on tells a water alpha from a land one.
static bool32 IsAnyOWEAlpha(bool32 water)
{
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *owe = &gObjectEvents[i];

        // The tile from the map: currentMetatileBehavior is 0 (land) until the
        // object's first movement update, see IsAnyOWEFromOtherArea.
        if (IsOWEAlpha(owe)
         && (MetatileBehavior_IsSurfableWaterOrUnderwater(MapGridGetMetatileBehaviorAt(owe->currentCoords.x, owe->currentCoords.y)) ? TRUE : FALSE) == water)
            return TRUE;
    }
    return FALSE;
}

static const u16 *GetOWEAlphaRoster(bool32 water)
{
    const struct AlphaRosterOWE *table = water ? sOWEAlphaRosterWater : sOWEAlphaRoster;
    u32 count = water ? ARRAY_COUNT(sOWEAlphaRosterWater) : ARRAY_COUNT(sOWEAlphaRoster);
    u32 map = GetOWEAlphaMapKey();

    for (u32 i = 0; i < count; i++)
    {
        if (table[i].map == map)
            return table[i].species;
    }
    return NULL;
}

static bool32 IsSpeciesInWildTable(const struct WildPokemonInfo *info, u32 slots, u32 speciesId)
{
    if (info == NULL || info->wildPokemon == NULL)
        return FALSE;
    for (u32 i = 0; i < slots; i++)
    {
        if (info->wildPokemon[i].species == speciesId)
            return TRUE;
    }
    return FALSE;
}

// The tables a species can come from for this kind of alpha: the land one,
// or on water the surf one and the three rods (P25).
static bool32 IsSpeciesInAlphaTables(const struct WildEncounterTypes *types, bool32 water, u32 speciesId)
{
    if (!water)
        return IsSpeciesInWildTable(types->landMonsInfo, LAND_WILD_COUNT, speciesId);
    return IsSpeciesInWildTable(types->waterMonsInfo, WATER_WILD_COUNT, speciesId)
        || IsSpeciesInWildTable(types->fishingMonsInfo, FISH_WILD_COUNT, speciesId);
}

// D23-3 and P22: a roster species found in the map's tables comes out only
// at the times of day it is in them; one in no table of the map (an
// evolution, D23-2) has no time and is always there.
static bool32 IsAlphaSpeciesAvailableNow(u32 headerId, bool32 water, u32 speciesId)
{
    const struct WildEncounterTypes *types = gWildMonHeaders[headerId].encounterTypes;
    enum TimeOfDay now = GetTimeOfDayForEncounters(headerId, water ? WILD_AREA_WATER : WILD_AREA_LAND);

    // Each table by its own time: the surf one can fall back to another time
    // of day (no table for now) while the rods have one, and that fallback's
    // fishing list would let a day-only rod species out at night.
    if (IsSpeciesInWildTable(water ? types[now].waterMonsInfo : types[now].landMonsInfo,
                             water ? WATER_WILD_COUNT : LAND_WILD_COUNT, speciesId))
        return TRUE;
    if (water && IsSpeciesInWildTable(types[GetTimeOfDayForEncounters(headerId, WILD_AREA_FISHING)].fishingMonsInfo,
                                      FISH_WILD_COUNT, speciesId))
        return TRUE;
    for (u32 t = 0; t < TIMES_OF_DAY_COUNT; t++)
    {
        if (IsSpeciesInAlphaTables(&types[t], water, speciesId))
            return FALSE;
    }
    return TRUE;
}

// P9: 1 in OWE_ALPHA_ODDS generated Pokémon becomes the map's alpha, with a
// species from the map's roster (D23-1: not necessarily the one rolled), at
// most one at a time and one per visit (P24), on land and on water apart
// (P25, each with its own roster). A shiny can be an alpha too (user, 06/12,
// as in Legends: Arceus; it was excluded before): the shininess lives in the
// object's graphics, so the species swap keeps it. Never a roamer, Feebas or
// outbreak, and only with OVERWORLD CATCH on (D20). The level is the rolled
// one + 10 (P10). Nothing is spawned here: a species whose sheet does not fit
// in VRAM fails CheckCanLoadOWE afterwards, as any other spawn would.
static void TryMakeOWEAlpha(struct InfoOWE *info, s32 x, s32 y)
{
    const u16 *roster;
    u16 available[OWE_ALPHA_ROSTER_SIZE];
    u32 i, count = 0, headerId, level, behavior;
    // A flag mask (PLAYER_AVATAR_FLAG_SURFING is 8): it indexes sOWEAlphaVisitMap.
    bool32 water = ShouldSpawnWaterOWE() ? TRUE : FALSE;

    behavior = MapGridGetMetatileBehaviorAt(x, y);
    if (info->speciesId == SPECIES_NONE
     || info->category != OWE_CATEGORY_WILD
     || !IsOverworldCatchEnabled()
     || GetSafariZoneFlag()
     || !(water ? MetatileBehavior_IsWaterWildEncounter(behavior) : MetatileBehavior_IsLandWildEncounter(behavior)))
        return;

    headerId = GetCurrentMapWildMonHeaderId();
    roster = GetOWEAlphaRoster(water);
    if (headerId == HEADER_NONE || roster == NULL
     || sOWEAlphaVisitMap[water] == GetOWEAlphaMapKey() + 1
     || IsAnyOWEAlpha(water))
        return;

    if (!gOWEDebugForceAlpha && (Random() % OWE_ALPHA_ODDS) != 0)
        return;

    for (i = 0; i < OWE_ALPHA_ROSTER_SIZE && roster[i] != SPECIES_NONE; i++)
    {
        if (IsAlphaSpeciesAvailableNow(headerId, water, roster[i]))
            available[count++] = roster[i];
    }
    if (count == 0)
        return; // P22: none at this time of day, no alpha this roll

    // With the wild Pokemon randomized the roster is not what lives here: the
    // Pokemon that was coming out, already randomized, is the alpha.
#if RANDOMIZER_AVAILABLE
    if (!RandomizerFeatureEnabled(RANDOMIZE_WILD_MON))
#endif
        info->speciesId = available[Random() % count];
    info->isFemale = (GetGenderFromSpeciesAndPersonality(info->speciesId, Random32()) == MON_FEMALE);
    level = info->level + OWE_ALPHA_LEVEL_BONUS;
    info->level = min(level, MAX_LEVEL);
    info->noDespawn = TRUE; // P12: it stays while the player is on the map
    info->isAlpha = TRUE;
}

// The alpha's sprite is drawn 1.5 times as large through an OAM matrix. Its
// 32x32 (or 64x64) frame is put in double-size mode, so the scaled picture
// is not cut, and raised by a quarter of its height, so its feet stay on its
// tile instead of hanging into the one below. Subsprites are turned off: the
// object engine splits a 32x32 Pokémon into two 32x16 halves, and two halves
// scaled each around its own centre would come apart.
//
// Applied every frame right before BuildOamBuffer (OverworldBasic), because
// the sprite is recreated whenever the object scrolls back on screen or the
// field reloads, and the object code may reset its subsprite mode. If all 32
// matrices are taken the alpha is drawn at its normal size.

// Puts one sprite in double-size mode with its own matrix at 1.5x; FALSE if
// it is in another affine mode or no matrix is free.
bool32 ScaleAlphaSprite(struct Sprite *sprite, u32 width, u32 height, bool32 flip)
{
    if (sprite->oam.affineMode != ST_OAM_AFFINE_DOUBLE)
    {
        u32 matrixNum;

        if (sprite->oam.affineMode != ST_OAM_AFFINE_OFF)
            return FALSE; // the swimming object's erase mode, or a Poké Ball effect: leave it
        matrixNum = AllocOamMatrix();
        if (matrixNum == 0xFF)
            return FALSE;
        sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        sprite->oam.matrixNum = matrixNum;
        // The dummy table never starts (BeginAffineAnim skips it), so
        // the sprite engine does not touch the matrix written below.
        sprite->affineAnims = gDummySpriteAffineAnimTable;
        sprite->affineAnimBeginning = TRUE;
    }

    sprite->subspriteMode = SUBSPRITES_OFF;
    sprite->centerToCornerVecX = -width;
    sprite->centerToCornerVecY = -height - height / 4;
    // In affine mode the hardware has no flip bits: east frames, which are
    // the west ones mirrored, mirror through the matrix.
    SetOamMatrix(sprite->oam.matrixNum, flip ? -OWE_ALPHA_MATRIX_SCALE : OWE_ALPHA_MATRIX_SCALE, 0, 0, OWE_ALPHA_MATRIX_SCALE);
    return TRUE;
}

// Gives a 1.5x sprite its matrix back. Out of affine mode bits 3-4 of
// matrixNum are the h/v flip bits, so a matrix 8-31 left there would mirror
// or turn the sprite upside down until its next animation frame: clear it and
// put back the flips of the frame on show.
void UnscaleAlphaSprite(struct Sprite *sprite)
{
    const union AnimCmd *cmd = &sprite->anims[sprite->animNum][sprite->animCmdIndex];

    FreeSpriteOamMatrix(sprite);
    sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
    sprite->oam.matrixNum = 0;
    if (cmd->type >= 0) // a frame, not an end, jump or loop command
        SetSpriteOamFlipBits(sprite, cmd->frame.hFlip, cmd->frame.vFlip);
}

// The follower of an alpha in the lead grows like a wild alpha (plan D9,
// phase 14). Its own Poké Ball effects use a matrix too (NORMAL mode, from
// InitSpriteAffineAnim), so during those it is put back to normal size and
// left alone; DOUBLE mode on the follower is only ever ours, so a follower in
// DOUBLE mode that should not be big gives its matrix back here. Graphics
// changes (ObjectEventSetGraphics) do not touch the affine mode: a new lead
// keeps the matrix and is scaled or restored the same frame.
static bool32 ShouldFollowerBeAlpha(struct ObjectEvent *follower, struct Sprite *sprite)
{
    struct Pokemon *mon;

    if (follower->invisible || sprite->invisible)
        return FALSE;
    // Held (warps, Surf) or single (SendFollowerIntoPokeball, coming back
    // out in MovementType_FollowPlayer): both leave the id while running.
    if ((follower->movementActionId == MOVEMENT_ACTION_ENTER_POKEBALL
      || follower->movementActionId == MOVEMENT_ACTION_EXIT_POKEBALL)
     && (follower->singleMovementActive || (follower->heldMovementActive && !follower->heldMovementFinished)))
        return FALSE;
    if (!ArePartyAlphasBig())
        return FALSE; // ALPHA SIZE: NORMAL, a DOUBLE sprite gives its matrix back
    mon = GetFirstLiveMon();
    return mon != NULL && GetMonData(mon, MON_DATA_IS_ALPHA)
        && OW_SPECIES(follower) == GetMonData(mon, MON_DATA_SPECIES);
}

static void UpdateAlphaFollowerSprite(void)
{
    struct ObjectEvent *follower = GetFollowerObject();
    struct Sprite *sprite;
    const struct ObjectEventGraphicsInfo *graphicsInfo;

    if (follower == NULL || follower->spriteId >= MAX_SPRITES)
        return;
    sprite = &gSprites[follower->spriteId];
    if (!sprite->inUse)
        return;

    graphicsInfo = GetObjectEventGraphicsInfo(follower->graphicsId);
    if (ShouldFollowerBeAlpha(follower, sprite))
    {
        ScaleAlphaSprite(sprite, graphicsInfo->width, graphicsInfo->height,
                         follower->facingDirection == DIR_EAST && sprite->anims[ANIM_STD_FACE_EAST][0].frame.hFlip);
    }
    else if (sprite->oam.affineMode == ST_OAM_AFFINE_DOUBLE)
    {
        UnscaleAlphaSprite(sprite);
        sprite->subspriteMode = SUBSPRITES_IGNORE_PRIORITY; // as CreateObjectSprite leaves it
        sprite->centerToCornerVecX = -(graphicsInfo->width >> 1);
        sprite->centerToCornerVecY = -(graphicsInfo->height >> 1);
    }
}

void UpdateAlphaOWESprites(void)
{
    UpdateAlphaFollowerSprite();
    UpdateAlphaSurfMonSprites();

    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *owe = &gObjectEvents[i];
        struct Sprite *sprite;
        const struct ObjectEventGraphicsInfo *graphicsInfo;

        if (!(IsOWEAlpha(owe) || SideBattle_IsAlphaObject(owe)) || owe->spriteId >= MAX_SPRITES)
            continue;
        sprite = &gSprites[owe->spriteId];
        if (!sprite->inUse)
            continue;

        // On water the object is hidden (erase mode) under its swim sprite,
        // 32x32 like the surf mount's: that one grows instead (P25). Its
        // east animation is the west one flipped (gSurfablePokemonAnimTable).
        if (sprite->oam.affineMode == ST_OAM_AFFINE_ERASE)
        {
            struct Sprite *swim = GetOWESwimSprite(i);

            if (swim != NULL)
                ScaleAlphaSprite(swim, 32, 32, swim->anims[swim->animNum][0].frame.hFlip);
            continue;
        }

        graphicsInfo = GetObjectEventGraphicsInfo(owe->graphicsId);
        ScaleAlphaSprite(sprite, graphicsInfo->width, graphicsInfo->height,
                         owe->facingDirection == DIR_EAST && sprite->anims[ANIM_STD_FACE_EAST][0].frame.hFlip);
    }
}

// ---------------------------------------------------------------------------
// Shiny sparkle (#220, plan open-issues-2 phase 9)
// ---------------------------------------------------------------------------
// A shiny OWE keeps the spawn sparkle (FLDEFFOBJ_SHINY_SPARKLE, a star that
// rises and fades) above its head, looping with a pause, until it is gone:
// battle, capture, despawn, map change. Static encounters are not objects
// that know they are shiny (the roll happens in CreateMon when the battle
// starts), so only OWEs get it. Nothing is saved: after a reload the sparkle
// comes back by itself. A sparkle that cannot be created (no sprite, no
// tiles past the headroom kept for emotes, no palette) is simply not there.

#define sSparkleObjectId    data[0]
#define sSparkleLocalId     data[1]
#define sSparklePause       data[2]

#define OWE_SHINY_SPARKLE_PAUSE  60 // frames between two stars
#define OWE_SHINY_SPARKLE_FIRST_DELAY 40
#define OWE_SHINY_SPARKLE_TILES  8  // one 16x32 frame (TAG_NONE: tiles per sprite)

static EWRAM_DATA u8 sOWEShinySparkleIds[OBJECT_EVENTS_COUNT] = {0}; // spriteId + 1, 0 = none

static void SpriteCB_OWEShinySparkle(struct Sprite *sprite)
{
    if (sprite->sSparklePause != 0)
    {
        if (--sprite->sSparklePause == 0)
            StartSpriteAnim(sprite, 0);
    }
    else if (sprite->animEnded)
    {
        sprite->sSparklePause = OWE_SHINY_SPARKLE_PAUSE;
    }
}

static struct Sprite *GetOWEShinySparkle(u32 objectEventId)
{
    u32 id = sOWEShinySparkleIds[objectEventId];
    struct Sprite *sprite;

    if (id == 0 || id > MAX_SPRITES)
        return NULL;
    sprite = &gSprites[id - 1];
    // A field reload (ResetSpriteData) or a reused slot leaves a stale id
    if (!sprite->inUse || sprite->callback != SpriteCB_OWEShinySparkle
     || sprite->sSparkleObjectId != objectEventId)
    {
        sOWEShinySparkleIds[objectEventId] = 0;
        return NULL;
    }
    return sprite;
}

static void DestroyOWEShinySparkle(u32 objectEventId)
{
    struct Sprite *sprite = GetOWEShinySparkle(objectEventId);

    if (sprite != NULL)
    {
        u8 paletteNum = sprite->oam.paletteNum;

        DestroySprite(sprite);
        FieldEffectFreePaletteIfUnused(paletteNum);
    }
    sOWEShinySparkleIds[objectEventId] = 0;
}

static struct Sprite *CreateOWEShinySparkle(u32 objectEventId, struct ObjectEvent *owe)
{
    // Static, not on the stack: the sprite keeps a pointer to its template
    // (DestroySpriteAndFreeResources reads it).
    static EWRAM_DATA struct SpriteTemplate sTemplate = {0};
    u8 paletteNum;
    u8 spriteId;

    sTemplate = *gFieldEffectObjectTemplatePointers[FLDEFFOBJ_SHINY_SPARKLE];
    sTemplate.callback = SpriteCB_OWEShinySparkle;
    paletteNum = IndexOfSpritePaletteTag(sTemplate.paletteTag);

    if (!CanAllocSpriteTiles(OWE_SHINY_SPARKLE_TILES + OWE_SPRITE_TILE_HEADROOM))
        return NULL;
    if (paletteNum == 0xFF)
    {
        // Only into a free slot: with all 16 taken LoadSpritePalette would
        // despawn the oldest OWE (maybe this shiny) for a cosmetic star.
        if (IndexOfSpritePaletteTag(TAG_NONE) == 0xFF)
            return NULL;
        paletteNum = LoadSpritePalette(&gSpritePalette_GeneralFieldEffect0);
        if (paletteNum == 0xFF)
            return NULL;
        UpdateSpritePaletteWithWeather(paletteNum, TRUE);
    }
    // Unchecked: CreateSprite stops the game on a full table (assertf).
    spriteId = CreateSpriteUnchecked(&sTemplate, 0, 0, 0);
    if (spriteId >= MAX_SPRITES)
    {
        FieldEffectFreePaletteIfUnused(paletteNum);
        return NULL;
    }
    gSprites[spriteId].coordOffsetEnabled = TRUE;
    gSprites[spriteId].sSparkleObjectId = objectEventId;
    gSprites[spriteId].sSparkleLocalId = owe->localId;
    // First star after the one-shot spawn sparkle (36 frames). The active
    // list cannot tell: FLDEFF_OW_ENCOUNTER_SPAWN_ANIM never leaves it.
    gSprites[spriteId].sSparklePause = OWE_SHINY_SPARKLE_FIRST_DELAY;
    gSprites[spriteId].invisible = TRUE;
    sOWEShinySparkleIds[objectEventId] = spriteId + 1;
    return &gSprites[spriteId];
}

// The sprite the player sees: on water the object is erased under its swim
// sprite. Its top, in screen space: a 1.5x alpha (DOUBLE, corner raised by a
// quarter of its height) reaches up to its full height above the centre.
static struct Sprite *GetOWEVisibleSprite(u32 objectEventId, struct ObjectEvent *owe, s32 *top)
{
    struct Sprite *sprite = &gSprites[owe->spriteId];

    if (sprite->oam.affineMode == ST_OAM_AFFINE_ERASE)
    {
        sprite = GetOWESwimSprite(objectEventId);
        if (sprite == NULL)
            return NULL;
    }
    if (sprite->oam.affineMode == ST_OAM_AFFINE_DOUBLE)
        *top = sprite->y + sprite->y2 + sprite->centerToCornerVecY * 4 / 5;
    else
        *top = sprite->y + sprite->y2 + sprite->centerToCornerVecY;
    return sprite;
}

static bool32 ShouldOWEHaveShinySparkle(struct ObjectEvent *owe)
{
    return IsOverworldWildEncounter(owe, OWE_ANY) && OW_SHINY(owe)
        && owe->spriteId < MAX_SPRITES && gSprites[owe->spriteId].inUse;
}

void UpdateOWEShinySparkles(void)
{
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *owe = &gObjectEvents[i];
        struct Sprite *sparkle = GetOWEShinySparkle(i);
        struct Sprite *monSprite;
        s32 top;

        if (!ShouldOWEHaveShinySparkle(owe)
         || (sparkle != NULL && sparkle->sSparkleLocalId != owe->localId))
        {
            DestroyOWEShinySparkle(i);
            continue;
        }
        if (sparkle == NULL)
        {
            sparkle = CreateOWEShinySparkle(i, owe);
            if (sparkle == NULL)
                continue;
        }

        monSprite = GetOWEVisibleSprite(i, owe, &top);
        if (monSprite == NULL)
        {
            sparkle->invisible = TRUE;
            continue;
        }
        // Held in a thrown Ball, or hidden by a script: hidden with it.
        sparkle->invisible = gSprites[owe->spriteId].invisible || owe->invisible || sparkle->sSparklePause != 0;
        sparkle->x = monSprite->x + monSprite->x2;
        sparkle->y = top - 12; // the star starts at the bottom of its 16x32 frame
        sparkle->oam.priority = monSprite->oam.priority;
        sparkle->subpriority = monSprite->subpriority > 0 ? monSprite->subpriority - 1 : 0;
    }
}

#undef sSparkleObjectId
#undef sSparkleLocalId
#undef sSparklePause
