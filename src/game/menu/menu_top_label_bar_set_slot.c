#include "game/pane_descriptors.h"
#include "game/screen.h"
#include "game/screen_transition.h"

/* [INFERENCE] Top-label bar slot and controller layout matching func_001c2f10 / func_0016f608. */
struct TopLabelSlot {
    float duration;
    struct BoundDisplayObject *object;
};

struct TopLabelBar {
    int selected;
    struct TopLabelSlot *slots[11];
};

static void set_display_active(struct DisplayObject *object, int active)
{
    unsigned type = func_0017a9a0(object, 0);
    if (type == 3) {
        func_00195a08(object, 0, active);
        return;
    }
    if (type == 5)
        goto set_type_five;
    if (type == 6)
        func_001826fc(object, active);
    return;
set_type_five:
    func_0015e948(object, active);
}

void func_001c2f10(struct TopLabelBar *bar, int index, int active)
{
    /* ORIGINAL BUG: index is not bounds-checked against bar->slots[11] or bss_00290dd8[index],
     * and table = bss_00290dd8[index] is dereferenced (table->count) without a null check
     * ([INFERENCE] gameplay reachability of out-of-range index or null descriptor is unproved). */
    struct TopLabelSlot *slot = bar->slots[index];
    const struct NameTable *table;
    struct BoundDisplayObject *object;

    if (slot == 0)
        return;
    table = bss_00290dd8[index];
    if (active != 0 && table->count > 0)
        slot->duration = 2000.0f;
    else
        slot->duration = 0.0f;
    object = slot->object;
    if (object == 0)
        return;
    set_display_active(&object->base, active);
    if (table->count > 0) {
        func_0017a968(&object->base, table, 0, 0);
        func_0016f534(object, 0, 0.0f);
    }
}
