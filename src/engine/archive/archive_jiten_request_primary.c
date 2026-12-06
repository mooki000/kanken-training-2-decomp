#include "game/command_state.h"
#include "game/messages.h"

void func_001772dc(struct W11TextResource *state, int value)
{
    if (state->state != 2) {
        func_00181a4c(15, 0, 0, value, 4);
        func_00186598();
        state->state = 1;
    }
}
