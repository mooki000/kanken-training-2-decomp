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

void QuestionHandwritingScene::onExit()
{
    if (func_00171e30() == 0 || func_00177124(7) != 0)
        return;
    func_00177084();
    func_00181b58(6);
    func_00168dbc();
    hide_lesson_audio(this);
    /* [INFERENCE] callee identity: inlined by armlink */
    /* [INFERENCE] callee identity: inlined by armlink; empty prompt-table teardown. */
    func_001acc18(prompts);
    if (controller != 0) {
        func_0016d4f8(controller);
        func_0016d310(controller);
    }
    switch (mode) {
    case 0: index = 7; break;
    case 1: index = 9; break;
    case 2: index = 8; break;
    case 3: index = 10; break;
    }
    func_00176e24(this);
    func_00176df4();
    func_00176dc8(index);
}
