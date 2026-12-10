#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "item.h"
#include "metatile_behavior.h"
#include "randomizer.h"
#include "rocket_infiltrators.h"
#include "script.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/opponents.h"

// Looker and his Abra appear next to the player after a grunt is beaten, and
// the player can be standing anywhere (a bridge, a doorway, a narrow path).
// So the scene does not use fixed coordinates: it walks out from the player
// the way the player could walk (walls, fences and other edges blocked in one
// direction, the player's level) and takes the closest tiles where someone could
// have arrived on foot: never across a fence, never on a bridge or a
// multi-level tile, always on screen. VAR_RESULT is how many it found (0-2):
//   Looker -> VAR_0x8004/VAR_0x8005, Abra -> VAR_0x8006/VAR_0x8007.
// The player walked in, so there is always a way back; with fewer than two the
// script still skips what has no room instead of waiting for an object that
// never appears (CLAUDE.md §6, OW_GFX_COMPRESS).
#define SPAWN_HALF_W 6 // tiles left and right of the player still on screen
#define SPAWN_HALF_H 4 // tiles above and below
#define SPAWN_W (SPAWN_HALF_W * 2 + 1)
#define SPAWN_H (SPAWN_HALF_H * 2 + 1)

// The player's sides first, so that at equal steps Looker stands beside the
// player rather than behind.
static const s8 sStepDx[] = {-1, 1, 0, 0};       // DIR_WEST, DIR_EAST, DIR_NORTH, DIR_SOUTH
static const s8 sStepDy[] = {0, 0, -1, 1};
static const u8 sStepDir[] = {DIR_WEST, DIR_EAST, DIR_NORTH, DIR_SOUTH};
// The message box covers the screen from two tiles below the player: Looker
// and the Abra go lower only if nothing is free above it.
#define SPAWN_BELOW_BOX 2

static bool32 IsTileOccupied(s16 x, s16 y)
{
    u32 i;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        const struct ObjectEvent *obj = &gObjectEvents[i];

        if (obj->active && ((obj->currentCoords.x == x && obj->currentCoords.y == y)
         || (obj->previousCoords.x == x && obj->previousCoords.y == y)))
            return TRUE;
    }
    return FALSE;
}

// A tile nobody would stand on, even passing through.
static bool32 IsUnwalkableBehavior(u32 behavior)
{
    return MetatileBehavior_IsSurfableWaterOrUnderwater(behavior) || MetatileBehavior_IsWarpDoor(behavior)
        || MetatileBehavior_IsJumpSouth(behavior) || MetatileBehavior_IsJumpNorth(behavior)
        || MetatileBehavior_IsJumpEast(behavior) || MetatileBehavior_IsJumpWest(behavior);
}

// One step as the engine allows the player (GetCollisionFlagsAtCoords without
// the objects): no wall, inside this map (not a connected one: the object would
// get coordinates outside it), the shared edge not blocked on either side
// (IsMetatileDirectionallyImpassable: stepping south, the south edge of the
// tile left and the north edge of the tile entered), the same level (0 and 15
// tiles connect levels).
static bool32 CanStep(s16 x, s16 y, u32 dir, u8 level)
{
    s16 nx = x + sStepDx[dir], ny = y + sStepDy[dir];
    u32 from = MapGridGetMetatileBehaviorAt(x, y);
    u32 to = MapGridGetMetatileBehaviorAt(nx, ny);

    if (MapGridGetCollisionAt(nx, ny) != 0 || GetMapBorderIdAt(nx, ny) != CONNECTION_NONE)
        return FALSE;
    if (IsElevationMismatchAt(level, nx, ny) || IsUnwalkableBehavior(to))
        return FALSE;
    switch (sStepDir[dir])
    {
    case DIR_SOUTH: return !MetatileBehavior_IsSouthBlocked(from) && !MetatileBehavior_IsNorthBlocked(to);
    case DIR_NORTH: return !MetatileBehavior_IsNorthBlocked(from) && !MetatileBehavior_IsSouthBlocked(to);
    case DIR_WEST:  return !MetatileBehavior_IsWestBlocked(from) && !MetatileBehavior_IsEastBlocked(to);
    default:        return !MetatileBehavior_IsEastBlocked(from) && !MetatileBehavior_IsWestBlocked(to);
    }
}

static bool32 CanStepBetween(s16 x, s16 y, s16 nx, s16 ny, u8 level)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sStepDir); i++)
    {
        if (x + sStepDx[i] == nx && y + sStepDy[i] == ny)
            return CanStep(x, y, i, level);
    }
    return FALSE;
}

