#include <string.h>
#include "game/input.h"
#include "game/w11_control.h"

/* ARMCC extension (docs/rulings/2026-10-17-armcc-extensions.md): __forceinline. */
static __forceinline float abs_gt(float x)
{
    return 0.0f > x ? -x : x;
}

void func_001b3d48(struct AnimationState *state)
{
    if (state->enabled) {
        struct TouchMotion *touch = state->drag_touch;
        float move = 0.0f;
        float cur = 0.0f;
        int drag_state;
        func_00170418(&touch->sample.pointer);
        drag_state = func_0016f08c(touch);
        if (state->drag_anchor == 0.0f && (drag_state == 2 || drag_state == 3) &&
            (bss_004972d8.buttons & 0x200000)) {
            memcpy(&state->drag_anchor, &bss_004972d8.position.x, sizeof(float));
            memcpy(&state->start_current, &state->current, sizeof(float));
            memcpy(&state->last_pos, &bss_004972d8.position.x, sizeof(float));
            state->last_delta = 0.0f;
            state->enabled |= 2;
        }
        if (state->drag_anchor != 0.0f) {
            if (bss_004972d8.active & 0x200000) {
                float delta;
                cur = bss_004972d8.position.x;
                delta = cur - state->last_pos;
                if ((delta <= 0.0f && state->last_delta >= 0.0f) ||
                    (delta >= 0.0f && state->last_delta <= 0.0f)) {
                    if (abs_gt(delta) < 2.0f)
                        cur = state->last_pos;
                }
                /* ORIGINAL BUG: last_pos is overwritten with cur before computing
                 * cur - state->last_pos, so last_delta is always stored as 0.0f. */
                state->last_pos = cur;
                state->last_delta = cur - state->last_pos;
            } else {
                state->drag_anchor = 0.0f;
                state->enabled &= ~2u;
                state->last_pos = 0.0f;
                state->last_delta = 0.0f;
            }
        }
        if (state->drag_anchor != 0.0f)
            move = (float)(int)(cur - state->drag_anchor);
        {
            float neg = -move;
            float mag = neg < 0.0f ? -neg : neg;
            if (mag != 0.0f) {
                state->current = state->start_current + neg;
                if (state->current < 0.0f)
                    state->current = 0.0f;
                if (state->current > state->upper)
                    state->current = state->upper;
                func_0016f288(state, state->current);
            }
        }
    }
}
