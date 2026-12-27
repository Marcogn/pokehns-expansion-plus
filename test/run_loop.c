#include "global.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "run_loop.h"
#include "test/test.h"
#include "constants/event_objects.h"

static void PutOn(struct ObjectEvent *object, s32 x, s32 y)
{
    object->active = TRUE;
    object->currentCoords.x = object->previousCoords.x = x;
    object->currentCoords.y = object->previousCoords.y = y;
}

TEST("Park runner and Tauros: they wait for the player and the follower, not for who else is on the way")
{
    struct ObjectEvent *runner = &gObjectEvents[0], *player = &gObjectEvents[1], *follower = &gObjectEvents[2];
    u32 savedPlayer = gPlayerAvatar.objectEventId;
    bool32 clear, byPlayer, byPlayerLeaving, byFollower, byFollowerLeaving, inBall, bySomebody;

    memset(gObjectEvents, 0, sizeof(struct ObjectEvent) * OBJECT_EVENTS_COUNT);
    gPlayerAvatar.objectEventId = 1;
    follower->localId = OBJ_EVENT_ID_FOLLOWER;
    PutOn(runner, 20, 20);
    PutOn(player, 30, 20);
    PutOn(follower, 31, 20);
    clear = !RunLoop_IsPlayerInTheWay(runner, DIR_EAST);

    PutOn(player, 21, 20);
    byPlayer = RunLoop_IsPlayerInTheWay(runner, DIR_EAST);
    player->currentCoords.y = 21; // still stepping off the tile
    byPlayerLeaving = RunLoop_IsPlayerInTheWay(runner, DIR_EAST);

    PutOn(player, 21, 21);
    PutOn(follower, 21, 20);
    byFollower = RunLoop_IsPlayerInTheWay(runner, DIR_EAST);
    follower->invisible = TRUE;
    inBall = !RunLoop_IsPlayerInTheWay(runner, DIR_EAST);
    follower->invisible = FALSE;
    follower->currentCoords.y = 21;
    byFollowerLeaving = RunLoop_IsPlayerInTheWay(runner, DIR_EAST);

    PutOn(follower, 21, 20);
    follower->localId = 5;
    bySomebody = RunLoop_IsPlayerInTheWay(runner, DIR_EAST);

    memset(gObjectEvents, 0, sizeof(struct ObjectEvent) * OBJECT_EVENTS_COUNT);
    gPlayerAvatar.objectEventId = savedPlayer;

    EXPECT(clear);
    EXPECT(byPlayer);
    EXPECT(byPlayerLeaving);
    EXPECT(byFollower);
    EXPECT(byFollowerLeaving);
    EXPECT(inBall);
    EXPECT(!bySomebody);
}
