#include "game/controller_transitions.h"
#include "game/deferred_callback.h"
#include "game/playback_screen.h"
#include "game/runtime.h"
#include "game/screen.h"
#include "game/selection.h"

namespace {
struct ParamInit : ParameterValue {
    ParamInit(int v) { value = v; }
};
} // namespace

extern "C" {
extern const MemberCallback data_002188b8;
}

extern "C" void func_001e7db0(TransitionScreenW19G *state)
{
    func_0019eb48();
    ParameterValue *null_val = 0;
    /* ORIGINAL BUG: failed allocations from operator new are forwarded as null
     * pointers inside values[] to func_00175654 / func_001754d0 without returning early. */
    if (state->buttons) {
        ParameterValue *values[2];
        ParameterValue *a = new (data_002232d5) ParamInit(0);
        values[0] = a;
        ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[1] = v ? func_001757d0(v) : 0;
        func_00175654(state->buttons, values);
        ParameterValue **array = values;
        for (int i = 0; i < 2; ++i) {
            if (array[i]) {
                /* [INFERENCE] callee identity: inlined to mov r0, r0 by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(array[i]));
                array[i] = null_val;
            }
        }
    }
    if (state->selector) {
        ParameterValue *values[3];
        ParameterValue *a = new (data_002232d5) ParamInit(0);
        values[0] = a;
        a = new (data_002232d5) ParamInit(1);
        values[1] = a;
        ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[2] = v ? func_00175648(v) : 0;
        func_001754d0(state->selector, values);
        ParameterValue **array = values;
        for (int i = 0; i < 3; ++i) {
            if (array[i]) {
                /* [INFERENCE] callee identity: inlined to mov r0, r0 by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(array[i]));
                array[i] = null_val;
            }
        }
    }
    func_00186598();
    func_00177b10(state, data_002188b8);
}
