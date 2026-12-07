#include "game/audio.h"
#include "game/task_runtime.h"

int func_0015e320(unsigned slot, unsigned resource)
{
    int index = (int)slot;
    if (!bss_0029f540.active) {
        return 0;
    }
    if (index == -1) {
        int i;
        const struct RuntimeActiveSlot *entry = bss_0029f540.slots;
        for (i = 0; i < 16; ++i, ++entry) {
            if (entry->identifier == -1) {
                break;
            }
        }
        index = i;
    }
    if (index == 16) {
        return -1;
    }
    {
        /* ORIGINAL BUG: caller-supplied slot values outside -1..15 (other than 16) are not bounds-checked. */
        struct RuntimeActiveSlot *target = &bss_0029f540.slots[index];
        target->identifier = (int)resource;
        func_001d018c(bss_0029f540.starter, target->track, resource, 0);
    }
    return index;
}
