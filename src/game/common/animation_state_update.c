#include "game/resource_runtime.h"
#include "game/runtime.h"
#include "game/screen.h"
#include "game/w11_control.h"

/* [INFERENCE] Applies the fade value to one bar slot; reports a missing slot.
 * Output-shaping: writing this test and store directly in the loop changes
 * the allocation of temporaries. */
static int set_slot_alpha(struct AnimationState *state, int index, float alpha)
{
    struct AnimationSlot *slot = state->slots[index];

    if (slot == 0)
        return 0;
    /* ORIGINAL BUG: if an enabled component has a slot but no asset,
     * func_0018271c dereferences the null pointer. [INFERENCE] Release
     * (func_001b41b8) clears the asset but also disables updates.
     * C99 6.7.2.1: converting to the first member preserves null. */
    func_00182718((struct BoundDisplayObject *)slot->asset, (unsigned char)alpha);
    return 1;
}

/* [INFERENCE] Per-frame update of the scroll component: remembers the current
 * position, runs the drag and the two arrow updates and, while the fade
 * motion is idle, restarts it and applies its value to the two bar slots
 * (2 and 3). The final loop visits the ten slots without doing anything. */
static void update_state(struct AnimationState *state)
{
    int i;

    if (state->disabled)
        return;
    state->previous_current = state->current;
    func_001b3d48(state);
    func_001b405c(state);
    func_001b3f04(state);
    if (!func_0016ec14(&state->motion.mode)) {
        float alpha;

        func_0016e924(&state->motion, -1.0f);
        alpha = func_0016e874(&state->motion);
        for (i = 2; i <= 3; ++i) {
            if (!set_slot_alpha(state, i, alpha))
                return;
        }
    }
    /* Output-shaping: the empty ten-slot traversal survives in this build.
     * [INFERENCE] Its original purpose is unknown. */
    for (i = 0; i < 10; ++i) {
    }
}

/* Component update entry called by ScreenResourceManager::onFinish (+0x6c).
 * The body is kept in update_state: written directly in this function the
 * object pointer and the loop index swap their registers (13 rows). An
 * exported function that forwards to a file-local implementation is also
 * the form of the accepted src/sdk/snd/ndsp_aux_set_enable.cpp
 * (func_0017e858). */
void func_001b4310(struct AnimationState *component)
{
    update_state(component);
}
