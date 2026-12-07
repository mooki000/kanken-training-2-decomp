#include "game/playback_screen.h"
#include "game/scene_lifecycle.h"
#include "game/scene_parameters.h"
template <int Count>
static void release_parameters(ParameterValue *(&parameters)[Count]) {
    for (int i = 0; i < Count; ++i) {
        if (parameters[i]) {
            /* [INFERENCE] callee identity: empty parameter destructor inlined by armlink. */
            func_001852f4(func_001ef884(parameters[i]));
            parameters[i] = 0;
        }
    }
}
static void release_groups(ArrayOwner *(&groups)[2]) {
    for (int i = 0; i < 2; ++i) {
        if (groups[i]) {
            func_001852f4(func_001748b8(groups[i]));
            groups[i] = 0;
        }
    }
}
void AbilityDetourScene::onEnter() {
    func_0019eb48();
    objects = func_001c1f84();
    func_001c20d0(objects);
    /* ORIGINAL BUG: failed allocations (including W11PositionCommand) are forwarded as null parameters. */
    if (buttons) {
        ParameterValue *values[2];
        ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 3;
        values[0] = v;
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[1] = end ? func_001757d0(end) : 0;
        func_00175654(buttons, values);
        release_parameters(values);
    }
    if (selector) {
        ParameterValue *values[2];
        ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 0x6d;
        values[0] = v;
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[1] = end ? func_00172988(end) : 0;
        func_00172818(selector, values);
        release_parameters(values);
    }
    if (handle_panel) {
        ParameterValue *values[3];
        ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 0x1b;
        values[0] = v;
        v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 0x1c;
        values[1] = v;
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[2] = end ? func_0017280c(end) : 0;
        func_001725f4(handle_panel, values);
        release_parameters(values);
    }
    if (navigation) {
        ParameterValue *values[2];
        ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 6;
        values[0] = v;
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[1] = end ? func_00175648(end) : 0;
        func_001754d0(navigation, values);
        release_parameters(values);
    }
    if (controls) {
        ArrayOwner *groups[2];
        ArrayOwner *owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner) {
            void *storage = func_0019d788(sizeof(W11PositionCommand));
            W11BaseCommand *parameter;
            if (storage) {
                parameter = new (storage) W11PositionCommand(12, 0, 120.0f, -98.0f, 2.0f, 0x01000016);
            } else {
                parameter = 0;
            }
            owner = func_00174cc8(owner, 0, 1, parameter);
        }
        groups[0] = owner;
        ArrayOwner *end = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        groups[1] = end ? func_00174cb0(end) : 0;
        func_001748ec(controls, groups);
        release_groups(groups);
    }
    func_00186598();
    func_00177b10(this, data_00218668);
}
