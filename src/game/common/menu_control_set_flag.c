#include "game/selection.h"

void func_00179068(struct W6ListController *control, int index, int enabled)
{
    struct W6ListGroup *group = control->lists[index];
    if (group != 0) {
        if (enabled)
            group->flags |= 4;
        else
            group->flags &= ~4u;
    }
}
