/* [INFERENCE] MessageLayout_SetSlotEnabled: dispatches display activation
 * for a non-null MessageLayout slot by object type (3/5/6). */
#include "game/messages.h"

static __forceinline void set_active(struct DisplayObject *object, int active)
{
    switch (func_0017a9a0(object, 0)) {
    case 3:
        func_00195a08(object, 0, active);
        break;
    case 6:
        func_001826fc(object, active);
        break;
    case 5:
        func_0015e948(object, active);
        break;
    }
}

void func_00170dc0(struct MessageLayout *layout, int index, int enabled)
{
    /* ORIGINAL BUG: layout is not checked for null and index is not bounds-checked
     * against layout->entries. Preserved verbatim for byte match. */
    struct MessageEntry *entry = layout->entries[index];

    if (entry != 0 && entry->object != 0)
        set_active(&entry->object->bound.base, enabled);
}
