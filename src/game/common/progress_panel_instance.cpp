#include "game/resource_runtime.h"
#include "game/runtime.h"
#include "game/screen.h"
#include "game/selection_collections.h"

static void release_slot(ProgressSlot *slot)
{
    if (slot != 0 && slot->object != 0)
        func_00183208(slot->object);
}

static void reset_slot(ProgressSlot *slot)
{
    if (slot != 0) {
        slot->object = 0;
        slot->table = 0;
        slot->flag = 0xff;
        slot->timer = 0;
    }
}

static void clear_slots(ProgressPanel *owner)
{
    int i;
    for (i = 0; i < 4; ++i) {
        ProgressSlot *slot = owner->slots[i];
        if (slot == 0)
            continue;
        release_slot(slot);
        reset_slot(owner->slots[i]);
        func_001852f4(slot);
        owner->slots[i] = 0;
    }
}

/* [INFERENCE] Releases, resets and frees the four progress slots. */
ProgressPanel::~ProgressPanel()
{
    clear_slots(this);
}

/* [INFERENCE] Guard release and static-destructor registration were erased by
 * armlink; the native local static keeps the C++ lifetime semantics (same
 * shape as the accepted func_001b6400 and func_001b44fc). */
extern "C" ProgressPanel *func_001aea80()
{
    static ProgressPanel bss_00247150;
    return &bss_00247150;
}
