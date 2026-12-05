#include "game/animation.h"

void func_00179e00(struct W6ListController *owner, int index, float x, float y)
{
    struct W6ListGroup *panel = owner->lists[index];
    if (panel != 0) {
        panel->position[0] = func_0016702c(&panel->bounds, x);
        panel->position[1] = func_00167000(&panel->bounds, y);
    }
}
