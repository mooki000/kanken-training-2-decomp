#include "game/menu_controller.h"

void func_001a2e6c(struct TrainingScene *state, int find_selected)
{
    int selection;
    if (!find_selected) {
        selection = func_001795bc();
        state->selection = selection;
    } else {
        for (selection = 0; selection < 12; ++selection)
            if (func_00174160(state->base.controls, 1, selection) == 1)
                break;
        if (selection == 12)
            return;
    }
    func_00166f1c(state->base.numbers, 3, 0);
    if (selection == -1) {
        func_00174210(state->base.selector, 29);
    } else if (selection == 1 || selection == 3) {
        func_00174210(state->base.selector, 31);
        func_001741f8(state->base.numbers, 3, -53.0f, 96.0f);
        func_0017a034(state->base.numbers, 3, selection);
    } else if (selection == 11) {
        func_00174210(state->base.selector, 32);
        func_001741f8(state->base.numbers, 3, -57.0f, 96.0f);
        func_0017a034(state->base.numbers, 3, selection);
    } else {
        func_00174210(state->base.selector, 30);
        func_001741f8(state->base.numbers, 3, -62.0f, 96.0f);
        func_0017a034(state->base.numbers, 3, selection);
    }
}
