#include "game/animation.h"

void func_00171db8(struct W6ListController *owner, int index, int child_index, float x, float y)
{
    struct W6ListGroup *group = owner->lists[index];
    if (group) {
        struct W6ListItem *child = group->items[child_index];
        if (child) {
            struct BoundDisplayObject *object;
            child->current_position.x = x;
            child->current_position.y = y;
            /* ORIGINAL BUG: child->object is dereferenced without a null check. */
            object = &child->object->bound;
            object->base.position[0] = x;
            object->base.position[1] = y;
            switch (func_0017a9a0(&object->base, 0)) {
            case 5:
                func_0015e684(object, 0,
                              object->base.position[0], object->base.position[1], object->base.position[2]);
                break;
            case 6:
                func_00181700(object,
                              object->base.position[0], object->base.position[1], object->base.position[2]);
                break;
            }
        }
    }
}
