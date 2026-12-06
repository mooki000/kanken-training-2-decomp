#include "game/animation.h"
#include "game/menu_controller.h"

static void find_child(struct W6ListController *owner, int index, int child_index,
                       struct W6ListItem **result)
{
    *result = 0;
    if (owner->lists[index] && child_index >= 0)
        *result = owner->lists[index]->items[child_index];
}

/* [INFERENCE] Compiler-inlined helper boundaries are reconstructed; mode is
 * a real setter input, fixed to zero by the public operation below. */
static void update_text(struct W6ListController *owner, int index, int child_index,
                        int text, int mode)
{
    struct W6ListItem *child;
    find_child(owner, index, child_index, &child);
    if (child) {
        /* ORIGINAL BUG: a null child->object is forwarded as a null display
         * object through func_0017a968 to func_00195900 without a guard. */
        func_0017a968(child->object ? &child->object->bound.base : 0, child->table, text, mode);
        child->saved_frame = text;
    }
}

void func_00171d40(struct W6ListController *owner, int index, int child_index, int text)
{
    update_text(owner, index, child_index, text, 0);
}
