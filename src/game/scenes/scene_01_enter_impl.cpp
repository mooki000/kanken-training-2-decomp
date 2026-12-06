#include "game/playback_screen.h"

void TitleScreenScene::onEnter()
{
    int i;
    func_0019eb48();
    first_options = func_001b6bf4();
    second_options = func_001b7e00();
    func_001b6d2c(first_options);
    func_001b7f38(second_options);
    /* ORIGINAL BUG: failed allocations (including W11PositionCommand) are forwarded as null parameters. */
    if (buttons) {
        ParameterValue *values[2];
        ParameterValue *value = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (value) value->value = 20;
        values[0] = value;
        value = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[1] = value ? func_001757d0(value) : 0;
        func_00175654(buttons, values);
        ParameterValue **array = values;
        for (i = 0; i < 2; ++i) {
            if (array[i]) {
                /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(array[i]));
                array[i] = 0;
            }
        }
    }
    if (navigation) {
        ParameterValue *values[2];
        ParameterValue *value = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (value) value->value = 25;
        values[0] = value;
        value = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[1] = value ? func_00175648(value) : 0;
        func_001754d0(navigation, values);
        ParameterValue **array = values;
        for (i = 0; i < 2; ++i) {
            if (array[i]) {
                /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(array[i]));
                array[i] = 0;
            }
        }
    }
    if (controls) {
        ArrayOwner *values[2];
        ArrayOwner *owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        ArrayOwner *first_owner = owner;
        if (owner) {
            W11PositionCommand *command = new W11PositionCommand(43, 0, 0.0f, 0.0f, 2.0f, 0);
            first_owner = func_00174cc8(owner, 0, 1, static_cast<W11BaseCommand *>(command));
        }
        values[0] = first_owner;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        values[1] = owner ? func_00174cb0(owner) : 0;
        func_001748ec(controls, values);
        ArrayOwner **array = values;
        for (i = 0; i < 2; ++i) {
            if (array[i]) {
                func_001852f4(func_001748b8(array[i]));
                array[i] = 0;
            }
        }
    }
    if (display) {
        VectorParameter *values[2];
        VectorParameter *value = static_cast<VectorParameter *>(::operator new(sizeof(VectorParameter), data_002232d5));
        values[0] = value ? func_00174f04(value, L"Ver 1.1", 16, 3, 0.0f, 0.0f, 1.0f) : 0;
        value = static_cast<VectorParameter *>(::operator new(sizeof(VectorParameter), data_002232d5));
        values[1] = value ? func_00174ef8(value) : 0;
        func_00174df0(display, values);
        VectorParameter **array = values;
        for (i = 0; i < 2; ++i) {
            if (array[i]) {
                /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(array[i]));
                array[i] = 0;
            }
        }
    }
    func_00186598();
    func_00177b10(this, data_002188d0);
}
