#include "game/selection.h"

static void apply_item(struct W6ListItem *item, int label, int mode)
{
    /* ORIGINAL BUG: a null item->object is forwarded as a null display object
     * through func_0017a968 to func_00195900 without a guard. */
    if (item)
        func_0017a968((struct DisplayObject *)item->object, item->table, label, mode);
}

static void apply_group(struct W6ListGroup *group, int item_index, int label, int mode)
{
    if (group && item_index >= 0)
        apply_item(group->items[item_index], label, mode);
}

void func_001e89e8(struct W6ListController *controller, int group_index,
                   int item_index, int label, int mode)
{
    apply_group(controller->lists[group_index], item_index, label, mode);
}
