#include "game/playback_screen.h"
#include "game/prompt.h"
#include "game/scene_parameters.h"

template <int Count>
static void release_parameters(ParameterValue *(&parameters)[Count])
{
    for (int i = 0; i < Count; ++i) {
        if (parameters[i]) {
            /* [INFERENCE] callee identity: empty parameter destructor inlined by armlink. */
            func_001852f4(func_001ef884(parameters[i]));
            parameters[i] = 0;
        }
    }
}

static void release_groups(ArrayOwner *(&groups)[2])
{
    for (int i = 0; i < 2; ++i) {
        if (groups[i]) {
            func_001852f4(func_001748b8(groups[i]));
            groups[i] = 0;
        }
    }
}

void CreditsScene::onEnter()
{
    func_0019eb48();
    /* ORIGINAL BUG: failed allocations (including W11PositionCommand) are forwarded as null parameters. */
    if (buttons) {
        ParameterValue *values[2];
        values[0] = new (data_002232d5) ParameterSelection(16);
        ParameterValue *end = new (data_002232d5) ParameterValue;
        values[1] = end ? func_001757d0(end) : 0;
        func_00175654(buttons, values);
        release_parameters(values);
    }
    if (navigation) {
        ParameterValue *values[3];
        values[0] = new (data_002232d5) ParameterSequence(13);
        values[1] = new (data_002232d5) ParameterSequence(14);
        ParameterValue *end = new (data_002232d5) ParameterValue;
        values[2] = end ? func_00175648(end) : 0;
        func_001754d0(navigation, values);
        release_parameters(values);
    }
    if (controls) {
        ArrayOwner *groups[2];
        ArrayOwner *owner = static_cast<ArrayOwner *>(
            ::operator new(sizeof(ArrayOwner), data_002232d5));
        if (owner) {
            owner = func_00174cc8(owner, 0, 1,
                static_cast<W11BaseCommand *>(
                    new W11PositionCommand(10, 0, 120.0f, -98.0f, 2.0f, 0x01000017)));
        }
        groups[0] = owner;
        ArrayOwner *end = static_cast<ArrayOwner *>(
            ::operator new(sizeof(ArrayOwner), data_002232d5));
        groups[1] = end ? func_00174cb0(end) : 0;
        func_001748ec(controls, groups);
        release_groups(groups);
    }
    func_001c16e8(func_0016e270());
    func_00186598();
    func_00177b10(this, data_00218870);
}
