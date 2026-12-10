#include "game/pane_descriptors.h"

static void initializeDisplay(struct AssetSlot *handle, int index, float depth)
{
    struct NameTable *table = bss_00290d54[index];
    struct ResourceEvent *object = func_0017a818(table, 3, 0, 0.0f, 0.0f, depth);
    /* No null display reaches 0x0017a968: a failed creation faults inside the
     * factory's own name binding for a named entry, and without one the label
     * call returns before using the display. */
    if (table->count > 0)
        func_0017a968(reinterpret_cast<DisplayObject *>(
                          reinterpret_cast<BoundDisplayObject *>(object)), table, 0, 0);
    handle->asset = object;
}

template <int Count>
static void initialize_option_displays(struct AssetSlot *(&handles)[Count])
{
    for (int i = 0; i < Count; ++i) {
        struct AssetSlot *handle = handles[i];
        if (handle != 0 && handle->asset == 0)
            initializeDisplay(handle, i, 2.0f);
    }
}
extern "C" void func_001b6c90(struct MenuOptionGroup *options)
{
    initialize_option_displays(options->handles);
}
