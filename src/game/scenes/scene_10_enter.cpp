#include "game/command_state.h"
#include "game/deferred_callback.h"
#include "game/display_groups.h"
#include "game/notification.h"
#include "game/playback_screen.h"
#include "game/runtime.h"
#include "game/scene_classes.h"
#include "game/scene_enter_decls.h"
#include "game/scene_lifecycle.h"
#include "game/scene_parameters.h"
#include "game/screen.h"
#include "game/selection.h"

template <typename T, int N>
static void release_parameters(T *(&values)[N])
{
    for (int i = 0; i < N; ++i) {
        if (values[i]) {
            /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
            func_001852f4(func_001ef884(values[i]));
            values[i] = 0;
        }
    }
}

void AbilityIntroScene::onEnter()
{
    func_0019eb48();
    objects = func_001c1f84();
    func_001c20d0(objects);
    switch (func_00175838()) {
    case 1:
        flow_mode = 1;
        break;
    case 6:
        flow_mode = (flow_mode != 0) ? 3 : 2;
        break;
    case 8:
        flow_mode = 0;
        break;
    }
    /* ORIGINAL BUG: failed allocations from operator new / W11PositionCommand are forwarded as null
     * pointers inside the parameter arrays to component setup functions without returning early. */
    if (buttons) {
        ParameterValue *values[2];
        values[0] = new (data_002232d5) ParameterSelection(3);
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[1] = end ? func_001757d0(end) : 0;
        func_00175654(buttons, values);
        release_parameters(values);
    }
    if (selector) {
        ParameterValue *values[4];
        values[0] = new (data_002232d5) ParameterSelection(106);
        values[1] = new (data_002232d5) ParameterSelection(107);
        values[2] = new (data_002232d5) ParameterSelection(108);
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[3] = end ? func_00172988(end) : 0;
        func_00172818(selector, values);
        ParameterValue **arr = values;
        for (int i = 0; i < 4; ++i) {
            if (arr[i]) {
                /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(arr[i]));
                arr[i] = 0;
            }
        }
    }
    if (handle_panel) {
        ParameterValue *values[17];
        ParameterValue *v;
        values[0] = new (data_002232d5) ParameterSelection(11);
        values[1] = new (data_002232d5) ParameterSelection(12);
        values[2] = new (data_002232d5) ParameterSelection(13);
        values[3] = new (data_002232d5) ParameterSelection(14);
        v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 15;
        values[4] = v;
        v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 16;
        values[5] = v;
        v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 17;
        values[6] = v;
        v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 18;
        values[7] = v;
        values[8] = new (data_002232d5) ParameterSelection(19);
        values[9] = new (data_002232d5) ParameterSelection(20);
        values[10] = new (data_002232d5) ParameterSelection(21);
        values[11] = new (data_002232d5) ParameterSelection(22);
        values[12] = new (data_002232d5) ParameterSelection(23);
        values[13] = new (data_002232d5) ParameterSelection(24);
        values[14] = new (data_002232d5) ParameterSelection(25);
        values[15] = new (data_002232d5) ParameterSelection(26);
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[16] = end ? func_0017280c(end) : 0;
        func_001725f4(handle_panel, values);
        for (int i = 0; i < 17; ++i) {
            if (values[i]) {
                /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(values[i]));
                values[i] = 0;
            }
        }
    }
    if (navigation) {
        ParameterValue *values[2];
        values[0] = new (data_002232d5) ParameterSequence(6);
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[1] = end ? func_00175648(end) : 0;
        func_001754d0(navigation, values);
        for (int i = 0; i < 2; ++i) {
            if (values[i]) {
                /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(values[i]));
                values[i] = 0;
            }
        }
    }
    if (scalar) {
        ParameterValue *values[2];
        values[0] = new (data_002232d5) ParameterSelection(3);
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[1] = end ? func_001725e8(end) : 0;
        func_0017245c(scalar, values);
        for (int i = 0; i < 2; ++i) {
            if (values[i]) {
                /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(values[i]));
                values[i] = 0;
            }
        }
    }
    if (optional_panel) {
        ParameterValue *values[4];
        values[0] = new (data_002232d5) ParameterSelection(5);
        values[1] = new (data_002232d5) ParameterSelection(6);
        values[2] = new (data_002232d5) ParameterSelection(7);
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[3] = end ? func_00172450(end) : 0;
        func_001721e4(optional_panel, values);
        for (int i = 0; i < 4; ++i) {
            if (values[i]) {
                /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(values[i]));
                values[i] = 0;
            }
        }
    }
    if (numbers) {
        ParameterRecord *values[4];
        ParameterRecord *rec = static_cast<ParameterRecord *>(::operator new(sizeof(ParameterRecord), data_002232d5));
        values[0] = rec ? func_00175114(rec, 1, -1, 0, 4, 108.0f, -18.0f, 2.0f) : 0;
        rec = static_cast<ParameterRecord *>(::operator new(sizeof(ParameterRecord), data_002232d5));
        values[1] = rec ? func_00175114(rec, 0, 0, 32, 4, 50.0f, 22.0f, 2.0f) : 0;
        rec = static_cast<ParameterRecord *>(::operator new(sizeof(ParameterRecord), data_002232d5));
        values[2] = rec ? func_00175114(rec, 0, 0, 32, 4, 114.0f, 22.0f, 2.0f) : 0;
        ParameterRecord *end = static_cast<ParameterRecord *>(::operator new(sizeof(ParameterRecord), data_002232d5));
        values[3] = end ? func_00175108(end) : 0;
        func_00174f20(numbers, values);
        for (int i = 0; i < 4; ++i) {
            if (values[i]) {
                /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(values[i]));
                values[i] = 0;
            }
        }
    }
    if (display) {
        VectorParameter *values[2];
        VectorParameter *vec = static_cast<VectorParameter *>(::operator new(sizeof(VectorParameter), data_002232d5));
        values[0] = vec ? func_00174f04(vec, func_00172008(-1), 528, 4, -100.0f, 61.0f, 2.0f) : 0;
        vec = static_cast<VectorParameter *>(::operator new(sizeof(VectorParameter), data_002232d5));
        values[1] = vec ? func_00174ef8(vec) : 0;
        func_00174df0(display, values);
        for (int i = 0; i < 2; ++i) {
            if (values[i]) {
                /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(values[i]));
                values[i] = 0;
            }
        }
    }
    if (controls) {
        ArrayOwner *values[2];
        ArrayOwner *owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        ArrayOwner *first = owner;
        if (owner) {
            W11PositionCommand *r2 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11PositionCommand *c2;
            if (r2) c2 = new (r2) W11PositionCommand(113, 2, 0.0f, -37.0f, 2.0f, 0x01000016u); else c2 = 0;
            W11PositionCommand *r1 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11PositionCommand *c1 = r1 ? new (r1) W11PositionCommand(12, 1, 120.0f, -98.0f, 2.0f, 0x01000016u) : r1;
            W11PositionCommand *r0 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11PositionCommand *c0 = r0 ? new (r0) W11PositionCommand(3, 0, 120.0f, -98.0f, 2.0f, 0x01000017u) : 0;
            first = func_00174cc8(owner, 0, 3, c0, c1, c2);
        }
        values[0] = first;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        values[1] = owner ? func_00174cb0(owner) : 0;
        func_001748ec(controls, values);
        ArrayOwner **arr = values;
        for (int i = 0; i < 2; ++i) {
            if (arr[i]) {
                func_001852f4(func_001748b8(arr[i]));
                arr[i] = 0;
            }
        }
    }
    if (subpanel)
        func_00171e44(subpanel);
    func_00186598();
    func_00177b10(this, data_00218650);
}
