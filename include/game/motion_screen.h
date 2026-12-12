#ifndef GAME_MOTION_SCREEN_H
#define GAME_MOTION_SCREEN_H
#include "game/list_controller.h"
#include "game/runtime.h"

/* [INFERENCE] func_001dfe88 copies two 0x18-byte keys by value for list 8.
 * This models the copied span, not the historical template boundaries. */
struct MotionKeyPair {
    struct MotionKey keys[2];
};

#ifdef __cplusplus
extern "C" {
#endif
extern const struct MotionKeyPair data_00218728;
extern void func_0016cf80(struct W6ListController *screen, int index, const struct MotionKey *keys);
extern bool func_00178fd4(const struct W6ListController *owner, int index);
extern void func_0017457c(struct W6ListController *screen);
extern void func_001e96d4(struct W6ListController *screen, int index, const struct MotionKey *keys);
extern void func_001e9754(struct W6ListController *screen, int index,
                        float start, float finish, float duration);
#ifdef __cplusplus
}
#endif

#endif
