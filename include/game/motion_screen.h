#ifndef GAME_MOTION_SCREEN_H
#define GAME_MOTION_SCREEN_H
#include "game/list_controller.h"
#include "game/runtime.h"

#ifdef __cplusplus
extern "C" {
#endif
extern void func_0016cf80(struct W6ListController *screen, int index, const struct MotionKey *keys);
extern void func_0017457c(struct W6ListController *screen);
extern void func_001e96d4(struct W6ListController *screen, int index, const struct MotionKey *keys);
extern void func_001e9754(struct W6ListController *screen, int index,
                        float start, float finish, float duration);
#ifdef __cplusplus
}
#endif

#endif
