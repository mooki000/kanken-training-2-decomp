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

/* Keeping the exit path in its own helper preserves the destructor prologue. */
static void exit_question_choice(QuestionChoiceScene *scene)
{
    if (func_00177124(7))
        return;
    func_00177084();
    func_00181b58(7);
    close_overlay(scene);
    /* [INFERENCE] callee identity: inlined by armlink; empty prompt-table
     * teardown, as in QuestionHandwritingScene::~QuestionHandwritingScene. */
    func_001acc18(scene->prompts);
    switch (scene->selection) {
    case 0: scene->index = 7; break;
    case 1: scene->index = 9; break;
    case 2: scene->index = 8; break;
    case 3: scene->index = 10; break;
    }
    func_00176e24(scene);
    func_00176df4();
    func_00176dc8(scene->index);
}

QuestionChoiceScene::~QuestionChoiceScene()
{
    exit_question_choice(this);
}
