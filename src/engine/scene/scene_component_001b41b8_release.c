#include "game/command_state.h"
#include "game/exp_heap.h"
#include "game/functions.h"
#include "game/property_descriptor.h"
#include "game/resource_runtime.h"

void func_001b41b8(struct AnimationState *component)
{
    const struct NameTable **table;
    int i, j, k, count;

    for (i = 0; i < 10; ++i) {
        if (component->slots[i] != 0) {
            struct AnimationSlot *slot;
            if (component->slots[i]->asset != 0) {
                func_00183208(component->slots[i]->asset);
            }
            slot = component->slots[i];
            if (slot != 0) {
                slot->asset = 0;
            }
        }
    }

    /* ORIGINAL BUG: unchecked allocation return from func_0019ffa8 */
    table = (const struct NameTable **)func_0019ffa8(2 * sizeof(*table));
    for (i = 0; i < 2; ++i) {
        table[i] = 0;
    }

    count = 0;
    k = 0;
    for (i = 0; i < component->controller.word_count; ++i) {
        for (j = 0; j < component->controller.bits_per_word; ++j) {
            if ((1u << j) & component->controller.masks[i]) {
                table[count] = data_0023ecc4[k];
                ++count;
            }
            ++k;
            if (k >= 1) {
                break;
            }
        }
    }
    if (count > 0) {
        table[count] = data_0023ecc4[1];
        func_0017a938(table, -1, 0);
    }
    for (i = 0; i < component->controller.word_count; ++i) {
        component->controller.masks[i] = 0;
    }

    func_0016f024(&component->motion);
    component->disabled = 1;
    func_001852f8(table);
}
