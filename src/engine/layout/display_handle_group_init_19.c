#include "game/property_descriptor.h"
#include "game/screen.h"

struct NineteenPanelSet {
    struct DisplayHandle *handles[19];
};

static struct ResourceEvent *create_panel(const struct NameTable *table, float depth)
{
    struct ResourceEvent *object = func_0017a818(table, 3, 0, 0.0f, 0.0f, depth);
    /* ORIGINAL BUG: label setup is not skipped if allocation fails. */
    if (table->count > 0)
        func_0017a968(&object->base, table, 0, 0);
    return object;
}

void func_001c38ac(struct NineteenPanelSet *set)
{
    int i = 0;
    do {
        struct DisplayHandle *handle = set->handles[i];
        if (handle && !handle->object) {
            float depth = 1.0f + (float)i * 0.05f;
            handle->object = create_panel(bss_002910b4[i], depth);
        }
    } while (++i < 19);
}
