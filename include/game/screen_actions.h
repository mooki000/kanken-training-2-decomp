#ifndef GAME_SCREEN_ACTIONS_H
#define GAME_SCREEN_ACTIONS_H
#include "game/screen.h"

/* [INFERENCE] Partial action-owner and sentinel-terminated action records.
 * WidgetPosition retains the independent s0/s1 value-argument contract. The
 * owner view's +0x210 word is UserSetupScene::slots19, the nineteen-slot owner
 * returned by getter 0x001c37b8; the helpers receive its handles array. */
struct ScreenAction { int index; struct WidgetPosition position; };
struct ScreenActionOwner {
    unsigned char reserved00[0xee];
    unsigned char flags;
    unsigned char reservedef[0x210 - 0xef];
    struct UserSetupTopSlots *top_slots;
};
#ifdef __cplusplus
extern "C" {
#endif
void func_0016c358(struct AssetSlot *const *slots, int index, int active,
                   struct WidgetPosition position);
void func_001c3988(struct AssetSlot *const *slots, int index, int value);
void func_0016c0f8(struct ScreenActionOwner *owner, const struct ScreenAction *action);
#ifdef __cplusplus
}
#endif
#endif
