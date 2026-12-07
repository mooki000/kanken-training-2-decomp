#include "game/runtime.h"

/* [INFERENCE] Curve-key interpolation used for key mode 2; not yet matched. */
extern float func_001dc96c(const struct MotionState *state);

float func_0016e874(const struct MotionState *state)
{
    float value = 0.0f;
    if (state != 0 && state->allocation != 0) {
        if (state->count == 1) {
            value = state->allocation[0].value;
        } else if (state->key_flags == 1) {
            /* ORIGINAL BUG: the neighbouring key index (current - 1 when the
             * reverse flag 0x100 is set, otherwise current + 1) is not
             * bounds-checked against count before allocation[] is read. */
            int cur = state->current;
            int next;
            float d;
            if ((state->flags & 0x100u) != 0)
                next = cur - 1;
            else
                next = cur + 1;
            d = state->allocation[next].value - state->allocation[cur].value;
            value = state->allocation[cur].value + d * state->blend;
        } else if (state->key_flags == 2) {
            return func_001dc96c(state);
        } else {
            /* ORIGINAL BUG: stepping to current + 1 when blend reaches 1.0 is
             * not bounds-checked against count. */
            int idx = state->current;
            if (state->blend >= 1.0f)
                ++idx;
            value = state->allocation[idx].value;
        }
    }
    return value;
}
