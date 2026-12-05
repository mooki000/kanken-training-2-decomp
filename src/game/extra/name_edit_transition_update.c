#include "game/animation.h"
#include "game/choice_screen.h"
#include "game/screen_operations.h"

void func_001e42fc(struct W8ScreenState *state)
{
    switch (state->phases[state->current]) {
    case 2:
        func_001770cc(state->choices, 0, 0);
        func_001770cc(state->choices, 1, 0);
        func_001770cc(state->choices, 2, 0);
        func_001770cc(state->choices, 3, 0);
        func_001770cc(state->choices, 4, 0);
        func_001770cc(state->choices, 5, 0);
        func_00181b68(7, 1, 1);
        state->phases[state->current] = 3;
        state->elapsed = 0;
        break;
    case 3:
        if (!func_00177124(7)) {
            func_001e403c(state);
            func_00181b68(7, 0, 1);
            state->phases[state->current] = 4;
            state->elapsed = 0;
        }
        break;
    case 4: {
        int active = func_00177124(7);
        if (!active)
            state->current = active;
        break;
    }
    }
}
