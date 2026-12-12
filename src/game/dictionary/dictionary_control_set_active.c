#include "game/w11_control.h"
static __inline void set_object_active(struct ResourceEvent *event, int enabled)
{
    if (event != 0) {
        struct DisplayObject *object = &event->bound.base;
        switch (func_0017a9a0(object, 0)) {
        case 3: func_00195a08(object, 0, enabled); break;
        case 5: func_0015e948(object, enabled); break;
        case 6: func_001826fc(object, enabled); break;
        }
    }
}

void func_0016ff68(struct DictionaryChoiceCollection *screen, int index, int enabled)
{
    struct ChoiceDisplayHandle *slot = screen->entries[index];
    if (slot != 0) {
        slot->active = enabled;
        if (enabled == 0)
            slot->selected = -1;
        set_object_active(slot->object, enabled);
    }
}
