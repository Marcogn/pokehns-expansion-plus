#include "global.h"
#include "data.h"
#include "overworld_auto_battle.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "follower_helper.h"
#include "metatile_behavior.h"
#include "nuzlocke.h"
#include "overworld.h"
#include "overworld_catch.h"
#include "pokemon.h"
#include "sound.h"
#include "wild_encounter_ow.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/songs.h"

// Hasep: the battle on the map, played out by the following Pokémon and the
// wild one: the run there, two hops each, the run back. How it ends is worked
// out in overworld_auto_battle.c; R and the panel are in overworld_catch.c.
// The numbers D.. and P.. are the decisions of
// docs/plans/overworld-auto-battle.md.
//
// Both objects are driven by held movements only, never left without one: a
// held movement that is over but not cleared keeps the object's own behaviour
// (following, wandering, chasing) from running, and no script's release undoes
// it as it would a freeze. The follower keeps MOVEMENT_TYPE_FOLLOW_PLAYER, so
// it never stands in the player's way.

#define CLASH_HOPS              4   // two each, in turn
#define CLASH_PAUSE_FRAMES      8   // before the first hop and after each one
#define DEFEAT_BLINK_FRAMES     16
#define TRAIL_MAX               16
#define ROUTE_MAX               (THROW_RANGE + 2)
#define TRAIL_FAR               4   // tiles to go from which it runs back at double speed

enum FightState
{
    FIGHT_NONE,
    FIGHT_CALLED,       // the player's arm is up; the follower ends the step it was on
    FIGHT_RUN_OUT,
    FIGHT_CLASH,        // the outcome is known from here on
    FIGHT_DEFEATED,     // the wild Pokémon blinks out
    FIGHT_RETURN,
    FIGHT_FACE_PLAYER,
    FIGHT_RECALL,       // no way back on foot: into its Ball, out again at the player's next step
};

// D12: a second wild Pokémon touched the player or the fighter.
enum FightJoin
{
    JOIN_NONE,
    JOIN_PENDING,   // the contact's script runs; the two stand where they are
    JOIN_BATTLE,    // the double battle is set up, the screen is still the map
};

struct AutoBattleFight
{
    u8 state;
    u8 timer;
    u8 hopsDone;
    u8 partySlot;
    u8 foeObjectEventId;
    u8 foeLocalId;
    u8 foeMapNum;
    u8 foeMapGroup;
    u16 foeGraphicsId;
    u16 foeSpecies;         // for the Nuzlocke, once it is gone
    u8 holdsFoe:1;          // the wild Pokémon does nothing of its own
    u8 foeHadNoDespawn:1;   // its no-despawn flag before the fight
    u8 hopping:1;
    u8 trailLost:1;         // the trail no longer leads to the player
    u8 attackDirection;     // from the follower to the wild Pokémon
    u8 route[ROUTE_MAX];    // the run there, one direction per tile
    u8 routeLength;
    u8 routeDone;
    u8 mapNum;
    u8 mapGroup;
    u8 join;
    u8 mapSec;              // the Nuzlocke area it began in: the player can walk into the next one
    // The way back: the tiles from the follower's (trail[0]) to the player's,
    // kept up as either moves. The player walked them, or they were found
    // clear for the run there, so there is no path to look for.
    struct Coords16 trail[TRAIL_MAX];
    u8 trailLength;
    struct Coords16 home;   // the follower's place: the tile the player was on before
    struct AutoBattleOutcome outcome;
    struct Pokemon foeMon;  // the one the outcome was worked out with: a double battle needs that one
};

static EWRAM_DATA struct AutoBattleFight sFight = {0};

bool32 AutoBattle_IsActive(void)
{
    return sFight.state != FIGHT_NONE;
}

static struct ObjectEvent *GetPlayerObject(void)
{
    return &gObjectEvents[gPlayerAvatar.objectEventId];
}

// The wild Pokémon, if it is still that one (GetThrowTarget in
// overworld_catch.c has the same check): a DexNav search, a Repel or an NPC
// walking over it can take it away.
static struct ObjectEvent *GetFoe(void)
{
    struct ObjectEvent *foe = &gObjectEvents[sFight.foeObjectEventId];

    if (sFight.foeObjectEventId >= OBJECT_EVENTS_COUNT
     || !IsOverworldWildEncounter(foe, OWE_GENERATED)
     || foe->localId != sFight.foeLocalId
     || foe->mapNum != sFight.foeMapNum
     || foe->mapGroup != sFight.foeMapGroup
     || foe->graphicsId != sFight.foeGraphicsId)
        return NULL;
    return foe;
}

