#ifndef GAME_SCREEN_ACTIONS_H
#define GAME_SCREEN_ACTIONS_H
#include "game/screen.h"

/* [INFERENCE] Sentinel-terminated action records applied to UserSetupScene's
 * nineteen-slot owner (UserSetupScene::slots19, returned by getter 0x001c37b8);
 * the helpers receive its handles array. WidgetPosition retains the independent
 * s0/s1 value-argument contract. */
struct ScreenAction { int index; struct WidgetPosition position; };
struct UserSetupScene;
#ifdef __cplusplus
extern "C" {
#endif
void func_0016c358(struct AssetSlot *const *slots, int index, int active,
                   struct WidgetPosition position);
void func_001c3988(struct AssetSlot *const *slots, int index, int value);
void func_0016c0f8(struct UserSetupScene *scene, const struct ScreenAction *action);
#ifdef __cplusplus
}
#endif
#endif
