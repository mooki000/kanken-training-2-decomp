#include "game/category_progress.h"
#include "game/controller_transitions.h"
#include "game/functions.h"
#include "game/screen.h"
#include "game/selection.h"

void func_001ed2cc(struct RecordScene *state)
{
    func_00166f1c(state->base.numbers, 5, 0);
    func_00166f1c(state->base.numbers, 6, 0);
    switch (state->category) {
    case 1:
    case 3:
        func_001741f8(state->base.numbers, 5, -53.0f, 96.0f);
        func_001741f8(state->base.numbers, 6, 37.0f, -97.0f);
        func_00174210(state->base.selector, 116);
        break;
    case 11:
        func_001741f8(state->base.numbers, 5, -57.0f, 96.0f);
        func_001741f8(state->base.numbers, 6, 32.0f, -97.0f);
        func_00174210(state->base.selector, 117);
        break;
    default:
        func_001741f8(state->base.numbers, 5, -63.0f, 96.0f);
        func_001741f8(state->base.numbers, 6, 28.0f, -97.0f);
        func_00174210(state->base.selector, 115);
        break;
    }
    func_0017a034(state->base.numbers, 5, state->category);
    func_0017a034(state->base.numbers, 6, state->category);
    if (state->category >= 11)
        func_001780c4(state->base.controls, 3, 1, 0);
    else
        func_001780c4(state->base.controls, 3, 1, 1);
    if (state->category <= 0)
        func_001780c4(state->base.controls, 3, 2, 0);
    else
        func_001780c4(state->base.controls, 3, 2, 1);
}
