#include "game/command_state.h"
#include "game/packed_records.h"

void func_001774e0(struct PackedRecordSet *state, int value)
{
    if (state->state != 2) {
        func_00181a4c(15, 1, 1, value, 4);
        func_00186598();
        state->state = 1;
    }
}
