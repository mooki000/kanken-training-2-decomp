#ifndef GAME_MENU_CONTROLLER_H
#define GAME_MENU_CONTROLLER_H

#include "game/animation.h"
#include "game/selection.h"
#include "game/transition_controller.h"
#include "game/scene_classes.h"

struct Tu441SecondaryController;

#ifdef __cplusplus
extern "C" {
#endif
/* [INFERENCE] Erased secondary update and state-accessor identities remain unknown. */
void tu441_update_secondary(struct WidgetSlot **controller);
signed char tu441_transition_active(const struct PairCollection *controller);
int func_00171e30(void);
void func_001c1080(struct ExamResultIconSlots *icons);
void func_0016337c(struct ExamScene *state, int current);
int func_00171d88(const struct W6ListController *owner, int index, int child_index);
void func_00171d40(struct W6ListController *owner, int index, int child_index, int text);
void func_00171db8(struct W6ListController *owner, int index, int child_index, float x, float y);
void func_001ea6d8(struct W11jVisualOwner *layout, int index, float x, float y);
void func_001a3978(struct TrainingScene *scene);
void func_001a3ee0(struct TrainingScene *scene);
void func_001a2fc4(struct TrainingScene *scene, int entered);
void func_001a2e6c(struct TrainingScene *state, int find_selected);
void func_001a7b54(struct MyKankenScene *scene);
void func_001a8048(struct MyKankenScene *scene);
void func_00171268(struct MyKankenScene *scene, int selection);
#ifdef __cplusplus
}
#endif

#endif
