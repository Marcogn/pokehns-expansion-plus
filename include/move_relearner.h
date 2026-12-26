#ifndef GUARD_MOVE_RELEARNER_H
#define GUARD_MOVE_RELEARNER_H

#include "constants/move_relearner.h"

void TeachMoveRelearnerMove(void);
void CB2_InitLearnMove(void);
void CB2_MoveRelearnerMain(void); // the screen on screen, see Menu_HasSlantLook
bool32 CanBoxMonRelearnAnyMove(struct BoxPokemon *boxMon);
bool32 CanBoxMonRelearnMoves(struct BoxPokemon *boxMon, enum MoveRelearnerStates state);
// Moves not known yet, regardless of the paid flags; moves holds MAX_RELEARNER_MOVES.
u32 GetBoxMonEggMoves(struct BoxPokemon *mon, u16 *moves);
u32 GetBoxMonTutorMoves(struct BoxPokemon *mon, u16 *moves);

extern enum MoveRelearnerStates gMoveRelearnerState;
extern enum RelearnMode gRelearnMode;

#endif //GUARD_MOVE_RELEARNER_H
