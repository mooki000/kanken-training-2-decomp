#ifndef GAME_DISPLAY_UPDATE_H
#define GAME_DISPLAY_UPDATE_H
#include "game/functions.h"
#include "game/resource_runtime.h"
#include "game/screen.h"
#include "game/selection_components.h"

/* Scene per-frame update helpers operate on the unified ScreenResourceManager
 * and its canonical 0x4c / 0x50 / 0x6c vector elements declared in
 * resource_runtime.h and screen.h. */
#ifdef __cplusplus
extern "C" {
#endif
extern void func_001b4310(struct AnimationState *component);
extern void func_001ad7a0(struct Component001ad7a0 *component);
extern void func_001b6098(struct W24ExtendedWidgetScreen *component);
extern void func_001b4d58(struct SoundResourceCache *component);
extern int func_001b6604(struct PairCollection *group);
extern void func_001ebb14(struct ScreenResourceManager *manager, struct DisplayResource4c *entry);
extern void func_001eb95c(struct ScreenResourceManager *manager, struct DisplayResource50 *entry);
#ifdef __cplusplus
}
#endif
#endif
