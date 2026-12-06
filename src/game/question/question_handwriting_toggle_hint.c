#include "game/training_screen.h"

int func_001689c8(struct QuestionHandwritingScene *state)
{
    int result = func_0017710c(state->base.controls, state->control_index);
    if (result == 0) {
        func_00168dd0(state, 0);
        func_00178e98(state->base.controls, state->control_index);
    } else if (result == 1) {
        func_00168dd0(state, 1);
        func_00178e98(state->base.controls, state->control_index);
    }
    if (result != -1)
        func_0016dbc4(state->base.controller);
    return result;
}
