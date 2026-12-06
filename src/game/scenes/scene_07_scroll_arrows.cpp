#include "game/animation.h"
#include "game/menu_controller.h"

void func_0016337c(ExamScene *state, int current)
{
    float x = 0.0f;
    float y = 0.0f;
    int list;
    int stage = current ? state->stages[state->depth] : state->stages[0];
    if (stage == 2) {
        list = 2;
    } else {
        return;
    }
    func_00178fb0(state->controls, list, &x, &y);
    if (func_00174324(state->controls, 9)) {
        if (x <= 0.0f)
            func_00179600(state->controls, 9, 0);
    } else {
        if (x > 0.0f)
            func_00179600(state->controls, 9, 1);
    }
    if (func_00174324(state->controls, 10)) {
        if (x >= 1056.0f)
            func_00179600(state->controls, 10, 0);
    } else {
        if (x < 1056.0f)
            func_00179600(state->controls, 10, 1);
    }
}
