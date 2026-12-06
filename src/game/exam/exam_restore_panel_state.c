#include "game/scene_classes.h"
#include "game/selection.h"

void func_001732b4(struct ExamScene *state)
{
    int resource = state->resource;
    if (resource == 19) {
        func_00174210(state->base.selector, 19);
    } else if (resource == 24) {
        func_00174210(state->base.selector, 24);
    } else {
        func_00174210(state->base.selector, resource);
        if (state->first != -1) {
            func_001741f8(state->base.numbers, state->first,
                           state->first_position[0], state->first_position[1]);
            func_0017a034(state->base.numbers, state->first, state->first_value);
        }
        if (state->second != -1) {
            func_001741f8(state->base.numbers, state->second,
                           state->second_position[0], state->second_position[1]);
            func_0017a034(state->base.numbers, state->second, state->second_value);
        }
    }
}
