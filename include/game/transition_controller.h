#ifndef GAME_TRANSITION_CONTROLLER_H
#define GAME_TRANSITION_CONTROLLER_H

#include "game/selection_collections.h"

struct W6ListController;

#ifdef __cplusplus
extern "C" {
#endif
void func_001729e4(struct PairCollection *controller);
void func_00172c04(struct PairCollection *controller, int mode);
void func_00172c28(struct PairCollection *controller);
void func_00173f9c(struct PairCollection *controller, int paused);
void func_001b6788(struct PairCollection *controller, int mode);
/* [INFERENCE] Candidate-only active-byte accessor identities are not recovered. */
int transition_active(const struct PairCollection *controller);
signed char r4040_transition_active(const struct PairCollection *controller);
#ifdef __cplusplus
}
#endif

#endif
