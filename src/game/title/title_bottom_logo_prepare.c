#include "game/command_state.h"
#include "game/property_descriptor.h"
#include "game/screen.h"

void func_001b7e9c(struct TitleBottomLogoGroup *options)
{
    int i;
    struct AssetSlot **handles = options->handles;
    const float z = 2.0f;

    for (i = 0; i < 4; ++i) {
        struct AssetSlot *handle = handles[i];
        if (handle != 0 && handle->asset == 0) {
            const struct NameTable *table = bss_00290d28[i];
            struct ResourceEvent *object =
                func_0017a818((const struct ResourceDescriptor *)table, 4, 0, 0.0f, 0.0f, z);
            /* No null display reaches 0x0017a968: a failed creation faults
             * inside the factory's own name binding for a named entry, and
             * without one the label call returns before using the display.
             * Cast through the two initial members without dereferencing it. */
            if (table->count > 0)
                func_0017a968((struct DisplayObject *)(struct BoundDisplayObject *)object, table, 0, 1);
            handle->asset = object;
        }
    }
}
