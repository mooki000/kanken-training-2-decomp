#include "game/character_panel.h"
#include "game/pane_descriptors.h"
#include "game/selection.h"

/* [INFERENCE] Activates a slot's display object according to its runtime display
 * object kind. Uses ARMCC intrinsic __schedule_barrier() in case 5 (with
 * __forceinline) to prevent ARMCC 5.04 from folding the constant enabled=1 past
 * the tail-call register restore, preserving retail argument setup. */
static __forceinline void set_active(struct ResourceEvent *event, int enabled)
{
    if (event == 0)
        return;
    struct DisplayObject *object = &event->bound.base;
    switch (func_0017a9a0(object, 0)) {
    case 3:
        func_00195a08(object, 0, enabled);
        break;
    case 5:
        __schedule_barrier();
        func_0015e948(object, enabled);
        break;
    case 6:
        func_001826fc(object, enabled);
        break;
    }
}

/* ORIGINAL BUG: slot_index is not bounds-checked against panel->slots or the
 * bss_00246f7c placement table, and the placement entry is not null-checked. */
extern "C" void func_001b5cc0(struct CharacterPanel *panel, int slot_index, int row)
{
    struct WidgetSlot *slot = panel->slots[slot_index];
    if (slot == 0 || slot->object == 0)
        return;
    struct BoundDisplayObject *object = &slot->object->bound;
    struct PanePlacement *placement = bss_00246f7c[slot_index];
    float x = placement->x;
    if (func_00179148() == 0)
        x = -x;
    float y = placement->y - (float)row * 33.0f;
    object->base.position[0] = x;
    object->base.position[1] = y;
    switch (func_0017a9a0(&object->base, 0)) {
    case 6:
        func_00181700(object, object->base.position[0], object->base.position[1],
                      object->base.position[2]);
        break;
    case 5:
        func_0015e684(object, 0, object->base.position[0], object->base.position[1],
                      object->base.position[2]);
        break;
    }
    set_active(slot->object, 1);
}
