#include "game/training_screen.h"

int func_001689c8(struct L041InitializeScreen *state)
{
    int result = func_0017710c(state->controls, state->control_index);
    if (result == 0) {
        func_00168dd0(state, 0);
        func_00178e98(state->controls, state->control_index);
    } else if (result == 1) {
        func_00168dd0(state, 1);
        func_00178e98(state->controls, state->control_index);
    }
    if (result != -1)
        func_0016dbc4(state->drawing);
    return result;
}
