#include "game/input.h"
#include "game/property_descriptor.h"
#include "game/resource_runtime.h"
#include "game/screen.h"
#include "game/w11_control.h"

static __inline void clamp_lower(struct AnimationState *state)
{
    if (state->current <= 0.0f)
        state->current = 0.0f;
}

static __inline void set_anim(struct AnimationState *state, int anim)
{
    int i;
    for (i = 0; i <= 1; ++i) {
        if (!state->slots[i])
            break;
        /* ORIGINAL BUG: slot->asset (cleared to null on release) and data_0023ecc4[0]
         * (non-throwing allocation) are forwarded unchecked to func_0017a968.
         * C99 6.7.2.1p13 null-preserving first-member conversions avoid null-base member UB. */
        func_0017a968((struct DisplayObject *)(struct BoundDisplayObject *)state->slots[i]->asset,
                      data_0023ecc4[0], anim, 0);
    }
}

void func_001b405c(struct AnimationState *state)
{
    if (state->enabled && !(state->enabled & 2)) {
        struct TouchMotion *touch = state->prev_touch;
        int drag_state;
        func_00170418(&touch->sample.pointer);
        drag_state = func_0016f08c(touch);
        if (drag_state >= 2 || (bss_004972d8.direction & 8)) {
            if (drag_state == 3 && (bss_004972d8.buttons & 0x200000)) {
                set_anim(state, 1);
                state->enabled |= 4;
            }
            if ((state->enabled & 4) || (bss_004972d8.direction & 8)) {
                float q = state->current / state->step;
                q = (float)(int)q - 1.0f;
                state->current = state->step * q;
                clamp_lower(state);
                func_0016f288(state, state->current);
            }
        }
        if (drag_state == 1) {
            set_anim(state, 0);
            state->enabled &= ~4u;
        }
    }
}
