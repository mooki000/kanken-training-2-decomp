#include "game/command_state.h"
#include "game/exp_heap.h"
#include "game/pane_descriptors.h"
#include "game/resource_runtime.h"

static const struct NameTable **alloc_zero_12(void)
{
    /* ORIGINAL BUG: unchecked allocation return from func_0019ffa8. */
    const struct NameTable **p = (const struct NameTable **)func_0019ffa8(12 * sizeof(*p));
    int i;
    for (i = 0; i < 12; ++i)
        p[i] = 0;
    return p;
}

void func_001aeb30(struct ProgressPanel *component)
{
    const struct NameTable **descriptors;
    int i;
    int j;
    int out_count;
    int descriptor_index;

    for (i = 0; i < 4; ++i) {
        struct ProgressSlot *slot = component->slots[i];
        if (slot) {
            if (slot->object)
                func_00183208(slot->object);
            slot = component->slots[i];
            if (slot) {
                slot->object = 0;
                slot->table = 0;
                slot->flag = 0xff;
                slot->timer = 0;
            }
        }
    }

    descriptors = alloc_zero_12();

    out_count = 0;
    descriptor_index = 0;
    for (i = 0; i < component->controller.word_count; ++i) {
        for (j = 0; j < component->controller.bits_per_word; ++j) {
            if (component->controller.masks[i] & (1u << j))
                descriptors[out_count++] = bss_0024716c[descriptor_index];
            ++descriptor_index;
            if (descriptor_index >= 11)
                break;
        }
    }

    if (out_count > 0) {
        descriptors[out_count] = bss_0024716c[11];
        func_0017a938(descriptors, -1, 0);
    }

    for (i = 0; i < component->controller.word_count; ++i)
        component->controller.masks[i] = 0;

    func_001852f8(descriptors);
}
