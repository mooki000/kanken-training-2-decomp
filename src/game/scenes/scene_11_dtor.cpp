#include "game/functions.h"
#include "game/training_screen.h"
#include "game/scene_lifecycle.h"

static void hide_lesson_audio(QuestionHandwritingScene *state)
{
    if (state->audio_phase != 0) {
        func_00169018(state, 0);
        state->audio_phase = 0;
    }
}

static __forceinline void exit_question_handwriting(QuestionHandwritingScene *scene)
{
    if (func_00171e30() == 0 || func_00177124(7) != 0)
        return;
    func_00177084();
    func_00181b58(6);
    func_00168dbc();
    hide_lesson_audio(scene);
    /* [INFERENCE] callee identity: inlined by armlink; empty prompt-table teardown. */
    func_001acc18(scene->prompts);
    if (scene->controller != 0) {
        func_0016d4f8(scene->controller);
        func_0016d310(scene->controller);
    }
    switch (scene->mode) {
    case 0: scene->index = 7; break;
    case 1: scene->index = 9; break;
    case 2: scene->index = 8; break;
    case 3: scene->index = 10; break;
    }
    func_00176e24(scene);
    func_00176df4();
    func_00176dc8(scene->index);
}

QuestionHandwritingScene::~QuestionHandwritingScene()
{
    exit_question_handwriting(this);
}
