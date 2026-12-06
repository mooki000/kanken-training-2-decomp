#include <string.h>

#include "game/animation.h"

void func_00178fb0(const struct W6ListController *owner, int index,
                   float *width, float *height)
{
    const struct W6ListGroup *group = owner->lists[index];
    if (group != 0) {
        memcpy(width, &group->position[0], sizeof *width);
        memcpy(height, &group->position[1], sizeof *height);
    }
}
