#ifndef GAME_TRANSITION_CONTROLLER_H
#define GAME_TRANSITION_CONTROLLER_H

#include "game/selection_collections.h"

struct W6ListController;
struct W11jTransitionScreen {
    unsigned char reserved00[0x4c];
    struct W6ListController *animations;
    unsigned char reserved50[0x3c];
    struct PairCollection *group;
    int depth;
#ifndef __cplusplus
    int stages[];
#endif
};

#ifdef __cplusplus
extern "C" {
#endif
void func_00172c04(struct PairCollection *controller, int mode);
void func_00172c28(struct PairCollection *controller);
void func_00173f9c(struct PairCollection *controller, int paused);
void func_001b6788(struct PairCollection *controller, int mode);
void func_001a00f8(struct W11jTransitionScreen *screen);
void func_001a8048(struct W11jTransitionScreen *screen);
/* [INFERENCE] Candidate-only active-byte accessor identities are not recovered. */
int transition_active(const struct PairCollection *controller);
signed char r4040_transition_active(const struct PairCollection *controller);
#ifdef __cplusplus
}
#endif

#endif
