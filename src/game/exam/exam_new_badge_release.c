#include "game/command_state.h"
#include "game/resource_runtime.h"
#include "game/display_animation.h"
#include "game/property_descriptor.h"


/* ARMCC inline spelling retains the reset on the reloaded slot. */
static __inline void reset_slot(struct DisplayRegistration *slot)
{
    if (slot != 0) {
        slot->object = 0;
        slot->enabled = 0;
    }
}

void func_001c1cfc(struct DisplayRegistration **slots)
{
    if (slots[0] != 0) {
        if (slots[0]->object != 0)
            /* The registered display is the initial member of the allocated event. */
            func_00183208((struct ResourceEvent *)(struct BoundDisplayObject *)slots[0]->object);
        reset_slot(slots[0]);
    }
    func_0017a938(data_0023efdc, -1, 0);
}
