#include "game/functions.h"
#include "game/image_activation.h"
#include "game/playback_screen.h"
#include "game/runtime.h"
#include "game/scene_classes.h"
#include "game/scene_enter_decls.h"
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

/* Output-shaping spellings (each reproduces the original register allocation and block
 * order; behaviour equals the plain forms): ParameterValue and W11HandleB records allocated
 * with raw ::operator new plus a guarded value store (ParameterSelection(N) mismatches);
 * conditional-expression end markers; most W11PositionCommand values built in explicit
 * func_0019d788 storage with a per-site `: p` or `: 0` null result, the first command of
 * groups 3 and 4 with a plain new-expression; the separate result local res7; the
 * release_parameters template helper and the `array` alias of the controls loop. */
void UserSetupScene::onEnter()
{
    func_0019eb48();
    slots19 = func_001c37b8();
    slots18 = func_001c424c();
    func_001c395c(slots19->handles);
    func_001c43f0(slots18->handles);
    option = 0;
    func_001db964(3, 0, &option, 0, 0);
    func_0016f55c(3, 0, 0, 0.0f, 0.0f, 0, 0);
    func_0016f55c(3, 1, 0, 0.0f, 0.0f, 0, 0);
    /* ORIGINAL BUG: failed allocations from operator new / W11PositionCommand are forwarded as null
     * pointers inside the parameter arrays to component setup functions without returning early. */
    if (buttons) {
        ParameterValue *values[2];
        ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 0x16;
        values[0] = v;
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[1] = end ? func_001757d0(end) : 0;
        func_00175654(buttons, values);
        release_parameters(values);
    }
    if (navigation) {
        ParameterValue *values[3];
        ParameterValue *v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 0x1b;
        values[0] = v;
        v = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        if (v) v->value = 0x1c;
        values[1] = v;
        ParameterValue *end = static_cast<ParameterValue *>(::operator new(sizeof(ParameterValue), data_002232d5));
        values[2] = end ? func_00175648(end) : 0;
        func_001754d0(navigation, values);
        release_parameters(values);
    }
    if (controls) {
        ArrayOwner *values[10];
        ArrayOwner *owner;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner) {
            W11PositionCommand *p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c0 = p ? new (p) W11PositionCommand(2, 1, 120.0f, -98.0f, 1.8f, 0x01000016u) : p;
            owner = func_00174cc8(owner, 0, 1, c0);
        }
        values[0] = owner;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner) {
            W11PositionCommand *p1 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c1 = p1 ? new (p1) W11PositionCommand(0x2e, 1, 61.0f, 23.0f, 1.8f) : 0;
            W11PositionCommand *p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c0 = p ? new (p) W11PositionCommand(0x2d, 0, -59.0f, 23.0f, 1.8f) : p;
            owner = func_00174cc8(owner, 1, 2, c0, c1);
        }
        values[1] = owner;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner) {
            W11PositionCommand *p2 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c2 = p2 ? new (p2) W11PositionCommand(0x81, 2, 127.0f, -53.0f, 1.8f) : p2;
            W11PositionCommand *p1 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c1 = p1 ? new (p1) W11PositionCommand(0x80, 1, 127.0f, 12.0f, 1.8f) : 0;
            W11PositionCommand *p0 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c0 = p0 ? new (p0) W11PositionCommand(0x7f, 0, 127.0f, 77.0f, 1.8f) : p0;
            owner = func_00174cc8(owner, 2, 3, c0, c1, c2);
        }
        values[2] = owner;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner) {
            W11PositionCommand *p2 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c2 = p2 ? new (p2) W11PositionCommand(0x72, 2, 100.0f, -105.0f, 1.8f, 0x01000016u) : p2;
            W11PositionCommand *p1 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c1 = p1 ? new (p1) W11PositionCommand(0x73, 1, 0.0f, -105.0f, 1.8f, 0x01000019u) : p1;
            owner = func_00174cc8(owner, 3, 3, static_cast<W11BaseCommand *>(new W11PositionCommand(0x74, 0, -100.0f, -105.0f, 1.8f, 0x01000016u)), c1, c2);
        }
        values[3] = owner;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner) {
            W11PositionCommand *p2 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c2 = p2 ? new (p2) W11PositionCommand(0x15, 2, 110.0f, 26.0f, 1.8f) : p2;
            W11PositionCommand *p1 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c1 = p1 ? new (p1) W11PositionCommand(0x14, 1, 64.0f, 26.0f, 1.8f) : 0;
            owner = func_00174cc8(owner, 4, 3, static_cast<W11BaseCommand *>(new W11PositionCommand(0x13, 0, 16.0f, 26.0f, 1.8f)), c1, c2);
        }
        values[4] = owner;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner) {
            W11PositionCommand *p1 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c1 = p1 ? new (p1) W11PositionCommand(0x10, 1, 99.0f, 26.0f, 1.8f) : p1;
            W11PositionCommand *p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c0 = p ? new (p) W11PositionCommand(0xf, 0, 28.0f, 26.0f, 1.8f) : p;
            owner = func_00174cc8(owner, 5, 2, c0, c1);
        }
        values[5] = owner;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner) {
            W11PositionCommand *p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c1 = p ? new (p) W11PositionCommand(0x10, 1, 99.0f, 26.0f, 1.8f) : p;
            p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c0 = p ? new (p) W11PositionCommand(0xf, 0, 28.0f, 26.0f, 1.8f) : p;
            owner = func_00174cc8(owner, 6, 2, c0, c1);
        }
        values[6] = owner;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        ArrayOwner *res7 = owner;
        if (owner) {
            W11PositionCommand *p1 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c1 = p1 ? new (p1) W11PositionCommand(0x20, 1, 99.0f, 26.0f, 1.8f) : p1;
            W11PositionCommand *p0 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c0 = p0 ? new (p0) W11PositionCommand(0x1f, 0, 28.0f, 26.0f, 1.8f) : 0;
            res7 = func_00174cc8(owner, 7, 2, c0, c1);
        }
        values[7] = res7;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner) {
            W11PositionCommand *p = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c1 = p ? new (p) W11PositionCommand(0x10, 1, 99.0f, 26.0f, 1.8f) : p;
            W11PositionCommand *p0 = static_cast<W11PositionCommand *>(func_0019d788(sizeof(W11PositionCommand)));
            W11BaseCommand *c0 = p0 ? new (p0) W11PositionCommand(0xf, 0, 28.0f, 26.0f, 1.8f) : p0;
            owner = func_00174cc8(owner, 8, 2, c0, c1);
        }
        values[8] = owner;
        owner = static_cast<ArrayOwner *>(::operator new(sizeof(ArrayOwner), data_002232d5));
        values[9] = owner ? func_00174cb0(owner) : owner;
        func_001748ec(controls, values);
        ArrayOwner **array = values;
        for (int i = 0; i < 10; ++i) {
            if (array[i]) {
                func_001852f4(func_001748b8(array[i]));
                array[i] = 0;
            }
        }
    }
    if (items) {
        W11HandleB *values[4];
        W11HandleB *v = static_cast<W11HandleB *>(::operator new(sizeof(W11HandleB), data_002232d5));
        if (v) v->id = 0xf;
        values[0] = v;
        v = static_cast<W11HandleB *>(::operator new(sizeof(W11HandleB), data_002232d5));
        if (v) v->id = 0x10;
        values[1] = v;
        v = static_cast<W11HandleB *>(::operator new(sizeof(W11HandleB), data_002232d5));
        if (v) v->id = 0x11;
        values[2] = v;
        W11HandleB *end = static_cast<W11HandleB *>(::operator new(sizeof(W11HandleB), data_002232d5));
        values[3] = end ? func_001748ac(end) : 0;
        func_00174658(items, values);
        release_parameters(values);
    }
    if (option) {
        if (!controller)
            controller = func_001819f4();
        func_00181994(controller);
        func_0018191c(controller);
        func_0016dc94(controller, 0);
    }
    if (subpanel)
        func_00171e44(subpanel);
    func_00186598();
    func_00177b10(this, data_00218adc);
}
