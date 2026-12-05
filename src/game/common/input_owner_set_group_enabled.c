#include "game/training_screen.h"

void func_00175a90(struct W6ListController *owner, int index, int enabled)
{
    struct W6ListGroup *item = owner->lists[index];
    if (item) {
        if (enabled)
            item->flags |= 8;
        else
            item->flags &= ~8u;
    }
}