// One of the two in the fight. The wild one is nobody else's to touch, and
// the follower cannot be talked to until it is back.
bool32 AutoBattle_IsFoe(const struct ObjectEvent *object)
{
    return sFight.state != FIGHT_NONE && sFight.holdsFoe && GetFoe() == object;
}

bool32 AutoBattle_IsFighter(const struct ObjectEvent *object)
{
    return AutoBattle_IsFoe(object)
        || (sFight.state != FIGHT_NONE && object->active && object->localId == OBJ_EVENT_ID_FOLLOWER);
}

// ---------------------------------------------------------------------------
// Movement
// ---------------------------------------------------------------------------

static void SetAction(struct ObjectEvent *object, u32 movementActionId)
{
    ObjectEventClearHeldMovement(object);
    ObjectEventSetHeldMovement(object, movementActionId);
}

static bool32 IsActionDone(struct ObjectEvent *object)
{
    return ObjectEventCheckHeldMovementStatus(object) != 0;
}

// Takes the object from its own behaviour. A step under way goes on to its
// end as a held movement, same action and same frame of it: cleared halfway
// it would leave the sprite between two tiles.
static void TakeControl(struct ObjectEvent *object)
{
    if (object->heldMovementActive)
        return;

    if (!object->singleMovementActive
     || object->movementActionId == MOVEMENT_ACTION_NONE
     || (object->movementActionId >= MOVEMENT_ACTION_WALK_IN_PLACE_SLOW_DOWN
      && object->movementActionId <= MOVEMENT_ACTION_WALK_IN_PLACE_FASTER_RIGHT))
    {
        ClearObjectEventMovement(object, &gSprites[object->spriteId]);
        gSprites[object->spriteId].y2 = 0; // the bobbing
        SetAction(object, GetFaceDirectionMovementAction(object->facingDirection));
        return;
    }
    object->singleMovementActive = FALSE;
    object->heldMovementActive = TRUE;
    object->heldMovementFinished = FALSE;
}

// Cut short, a hop or a step leaves the sprite off the object's tile.
static void SnapToTile(struct ObjectEvent *object, s16 x, s16 y)
{
    struct Sprite *sprite = &gSprites[object->spriteId];

    MoveObjectEventToMapCoords(object, x, y);
    sprite->x2 = 0;
    sprite->y2 = 0;
}

static bool32 IsSidewaysStairs(u32 behavior)
{
    return MetatileBehavior_IsSidewaysStairsLeftSideAny(behavior)
        || MetatileBehavior_IsSidewaysStairsRightSideAny(behavior);
}

// Whether the follower can walk from this tile to the next one and back. The
// Ball flies over ledges and water, a Pokémon on foot does not. Heights are read
// as the engine reads them for a step and not with OverworldCatch_AreLevelsApart:
// that one takes water (1) and ground (3) as one level, and some tiles at the
// water's height are not water (the railway's edge on Route 32).
static bool32 CanWalkBothWays(const struct ObjectEvent *follower, s16 x, s16 y, enum Direction direction)
{
    struct ObjectEvent probe = *follower;
    enum Direction back = GetOppositeDirection(direction);
    s16 nextX = x, nextY = y;
    u32 behavior = MapGridGetMetatileBehaviorAt(x, y);
    u32 nextBehavior;
    u32 elevation = MapGridGetElevationAt(x, y);

    MoveCoords(direction, &nextX, &nextY);
    nextBehavior = MapGridGetMetatileBehaviorAt(nextX, nextY);

    if (MapGridGetCollisionAt(nextX, nextY)
     || GetMapBorderIdAt(nextX, nextY) == CONNECTION_INVALID
     || (elevation != ELEVATION_MULTI_LEVEL && IsElevationMismatchAt(elevation, nextX, nextY))
     || MetatileBehavior_IsSurfableWaterOrUnderwater(nextBehavior)
     || IsSidewaysStairs(behavior) || IsSidewaysStairs(nextBehavior)
     || GetLedgeJumpDirection(nextX, nextY, direction) != DIR_NONE
     || GetLedgeJumpDirection(x, y, back) != DIR_NONE)
        return FALSE;

    probe.currentMetatileBehavior = behavior;
    if (IsMetatileDirectionallyImpassable(&probe, nextX, nextY, direction))
        return FALSE;
    probe.currentMetatileBehavior = nextBehavior;
    return !IsMetatileDirectionallyImpassable(&probe, x, y, back);
}

