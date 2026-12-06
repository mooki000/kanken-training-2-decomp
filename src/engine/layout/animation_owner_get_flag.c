#include "game/animation.h"

int func_001770b4(const struct W6ListController *owner, int index)
{
    const struct W6ListGroup *group = owner->lists[index];
    return group != 0 ? group->mode : -1;
}
