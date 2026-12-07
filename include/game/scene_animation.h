#ifndef GAME_SCENE_ANIMATION_H
#define GAME_SCENE_ANIMATION_H

#include "game/animation.h"
#include "game/screen.h"

/* np007 and the accepted func_001409c0 agree on this resource prefix.
 * Scene objects and tracks are unified with ResourceEvent / DisplayBinding /
 * DisplayBindingTarget in game/screen.h (zero dual views). */
struct AnimationHeader {
    unsigned char reserved00[8];
    unsigned short frame_count;
};

#ifdef __cplusplus
extern "C" {
#endif
extern unsigned func_001409c0(const struct DisplayBindingTarget *resource);
extern void func_00135908(struct ResourceEvent *object, int index);
#ifdef __cplusplus
}
#endif

#endif
