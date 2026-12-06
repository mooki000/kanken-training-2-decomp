#include "game/screen.h"
#include "game/object_pool.h"

struct DisplayHandleGroup {
    struct DisplayHandle *handles[9];
};

static struct ResourceEvent *create_panel(const struct NameTable *table, float depth)
{
    struct ResourceEvent *object = func_0017a818(table, 3, 0, 0.0f, 0.0f, depth);
    /* ORIGINAL BUG: label setup is not skipped if allocation fails. */
    if (table->count > 0)
        func_0017a968(&object->base, table, 0, 0);
    return object;
}

void func_001c1b14(struct DisplayHandleGroup *group)
{
    int i = 0;
    do {
        struct DisplayHandle *handle = group->handles[i];
        if (handle != 0 && handle->object == 0) {
            float depth = 1.0f + (float)i * 0.05f;
            handle->object = create_panel(bss_00290e2c[i], depth);
        }
    } while (++i < 9);
}