static bool32 IsTileFree(s16 x, s16 y)
{
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        const struct ObjectEvent *object = &gObjectEvents[i];

        if (object->active && object->localId != OBJ_EVENT_ID_FOLLOWER
         && object->currentCoords.x == x && object->currentCoords.y == y)
            return FALSE;
    }
    return TRUE;
}

// ---------------------------------------------------------------------------
// The trail
// ---------------------------------------------------------------------------

static bool32 IsAt(const struct Coords16 *coords, s16 x, s16 y)
{
    return coords->x == x && coords->y == y;
}

static s32 FindOnTrail(s16 x, s16 y)
{
    for (u32 i = 0; i < sFight.trailLength; i++)
    {
        if (IsAt(&sFight.trail[i], x, y))
            return i;
    }
    return -1;
}

// The follower's end. A tile already on the trail is a step towards the
// player, any other one lengthens it.
static void MoveTrailHead(s16 x, s16 y)
{
    s32 found = FindOnTrail(x, y);

    if (found >= 0)
    {
        sFight.trailLength -= found;
        for (u32 i = 0; i < sFight.trailLength; i++)
            sFight.trail[i] = sFight.trail[i + found];
        return;
    }
    if (sFight.trailLength == TRAIL_MAX)
    {
        sFight.trailLost = TRUE;
        return;
    }
    for (u32 i = sFight.trailLength; i > 0; i--)
        sFight.trail[i] = sFight.trail[i - 1];
    sFight.trail[0].x = x;
    sFight.trail[0].y = y;
    sFight.trailLength++;
}

// The player's end, every frame. Going back over the trail shortens it. Too
// long, or on another map (crossing into it moves the origin of all
// coordinates), it is given up, and the follower comes back in its Ball.
static void UpdateTrailEnd(void)
{
    const struct ObjectEvent *player = GetPlayerObject();
    s16 x = player->currentCoords.x;
    s16 y = player->currentCoords.y;
    struct Coords16 last;
    s32 found;

    if (sFight.mapNum != gSaveBlock1Ptr->location.mapNum || sFight.mapGroup != gSaveBlock1Ptr->location.mapGroup)
        sFight.trailLost = TRUE;
    if (sFight.trailLost)
        return;

    last = sFight.trail[sFight.trailLength - 1];
    if (IsAt(&last, x, y))
        return;
    if (abs(last.x - x) > 1 || abs(last.y - y) > 1)
    {
        sFight.trailLost = TRUE;
        return;
    }

    sFight.home = last;
    found = FindOnTrail(x, y);
    if (found >= 0)
    {
        sFight.trailLength = found + 1;
        return;
    }
    if (sFight.trailLength == TRAIL_MAX)
    {
        sFight.trailLost = TRUE;
        return;
    }
    sFight.trail[sFight.trailLength].x = x;
    sFight.trail[sFight.trailLength].y = y;
    sFight.trailLength++;
}

// One step, as FollowablePlayerMovement_Step does it (ledges, sideways stairs).
static void StepTo(struct ObjectEvent *follower, s16 targetX, s16 targetY, bool32 faster)
{
    s16 x = follower->currentCoords.x;
    s16 y = follower->currentCoords.y;
    enum Direction direction = GetDirectionToFace(x, y, targetX, targetY);

    MoveCoords(direction, &x, &y);
    GetCollisionAtCoords(follower, x, y, direction); // sets directionOverwrite for stairs
    if (GetLedgeJumpDirection(x, y, direction) != DIR_NONE)
    {
        MoveCoords(direction, &x, &y);
        MoveTrailHead(x, y);
        SetAction(follower, GetJump2MovementAction(direction));
        return;
    }
    MoveTrailHead(targetX, targetY);
    SetAction(follower, faster ? GetWalkFasterMovementAction(direction) : GetWalkFastMovementAction(direction));
}

// ---------------------------------------------------------------------------
// The start
// ---------------------------------------------------------------------------

static void AddToRoute(enum Direction direction)
{
    sFight.route[sFight.routeLength++] = direction;
}

