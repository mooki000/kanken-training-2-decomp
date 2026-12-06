#include "game/animation.h"
void func_00175a5c(struct W6ListController *owner, int index,
                   float x, float y, float width, float height)
{
    struct W6ListGroup *group = owner->lists[index];
    if (group != 0) {
        x -= 160.0f;
        y += 120.0f;
        func_001670e4(&group->clip_rect, x, y, width, height);
    }
}
