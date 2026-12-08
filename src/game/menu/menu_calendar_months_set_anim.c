#include "game/object_pool.h"
#include "game/display_groups.h"


void func_001c1bf0(struct W17SmallCollection *collection, int index, int value)
{
    struct SelectionCell *handle = collection->handles[index];
    if (handle)
        func_0017a968(handle->object ? &handle->object->bound.base : 0,
                     bss_00290e2c[index], value, 1);
}
