#include "game/animation.h"
#include "game/choice_screen.h"
#include "game/screen_operations.h"

void func_001e42fc(struct NameEditScene *state)
{
    switch (state->phases[state->mode]) {
    case 2:
        func_001770cc(state->base.controls, 0, 0);
        func_001770cc(state->base.controls, 1, 0);
        func_001770cc(state->base.controls, 2, 0);
        func_001770cc(state->base.controls, 3, 0);
        func_001770cc(state->base.controls, 4, 0);
        func_001770cc(state->base.controls, 5, 0);
        func_00181b68(7, 1, 1);
        state->phases[state->mode] = 3;
        state->initialized = 0;
        break;
    case 3:
        if (!func_00177124(7)) {
            func_001e403c(state);
            func_00181b68(7, 0, 1);
            state->phases[state->mode] = 4;
            state->initialized = 0;
        }
        break;
    case 4: {
        int active = func_00177124(7);
        if (!active)
            state->mode = active;
        break;
    }
    }
}
