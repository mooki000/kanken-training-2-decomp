#include "game/screen.h"

void func_00179160(struct W8DisplaySet *set, int index, float x, float y)
{
    struct W8DisplayHandle *handle = set->handles[index];
    struct BoundDisplayObject *bound;
    if (handle == 0)
        return;
    handle->scale.x = x;
    handle->scale.y = y;
    /* ORIGINAL BUG: a non-null handle is assumed to contain a non-null object. */
    bound = &handle->object->bound;
    bound->base.scale[0] = x;
    bound->base.scale[1] = y;
    bound->base.scale[2] = 1.0f;
    switch (func_0017a9a0(&bound->base, 0)) {
    case 5:
        func_0015e474(&bound->base, 0, bound->base.scale[0], bound->base.scale[1], bound->base.scale[2]);
        break;
    case 6:
        func_001816e0(bound, bound->base.scale[0], bound->base.scale[1]);
        break;
    }
}
