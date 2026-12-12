#ifndef GAME_SOUND_BASE_STATE_H
#define GAME_SOUND_BASE_STATE_H

#include <stdbool.h>
#include "game/functions.h"
#include "game/synchronization.h"

/* [INFERENCE] Player base initialized by 0016a068. Finalization signals the event
 * in sync, and the address-only destructor installs the base table in sync.vtable. */
struct BaseState {
    struct SynchronizationOwner sync;
    unsigned char registered;
    unsigned char started;
    unsigned char paused;
    unsigned char finished;
    unsigned char flag10;
    float scale_x;
    float scale_y;
    float value1c;
    float value20;
    float value24;
    float value28;
    unsigned char level;
    unsigned char reserved2d;
    bool front_bypass;  /* +0x2e, passed to Channel::SetFrontBypass at 001d5864. */
    float value30;
    unsigned char flag34;
    unsigned char flag35;
    float value38;
    float value3c;
    unsigned int value40;
};

#ifdef __cplusplus
extern "C" {
#endif
extern void func_0016a068(struct BaseState *state);
#ifdef __cplusplus
}
#endif

#endif
