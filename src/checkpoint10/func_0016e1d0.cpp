#include "game/screen.h"
#include "game/selection_collections.h"

inline void ChoiceDisplayHandle::set_active(int enabled)
{
    struct ResourceEvent *event = this->object;
    struct DisplayObject *object;
    if (event == 0)
        return;
    object = &event->bound.base;
    switch (func_0017a9a0(object, 0)) {
    case 3:
        func_00195a08(object, 0, enabled);
        break;
    case 5:
        func_0015e948(object, enabled);
        break;
    case 6:
        func_001826fc(object, enabled);
        break;
    }
}

extern "C" void func_0016e1d0(ChoiceCollection *screen, int index, int enabled)
{
    ChoiceDisplayHandle *slot = screen->entries[index];
    if (slot) {
        switch (index) {
        case 0x31:
        case 0x32:
            slot->active = enabled;
            if (enabled == 0)
                slot->selected = -1;
            break;
        }
        slot->set_active(enabled);
    }
}
