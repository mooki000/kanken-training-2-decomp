#include "game/animation.h"

int func_00171d88(const struct W6ListController *owner, int index, int child_index)
{
    int text = -1;
    struct W6ListGroup *const *slot = &owner->lists[index];
    if (*slot && child_index >= 0) {
        const struct W6ListItem *child = (*slot)->items[child_index];
        if (child)
            text = child->saved_frame;
    }
    return text;
}
