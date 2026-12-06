#ifndef GAME_SOUND_BASE_STATE_H
#define GAME_SOUND_BASE_STATE_H

#include "game/functions.h"

/* [INFERENCE] Shared audio voice/channel base state initialized by func_0016a068
 * and embedded at offset 0 of VoiceState001d57e4 (func_001d57e4). */
struct BaseState {
    unsigned char reserved00[0x0c];
    unsigned char flag0c;
    unsigned char flag0d;
    unsigned char flag0e;
    unsigned char flag0f;
    unsigned char flag10;
    float scale_x;
    float scale_y;
    float value1c;
    float value20;
    float value24;
    float value28;
    unsigned char level;
    unsigned char reserved2d;
    unsigned char flag2e;
    float value30;
    unsigned char flag34;
    unsigned char flag35;
    float value38;
    float value3c;
    unsigned int value40;
};

struct VoiceState001d57e4 {
    struct BaseState base;
    unsigned char reserved44[0x18];
    unsigned char flag5c;
    unsigned char flag5d;
    unsigned char flag5e;
    signed char flag5f;
    float value60;
    unsigned int field64;
    unsigned int field68;
    int field6c;
    unsigned char reserved70[8];
    struct TimingState timing;
    float value88;
    unsigned char reserved8c[5];
    unsigned char flag91;
    unsigned char flag92;
    unsigned char flag93;
    unsigned char flag94;
    unsigned char flag95;
    unsigned char reserved96[6];
    unsigned int field9c;
    unsigned char flaga0;
    unsigned char flaga1;
    unsigned char flaga2;
    unsigned char flaga3;
};

#ifdef __cplusplus
extern "C" {
#endif
extern void func_0016a068(struct BaseState *state);
extern void func_001d57e4(struct VoiceState001d57e4 *self);
#ifdef __cplusplus
}
#endif

#endif
