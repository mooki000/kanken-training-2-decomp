#include "game/character_panel.h"
#include "game/screen.h"

static void set_active(struct WidgetSlot *slot, int enabled)
{
    struct ResourceEvent *event = slot->object;
    struct DisplayObject *object;
    int active = enabled != 0;
    if (event == 0)
        return;
    object = &event->bound.base;
    switch (func_0017a9a0(object, 0)) {
    case 3: func_00195a08(object, 0, active); break;
    case 5: func_0015e948(object, active); break;
    case 6: func_001826fc(object, active); break;
    }
}

static void set_slot(struct CharacterPanel *panel, int slot_idx, int index, int enabled)
{
    struct WidgetSlot *slot = panel->slots[slot_idx];
    if (slot != 0 && slot->object != 0) {
        if (index == 2 && (slot->state.byte_flags[0] & 8))
            index = 1;
        if (index == 0)
            slot->state.flags &= ~8u;
        else
            slot->state.flags |= 8;
        func_0017a968(&slot->object->bound.base, bss_00246f4c[slot_idx], index, 0);
        set_active(slot, enabled);
    }
}

void func_001794e8(struct CharacterPanel *panel, int index)
{
    set_slot(panel, 7, index, 1);
}
