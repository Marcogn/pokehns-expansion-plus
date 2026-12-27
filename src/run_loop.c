#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_control_avatar.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "follower_npc.h"
#include "overworld.h"
#include "quest_log.h"
#include "run_loop.h"
#include "script.h"
#include "constants/event_objects.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"
#include "constants/quests.h"
#include "event_scripts.h"

// Somebody who runs round and round a map until his quest is over: the boy of
// The Deadly Buzz (National Park) and the Tauros of The Raging Bull (Route 39).
//
// The object engine removes what leaves the screen and puts it back on its
// template's tile, so a loop larger than the screen would never close. Here the
// template follows the runner: while the object exists each step writes it
// (RunLoop_OnStepDone), and off screen it goes on by itself, one tile every
// RUN_LOOP_STEP_FRAMES, until it is near the screen again (RunLoop_Update).
// Nothing else is saved: the direction comes from the tile.

#define RUN_LOOP_STEP_FRAMES 8 // MOVEMENT_ACTION_WALK_FAST_*, 2 px a frame

struct RunLoop
{
    u16 map;
    u8 localId;
    u8 cornerCount;
    const u8 (*corners)[2]; // map tiles, each in line with the next
    bool32 (*isRunning)(void);
};

// The paved ring of the park, clockwise.
static const u8 sParkCorners[][2] =
{
    {32, 34}, {14, 34}, {14, 33}, {11, 33}, {11, 31}, {9, 31}, {9, 29}, {7, 29}, {7, 26}, {5, 26},
    {5, 12}, {7, 12}, {7, 10}, {9, 10}, {9, 8}, {11, 8}, {11, 6}, {15, 6}, {15, 5}, {27, 5},
    {27, 6}, {31, 6}, {31, 8}, {33, 8}, {33, 10}, {35, 10}, {35, 12}, {36, 12}, {36, 26}, {34, 26},
    {34, 28}, {32, 28},
};

// The Miltank's pasture, around its tree.
static const u8 sPastureCorners[][2] = {{16, 22}, {24, 22}, {24, 27}, {16, 27}};

static bool32 IsParkRunnerRunning(void)
{
    u32 state = QuestLog_GetState(QUEST_DEADLY_BUZZ);

    return state != QUEST_STATE_REWARD && state != QUEST_STATE_COMPLETED;
}

static bool32 IsTaurosRunning(void)
{
    return QuestLog_GetState(QUEST_RAGING_BULL) == QUEST_STATE_ACTIVE;
}

static const struct RunLoop sRunLoops[] =
{
    {MAP_NATIONAL_PARK_NORMAL_HNS, LOCALID_PARK_RUNNER, ARRAY_COUNT(sParkCorners), sParkCorners, IsParkRunnerRunning},
    {MAP_ROUTE39_HNS, LOCALID_R39_TAUROS, ARRAY_COUNT(sPastureCorners), sPastureCorners, IsTaurosRunning},
};

static EWRAM_DATA u8 sStepTimer = 0; // never two loops on one map

static const struct RunLoop *GetRunLoop(u32 localId)
{
    u32 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    for (u32 i = 0; i < ARRAY_COUNT(sRunLoops); i++)
    {
        if (sRunLoops[i].map == map && (localId == LOCALID_NONE || sRunLoops[i].localId == localId))
            return &sRunLoops[i];
    }
    return NULL;
}

// The way on from a tile of the loop; DIR_NONE off it.
static enum Direction GetLoopDirection(const struct RunLoop *loop, s32 x, s32 y)
{
    for (u32 i = 0; i < loop->cornerCount; i++)
    {
        const u8 *from = loop->corners[i];
        const u8 *to = loop->corners[(i + 1) % loop->cornerCount];

        // The last tile of a side belongs to the next one.
        if (y == from[1] && y == to[1])
        {
            if (x >= from[0] && x < to[0])
                return DIR_EAST;
            if (x <= from[0] && x > to[0])
                return DIR_WEST;
        }
        else if (x == from[0] && x == to[0])
        {
            if (y >= from[1] && y < to[1])
                return DIR_SOUTH;
            if (y <= from[1] && y > to[1])
                return DIR_NORTH;
        }
    }
    return DIR_NONE;
}

enum Direction RunLoop_GetNextDirection(const struct ObjectEvent *objectEvent)
{
    const struct RunLoop *loop = GetRunLoop(objectEvent->localId);

