#include "game/scene_parameters.h"

template <int Count>
static void release_parameters(ParameterValue *(&parameters)[Count])
{
    for (int i = 0; i < Count; ++i) {
        ParameterValue *parameter = parameters[i];
        if (parameter) {
            /* [INFERENCE] callee identity: inlined by armlink; trivial
             * parameter finalization, as in the matching playback unit. */
            func_001852f4(func_001ef884(parameter));
            parameters[i] = 0;
        }
    }
}

void TitleSplashScene::onEnter()
{
    func_0019eb48();
    first_options = func_001b6bf4();
    second_options = func_001b7e00();
    func_001b6d2c(first_options);
    func_001b7f38(second_options);
    /* ORIGINAL BUG: failed allocations are forwarded as null parameters. */
    if (buttons) {
        ParameterValue *values[3];
        values[0] = new (data_002232d5) ParameterSelection(19);
        values[1] = new (data_002232d5) ParameterSelection(21);
        ParameterValue *parameter = new (data_002232d5) ParameterValue;
        values[2] = parameter ? func_001757d0(parameter) : 0;
        func_00175654(buttons, values);
        release_parameters(values);
    }
    if (navigation) {
        ParameterValue *values[3];
        values[0] = new (data_002232d5) ParameterSequence(24);
        values[1] = new (data_002232d5) ParameterSequence(26);
        ParameterValue *parameter = new (data_002232d5) ParameterValue;
        values[2] = parameter ? func_00175648(parameter) : 0;
        func_001754d0(navigation, values);
        release_parameters(values);
    }
    func_00186598();
    func_00177b10(this, data_002184b8);
}
