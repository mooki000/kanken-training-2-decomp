#include "game/functions.h"
#include "game/scene_classes.h"
#include "game/screen_transition.h"
#include "game/selection.h"
#include "game/transition_controller.h"

/* [INFERENCE] Not yet matched: the exam scene's primary-depth step and its
 * selection reset helper. */
extern "C" void func_00163770(ExamScene *scene);
extern "C" void func_00178154(ExamScene *scene, int value);

static void set_stage(ExamScene *scene, int stage)
{
    scene->stages[scene->depth] = stage;
}

static void step_submode(ExamScene *scene)
{
    switch (scene->stages[1]) {
    case 0x10:
        func_00181b68(7, 1, 1);
        set_stage(scene, 0x11);
        break;
    case 0x11:
        if (func_00177124(7) == 0) {
            scene->selected = -1;
            func_00178154(scene, 0);
            func_00181b68(7, 0, 1);
            set_stage(scene, 0x12);
        }
        break;
    case 0x12: {
        int state = func_00177124(7);
        if (state == 0)
            scene->depth = state;
        break;
    }
    }
}

/* [INFERENCE] ExamScene::onSubUpdate (vtable slot[6]): dispatches on the
 * current depth. */
void ExamScene::onSubUpdate()
{
    switch (depth) {
    case 0:
        func_00163770(this);
        break;
    case 1:
        step_submode(this);
        break;
    case 2:
        func_001a00f8(this);
        break;
    }
}
