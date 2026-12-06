#include "game/animation.h"

void func_00179e40(struct W6ListController *owner, int index,
                   float x, float y, float width, float height)
{
    struct W6ListGroup *panel = owner->lists[index];
    if (panel != 0)
        func_001670e4(&panel->bounds, x, y, width, height);
}
