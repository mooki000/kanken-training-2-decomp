#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "game/w11_control.h"
#include "game/screen.h"
#include "game/functions.h"
#include "game/motion_screen.h"
#include "game/scene_classes.h"

#ifdef __cplusplus
extern "C" {
#endif
void func_0015fc3c(struct QuestionChoiceScene *controller);
void func_0015f8f0(struct QuestionChoiceScene *scene);
void func_00179a48(struct QuestionChoiceScene *scene, int active);
int func_0017a210(const struct AnimationState *state);
void func_0017a164(struct Screen *screen, int state);
#ifdef __cplusplus
}
#endif

#endif
