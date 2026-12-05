#ifndef GAME_CHOICE_SCREEN_H
#define GAME_CHOICE_SCREEN_H
#include "game/screen.h"
#include "game/selection.h"

/* Unified Scene 14 (bss_0028f200) view; +0x4c is the unified component03
 * W6ListController singleton, and +0x90..+0xa7 is the 2-layer phase table
 * initialized in func_001e4494 and consumed by func_001e3f38/func_001e403c/func_001e42fc. */
struct W8ScreenState {
    unsigned char reserved00[0x14];
    struct W10DrawingInput *effects;
    unsigned char reserved18[0x34];
    struct W6ListController *choices;
    struct W8DisplaySet *display;
    struct Screen *buttons;
    struct W6Selector *first_resource;
    struct W6HandlePanel10 *second_resource;
    struct Screen *selector;
    struct Screen *other;
    unsigned char reserved68[0x28];
    int current;
    int phases[2];
    int previous_phases[2];
    unsigned elapsed;
    unsigned char reserveda8[8];
    int text_length;
    unsigned char reservedb4[0x0c];
    unsigned short text[25];
    unsigned char reservedf2[0x8e];
    struct DisplayObject *cursor;
};
#ifdef __cplusplus
extern "C" {
#endif
extern void func_001e403c(struct W8ScreenState *state);
extern void func_001e42fc(struct W8ScreenState *state);
#ifdef __cplusplus
}
#endif
#endif
