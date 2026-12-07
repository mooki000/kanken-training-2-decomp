#include "game/command_state.h"
#include "game/exp_heap.h"
#include "game/functions.h"
#include "game/resource_descriptors.h"
#include "game/resource_runtime.h"
#include "game/selection_components.h"

void func_001ae140(struct W19SelectionPanel *component)
{
    const struct ResourceDescriptor **table;
    const struct ResourceDescriptor **p;
    int i, j, k, count;

    for (i = 0; i < 25; ++i) {
        struct WidgetSlot *slot = component->slots[i];
        if (!slot)
            continue;
        if (slot->object)
            func_00183208(slot->object);
        slot = component->slots[i];
        if (slot)
            slot->object = 0;
    }

    component->selected = -1;
    /* ORIGINAL BUG: unchecked allocation return from func_0019ffa8 */
    table = (const struct ResourceDescriptor **)func_0019ffa8(13 * sizeof(*table));
    p = table;
    for (i = 0; i < 13; ++i) {
        p[i] = 0;
    }

    count = 0;
    k = 0;
    for (i = 0; i < component->controller.word_count; ++i) {
        for (j = 0; j < component->controller.bits_per_word; ++j) {
            if ((1u << j) & component->controller.masks[i]) {
                table[count] = bss_00247098[k];
                ++count;
            }
            ++k;
            if (k >= 12) {
                break;
            }
        }
    }
    if (count > 0) {
        table[count] = bss_00247098[12];
        func_0017a938(table, -1, 0);
    }
    for (i = 0; i < component->controller.word_count; ++i) {
        component->controller.masks[i] = 0;
    }

    func_0019d95c(8, component->archive_index, 0);
    if (component->texture_slot != -1) {
        func_00180314(component->texture_slot);
        component->texture_slot = -1;
    }
    func_001852f8(table);
}
