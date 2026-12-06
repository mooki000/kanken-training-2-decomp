#include "game/command_state.h"
#include "game/screen.h"

static void broadcast_targets(int first, const int *targets)
{
    int index;
    for (index = first; index < 3; ++index)
        func_00181a4c(1, targets[index], targets[index], 3, 0x80);
}

void func_00181994(const struct W10DrawingInput *state)
{
    if (state->notification_active != 1) {
        const int targets[3] = { 3, 1, 2 };
        broadcast_targets(0, targets);
        func_00186598();
    }
}
