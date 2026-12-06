#include "game/input.h"
#include "game/list_controller.h"

void func_0016f930(const struct W6ListController *owner, int index)
{
    struct W6ListGroup *group = owner->lists[index];
    int i;
    if (group && group->count > 0) {
        group->preserve_selected = 1;
        func_00170418(&group->pointer);
        for (i = 0; i < group->count; ++i) {
            struct W6ListItem *item = group->items[i];
            if (item) {
                item->countdown = 0;
                item->value = 0;
                item->flags &= ~6;
            }
        }
    }
}
