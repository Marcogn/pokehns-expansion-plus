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
// So the scene does not use fixed coordinates: it looks for free tiles within
// two steps of the player. VAR_RESULT is how many it found (0-2):
//   Looker -> VAR_0x8004/VAR_0x8005, Abra -> VAR_0x8006/VAR_0x8007.
// With fewer than two the script skips what has no room instead of waiting
// for an object that never appears (CLAUDE.md §6, OW_GFX_COMPRESS).
#define SEARCH_RADIUS 2

static bool32 IsFreeSpawnTile(s16 x, s16 y, u8 elevation, s16 avoidX, s16 avoidY)
{
    u32 i, behavior;

    if (x == avoidX && y == avoidY)
        return FALSE;
    if (MapGridGetCollisionAt(x, y) != 0)
        return FALSE;
    if (MapGridGetElevationAt(x, y) != elevation)
        return FALSE;
    behavior = MapGridGetMetatileBehaviorAt(x, y);
    // Every ledge, not only the south one: an object standing on a ledge
    // tile looks out of place whichever way it faces.
    if (MetatileBehavior_IsSurfableWaterOrUnderwater(behavior) || MetatileBehavior_IsWarpDoor(behavior)
     || MetatileBehavior_IsJumpSouth(behavior) || MetatileBehavior_IsJumpNorth(behavior)
     || MetatileBehavior_IsJumpEast(behavior) || MetatileBehavior_IsJumpWest(behavior))
        return FALSE;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        const struct ObjectEvent *obj = &gObjectEvents[i];

        if (!obj->active)
            continue;
        if ((obj->currentCoords.x == x && obj->currentCoords.y == y)
         || (obj->previousCoords.x == x && obj->previousCoords.y == y))
            return FALSE;
    }
    return TRUE;
}

void RocketInfiltrator_FindFreeTiles(void)
{
    s16 px, py, dx, dy;
    s16 lookerX = 0, lookerY = 0, abraX = 0, abraY = 0;
    u8 elevation = gObjectEvents[gPlayerAvatar.objectEventId].currentElevation;
    u32 found = 0, bestDist = 0xFFFF, radius;

    PlayerGetDestCoords(&px, &py);
    // Ring by ring, so Looker takes the closest free tile.
    for (radius = 1; radius <= SEARCH_RADIUS && found == 0; radius++)
    {
        for (dy = -(s16)radius; dy <= (s16)radius && found == 0; dy++)
        {
            for (dx = -(s16)radius; dx <= (s16)radius; dx++)
            {
                if (abs(dx) != (s16)radius && abs(dy) != (s16)radius)
                    continue;
                if (IsFreeSpawnTile(px + dx, py + dy, elevation, px, py))
                {
                    lookerX = px + dx;
                    lookerY = py + dy;
                    found = 1;
                    break;
                }
            }
        }
    }
    if (found)
    {
        // The Abra goes to the free tile closest to Looker.
        for (dy = -SEARCH_RADIUS; dy <= SEARCH_RADIUS; dy++)
        {
            for (dx = -SEARCH_RADIUS; dx <= SEARCH_RADIUS; dx++)
            {
                s16 x = lookerX + dx, y = lookerY + dy;
                u32 dist = abs(dx) + abs(dy);

                if (dist == 0 || dist >= bestDist || (x == px && y == py))
                    continue;
                if (IsFreeSpawnTile(x, y, elevation, px, py) && !(x == lookerX && y == lookerY))
                {
                    abraX = x;
                    abraY = y;
                    bestDist = dist;
                    found = 2;
                }
            }
        }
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
