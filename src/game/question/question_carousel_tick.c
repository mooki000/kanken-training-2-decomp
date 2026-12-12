#include "game/display_update.h"
#include "game/input.h"
#include "game/screen.h"
#include "game/sound_cache_registration.h"

/* ARMCC extension (docs/rulings/2026-10-17-armcc-extensions.md): __forceinline. */
static __forceinline int poll_touch_button(struct TouchSample *input)
{
    int result = 0;
    if (input->state & 4)
        return result;
    if (!(input->state & 1))
        return result;
    if (input->state & 2) {
        result = 2;
        if (input->pointer.released ||
            !func_001703c4(&input->rectangle, input->pointer.position.x, input->pointer.position.y)) {
            result = 1;
            input->state = 1;
        }
    } else if (input->pointer.active == 1 && input->pointer.previous_active == 0) {
        if (!func_001703c4(&input->rectangle, input->pointer.position.x, input->pointer.position.y))
            input->state = 1;
        else {
            result = 3;
            input->state |= 2;
        }
    }
    return result;
}

static void position_display(struct BoundDisplayObject *object, float x, float y)
{
    object->base.position[0] = x;
    object->base.position[1] = y;
    switch (func_0017a9a0(&object->base, 0)) {
    case 6:
        func_00181700(object,
                      object->base.position[0], object->base.position[1], object->base.position[2]);
        break;
    case 5:
        func_0015e684(object, 0,
                      object->base.position[0], object->base.position[1], object->base.position[2]);
        break;
    }
}

/* [INFERENCE] Empty per-slot helper preserved for code-generation qualification:
 * replacing this loop with `return 10;` or removing the slot load changes the
 * emitted extent from 0x170 to 0x164 and mismatches; historical helper identity
 * and outlining remain unproved. */
static void tick_slot(struct SoundCacheSlot *slot)
{
    (void)slot;
}

/* [INFERENCE] Slot +0x80 component tick on ScreenResourceManager::handwriting;
 * ScreenResourceManager::onFinish discards the completed slot-loop count. */
int func_001b4d58(struct SoundResourceCache *component)
{
    int i;
    if (component->enabled != 0) {
        for (i = 0; i < 7; ++i) {
            /* ORIGINAL BUG: an enabled component dereferences each input
             * even if its allocation by func_001b4f58 failed. */
            struct TouchSample *input = component->inputs[i];
            func_00170418(&input->pointer);
            if (poll_touch_button(input) != 0) {
                if (i < component->count) {
                    struct SoundCacheSlot *slot;
                    component->current = i;
                    slot = component->slots[0];
                    if (slot != 0 && slot->object != 0)
                        position_display(&slot->object->bound, (3 - i) * -33.0f, 0.0f);
                }
            }
        }
    }
    for (i = 0; i < 10; ++i)
        tick_slot(component->slots[i]);
    return i;
}
