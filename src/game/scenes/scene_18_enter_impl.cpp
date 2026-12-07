#include "game/scene_parameters.h"

template <int Count>
static void release_parameters(ParameterValue *(&parameters)[Count])
{
    for (int i = 0; i < Count; ++i) {
        if (parameters[i]) {
            /* [INFERENCE] callee identity: inlined by armlink; trivial
             * parameter finalization, as in the matching playback unit. */
            func_001852f4(func_001ef884(parameters[i]));
            parameters[i] = 0;
        }
    }
}

void DevStub18Scene::onEnter()
{
    func_0019eb48();
    /* ORIGINAL BUG: failed allocations are forwarded as null parameters. */
    if (buttons) {
        ParameterValue *values[2];
        values[0] = new (data_002232d5) ParameterSelection(0);
        ParameterValue *parameter = new (data_002232d5) ParameterValue;
        values[1] = parameter ? func_001757d0(parameter) : 0;
        func_00175654(buttons, values);
        release_parameters(values);
    }
    if (navigation) {
        ParameterValue *values[3];
        values[0] = new (data_002232d5) ParameterSequence(0);
        values[1] = new (data_002232d5) ParameterSequence(1);
        ParameterValue *parameter = new (data_002232d5) ParameterValue;
        values[2] = parameter ? func_00175648(parameter) : 0;
        func_001754d0(navigation, values);
        release_parameters(values);
    }
    if (message)
        func_001757dc(message);
    func_00186598();
    func_00177b10(this, data_00218888);
}
