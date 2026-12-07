#include "game/command_state.h"
#include "game/property_descriptor.h"
#include "game/screen.h"

void func_001b7e9c(struct MenuOptionGroup *options)
{
    int i;
    struct DisplayHandle **handles = options->handles;
    const float z = 2.0f;

    for (i = 0; i < 4; ++i) {
        struct DisplayHandle *handle = handles[i];
        if (handle != 0 && handle->object == 0) {
            const struct NameTable *table = bss_00290d28[i];
            struct ResourceEvent *object =
                func_0017a818((const struct ResourceDescriptor *)table, 4, 0, 0.0f, 0.0f, z);
            /* ORIGINAL BUG: table (bss_00290d28[i]) is dereferenced without a null check,
             * and func_0017a818 return value is forwarded to func_0017a968 without a null check when table->count > 0.
             * C99 6.7.2.1p13 null-preserving first-member conversions avoid null-base member UB. */
            if (table->count > 0)
                func_0017a968((struct DisplayObject *)(struct BoundDisplayObject *)object, table, 0, 1);
            handle->object = object;
        }
    }
}
