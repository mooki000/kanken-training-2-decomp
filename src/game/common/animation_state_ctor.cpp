/* Project-written. Constructor of the scroll component (0x001b43bc), called by
 * its singleton getter func_00167284 through the C name func_001b43bc: one
 * mask word, ten eight-byte slots (a slot left by an earlier initialization
 * is kept), three drag trackers (bar, next arrow, previous arrow) and the
 * disabled flag. [INFERENCE] role names.
 *
 * The accepted getter and include/game/w11_control.h use the C name and the
 * AnimationState model, kept here (the stale c010 labels
 * W22WeightedGroup::W22WeightedGroup() C1/C2 for this address, a class no
 * source defines, are removed from config/names.json). */
#include "game/input.h"
#include "game/runtime.h"
#include "game/w11_control.h"

/* Output-shaping, as in src/game/common/touch_panel_constructors.cpp: the
 * mask and slot initialization is an inline helper (written in the function
 * the object pointer and the slot index take each other's registers), the
 * word count is the quotient computed from the stored width, and only mask
 * word 0 is cleared, as in the image. */
static inline void prepare_slots(AnimationState *state)
{
    state->controller.bits_per_word = 32;
    state->controller.word_count = (state->controller.bits_per_word + 31) / 32;
    state->controller.masks[0] = 0;
    for (int i = 0; i < 10; ++i) {
        if (!state->slots[i])
            state->slots[i] = new (data_002232d5) AnimationSlot;
    }
}

extern "C" AnimationState *func_001b43bc(AnimationState *state)
{
    prepare_slots(state);
    state->drag_touch = new (data_002232d5) TouchMotion;
    state->next_touch = new (data_002232d5) TouchMotion;
    state->prev_touch = new (data_002232d5) TouchMotion;
    state->disabled = 1;
    return state;
}
