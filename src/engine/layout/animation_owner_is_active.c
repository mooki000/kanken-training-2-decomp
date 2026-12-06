#include "game/animation.h"

int func_00174324(const struct W6ListController *owner, int index)
{
    const struct W6ListGroup *group = owner->lists[index];
    return group != 0 ? (group->flags & 1) : 0;
}