// The run there: over the player's tile, then straight on to the tile before
// the wild Pokémon. With the wild one right in front of the player that tile
// is the player's own: it goes round to one side, or fights from there if
// both are closed. FALSE if something on the way stops a Pokémon on foot.
static bool32 PlanRoute(const struct ObjectEvent *follower, const struct ObjectEvent *foe, u32 distance)
{
    const struct ObjectEvent *player = GetPlayerObject();
    enum Direction direction = player->facingDirection;
    s16 followerX = follower->currentCoords.x;
    s16 followerY = follower->currentCoords.y;
    s16 x = player->currentCoords.x;
    s16 y = player->currentCoords.y;
    bool32 onPlayerTile = (followerX == x && followerY == y);

    sFight.routeLength = 0;
    sFight.routeDone = 0;
    sFight.attackDirection = direction;

    if (!onPlayerTile)
        AddToRoute(GetDirectionToFace(followerX, followerY, x, y));

    if (distance == 1)
    {
        s32 chosen = -1;

        for (u32 i = 0; i < 2; i++)
        {
            enum Direction side = GetNinetyDegreeDirection(direction, i);
            s16 sideX = x, sideY = y, besideX, besideY;

            MoveCoords(side, &sideX, &sideY);
            besideX = sideX;
            besideY = sideY;
            MoveCoords(direction, &besideX, &besideY);
            if (!CanWalkBothWays(follower, x, y, side) || !CanWalkBothWays(follower, sideX, sideY, direction)
             || !IsTileFree(sideX, sideY) || !IsTileFree(besideX, besideY))
                continue;
            if (chosen < 0)
                chosen = i;
            if (followerX == sideX && followerY == sideY)
            {
                // Already on that side: one step up.
                chosen = i;
                sFight.routeLength = 0;
                break;
            }
        }
        if (chosen >= 0)
        {
            enum Direction side = GetNinetyDegreeDirection(direction, chosen);

            if (sFight.routeLength != 0 || onPlayerTile)
                AddToRoute(side);
            AddToRoute(direction);
            sFight.attackDirection = GetOppositeDirection(side);
        }
        return TRUE;
    }

    for (u32 i = 1; i < distance; i++)
    {
        if (!CanWalkBothWays(follower, x, y, direction))
            return FALSE;
        MoveCoords(direction, &x, &y);
        // The follower stands on the line, ahead of the player.
        if (followerX == x && followerY == y)
            sFight.routeLength = 0;
        else
            AddToRoute(direction);
    }
    return TRUE;
}

static bool32 IsNextToPlayer(const struct ObjectEvent *follower)
{
    const struct ObjectEvent *player = GetPlayerObject();
    s16 x = follower->currentCoords.x;
    s16 y = follower->currentCoords.y;
    s16 dx = player->currentCoords.x - x;
    s16 dy = player->currentCoords.y - y;
    enum Direction direction;

    if (abs(dx) + abs(dy) <= 1)
        return TRUE;
    if (abs(dx) + abs(dy) != 2 || (dx != 0 && dy != 0))
        return FALSE;
    direction = GetDirectionToFace(x, y, player->currentCoords.x, player->currentCoords.y);
    MoveCoords(direction, &x, &y);
    return GetLedgeJumpDirection(x, y, direction) != DIR_NONE;
}

// D2, and P10 by the caller: only generated wild Pokémon are ever a target.
static bool32 IsFoeRefused(const struct ObjectEvent *foe)
{
    return OW_SHINY(foe) || IsOWEAlpha(foe) || IsOWEBattleOnly(foe);
}

