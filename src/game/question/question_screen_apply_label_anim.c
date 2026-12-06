#include "game/screen.h"
#include "game/selection_collections.h"

void func_001b7c9c(struct ChoiceCollection *screen, int index, int value,
                   const struct NameTable *const *labels)
{
    struct ChoiceDisplayHandle *slot = screen->entries[index];
    if (slot != 0) {
        /* ORIGINAL BUG: a null slot->object is forwarded as a null display
         * object through func_0017a968 to func_00195900 without a guard. */
        if (index == 0x31 || index == 0x32) {
            if (slot->active != 0 && slot->selected != value) {
                slot->selected = value;
                func_0017a968(slot->object != 0 ? &slot->object->bound.base : 0,
                              labels[index - 0x31], value, 1);
            }
        } else {
            func_0017a968(slot->object != 0 ? &slot->object->bound.base : 0,
                          labels[index - 0x31], value, 0);
        }
    }
}