// Where Looker or the Abra may stand: on the player's level itself (not a 0/15
// tile, which on bridges is above or below at once), not a bridge, and free.
static bool32 IsGoodSpawnTile(s16 x, s16 y, u8 level)
{
    u32 behavior = MapGridGetMetatileBehaviorAt(x, y);

    if (MapGridGetElevationAt(x, y) != level)
        return FALSE;
    if (MetatileBehavior_GetBridgeType(behavior) != BRIDGE_TYPE_OCEAN || MetatileBehavior_IsBridgeOverWater(behavior)
     || MetatileBehavior_IsFortreeBridge(behavior))
        return FALSE;
    return !IsTileOccupied(x, y);
}

// Whether the map draws something over a sprite standing here: the top bg
// layer (NORMAL and SPLIT metatiles) with any tile in it. Tile 0 is the empty
// one. In Vermilion City the row behind a roof is walkable, and Looker stood
// there hidden under it.
static bool32 IsCoveredByMap(s16 x, s16 y)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u32 id = MapGridGetMetatileIdAt(x, y);
    const u16 *tiles;
    u32 i;

    if (MapGridGetMetatileLayerTypeAt(x, y) == METATILE_LAYER_TYPE_COVERED || id >= NUM_METATILES_TOTAL)
        return FALSE;
    if (id < GetNumMetatilesInPrimary(layout))
        tiles = layout->primaryTileset->metatiles + id * NUM_TILES_PER_METATILE;
    else
        tiles = layout->secondaryTileset->metatiles + (id - GetNumMetatilesInPrimary(layout)) * NUM_TILES_PER_METATILE;
    for (i = 4; i < NUM_TILES_PER_METATILE; i++)
    {
        if ((tiles[i] & 0x3FF) != 0)
            return TRUE;
    }
    return FALSE;
}

// Lower is better: steps from the player, then a tile under the message box,
// then one the map draws over, which is taken only when nothing else is free.
static u32 SpawnPenalty(s16 x, s16 y, s16 py)
{
    return (y - py >= SPAWN_BELOW_BOX) * 256 + IsCoveredByMap(x, y) * 8192;
}

void RocketInfiltrator_FindFreeTiles(void)
{
    // Breadth first over the screen around the player: distance = steps.
    u8 dist[SPAWN_H][SPAWN_W];
    u8 queue[SPAWN_W * SPAWN_H];
    u32 head = 0, tail = 0, i, found = 0, bestScore = 0xFFFFFFFF;
    s16 px, py, lookerX = 0, lookerY = 0, abraX = 0, abraY = 0;
    const struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    u8 level = player->previousElevation; // the real level, also on a 0/15 tile

    PlayerGetDestCoords(&px, &py);
    memset(dist, 0xFF, sizeof(dist));
    dist[SPAWN_HALF_H][SPAWN_HALF_W] = 0;
    queue[tail++] = SPAWN_HALF_H * SPAWN_W + SPAWN_HALF_W;
    while (head < tail)
    {
        u32 cell = queue[head++];
        s16 cx = cell % SPAWN_W, cy = cell / SPAWN_W;
        s16 x = px + cx - SPAWN_HALF_W, y = py + cy - SPAWN_HALF_H;

        for (i = 0; i < ARRAY_COUNT(sStepDir); i++)
        {
            s16 nx = cx + sStepDx[i], ny = cy + sStepDy[i];

            if (nx < 0 || nx >= SPAWN_W || ny < 0 || ny >= SPAWN_H || dist[ny][nx] != 0xFF)
                continue;
            if (!CanStep(x, y, i, level))
                continue;
            dist[ny][nx] = dist[cy][cx] + 1;
            queue[tail++] = ny * SPAWN_W + nx;
        }
    }
    // Looker: the first good tile in walking order (the queue is sorted by
    // steps), above the message box if any is.
    for (i = 1; i < tail; i++)
    {
        s16 x = px + queue[i] % SPAWN_W - SPAWN_HALF_W, y = py + queue[i] / SPAWN_W - SPAWN_HALF_H;
        u32 score = SpawnPenalty(x, y, py) + dist[queue[i] / SPAWN_W][queue[i] % SPAWN_W];

        if (score >= bestScore || !IsGoodSpawnTile(x, y, level))
            continue;
        lookerX = x;
        lookerY = y;
        bestScore = score;
        found = 1;
    }
    // The Abra: the good tile closest to Looker, then closest to the player,
    // also above the message box if any is.
    bestScore = 0xFFFFFFFF;
    for (i = 1; found != 0 && i < tail; i++)
    {
        s16 x = px + queue[i] % SPAWN_W - SPAWN_HALF_W, y = py + queue[i] / SPAWN_W - SPAWN_HALF_H;
        u32 apart = abs(x - lookerX) + abs(y - lookerY);
        u32 score;

        // Next to Looker only if one could step there from him: a tile across
        // a fence from him counts as farther away.
        if (apart == 1 && !CanStepBetween(lookerX, lookerY, x, y, level))
            apart = 3;
        score = SpawnPenalty(x, y, py) * 16 + apart * 64 + dist[queue[i] / SPAWN_W][queue[i] % SPAWN_W];

        if ((x == lookerX && y == lookerY) || score >= bestScore || !IsGoodSpawnTile(x, y, level))
            continue;
        abraX = x;
        abraY = y;
        bestScore = score;
        found = 2;
    }
    // Out in map coordinates, the ones setobjectxyperm and getplayerxy use:
    // everything above works on object coordinates, which have MAP_OFFSET added.
    gSpecialVar_0x8004 = lookerX - MAP_OFFSET;
    gSpecialVar_0x8005 = lookerY - MAP_OFFSET;
    gSpecialVar_0x8006 = abraX - MAP_OFFSET;
    gSpecialVar_0x8007 = abraY - MAP_OFFSET;
    gSpecialVar_Result = found;
}