// Sends the follower at the wild Pokémon distance tiles in front of the
// player. FALSE, and nothing done, if it cannot or will not go.
bool32 AutoBattle_TryStart(struct ObjectEvent *foe, u32 distance)
{
    struct ObjectEvent *follower = GetFollowerObject();
    const struct ObjectEvent *player = GetPlayerObject();
    struct Pokemon *mon = GetFirstLiveMon();

    if (sFight.state != FIGHT_NONE || follower == NULL || mon == NULL
     || !IsFollowerVisible() || !AutoBattle_CanMonFight(mon) || IsFoeRefused(foe)
     // On its way into its Ball: a moment, and it can come out again.
     || follower->movementActionId == MOVEMENT_ACTION_ENTER_POKEBALL)
        return FALSE;

    // Not a step away, nor just above a ledge the player has jumped: it would
    // have to find its way. From its Ball it starts on the player's tile.
    if (!follower->invisible && !IsNextToPlayer(follower))
    {
        SendFollowerIntoPokeball();
        return FALSE;
    }
    if (follower->invisible)
    {
        ClearObjectEventMovement(follower, &gSprites[follower->spriteId]);
        MoveObjectEventToMapCoords(follower, player->currentCoords.x, player->currentCoords.y);
    }

    if (!PlanRoute(follower, foe, distance))
        return FALSE;

    sFight.partySlot = mon - gPlayerParty;
    sFight.foeObjectEventId = foe - gObjectEvents;
    sFight.foeLocalId = foe->localId;
    sFight.foeMapNum = foe->mapNum;
    sFight.foeMapGroup = foe->mapGroup;
    sFight.foeGraphicsId = foe->graphicsId;
    sFight.mapNum = gSaveBlock1Ptr->location.mapNum;
    sFight.mapGroup = gSaveBlock1Ptr->location.mapGroup;
    sFight.mapSec = NuzlockeGetCurrentRegionMapSectionId();
    sFight.hopsDone = 0;
    sFight.join = JOIN_NONE;
    sFight.hopping = FALSE;
    sFight.trailLost = FALSE;
    sFight.trail[0] = player->currentCoords;
    sFight.trailLength = 1;
    sFight.home = player->currentCoords;
    if (follower->invisible)
    {
        // Out of its Ball on the player's tile; its place will be behind.
        enum Direction back = GetOppositeDirection(player->facingDirection);

        if (CanWalkBothWays(follower, sFight.home.x, sFight.home.y, back))
            MoveCoords(back, &sFight.home.x, &sFight.home.y);
        SetAction(follower, MOVEMENT_ACTION_EXIT_POKEBALL);
    }
    else
    {
        sFight.home = follower->currentCoords;
        MoveTrailHead(follower->currentCoords.x, follower->currentCoords.y);
        TakeControl(follower);
    }

    sFight.holdsFoe = TRUE;
    sFight.foeHadNoDespawn = HoldOWEForThrow(foe);
    TakeControl(foe);
    sFight.state = FIGHT_CALLED;
    return TRUE;
}

// ---------------------------------------------------------------------------
// The end
// ---------------------------------------------------------------------------

// Back to its own behaviour, where it stands.
static void ReleaseFoe(void)
{
    struct ObjectEvent *foe = sFight.holdsFoe ? GetFoe() : NULL;

    sFight.holdsFoe = FALSE;
    if (foe == NULL)
        return;
    ReleaseOWEFromThrowHold(foe, sFight.foeHadNoDespawn);
    foe->invisible = FALSE;
    if (!IsActionDone(foe))
        SnapToTile(foe, foe->currentCoords.x, foe->currentCoords.y);
    ObjectEventClearHeldMovement(foe);
}

static void RemoveFoe(void)
{
    struct ObjectEvent *foe = GetFoe();

    sFight.holdsFoe = FALSE;
    if (foe != NULL)
        RemoveCaughtOWE(foe);
}

// Once per fight: the HP and the Exp., the area's encounter on a win (D5),
// and the note that says so (D11).
static void ApplyOutcome(void)
{
    struct Pokemon *mon = &gPlayerParty[sFight.partySlot];
    u32 oldLevel = GetMonData(mon, MON_DATA_LEVEL);
    u32 levelsGained = AutoBattle_Apply(mon, &sFight.outcome);
    enum Move move = MOVE_NONE;

    if (sFight.outcome.won)
    {
        struct CaptureChallengeChecks checks;

        // Never a shiny (D2).
        GetCaptureChallengeChecks(sFight.foeSpecies, FALSE, FALSE, &checks);
        NuzlockeUseZone(&checks, sFight.mapSec);
    }
    if (levelsGained != 0)
        move = AutoBattle_GetNewMove(mon, oldLevel);
    OverworldCatch_AddFightBanner(mon, sFight.outcome.won, sFight.outcome.exp,
                                  levelsGained != 0 ? oldLevel + levelsGained : 0, move);
}

// From the player's tile to the follower's place behind it.
static bool32 CanWalkHome(const struct ObjectEvent *follower)
{
    s16 x = GetPlayerObject()->currentCoords.x;
    s16 y = GetPlayerObject()->currentCoords.y;

    return abs(sFight.home.x - x) + abs(sFight.home.y - y) == 1
        && CanWalkBothWays(follower, x, y, GetDirectionToFace(x, y, sFight.home.x, sFight.home.y));
}

