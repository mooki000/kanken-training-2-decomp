#include "game/animation.h"

void func_00171db8(struct W6ListController *owner, int index, int child_index, float x, float y)
{
    struct W6ListGroup *group = owner->lists[index];
    if (group) {
        struct W6ListItem *child = group->items[child_index];
        if (child) {
            struct DisplayObject *object;
            child->x = x;
            child->y = y;
            object = child->object;
            object->position[0] = x;
            object->position[1] = y;
            switch (func_0017a9a0(object, 0)) {
            case 5:
                func_0015e684((struct BoundDisplayObject *)object, 0,
                              object->position[0], object->position[1], object->position[2]);
                break;
            case 6:
                func_00181700((struct BoundDisplayObject *)object,
                              object->position[0], object->position[1], object->position[2]);
                break;
            }
        }
    }
}
