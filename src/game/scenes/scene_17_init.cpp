#include "game/controller_transitions.h"
#include "game/playback_screen.h"
#include "game/scene_lifecycle.h"
#include "game/screen_operations.h"

static void set_selection(AbilityDetourScene *state, int index)
{
    state->stack_index = index;
}

struct DetourActivation {
    int selection, mode;
    DetourActivation() : selection(1), mode(4) {}
};

static void activate(AbilityDetourScene *state, DetourActivation activation)
{
    state->modes[1] = activation.mode;
    set_selection(state, activation.selection);
}

static void reset_modes(AbilityDetourScene *state)
{
    activate(state, DetourActivation());
    state->previous_modes[0] = state->modes[0];
    state->modes[0] = 1;
    state->previous_modes[0] = -1;
    state->previous_modes[1] = -1;
}

void AbilityDetourScene::onInit()
{
    if (func_0019efd0() != 0)
        return;
    func_00176d98();
    reset_modes(this);
    elapsed = 0.0f;
    selected = -1;
    func_001c2020(objects);
    if (buttons)
        func_00176b24(buttons);
    if (selector) {
        /* [INFERENCE] callee identity: inlined by armlink. */
        func_00174480(selector);
        func_00174210(selector, 0x6d);
    }
    /* [INFERENCE] callee identity: inlined by armlink. */
    if (handle_panel)
        func_00174480(handle_panel);
    if (navigation)
        func_0017697c(navigation);
    if (controls) {
        func_001e9944(controls);
        func_00179600(controls, 0, 1);
    }
    func_0016c55c(this);
    if (func_00172994(0) != 0x01000002)
        func_0017abf8(0, 0x01000002);
    func_00177b10(this, data_00218670);
    func_00175848();
}