// The follower next to the player at once, or in its Ball.
static void PutFollowerBack(void)
{
    struct ObjectEvent *follower = GetFollowerObject();
    const struct ObjectEvent *player = GetPlayerObject();

    if (follower == NULL)
        return;
    follower->fixedPriority = FALSE;
    if ((follower->movementActionId == MOVEMENT_ACTION_EXIT_POKEBALL
      || follower->movementActionId == MOVEMENT_ACTION_ENTER_POKEBALL) && !IsActionDone(follower))
    {
        // Halfway it is drawn as a Ball, in white, on an affine matrix: made
        // anew, it waits in its Ball for the player's next step.
        FreeSpriteOamMatrix(&gSprites[follower->spriteId]);
        RemoveFollowingPokemon();
        UpdateFollowingPokemon();
        return;
    }
    if (!follower->invisible && !sFight.trailLost && IsFollowerVisible() && CanWalkHome(follower))
    {
        SnapToTile(follower, sFight.home.x, sFight.home.y);
    }
    else
    {
        SnapToTile(follower, player->currentCoords.x, player->currentCoords.y);
        follower->invisible = TRUE;
    }
}

// Ends the fight on the spot (P8, P10): a battle or a script starts, or
// something took the follower away (a mount, a warp, a screen that rebuilt the
// field). What was decided counts, what was not never happened. Nor did the
// fight of a Pokémon that poison has just made faint: its script is the one
// starting, and a Pokémon at 0 HP takes no Exp. (AutoBattle_Apply), so the note
// would lie, and the wild one and the area's encounter would go for nothing.
void AutoBattle_Finish(void)
{
    enum FightState state = sFight.state;
    bool32 isDecided;

    // The double battle has taken it over (AutoBattle_OnBattleLoaded).
    if (state == FIGHT_NONE || sFight.join == JOIN_BATTLE)
        return;

    isDecided = (state == FIGHT_CLASH && GetMonData(&gPlayerParty[sFight.partySlot], MON_DATA_HP) != 0);
    if (isDecided)
        ApplyOutcome();
    if (state == FIGHT_DEFEATED || (isDecided && sFight.outcome.won))
        RemoveFoe();
    else
        ReleaseFoe();
    sFight.state = FIGHT_NONE;
    sFight.join = JOIN_NONE;
    PutFollowerBack();
}

// ---------------------------------------------------------------------------
// The double battle (D12)
// ---------------------------------------------------------------------------

// owe touched the player or the fighter, and its script is about to start.
// Called before that script locks the controls: from then on a fight nobody
// joined is closed (OverworldCatch_UpdatePanel), and the battle is a single
// one (P8). Only while the two are clashing: before, nothing has happened yet;
// after, it is over.
void AutoBattle_TryJoin(struct ObjectEvent *owe)
{
    if (sFight.state != FIGHT_CLASH
     || GetFoe() == NULL || GetFoe() == owe
     // Fixed encounters keep their own battle (P10); roamers and outbreaks
     // are built by theirs.
     || !IsOverworldWildEncounter(owe, OWE_GENERATED) || IsOWEBattleOnly(owe)
     || GetMonsStateToDoubles() != PLAYER_HAS_TWO_USABLE_MONS
     // Poison may have taken it meanwhile: another one would lead the battle.
     || GetFirstLiveMon() != &gPlayerParty[sFight.partySlot])
        return;

    sFight.join = JOIN_PENDING;
}

bool32 AutoBattle_HasJoiner(void)
{
    return sFight.state != FIGHT_NONE && sFight.join != JOIN_NONE;
}

// The one that joined is in gEnemyParty[0]; the fighter's opponent goes next to
// it, both fighters with the HP lost so far. The fight itself is void: no Exp.,
// no note. FALSE if nobody joined, or the opponent is gone.
bool32 AutoBattle_TrySetUpDoubleBattle(void)
{
    u32 hops = sFight.hopsDone;

    if (!AutoBattle_HasJoiner() || GetFoe() == NULL)
        return FALSE;

    // A hop under way when the script began has landed since.
    if (sFight.hopping)
        hops++;
    gEnemyParty[1] = sFight.foeMon;
    AutoBattle_ApplyPartial(&gPlayerParty[sFight.partySlot], &gEnemyParty[1], &sFight.outcome, hops, CLASH_HOPS);
    SetNuzlockeChecksForDouble(sFight.mapSec);
    sFight.join = JOIN_BATTLE;
    return TRUE;
}

// The transition has covered the map: the follower goes back unseen. Returns
// the second wild Pokémon in the battle, to be taken off the map like the
// first, or NULL.
struct ObjectEvent *AutoBattle_OnBattleLoaded(void)
{
    struct ObjectEvent *foe;

    if (!AutoBattle_HasJoiner())
        return NULL;

