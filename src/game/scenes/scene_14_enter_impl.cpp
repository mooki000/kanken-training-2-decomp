#include "game/playback_screen.h"
#include "game/notification.h"
#include "game/image_activation.h"
#include "game/functions.h"

#include "game/runtime.h"
void *operator new(unsigned size) throw();

template <typename T, int Count>
static void ReleaseParameters(T *(&parameters)[Count])
{
    for (int i = 0; i < Count; ++i) {
        if (parameters[i]) {
            /* [INFERENCE] callee identity: empty parameter destructor inlined by armlink. */
            func_001852f4(func_001ef884(parameters[i]));
            parameters[i] = 0;
        }
    }
}

static void ReleaseGroups(ArrayOwner *(&parameters)[7])
{
    for (int i = 0; i < 7; ++i) {
        if (parameters[i]) {
            func_001852f4(func_001748b8(parameters[i]));
            parameters[i] = 0;
        }
    }
}

void NameEditScene::onEnter()
{
    func_0019eb48();
    if (buttons) {
        ParameterValue *parameters[2];
        ParameterValue *value = static_cast<ParameterValue *>(
            ::operator new(sizeof(ParameterValue), data_002232d5));
        if (value)
            value->value = 12;
        parameters[0] = value;
        ParameterValue *end = static_cast<ParameterValue *>(
            ::operator new(sizeof(ParameterValue), data_002232d5));
        if (end)
            end = func_001757d0(end);
        parameters[1] = end;
        func_00175654(buttons, parameters);
        ReleaseParameters(parameters);
    }
    if (selector) {
        ParameterValue *parameters[3];
        ParameterValue *value = static_cast<ParameterValue *>(
            ::operator new(sizeof(ParameterValue), data_002232d5));
        if (value)
            value->value = 133;
        parameters[0] = value;
        value = static_cast<ParameterValue *>(
            ::operator new(sizeof(ParameterValue), data_002232d5));
        if (value)
            value->value = 123;
        parameters[1] = value;
        ParameterValue *end = static_cast<ParameterValue *>(
            ::operator new(sizeof(ParameterValue), data_002232d5));
        if (end)
            end = func_00172988(end);
        parameters[2] = end;
        func_00172818(selector, parameters);
        ReleaseParameters(parameters);
    }
    if (handle_panel) {
        ParameterValue *parameters[3];
        ParameterValue *value = static_cast<ParameterValue *>(
            ::operator new(sizeof(ParameterValue), data_002232d5));
        if (value)
            value->value = 34;
        parameters[0] = value;
        value = static_cast<ParameterValue *>(
            ::operator new(sizeof(ParameterValue), data_002232d5));
        if (value)
            value->value = 40;
        parameters[1] = value;
        ParameterValue *end = static_cast<ParameterValue *>(
            ::operator new(sizeof(ParameterValue), data_002232d5));
        if (end)
            end = func_0017280c(end);
        parameters[2] = end;
        func_001725f4(handle_panel, parameters);
        ReleaseParameters(parameters);
    }
    if (navigation) {
        ParameterValue *parameters[3];
        ParameterValue *value = static_cast<ParameterValue *>(
            ::operator new(sizeof(ParameterValue), data_002232d5));
        if (value)
            value->value = 17;
        parameters[0] = value;
        value = static_cast<ParameterValue *>(
            ::operator new(sizeof(ParameterValue), data_002232d5));
        if (value)
            value->value = 10;
        parameters[1] = value;
        ParameterValue *end = static_cast<ParameterValue *>(
            ::operator new(sizeof(ParameterValue), data_002232d5));
        if (end)
            end = func_00175648(end);
        parameters[2] = end;
        func_001754d0(navigation, parameters);
        ReleaseParameters(parameters);
    }
    if (scalar) {
        ParameterValue *parameters[2];
        ParameterValue *value = static_cast<ParameterValue *>(
            ::operator new(sizeof(ParameterValue), data_002232d5));
        if (value)
            value->value = 5;
        parameters[0] = value;
        ParameterValue *end = static_cast<ParameterValue *>(
            ::operator new(sizeof(ParameterValue), data_002232d5));
        if (end)
            end = func_001725e8(end);
        parameters[1] = end;
        func_0017245c(scalar, parameters);
        ReleaseParameters(parameters);
    }
    if (display) {
        VectorParameter *parameters[4];
        VectorParameter *parameter = static_cast<VectorParameter *>(
            ::operator new(sizeof(VectorParameter), data_002232d5));
        parameters[0] = parameter ? func_00174f04(parameter,
                                                reinterpret_cast<const wchar_t *>(func_00172008(-1)),
                                                0x210, 3, -120.0f, 8.0f, 2.0f) : 0;
        parameter = static_cast<VectorParameter *>(
            ::operator new(sizeof(VectorParameter), data_002232d5));
        parameters[1] = parameter ? func_00174f04(parameter,
                                                reinterpret_cast<const wchar_t *>(func_00172008(-1)),
                                                0x210, 3, -120.0f, -82.0f, 2.0f) : 0;
        parameter = static_cast<VectorParameter *>(
            ::operator new(sizeof(VectorParameter), data_002232d5));
        parameters[2] = parameter ? func_00174f04(parameter, L"", 0x210, 3,
                                                -128.0f, -36.0f, 2.0f) : 0;
        parameter = static_cast<VectorParameter *>(
            ::operator new(sizeof(VectorParameter), data_002232d5));
        parameters[3] = parameter ? func_00174ef8(parameter) : 0;
        func_00174df0(&display->base, parameters);
        ReleaseParameters(parameters);
    }
    if (controls) {
        ArrayOwner *groups[7];
        ArrayOwner *owner = static_cast<ArrayOwner *>(
            ::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner)
            owner = func_00174cc8(owner, 0, 1,
                static_cast<W11BaseCommand *>(
                    new W11PositionCommand(3, 0, 120.0f, -98.0f, 2.0f, 0x1000017)));
        groups[0] = owner;
        owner = static_cast<ArrayOwner *>(
            ::operator new(sizeof(ArrayOwner), data_002232d5));
        groups[1] = owner ? func_00174cc8(owner, 1, 2,
            static_cast<W11BaseCommand *>(
                new W11PositionCommand(17, 0, 30.0f, 63.0f, 2.0f)),
            static_cast<W11BaseCommand *>(
                new W11PositionCommand(18, 1, 99.0f, 63.0f, 2.0f))) : 0;
        owner = static_cast<ArrayOwner *>(
            ::operator new(sizeof(ArrayOwner), data_002232d5));
        groups[2] = owner ? func_00174cc8(owner, 2, 2,
            static_cast<W11BaseCommand *>(
                new W11PositionCommand(17, 0, 30.0f, 23.0f, 2.0f)),
            static_cast<W11BaseCommand *>(
                new W11PositionCommand(18, 1, 99.0f, 23.0f, 2.0f))) : 0;
        owner = static_cast<ArrayOwner *>(
            ::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner) {
            W11PositionCommand *storage = static_cast<W11PositionCommand *>(
                func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *parameter;
            if (storage) {
                parameter = func_00174d9c(storage, 0x1c, 1, 65.0f, -16.0f, 2.0f, 0x1000016);
            } else {
                parameter = 0;
            }
            owner = func_00174cc8(owner, 3, 1, parameter);
        }
        groups[3] = owner;
        owner = static_cast<ArrayOwner *>(
            ::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner) {
            W11BaseCommand *last = new W11PositionCommand(0x81, 2, 127.0f, -53.0f, 2.0f);
            W11PositionCommand *middle_storage = static_cast<W11PositionCommand *>(
                func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *middle = middle_storage ? func_00174d9c(
                middle_storage, 0x80, 1, 127.0f, 12.0f, 2.0f, 0) : 0;
            owner = func_00174cc8(owner, 4, 3, static_cast<W11BaseCommand *>(
                new W11PositionCommand(0x7f, 0, 127.0f, 77.0f, 2.0f)), middle, last);
        }
        groups[4] = owner;
        owner = static_cast<ArrayOwner *>(
            ::operator new(sizeof(ArrayOwner), data_002232d5));
        groups[5] = owner ? func_00174cc8(owner, 5, 3,
            static_cast<W11BaseCommand *>(
                new W11PositionCommand(114, 0, 100.0f, -105.0f, 2.0f, 0x1000016)),
            static_cast<W11BaseCommand *>(
                new W11PositionCommand(115, 1, 0.0f, -105.0f, 2.0f, 0x1000019)),
            static_cast<W11BaseCommand *>(
                new W11PositionCommand(116, 2, -100.0f, -105.0f, 2.0f, 0x1000016))) : 0;
        owner = static_cast<ArrayOwner *>(
            ::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner)
            owner = func_00174cb0(owner);
        groups[6] = owner;
        func_001748ec(controls, groups);
        ReleaseGroups(groups);
    }
    if (!controller)
        controller = func_001819f4();
    if (controller) {
        func_00181994(controller);
        func_0018191c(controller);
        func_0016dc94(controller, 0);
    }
    func_00186598();
    func_00177b10(this, data_00218680);
}
