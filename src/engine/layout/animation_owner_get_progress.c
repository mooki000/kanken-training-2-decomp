#include "game/animation.h"

float func_00179008(const struct W6ListController *owner, int index, int previous)
{
    const struct W6ListGroup *group = owner->lists[index];
    if (group == 0)
        return 0.0f;
    return previous ? group->base[1] : group->base[0];
}