    foe = GetFoe();
    sFight.holdsFoe = FALSE;
    sFight.state = FIGHT_NONE;
    sFight.join = JOIN_NONE;
    PutFollowerBack();
    return foe;
}

// ---------------------------------------------------------------------------
// Every frame
// ---------------------------------------------------------------------------

static void UpdateRunOut(struct ObjectEvent *follower, struct ObjectEvent *foe)
{
    if (!IsActionDone(follower))
        return;

    if (foe == NULL)
    {
        sFight.state = FIGHT_RETURN;
        return;
    }

    if (sFight.routeDone < sFight.routeLength)
    {
        s16 x = follower->currentCoords.x;
        s16 y = follower->currentCoords.y;

        MoveCoords(sFight.route[sFight.routeDone++], &x, &y);
        StepTo(follower, x, y, FALSE);
        return;
    }

    // There. The wild one may still be ending the step it was on.
    if (!IsActionDone(foe))
        return;
    SetAction(follower, GetFaceDirectionMovementAction(sFight.attackDirection));
    SetAction(foe, GetFaceDirectionMovementAction(GetOppositeDirection(sFight.attackDirection)));

    // Built once: its nature and IVs are rolled here, and a second one would
    // fight another battle. Not in gEnemyParty, where the spawn code builds
    // its own while the controls are free.
    CreateMonFromOWE(&sFight.foeMon, foe);
    sFight.foeSpecies = GetMonData(&sFight.foeMon, MON_DATA_SPECIES);
    AutoBattle_Decide(&gPlayerParty[sFight.partySlot], &sFight.foeMon, &sFight.outcome);
    sFight.state = FIGHT_CLASH;
    sFight.timer = CLASH_PAUSE_FRAMES;
}

static void UpdateClash(struct ObjectEvent *follower, struct ObjectEvent *foe)
{
    bool32 monHops = ((sFight.hopsDone & 1) == 0) == sFight.outcome.monStruckFirst;
    struct ObjectEvent *hopper = monHops ? follower : foe;

    if (sFight.timer != 0)
    {
        sFight.timer--;
        return;
    }

    if (sFight.hopping)
    {
        // With the wild one gone the fight still ends as decided.
        if (hopper != NULL && !IsActionDone(hopper))
            return;
        sFight.hopping = FALSE;
        sFight.hopsDone++;
        sFight.timer = CLASH_PAUSE_FRAMES;
        PlaySE(SE_EFFECTIVE);
        return;
    }

    if (sFight.hopsDone < CLASH_HOPS)
    {
        sFight.hopping = TRUE;
        if (hopper != NULL)
            SetAction(hopper, GetJumpInPlaceMovementAction(hopper->facingDirection));
        return;
    }

    ApplyOutcome();
    if (sFight.outcome.won)
    {
        sFight.state = FIGHT_DEFEATED;
        sFight.timer = DEFEAT_BLINK_FRAMES;
    }
    else
    {
        // The winner stays where it is until the other is back: let go now,
        // it would run after it and start a battle at the first step.
        sFight.state = FIGHT_RETURN;
        ObjectEventEmote(follower, FOLLOWER_EMOTION_SAD);
    }
}

static void UpdateDefeated(struct ObjectEvent *foe)
{
    if (sFight.timer != 0)
    {
        sFight.timer--;
        if (foe != NULL)
            foe->invisible = (sFight.timer & 2) != 0;
        return;
    }
    RemoveFoe();
    sFight.state = FIGHT_RETURN;
}

// The follower is at the top of a ledge the player is hopping down, or has
// just hopped down (the ledge's own tile is on the trail halfway). It waits
// there as it always does: the jump would land it on the player's tile.
static bool32 IsAboveLedgeOfPlayer(void)
{
    s16 x = sFight.trail[1].x;
    s16 y = sFight.trail[1].y;

    return (sFight.trailLength == 2 || sFight.trailLength == 3)
        && GetLedgeJumpDirection(x, y, GetDirectionToFace(sFight.trail[0].x, sFight.trail[0].y, x, y)) != DIR_NONE;
}

