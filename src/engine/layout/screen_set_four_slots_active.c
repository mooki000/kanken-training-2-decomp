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

static void set_slot_active(struct WidgetSlot *slot, int enabled)
{
    if (slot) set_display_active(slot->object, enabled);
}

static void set_index_active(struct Screen *screen, int index, int enabled)
{
    set_slot_active(screen->slots[index], enabled);
}

static void set_four_active(struct Screen *screen, int enabled)
{
    int i; for (i = 0; i < 4; ++i) set_index_active(screen, i, enabled);
}

void func_001af258(struct Screen *screen, int enabled)
{
    set_four_active(screen, enabled);
}
