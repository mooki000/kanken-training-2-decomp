#include "game/selection.h"
#include "game/scene_lifecycle.h"

void func_0016c55c(struct AbilityDetourScene *state)
{
    func_00178e98(state->base.controls, 0);
    if (state->previous_modes[0] == 1 || state->previous_modes[0] == 2)
        func_00171000(state->objects, -1, 0.0f, 0.0f);
    if (state->modes[0] == 1) {
        func_00173d8c(state->base.handle_panel, 27);
        func_00171000(state->objects, 8, 0.0f, 0.0f);
    } else if (state->modes[0] == 2) {
        func_00173d8c(state->base.handle_panel, 28);
        func_00171000(state->objects, 9, 0.0f, 0.0f);
    }
}
