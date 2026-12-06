#include "game/animation.h"

void func_001770cc(struct W6ListController *owner, int index, int enabled)
{
    struct W6ListGroup *group = owner->lists[index];
    if (group != 0) {
        if (enabled) {
            group->flags |= 2;
            group->selected = -1;
        } else {
            group->flags &= ~2u;
        }
        group->base[1] = 0.0f;
        group->base[0] = 0.0f;
    }
}
