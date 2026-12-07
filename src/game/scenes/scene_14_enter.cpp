#include "game/command_state.h"
#include "game/deferred_callback.h"
#include "game/functions.h"
#include "game/image_activation.h"
#include "game/notification.h"
#include "game/playback_screen.h"
#include "game/runtime.h"
#include "game/scene_classes.h"
#include "game/scene_lifecycle.h"
#include "game/scene_parameters.h"
#include "game/screen.h"
#include "game/selection.h"

template <typename T, int Count>
static void release_parameters(T *(&values)[Count])
{
    for (int i = 0; i < Count; ++i) {
        if (values[i]) {
            /* [INFERENCE] callee identity: empty parameter destructor inlined by armlink. */
            func_001852f4(func_001ef884(values[i]));
            values[i] = 0;
        }
    }
}

static void release_groups(ArrayOwner *(&groups)[7])
{
    for (int i = 0; i < 7; ++i) {
        if (groups[i]) {
            func_001852f4(func_001748b8(groups[i]));
            groups[i] = 0;
        }
    }
}

void NameEditScene::onEnter()
{
    func_0019eb48();
    /* ORIGINAL BUG: allocation failure is never reported and never ends the function early:
     * a null ParameterValue/VectorParameter/ArrayOwner result is stored in the array handed to
     * the component setup call, and a failed W11PositionCommand allocation is passed to
     * func_00174cc8 as a null command. */
    if (buttons) {
        ParameterValue *values[2];
        ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 12;
        values[0] = v;
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (end) end = func_001757d0(end);
        values[1] = end;
        func_00175654(buttons, values);
        release_parameters(values);
    }
    if (selector) {
        ParameterValue *values[3];
        ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 133;
        values[0] = v;
        v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 123;
        values[1] = v;
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[2] = end ? func_00172988(end) : 0;
        func_00172818(selector, values);
        release_parameters(values);
    }
    if (handle_panel) {
        ParameterValue *values[3];
        ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 34;
        values[0] = v;
        v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 40;
        values[1] = v;
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[2] = end ? func_0017280c(end) : 0;
        func_001725f4(handle_panel, values);
        release_parameters(values);
    }
    if (navigation) {
        ParameterValue *values[3];
        ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 17;
        values[0] = v;
        v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 10;
        values[1] = v;
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[2] = end ? func_00175648(end) : end;
        func_001754d0(navigation, values);
        release_parameters(values);
    }
    if (scalar) {
        ParameterValue *values[2];
        ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 5;
        values[0] = v;
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[1] = end ? func_001725e8(end) : 0;
        func_0017245c(scalar, values);
        release_parameters(values);
    }
    if (display) {
        VectorParameter *values[4];
        VectorParameter *vec = static_cast<VectorParameter *>(::operator new(sizeof(VectorParameter), data_002232d5));
        values[0] = vec ? func_00174f04(vec, func_00172008(-1), 0x210, 3, -120.0f, 8.0f, 2.0f) : 0;
        vec = static_cast<VectorParameter *>(::operator new(sizeof(VectorParameter), data_002232d5));
        values[1] = vec ? func_00174f04(vec, func_00172008(-1), 0x210, 3, -120.0f, -82.0f, 2.0f) : 0;
        vec = static_cast<VectorParameter *>(::operator new(sizeof(VectorParameter), data_002232d5));
        values[2] = vec ? func_00174f04(vec, L"", 0x210, 3, -128.0f, -36.0f, 2.0f) : 0;
        vec = static_cast<VectorParameter *>(::operator new(sizeof(VectorParameter), data_002232d5));
        if (vec)
            vec = func_00174ef8(vec);
        values[3] = vec;
        func_00174df0(display, values);
        release_parameters(values);
    }
    if (controls) {
        ArrayOwner *groups[7];
        ArrayOwner *owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner)
            owner = func_00174cc8(owner, 0, 1,
                static_cast<W11BaseCommand *>(new W11PositionCommand(3, 0, 120.0f, -98.0f, 2.0f, 0x01000017)));
        groups[0] = owner;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner)
            owner = func_00174cc8(owner, 1, 2,
                static_cast<W11BaseCommand *>(new W11PositionCommand(17, 0, 30.0f, 63.0f, 2.0f)),
                static_cast<W11BaseCommand *>(new W11PositionCommand(18, 1, 99.0f, 63.0f, 2.0f)));
        groups[1] = owner;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        groups[2] = owner ? func_00174cc8(owner, 2, 2,
            static_cast<W11BaseCommand *>(new W11PositionCommand(17, 0, 30.0f, 23.0f, 2.0f)),
            static_cast<W11BaseCommand *>(new W11PositionCommand(18, 1, 99.0f, 23.0f, 2.0f))) : 0;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner)
            owner = func_00174cc8(owner, 3, 1,
                static_cast<W11BaseCommand *>(new W11PositionCommand(0x1c, 1, 65.0f, -16.0f, 2.0f, 0x01000016)));
        groups[3] = owner;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        ArrayOwner *group = owner;
        if (owner) {
            /* Qualification: the third command (constructed first, as the last variadic
             * argument) is spelled with explicit storage from the same allocator as
             * W11BaseCommand::operator new; it behaves like the plain new-expression of its
             * siblings and is chosen because it reproduces the original register allocation
             * ([INFERENCE] original spelling). The per-group `if` / conditional-expression
             * null guards above and below are likewise output-equivalent spellings. */
            W11PositionCommand *storage = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *third = storage ? new (storage) W11PositionCommand(0x81, 2, 127.0f, -53.0f, 2.0f) : storage;
            group = func_00174cc8(owner, 4, 3,
                static_cast<W11BaseCommand *>(new W11PositionCommand(0x7f, 0, 127.0f, 77.0f, 2.0f)),
                static_cast<W11BaseCommand *>(new W11PositionCommand(0x80, 1, 127.0f, 12.0f, 2.0f)),
                third);
        }
        groups[4] = group;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner)
            owner = func_00174cc8(owner, 5, 3,
                static_cast<W11BaseCommand *>(new W11PositionCommand(114, 0, 100.0f, -105.0f, 2.0f, 0x01000016)),
                static_cast<W11BaseCommand *>(new W11PositionCommand(115, 1, 0.0f, -105.0f, 2.0f, 0x01000019)),
                static_cast<W11BaseCommand *>(new W11PositionCommand(116, 2, -100.0f, -105.0f, 2.0f, 0x01000016)));
        groups[5] = owner;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        groups[6] = owner ? func_00174cb0(owner) : 0;
        func_001748ec(controls, groups);
        release_groups(groups);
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
