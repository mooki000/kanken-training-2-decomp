#include "game/selection_collections.h"
#include "game/w11_control.h"
static void clear_slot(struct SelectionCell *slot)
{
    if (slot != 0)
        slot->object = 0;
}

void func_001729bc(struct SelectionSet2 *group)
{
    int index = 0;
    do {
        clear_slot(group->cells[index]);
    } while (++index < 2);
}
