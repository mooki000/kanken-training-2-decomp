#include "game/screen.h"
#include "game/display_groups.h"

static void set_active(int active, struct ResourceEvent *object)
{
    if (object == 0)
        return;
    switch (func_0017a9a0(&object->bound.base, 0)) {
    case 3: func_00195a08(&object->bound.base, 0, active); break;
    case 6: func_001826fc(&object->bound.base, active); break;
    case 5: func_0015e948(&object->bound.base, active); break;
    }
}

void func_001c2b9c(struct W6DisplayCollection *collection, int active)
{
    int enabled = active != 0;
    struct ResourceEvent **objects = collection->objects[0];
    int i;
    if (objects == 0)
        return;
    for (i = 0; i < 63; ++i)
        set_active(enabled, objects[i]);
}
