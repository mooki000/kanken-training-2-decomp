#include "game/playback_screen.h"
#include "game/scene_classes.h"
#include "game/scene_enter_decls.h"
#include "game/transition_controller.h"

void UserSelectScene::onEnter()
{
    int i;
    func_0019eb48();
    slots3 = func_001c3124();
    slots5 = func_001c357c();
    geometry = func_001c3a0c();
    func_001c32c8(slots3->handles);
    func_001c3730(slots5->handles);
    if (geometry)
        func_001c3ce0(geometry);

    /* ORIGINAL BUG: failed allocations from operator new / W11PositionCommand are forwarded as null
     * pointers inside parameter arrays without returning early. */
    if (buttons) {
        ParameterValue *values[2];
        ParameterValue *value = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (value) value->value = 23;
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
        if (value) value->value = 27;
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
        ArrayOwner *values[6];
        ArrayOwner *owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        values[0] = owner ? func_00174cc8(owner, 3, 1,
            static_cast<W11BaseCommand *>(new W11PositionCommand(11, 1, 105.0f, -98.0f, 2.0f, 0x01000016u))) : 0;

        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        values[1] = owner ? func_00174cc8(owner, 4, 1,
            static_cast<W11BaseCommand *>(new W11PositionCommand(3, 1, 105.0f, -98.0f, 1.55f, 0x01000017u))) : 0;

        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        {
            ArrayOwner *entry = owner;
            if (owner) {
                W11PositionCommand *p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
                W11BaseCommand *c4;
                if (p) c4 = new (p) W11PositionCommand(44, 4, 0.0f, -193.0f, 0.6f, 0); else c4 = 0;
                p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
                W11BaseCommand *c3 = p ? new (p) W11PositionCommand(44, 3, 0.0f, -123.0f, 0.6f, 0) : p;
                p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
                W11BaseCommand *c2 = p ? new (p) W11PositionCommand(44, 2, 0.0f, -53.0f, 0.6f, 0) : p;
                p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
                W11BaseCommand *c1 = p ? new (p) W11PositionCommand(44, 1, 0.0f, 17.0f, 0.6f, 0) : p;
                p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
                W11BaseCommand *c0 = p ? new (p) W11PositionCommand(44, 0, 0.0f, 87.0f, 0.6f, 0) : p;
                entry = func_00174cc8(owner, 5, 5, c0, c1, c2, c3, c4);
            }
            values[2] = entry;
        }

        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        values[3] = owner ? func_00174cc8(owner, 0, 1,
            static_cast<W11BaseCommand *>(new W11PositionCommand(37, 1, 0.0f, 113.0f, 0.8f, 0))) : 0;

        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        values[4] = owner ? func_00174cc8(owner, 1, 1,
            static_cast<W11BaseCommand *>(new W11PositionCommand(38, 1, 0.0f, -64.0f, 0.8f, 0))) : 0;

        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        values[5] = owner ? func_00174cb0(owner) : 0;

        func_001748ec(controls, values);
        ArrayOwner **array = values;
        for (i = 0; i < 6; ++i) {
            if (array[i]) {
                func_001852f4(func_001748b8(array[i]));
                array[i] = 0;
            }
        }
    }

    if (items) {
        W11HandleB *values[2];
        W11HandleB *value = static_cast<W11HandleB *>(::operator new(sizeof(W11HandleB), data_002232d5));
        if (value) value->id = 14;
        values[0] = value;
        value = static_cast<W11HandleB *>(::operator new(sizeof(W11HandleB), data_002232d5));
        values[1] = value ? func_001748ac(value) : 0;
        func_00174658(items, values);
        W11HandleB **array = values;
        for (i = 0; i < 2; ++i) {
            if (array[i]) {
                /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(array[i]));
                array[i] = 0;
            }
        }
    }

    if (transition) {
        W11HandleA *values[2];
        W11HandleA *value = static_cast<W11HandleA *>(::operator new(sizeof(W11HandleA), data_002232d5));
        if (value) value->id = 1;
        values[0] = value;
        value = static_cast<W11HandleA *>(::operator new(sizeof(W11HandleA), data_002232d5));
        values[1] = value ? func_001721d8(value) : 0;
        func_00172034(transition, values);
        W11HandleA **array = values;
        for (i = 0; i < 2; ++i) {
            if (array[i]) {
                /* [INFERENCE] callee identity: inlined by armlink; trivial parameter destructor. */
                func_001852f4(func_001ef884(array[i]));
                array[i] = 0;
            }
        }
    }

    func_00186598();
    func_00177b10(this, data_00218948);
}