// VAR_0x8004 = local id of the object, which turns to face the player. Reads the
// player itself: the coordinates would have to survive the script in variables.
void RocketInfiltrator_TurnToward(void)
{
    u8 id;
    struct ObjectEvent *obj;
    const struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];

    // Not TryGetObjectEventIdByLocalIdAndMap: it returns TRUE when the object is NOT there.
    id = GetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8004, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    if (id == OBJECT_EVENTS_COUNT)
        return;
    obj = &gObjectEvents[id];
    // The templates say elevation 0, which draws the sprite under a raised
    // level: put it on the player's, the level FindFreeTiles chose the tile on.
    obj->currentElevation = obj->previousElevation = player->previousElevation;
    SetObjectSubpriorityByElevation(obj->previousElevation, &gSprites[obj->spriteId], 1);
    ObjectEventTurn(obj, GetDirectionToFace(obj->currentCoords.x, obj->currentCoords.y, player->currentCoords.x, player->currentCoords.y));
}

#if IS_HNS
// Prize blocks. Thresholds, flags and items are also in RocketInfiltrator_EventScript_PayPrizes
// (data/scripts/rocket_infiltrators.inc): change them together.
static const struct { u8 beaten; u16 flag; u16 item; u8 count; } sTiers[] = {
    {5, FLAG_ROCKET_INFILTRATORS_PRIZE_5, ITEM_NUGGET, 2},
    {10, FLAG_ROCKET_INFILTRATORS_PRIZE_10, ITEM_NUGGET, 3},
    {15, FLAG_ROCKET_INFILTRATORS_PRIZE_15, ITEM_BIG_NUGGET, 2},
};
#endif

// Quest book: grunt number 0-14 (TRAINER_ROCKET_INFILTRATOR_1_HNS + index) beaten.
bool32 RocketInfiltrator_IsBeaten(u32 index)
{
#if IS_HNS
    return index < ROCKET_INFILTRATOR_COUNT && HasTrainerBeenFought(TRAINER_ROCKET_INFILTRATOR_1_HNS + index);
#else
    return FALSE;
#endif
}

u32 RocketInfiltrator_GetBeaten(void)
{
    u32 i, n = 0;

    for (i = 0; i < ROCKET_INFILTRATOR_COUNT; i++)
        if (RocketInfiltrator_IsBeaten(i))
            n++;
    return n;
}

bool32 RocketInfiltrator_IsAccepted(void)
{
#if IS_HNS
    return FlagGet(FLAG_ROCKET_INFILTRATORS_ACCEPTED);
#else
    return FALSE;
#endif
}

// Quest book: a prize block is reached and still unpaid. Unlike IsPrizeOwed this
// ignores the bag, since the book only tells the player to go and see Looker.
bool32 RocketInfiltrator_IsPrizeWaiting(void)
{
#if IS_HNS
    u32 i, beaten = RocketInfiltrator_GetBeaten();

    for (i = 0; i < ARRAY_COUNT(sTiers); i++)
        if (beaten >= sTiers[i].beaten && !FlagGet(sTiers[i].flag))
            return TRUE;
#endif
    return FALSE;
}

