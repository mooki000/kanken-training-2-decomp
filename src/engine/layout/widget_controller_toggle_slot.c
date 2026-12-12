#include "game/selection_components.h"

static void set_widget_active(struct SelectionCell *slot, int active)
{
    struct ResourceEvent *event = slot->object;
    struct DisplayObject *object;
    if (event == 0)
        return;
    object = &event->bound.base;
    switch (func_0017a9a0(object, 0)) {
    case 3:
        func_00195a08(object, 0, active);
        break;
    case 5:
        func_0015e948(object, active);
        break;
    case 6:
        func_001826fc(object, active);
        break;
    }
}

/* [INFERENCE] func_001ae75c operates on the same selection cells both
 * when hiding all 25 and when it calls this helper to reveal two of them. */
void func_001ae888(struct W19SelectionPanel *panel, int index, int active)
{
    /* ORIGINAL BUG: a category other than -1 is forwarded unchecked by
     * func_001ae75c. An invalid index would access outside the slot array. */
    struct SelectionCell *slot = panel->slots[index];
    if (slot != 0)
        set_widget_active(slot, active);
}
