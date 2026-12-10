#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "game/w11_control.h"
#include "game/screen.h"
#include "game/functions.h"
#include "game/motion_screen.h"
#include "game/scene_classes.h"
#include "game/selection_collections.h"

#ifdef __cplusplus
extern "C" {
#endif
void func_0015fc3c(struct QuestionChoiceScene *controller);
void func_0015f8f0(struct QuestionChoiceScene *scene);
void func_00179a48(struct QuestionChoiceScene *scene, int active);
/* [INFERENCE] Answer-button handler (mode 0 = confirm, 1 = alternate). */
void func_001799b4(struct QuestionChoiceScene *scene, int mode);
/* [INFERENCE] Answer display refresh (twin of QuestionHandwritingScene's func_00168a4c). */
void func_0017775c(struct QuestionChoiceScene *scene, int visible, int update);
/* [INFERENCE] Hint/answer text controller: shows the current item's prompt and,
 * when `reset` is set, rebuilds the counters, answer characters and choices. */
void func_00179ad8(struct QuestionChoiceScene *scene, int reset);
void func_0015feb4(struct QuestionChoiceScene *scene);
void func_00160014(struct QuestionChoiceScene *scene);
int func_0017a210(const struct AnimationState *state);
#ifdef __cplusplus
}
#endif

#endif
