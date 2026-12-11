#include "game/resource_runtime.h"
#include "game/runtime.h"
#include "game/selection_collections.h"

static void release_slot(SelectionCell *slot)
{
    if (slot != 0 && slot->object != 0)
        func_00183208(slot->object);
}

static void reset_slot(SelectionCell *slot)
{
    if (slot != 0)
        slot->object = 0;
}

static void clear_slots(W6HandlePanel10 *controller)
{
    int i;
    for (i = 0; i < 10; ++i) {
        if (controller->slots[i] != 0) {
            SelectionCell *slot = controller->slots[i];
            release_slot(controller->slots[i]);
            reset_slot(controller->slots[i]);
            func_001852f4(slot);
            controller->slots[i] = 0;
        }
    }
}

W6HandlePanel10::~W6HandlePanel10()
{
    clear_slots(this);
}

/* [INFERENCE] Guard release and static-destructor registration were erased by
 * armlink; the native local static keeps the C++ lifetime semantics (same
 * shape as the accepted func_001b6400 and func_001b44fc). */
extern "C" W6HandlePanel10 *func_001acf28()
{
    static W6HandlePanel10 bss_00246888;
    return &bss_00246888;
}
