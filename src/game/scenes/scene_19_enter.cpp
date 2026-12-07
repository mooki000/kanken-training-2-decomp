#include "game/controller_transitions.h"
#include "game/playback_screen.h"
#include "game/scene_classes.h"
#include "game/scene_enter_decls.h"

void DevStub19Scene::onEnter()
{
    int i;
    func_0019eb48();
    /* ORIGINAL BUG: failed allocations from operator new / W11PositionCommand are forwarded as null
     * pointers inside parameter arrays without returning early. */
    if (buttons) {
        ParameterValue *values[3];
        ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 4;
        values[0] = v;
        v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 5;
        values[1] = v;
        v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[2] = v ? func_001757d0(v) : 0;
        func_00175654(buttons, values);
        ParameterValue **array = values;
        for (i = 0; i < 3; ++i) {
            if (array[i]) {
                /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(array[i]));
                array[i] = 0;
            }
        }
    }
    {
        Screen *nav = func_001671d4();
        if (nav) {
            ParameterValue *values[2];
            ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
            if (v) v->value = 7;
            values[0] = v;
            v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
            values[1] = v ? func_00175648(v) : 0;
            func_001754d0(nav, values);
            ParameterValue **array = values;
            for (i = 0; i < 2; ++i) {
                if (array[i]) {
                    /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                    func_001852f4(func_001ef884(array[i]));
                    array[i] = 0;
                }
            }
        }
    }
    {
        AnimationState *other = func_00167284();
        if (other) {
            func_0017539c(other);
        }
    }
    if (numbers) {
        ParameterRecord *values[4];
        ParameterRecord *rec = static_cast<ParameterRecord *>(::operator new(sizeof(ParameterRecord), data_002232d5));
        values[0] = rec ? func_00175114(rec, 0, 0, 0x20, 3, -159.0f, -105.0f, 2.8f) : 0;
        rec = static_cast<ParameterRecord *>(::operator new(sizeof(ParameterRecord), data_002232d5));
        values[1] = rec ? func_00175114(rec, 0, 0, 0x20, 3, 156.0f, -95.0f, 2.8f) : 0;
        rec = static_cast<ParameterRecord *>(::operator new(sizeof(ParameterRecord), data_002232d5));
        values[2] = rec ? func_00175114(rec, 0, 0, 0x20, 3, 184.0f, -95.0f, 2.8f) : 0;
        rec = static_cast<ParameterRecord *>(::operator new(sizeof(ParameterRecord), data_002232d5));
        values[3] = rec ? func_00175108(rec) : 0;
        func_00174f20(numbers, values);
        ParameterRecord **array = values;
        for (i = 0; i < 4; ++i) {
            if (array[i]) {
                /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(array[i]));
                array[i] = 0;
            }
        }
    }
    if (controls) {
        ArrayOwner *values[3];
        ArrayOwner *owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        ArrayOwner *entry = owner;
        if (owner) {
            W11PositionCommand *p;
            entry = func_00174cc8(owner, 0, 3,
                static_cast<W11BaseCommand *>((p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand))), p ? new (p) W11PositionCommand(0x7c, 0, 127.0f, 77.0f, 2.0f, 0) : p)),
                static_cast<W11BaseCommand *>((p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand))), p ? new (p) W11PositionCommand(0x7d, 1, 127.0f, 12.0f, 2.0f, 0) : p)),
                static_cast<W11BaseCommand *>((p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand))), p ? new (p) W11PositionCommand(0x7e, 2, 127.0f, -53.0f, 2.0f, 0) : p)));
        }
        values[0] = entry;

        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        entry = owner;
        if (owner) {
            W11PositionCommand *p;
            entry = func_00174cc8(owner, 1, 2,
                static_cast<W11BaseCommand *>((p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand))), p ? new (p) W11PositionCommand(0x7c, 0, 127.0f, 77.0f, 2.0f, 0) : p)),
                static_cast<W11BaseCommand *>((p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand))), p ? new (p) W11PositionCommand(0x7e, 2, 127.0f, 12.0f, 2.0f, 0) : p)));
        }
        values[1] = entry;

        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        values[2] = owner ? func_00174cb0(owner) : 0;
        func_001748ec(controls, values);
        ArrayOwner **array = values;
        for (i = 0; i < 3; ++i) {
            if (array[i]) {
                func_001852f4(func_001748b8(array[i]));
                array[i] = 0;
            }
        }
    }
    func_00186598();
    func_00177b10(this, data_002188a0);
}
