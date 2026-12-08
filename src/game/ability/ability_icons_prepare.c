#include "game/display_groups.h"
#include "game/property_descriptor.h"
#include "game/screen.h"

/* [INFERENCE] Initializes up to ten ability icon display handles in order. */
static void initialize_ability_icon_display(struct DisplayHandle *handle,
                                            int index,
                                            float x,
                                            float z,
                                            float y)
{
    struct NameTable *table = bss_00290e98[index];
    struct ResourceEvent *object =
        func_0017a818((const struct ResourceDescriptor *)table, 4, 0, x, y, z);
    /* ORIGINAL BUG: table (bss_00290e98[index]) is not null-checked before
     * table->count, and func_0017a818 may return NULL while func_0017a968 is
     * still called when table->count > 0. */
    if (table->count > 0)
        func_0017a968((struct DisplayObject *)object, table, 0, 0);
    handle->object = object;
}

static void initialize_ability_icon_displays(struct DisplayHandle *const *handles)
{
    int i;
    /* ORIGINAL BUG: handles is not null-checked before indexing handles[i]. */
    for (i = 0; i < 10; ++i) {
        struct DisplayHandle *handle = handles[i];
        if (handle != 0 && handle->object == 0)
            initialize_ability_icon_display(handle, i, 0.0f, 1.5f + (float)i * 0.05f, 0.0f);
    }
}

void func_001c2020(struct W18DisplayCollection *collection)
{
    initialize_ability_icon_displays(collection->handles);
}
