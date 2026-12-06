#include "game/functions.h"
#include "game/resource_runtime.h"

int func_00177160(struct W11TextResource *state)
{
    if (state->entries) {
        func_0019d95c(15, 0, 0);
        state->entries = 0;
    }
    state->state = 0;
    return 0;
}
