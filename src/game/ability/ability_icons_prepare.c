#include "game/display_groups.h"
#include "game/property_descriptor.h"
#include "game/screen.h"

/* [INFERENCE] Initializes up to ten ability icon display handles in order. */
static void initialize_ability_icon_display(struct AssetSlot *handle,
                                            int index,
                                            float x,
                                            float z,
                                            float y)
{
    struct NameTable *table = bss_00290e98[index];
    struct ResourceEvent *object =
        func_0017a818((const struct ResourceDescriptor *)table, 4, 0, x, y, z);
    /* The descriptor must be valid already: the creator consumes it before this
     * count check. No null display reaches 0x0017a968: a failed creation faults
     * inside the factory's own name binding for a named entry, and without one
     * the label call returns before using the display. */
    if (table->count > 0)
        func_0017a968((struct DisplayObject *)object, table, 0, 0);
    handle->asset = object;
}

static void initialize_ability_icon_displays(struct AssetSlot *const *handles)
{
    int i;
    for (i = 0; i < 10; ++i) {
        struct AssetSlot *handle = handles[i];
        if (handle != 0 && handle->asset == 0)
            initialize_ability_icon_display(handle, i, 0.0f, 1.5f + (float)i * 0.05f, 0.0f);
    }
}

void func_001c2020(struct W18DisplayCollection *collection)
{
    initialize_ability_icon_displays(collection->handles);
}
