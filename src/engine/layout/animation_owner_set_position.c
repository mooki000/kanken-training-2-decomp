#include <string.h>

#include "game/animation.h"

void func_00179030(const struct W6ListController *owner, int index,
                   int child_index, float *width, float *height)
{
    const struct W6ListGroup *group = owner->lists[index];
    if (group != 0) {
        const struct W6ListItem *child = group->items[child_index];
        if (child != 0) {
            memcpy(width, &child->current_position.x, sizeof *width);
            memcpy(height, &child->current_position.y, sizeof *height);
        }
    }
}
