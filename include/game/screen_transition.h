#ifndef GAME_SCREEN_TRANSITION_H
#define GAME_SCREEN_TRANSITION_H

#include "game/animation.h"
#include "game/deferred_callback.h"
#include "game/category_progress.h"
#include "game/scene_classes.h"

#ifdef __cplusplus
extern "C" {
#endif
extern void func_0017433c(int channel, int duration);
extern void func_00181b68(int index, int first, int second);
extern void func_00172d48(int index);
extern void func_00166700(struct RecordScene *state, int mode);
#ifdef __cplusplus
}
#endif

/* [INFERENCE] Fixed-stride animation prefix, distinct from ScreenTransition. */
struct ScreenAnimation {
    int mode;
    unsigned char reserved04[0x1c];
    const struct NameTable *table;
    unsigned char reserved24[0x10];
    struct BoundDisplayObject *objects[5];
    unsigned char reserved48[0xc];
};
struct TransitionScene {
    unsigned char reserved00[0x18];
#ifndef __cplusplus
    struct ScreenAnimation animations[];
#endif
};
#ifdef __cplusplus
extern "C" {
#endif
extern void func_0016f39c(struct TransitionScene *scene, int index);
extern void func_0016f3a0(struct TransitionScene *scene, int index);
extern void func_0016f534(struct BoundDisplayObject *object, int index, float duration);
extern void func_0016fc1c(struct MainMenuScene *screen, int state, int flags, int transition);
extern void func_0016fa58(struct MainMenuScene *screen, int enabled);
extern void func_001b06a4(struct MainMenuScene *screen);
#ifdef __cplusplus
}
#endif

#endif
