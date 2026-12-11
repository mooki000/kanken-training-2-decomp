#include "game/resource_runtime.h"
#include "game/runtime.h"
#include "game/screen.h"

static void reset_slot(SelectionCell *slot)
{
    if (slot)
        slot->object = 0;
}

static void release_widget(SelectionCell *slot, TopBgPanel *controller, int index)
{
    if (slot->object)
        func_00183208(slot->object);
    reset_slot(controller->slots[index]);
    func_001852f4(slot);
    controller->slots[index] = 0;
}

static void clear_controller(TopBgPanel *controller)
{
    int index;
    for (index = 0; index < 24; ++index) {
        SelectionCell *slot = controller->slots[index];
        if (slot)
            release_widget(slot, controller, index);
    }
}

/* [INFERENCE] Releases, resets and frees the 24 cells. */
TopBgPanel::~TopBgPanel()
{
    clear_controller(this);
}

/* [INFERENCE] Guard release and static-destructor registration were erased by
 * armlink; the native local static keeps the C++ lifetime semantics (same
 * shape as the accepted func_001b6400 and func_001b44fc). */
extern "C" TopBgPanel *func_0015eae0()
{
    static TopBgPanel bss_002443f0;
    return &bss_002443f0;
}
