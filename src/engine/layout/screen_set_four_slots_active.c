#include "game/screen.h"

static void set_display_active(struct ResourceEvent *object, int enabled)
{
    if (!object) return;
    switch (func_0017a9a0(&object->bound.base, 0)) {
    case 3: func_00195a08(&object->bound.base, 0, enabled); break;
    case 6: func_001826fc(&object->bound.base, enabled); break;
    case 5: func_0015e948(&object->bound.base, enabled); break;
    }
}

static void set_slot_active(struct ProgressSlot *slot, int enabled)
{
    if (slot) set_display_active(slot->object, enabled);
}

static void set_index_active(struct ProgressPanel *panel, int index, int enabled)
{
    set_slot_active(panel->slots[index], enabled);
}

static void set_four_active(struct ProgressPanel *panel, int enabled)
{
    int i; for (i = 0; i < 4; ++i) set_index_active(panel, i, enabled);
}

void func_001af258(struct ProgressPanel *panel, int enabled)
{
    set_four_active(panel, enabled);
}
