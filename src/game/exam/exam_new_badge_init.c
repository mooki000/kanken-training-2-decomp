#include "game/screen.h"
#include "game/property_descriptor.h"

struct W16SingleDisplay {
    struct DisplayHandle *handle;
};


void func_001c1d4c(struct W16SingleDisplay *state)
{
    struct DisplayHandle *handle = state->handle;
    if (handle != 0 && handle->object == 0) {
        const struct NameTable *table = data_0023efdc[0];
        struct ResourceEvent *object =
            func_0017a818((const struct ResourceDescriptor *)table, 4, 0, 0.0f, 0.0f, 2.2f);
        /* ORIGINAL BUG: label setup is not skipped if allocation fails.
         * C99 6.7.2.1p13 null-preserving first-member conversions avoid null-base member UB. */
        if (table->count > 0)
            func_0017a968((struct DisplayObject *)(struct BoundDisplayObject *)object, table, 0, 0);
        handle->object = object;
    }
}