// Agents Looker has caught on his own, by how many grunts the player has beaten
// (index 0: when he gives the mission, "I've already caught eight"). It only
// grows, and it stops at 35 one grunt early: with the player's fourteenth one
// agent is left, and the player's fifteenth is the fiftieth. The mission text in
// Lavender Town quotes sLookerCaught[0].
#define LOOKER_CAUGHT_LAST 35
static const u8 sLookerCaught[ROCKET_INFILTRATOR_COUNT + 1] = {
    8, 10, 12, 14, 17, 19, 21, 23, 25, 27, 29, 31, 33, 34,
    [ROCKET_INFILTRATOR_COUNT - 1] = LOOKER_CAUGHT_LAST,
    [ROCKET_INFILTRATOR_COUNT] = LOOKER_CAUGHT_LAST,
};
// The last entry is what makes the player's fifteenth the fiftieth.
STATIC_ASSERT(LOOKER_CAUGHT_LAST + ROCKET_INFILTRATOR_COUNT == ROCKET_AGENTS_TOTAL, RocketAgentsAddUp);

u32 RocketInfiltrator_GetLookerCaught(void)
{
    return sLookerCaught[min(RocketInfiltrator_GetBeaten(), ROCKET_INFILTRATOR_COUNT)];
}

// STR_VAR_1 = grunts the player has beaten, STR_VAR_2 = agents Looker has caught,
// STR_VAR_3 = agents still at large, also in VAR_RESULT (Looker's line after each
// grunt). The quest book has its own: STR_VAR_2 is its map there.
static u32 BufferCountStrings(void)
{
    u32 player = RocketInfiltrator_GetBeaten();
    u32 looker = RocketInfiltrator_GetLookerCaught();
    // Clamped: a wrap would print a bogus count instead of the ending.
    u32 left = (looker + player >= ROCKET_AGENTS_TOTAL) ? 0 : ROCKET_AGENTS_TOTAL - looker - player;

    ConvertIntToDecimalStringN(gStringVar1, player, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, looker, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar3, left, STR_CONV_MODE_LEFT_ALIGN, 2);
    return left;
}

void RocketInfiltrator_BufferCounts(void)
{
    gSpecialVar_Result = BufferCountStrings();
}

// How many of the fifteen grunts have been beaten (for the prizes at 5/10/15).
void RocketInfiltrator_CountBeaten(void)
{
    gSpecialVar_Result = RocketInfiltrator_GetBeaten();
}

// giveitem turns a prize into another item with the field item randomizer
// (Std_ObtainItem), keyed on the map and gSpecialVar_LastTalked: deterministic,
// so the room is checked for the item the script will really give, as the census
// does (GetCensusGivenItem). LastTalked does not change between the check and the
// giveitem: the grunt in the scene, whatever it was before entering Lavender Town.
static u16 GetPrizeGivenItem(u16 item)
{
#if RANDOMIZER_AVAILABLE
    if (RandomizerFeatureEnabled(RANDOMIZE_FIELD_ITEMS))
        return RandomizeFoundItem(item, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, gSpecialVar_LastTalked);
#endif
    return item;
}

// checkitemspace for a prize: VAR_0x8000 = item, VAR_0x8001 = count (what giveitem
// sets right after), VAR_RESULT = whether the item really given fits.
void RocketInfiltrator_CheckPrizeSpace(void)
{
    gSpecialVar_Result = CheckBagHasSpace(GetPrizeGivenItem(gSpecialVar_0x8000), gSpecialVar_0x8001);
}

// VAR_RESULT = TRUE if a prize tier (5/10/15) is reached, not paid yet (the bag was
// full, or Looker had no room to appear) and fits in the bag now. Lavender Town checks
// it on entry so the prize of the fifteenth, after which no grunt is left to try again,
// is never lost; checking the room too keeps a still-full bag from bringing Looker back
// at every entrance. Must match RocketInfiltrator_EventScript_PayPrizes.
void RocketInfiltrator_IsPrizeOwed(void)
{
#if IS_HNS
    u32 i, beaten;

    RocketInfiltrator_CountBeaten();
    beaten = gSpecialVar_Result;
    gSpecialVar_Result = FALSE;
    if (!FlagGet(FLAG_ROCKET_INFILTRATORS_ACCEPTED))
        return;
    for (i = 0; i < ARRAY_COUNT(sTiers); i++)
    {
        if (beaten >= sTiers[i].beaten && !FlagGet(sTiers[i].flag)
         && CheckBagHasSpace(GetPrizeGivenItem(sTiers[i].item), sTiers[i].count))
            gSpecialVar_Result = TRUE;
    }
#else
    gSpecialVar_Result = FALSE;
#endif
}
