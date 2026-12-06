#include "game/functions.h"
#include "game/resource_runtime.h"

int func_0017731c(struct PackedRecordSet *state)
{
    if (state->records) {
        func_0019d95c(15, 1, 0);
        state->records = 0;
    }
    state->state = 0;
    return 0;
}