    if (loop == NULL || !loop->isRunning())
        return DIR_NONE;
    return GetLoopDirection(loop, objectEvent->currentCoords.x - MAP_OFFSET, objectEvent->currentCoords.y - MAP_OFFSET);
}

static bool32 IsOnTile(const struct ObjectEvent *objectEvent, s32 x, s32 y)
{
    return (objectEvent->currentCoords.x == x && objectEvent->currentCoords.y == y)
        || (objectEvent->previousCoords.x == x && objectEvent->previousCoords.y == y);
}

// Only the player and who follows them stop a runner: a wild Pokémon asleep on
// the path would do it for good.
bool32 RunLoop_IsPlayerInTheWay(const struct ObjectEvent *objectEvent, enum Direction direction)
{
    const struct ObjectEvent *follower = GetFollowerObject();
    s16 x = objectEvent->currentCoords.x;
    s16 y = objectEvent->currentCoords.y;

    MoveCoords(direction, &x, &y);
    if (IsOnTile(&gObjectEvents[gPlayerAvatar.objectEventId], x, y))
        return TRUE;
    if (PlayerHasFollowerNPC() && IsOnTile(&gObjectEvents[GetFollowerNPCObjectId()], x, y))
        return TRUE;
    // In its Ball it is still an object, on the player's tile.
    return follower != NULL && !follower->invisible && IsOnTile(follower, x, y);
}

void RunLoop_OnStepDone(struct ObjectEvent *objectEvent)
{
    objectEvent->initialCoords = objectEvent->currentCoords; // or it would only leave with its first tile
    SetObjEventTemplateCoords(objectEvent->localId, objectEvent->currentCoords.x - MAP_OFFSET, objectEvent->currentCoords.y - MAP_OFFSET);
}

// Where TrySpawnObjectEvents looks: two tiles past the edges of the screen.
static bool32 IsNearScreen(s32 x, s32 y)
{
    s32 dx = x + MAP_OFFSET - gSaveBlock1Ptr->pos.x;
    s32 dy = y + MAP_OFFSET - gSaveBlock1Ptr->pos.y;

    return dx >= -2 && dx <= MAP_OFFSET_W + 2 && dy >= 0 && dy <= MAP_OFFSET_H + 2;
}

// The Tauros goes for whoever sets foot in the pasture, once both are on the
// screen, and as a trainer does: between two steps of the player.
static bool32 TryStartTaurosCharge(const struct RunLoop *loop, u32 objectEventId)
{
    const struct ObjectEvent *tauros = &gObjectEvents[objectEventId];
    s32 x = gSaveBlock1Ptr->pos.x;
    s32 y = gSaveBlock1Ptr->pos.y;

    if (loop->localId != LOCALID_R39_TAUROS || loop->map != MAP_ROUTE39_HNS
     || x < 11 || x > 26 || y < 21 || y > 28
     || abs(tauros->currentCoords.x - MAP_OFFSET - x) > 6
     || tauros->currentCoords.y - MAP_OFFSET - y > 4 || tauros->currentCoords.y - MAP_OFFSET - y < -4
     || gPlayerAvatar.tileTransitionState == T_TILE_TRANSITION)
        return FALSE;
    gSelectedObjectEvent = objectEventId;
    LockPlayerFieldControls();
    ScriptContext_SetupScript(Route39_EventScript_TaurosCharge);
    return TRUE;
}

// Every frame in the field.
void RunLoop_Update(void)
{
    const struct RunLoop *loop = GetRunLoop(LOCALID_NONE);
    const struct ObjectEventTemplate *template;
    u8 objectEventId;
    s16 x, y;

    if (loop == NULL || ArePlayerFieldControlsLocked() || !loop->isRunning())
        return;
    if (!TryGetObjectEventIdByLocalIdAndMap(loop->localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &objectEventId))
    {
        sStepTimer = 0;
        TryStartTaurosCharge(loop, objectEventId);
        return;
    }
    template = GetObjectEventTemplateByLocalIdAndMap(loop->localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    // Hidden: the player met it on this visit. Or an old save, continued on
    // this map: its templates are from before.
    if (template == NULL || FlagGet(template->flagId))
        return;
    if (++sStepTimer < RUN_LOOP_STEP_FRAMES)
        return;
    sStepTimer = 0;
    x = template->x;
    y = template->y;
    MoveCoords(GetLoopDirection(loop, x, y), &x, &y);
    SetObjEventTemplateCoords(loop->localId, x, y);
    if (IsNearScreen(x, y))
        TrySpawnObjectEvent(loop->localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
}
