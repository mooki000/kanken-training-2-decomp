#include "game/command_state.h"
#include "game/exp_heap.h"
#include "game/pane_descriptors.h"
#include "game/resource_runtime.h"

void func_001b64b0(struct PairCollection *component)
{
    const struct NameTable **table;
    const struct NameTable **p;
    int i, j, k, count;

    for (i = 0; i < 10; ++i) {
        struct PairHandle *slot = component->entries[i];
        if (!slot)
            continue;
        if (slot->object)
            func_00183208(slot->object);
        slot = component->entries[i];
        if (slot)
            slot->object = 0;
    }

    /* ORIGINAL BUG: unchecked allocation return from func_0019ffa8 */
    p = (const struct NameTable **)func_0019ffa8(4 * sizeof(*table));
    table = p;
    for (i = 0; i < 4; ++i) {
        p[i] = 0;
    }

    count = 0;
    k = 0;
    for (i = 0; i < component->word_count; ++i) {
        for (j = 0; j < component->bits_per_word; ++j) {
            if ((1u << j) & component->mask[i]) {
                table[count] = bss_00247140[k];
                ++count;
            }
            ++k;
            if (k >= 3) {
                break;
            }
        }
    }
    if (count > 0) {
        table[count] = bss_00247140[3];
        func_0017a938(table, -1, 0);
    }
    for (i = 0; i < component->word_count; ++i) {
        component->mask[i] = 0;
    }

    func_001852f8(table);
}
