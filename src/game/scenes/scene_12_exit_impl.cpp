#include "game/functions.h"
#include "game/controller.h"
#include "game/scene_lifecycle.h"

static void close_overlay(QuestionChoiceScene *scene)
{
    if (scene->overlay_active) {
        func_00179a48(scene, 0);
        scene->overlay_active = 0;
    }
}

void QuestionChoiceScene::onExit()
{
    if (!func_00177124(7)) {
        func_00177084();
        func_00181b58(7);
        close_overlay(this);
        /* [INFERENCE] callee identity: inlined by armlink; transient-object cleanup. */
        release_choice_transient(transient);
        switch (selection) {
        case 0: index = 7; break;
        case 1: index = 9; break;
        case 2: index = 8; break;
        case 3: index = 10; break;
        }
        func_00176e24(this);
        func_00176df4();
        func_00176dc8(index);
    }
}
