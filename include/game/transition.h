#ifndef GAME_TRANSITION_H
#define GAME_TRANSITION_H

#include "game/animation.h"
#include "game/deferred_callback.h"
#include "game/scene_classes.h"
#include "game/screen_operations.h"

#ifdef __cplusplus
extern "C" {
#endif
/* [INFERENCE] An erased next-scene index setter is possible; historical identity unknown. */
struct ExamScene *set_completion(struct ExamScene *state, int completion);
void func_00172e00(struct ExamScene *screen, int completion);
/* [INFERENCE] Erased base-class next-scene index setter used by the
 * MyKanken and Training fade-out helpers; historical identity unknown. */
struct ScreenResourceManager *set_scene_index(struct ScreenResourceManager *scene, int index);
void func_00171208(struct MyKankenScene *screen, int completion);
void func_00171994(struct TrainingScene *screen, int completion);
#ifdef __cplusplus
}
#endif

#endif