// Along the trail to its place next to the player. The player may be walking
// on: past TRAIL_FAR it runs at twice the player's running speed.
static void UpdateReturn(struct ObjectEvent *follower)
{
    const struct ObjectEvent *player = GetPlayerObject();
    const struct Coords16 *here = &sFight.trail[0];

    if (!IsActionDone(follower))
        return;

    // No following in these places or on a bike either, and no way back known.
    if (sFight.trailLost || !IsAt(here, follower->currentCoords.x, follower->currentCoords.y) || !IsFollowerVisible())
    {
        SetAction(follower, MOVEMENT_ACTION_ENTER_POKEBALL);
        sFight.state = FIGHT_RECALL;
        return;
    }

    if (IsAboveLedgeOfPlayer())
    {
        // Let go while the player is in the air, it would copy the jump.
        if (gPlayerAvatar.tileTransitionState != T_NOT_MOVING)
            return;
    }
    else if (!IsAt(here, sFight.home.x, sFight.home.y))
    {
        bool32 homeOpen = CanWalkHome(follower);

        // The last step, from the player's own tile.
        if (sFight.trailLength == 1 && homeOpen)
        {
            StepTo(follower, sFight.home.x, sFight.home.y, FALSE);
            return;
        }
        // If its place cannot be walked to from there (the top of a ledge),
        // this side of the player will do.
        if (sFight.trailLength > 2 || (sFight.trailLength == 2 && homeOpen))
        {
            bool32 faster = sFight.trailLength > TRAIL_FAR || gPlayerAvatar.tileTransitionState != T_NOT_MOVING;

            StepTo(follower, sFight.trail[1].x, sFight.trail[1].y, faster);
            return;
        }
    }

    if (gPlayerAvatar.tileTransitionState == T_NOT_MOVING && sFight.trailLength > 1)
    {
        SetAction(follower, GetFaceDirectionMovementAction(GetDirectionToFace(here->x, here->y, player->currentCoords.x, player->currentCoords.y)));
        sFight.state = FIGHT_FACE_PLAYER;
        return;
    }
    ObjectEventClearHeldMovement(follower); // following again
    sFight.state = FIGHT_NONE;
}

// Going over the player's tile it passes behind the player (D9), whichever
// way it runs: by height alone, running north it would cover the player.
// fixedPriority is what stops the engine from working both out every frame.
static void UpdateFollowerPriority(struct ObjectEvent *follower)
{
    const struct ObjectEvent *player = GetPlayerObject();
    const struct Sprite *playerSprite = &gSprites[player->spriteId];
    struct Sprite *sprite = &gSprites[follower->spriteId];

    follower->fixedPriority = sFight.state != FIGHT_NONE
        && (IsAt(&player->currentCoords, follower->currentCoords.x, follower->currentCoords.y)
         || IsAt(&player->currentCoords, follower->previousCoords.x, follower->previousCoords.y));
    if (follower->fixedPriority)
    {
        sprite->oam.priority = playerSprite->oam.priority;
        sprite->subpriority = playerSprite->subpriority + 1;
    }
}

// Called while the controls are free (OverworldCatch_Update): a script that
// takes them closes the fight first (OverworldCatch_UpdatePanel).
void AutoBattle_Update(void)
{
    struct ObjectEvent *follower = GetFollowerObject();
    struct ObjectEvent *foe;

    if (sFight.state == FIGHT_NONE)
        return;

    // Joined, but the controls are back and no battle came of it.
    if (sFight.join != JOIN_NONE || follower == NULL || !follower->heldMovementActive
     || (follower->invisible && sFight.state != FIGHT_RECALL))
    {
        AutoBattle_Finish();
        return;
    }

    UpdateTrailEnd();
    foe = GetFoe();

    switch (sFight.state)
    {
    case FIGHT_CALLED:
        // The arm stays up for a moment (StartThrowPose).
        if (gObjectEvents[gPlayerAvatar.objectEventId].movementActionId == MOVEMENT_ACTION_DELAY_16
         && !IsActionDone(GetPlayerObject()))
            break;
        sFight.state = FIGHT_RUN_OUT;
        // fallthrough
    case FIGHT_RUN_OUT:
        UpdateRunOut(follower, foe);
        break;
    case FIGHT_CLASH:
        UpdateClash(follower, foe);
        break;
    case FIGHT_DEFEATED:
        UpdateDefeated(foe);
        break;
    case FIGHT_RETURN:
        UpdateReturn(follower);
        break;
    case FIGHT_FACE_PLAYER:
    case FIGHT_RECALL:
        if (IsActionDone(follower))
        {
            ObjectEventClearHeldMovement(follower);
            sFight.state = FIGHT_NONE;
        }
        break;
    }
    if (sFight.state == FIGHT_NONE)
        ReleaseFoe();
    UpdateFollowerPriority(follower);
}
