#include "game/controller_transitions.h"
#include "game/functions.h"
#include "game/scene_classes.h"
#include "game/screen.h"
#include "game/selection.h"

void func_001a79fc(struct MyKankenScene *state, int find_selected)
{
    int selection;
    if (!find_selected) {
        selection = func_001795bc();
        state->selection = selection;
    } else {
        for (selection = 0; selection < 12; ++selection)
            if (func_00174160(state->base.controls, 0, selection) == 1)
                break;
        if (selection == 12)
            return;
    }
    func_00166f1c(state->base.numbers, 0, 0);
    if (selection == -1) {
        func_00174210(state->base.selector, 68);
    } else if (selection == 1 || selection == 3) {
        func_00174210(state->base.selector, 71);
        func_001741f8(state->base.numbers, 0, -53.0f, 96.0f);
        func_0017a034(state->base.numbers, 0, selection);
    } else if (selection == 11) {
        func_00174210(state->base.selector, 72);
        func_001741f8(state->base.numbers, 0, -57.0f, 96.0f);
        func_0017a034(state->base.numbers, 0, selection);
    } else {
        func_00174210(state->base.selector, 70);
        func_001741f8(state->base.numbers, 0, -62.0f, 96.0f);
        func_0017a034(state->base.numbers, 0, selection);
    }
}
