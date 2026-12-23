#ifndef GUARD_RUN_LOOP_H
#define GUARD_RUN_LOOP_H

// MOVEMENT_TYPE_RUN_LOOP: an NPC or a Pokémon that runs round and round a map
// (docs/plans/side-quests-2.md). Its loop and when it runs: src/run_loop.c.
enum Direction RunLoop_GetNextDirection(const struct ObjectEvent *objectEvent);
void RunLoop_OnStepDone(struct ObjectEvent *objectEvent);
bool32 RunLoop_IsPlayerInTheWay(const struct ObjectEvent *objectEvent, enum Direction direction);
void RunLoop_Update(void);

#endif // GUARD_RUN_LOOP_H
