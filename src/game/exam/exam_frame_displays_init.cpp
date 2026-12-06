#include "game/pane_descriptors.h"
#include "game/screen.h"

struct ExamFrameDisplayGroup {
    struct DisplayHandle *handles[3];
};

static void initializeDisplay(struct DisplayHandle *handle, int index, float depth)
{
    struct NameTable *table = bss_00290e60[index];
    struct ResourceEvent *object = func_0017a818(table, 3, 0, 0.0f, 0.0f, depth);
    /* ORIGINAL BUG: label setup is not skipped if allocation fails. */
    if (table->count > 0)
        func_0017a968(&object->base, table, 0, 0);
    handle->object = object;
}

template <int Count>
static void initialize_displays(struct DisplayHandle *(&handles)[Count], float step, float base)
{
    for (int i = 0; i < Count; ++i) {
        struct DisplayHandle *handle = handles[i];
        if (handle != 0 && handle->object == 0)
            initializeDisplay(handle, i, base + (float)i * step);
    }
}

extern "C" void func_001c0fb8(struct ExamFrameDisplayGroup *group)
{
    initialize_displays(group->handles, 0.05f, 2.2f);
}
