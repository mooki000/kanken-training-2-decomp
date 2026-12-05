#include "game/animation.h"

int func_0017710c(const struct W6ListController *owner, int index)
{
    const struct W6ListGroup *group = owner->lists[index];
    return group != 0 ? group->selected : -1;
}
