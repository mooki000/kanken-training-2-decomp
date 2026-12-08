#include "game/screen.h"

#include "game/selection_collections.h"

static void set_active(int active, struct DisplayObject *object)
{
    if (object == 0)
        return;
    switch (func_0017a9a0(object, 0)) {
    case 3: func_00195a08(object, 0, active); break;
    case 6: func_001826fc(object, active); break;
    case 5: func_0015e948(object, active); break;
    }
}

/* ARMCC: force the dispatch/store helper into the successful flag branch. */
static __forceinline void update_handle(struct PairHandle *handle, int active, int initialized)
{
    /* Null-preserving conversion through the two initial members. */
    set_active(active, (struct DisplayObject *)(struct BoundDisplayObject *)handle->object);
    handle->active = initialized;
}

void func_00173dac(struct ExamResultIconSlots *icons, int index, int active)
{
    struct PairHandle *handle = icons->slots[index];
    if (handle) {
        int initialized = handle->active != 0;
        if (initialized) update_handle(handle, active, initialized);
    }
}
