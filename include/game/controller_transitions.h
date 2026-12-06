#ifndef GAME_CONTROLLER_TRANSITIONS_H
#define GAME_CONTROLLER_TRANSITIONS_H

#include "game/animation.h"
#include "game/deferred_callback.h"
#include "game/scene_classes.h"
#include "game/selection.h"
#include "game/w11_control.h"

#ifdef __cplusplus
extern "C" {
extern int func_0019efd0(void);
extern void func_00176d98(void);
extern void func_00176b24(WidgetController *set);
extern void func_0017697c(Screen *set);
extern int func_00170234(int channel);
extern void func_0017433c(int channel, int duration);
extern void func_00175848(void);
extern int data_0023f028;
extern void func_001b6c90(MenuOptionGroup *resource);
extern void func_001b7e9c(MenuOptionGroup *resource);
extern Screen *func_001671d4(void);
extern void func_0017673c(AnimationState *set);
extern void func_0017a258(AnimationState *set, float width, float height);
extern void func_001e9944(W6ListController *controller);
}
#endif

#endif
