#include "game/category_progress.h"

void func_00166ae8(struct RecordScene *state, int value, int slot)
{
    if (slot == -1) {
        state->previous_states[state->active_layer] = state->states[state->active_layer];
        state->states[state->active_layer] = value;
    } else {
        state->previous_states[slot] = state->states[slot];
        state->states[slot] = value;
    }
    state->phase = 0;
}
