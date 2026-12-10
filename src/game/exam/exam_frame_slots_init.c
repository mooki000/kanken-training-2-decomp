#include "game/property_descriptor.h"
#include "game/resource_runtime.h"
#include "game/screen.h"

/* Keep both initialization layers: flattening them changes register allocation. */
static void initialize_slot(struct PairHandle *slot, int index, float depth)
{
    struct NameTable *table = bss_00290e60[index];
    struct ResourceEvent *object = func_0017a818(&table->base, 3, 0, 0.0f, 0.0f, depth);
    /* No null display reaches 0x0017a968: a failed creation faults inside the
     * factory's own name binding for a named entry, and without one the label
     * call returns before using the display. */
    if (table->count > 0)
        func_0017a968(&object->bound.base, table, 0, 0);
    slot->object = object;
}

static void initialize_slots(struct PairHandle **slots, float step, float base)
{
    int i;
    for (i = 0; i < 3; ++i) {
        struct PairHandle *slot = slots[i];
        if (slot != 0 && slot->object == 0)
            initialize_slot(slot, i, base + (float)i * step);
    }
}

/* [INFERENCE] Creates the exam scene's three result-icon displays
 * (ExamScene::selection_slots, the ExamResultIconSlots singleton) from the
 * frame name tables, stacked from depth 2.2 in 0.05 steps; filled slots are
 * kept. Counterpart of func_001c0f5c. */
void func_001c0fb8(struct ExamResultIconSlots *icons)
{
    initialize_slots(icons->slots, 0.05f, 2.2f);
}
