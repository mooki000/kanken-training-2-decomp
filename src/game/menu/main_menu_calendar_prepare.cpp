#include "game/screen.h"
#include "game/display_groups.h"
#include "game/pane_descriptors.h"

extern "C" void func_001c2a34(W6DisplayCollection *collection)
{
    ResourceEvent **objects = collection->objects[0];
    if (objects != 0) {
        const struct NameTable *table = bss_00290d8c[5];
        float z = 2.1f + 0.001f;
        {
            ResourceEvent *object = func_0017a818(table, 3, 0, 0.0f, 0.0f, z);
            /* ORIGINAL BUG: label setup is not skipped if allocation fails. */
            if (table->count > 0)
                func_0017a968(&object->base, table, 0, 1);
            objects[62] = object;
        }
        {
            const struct NameTable *day_table = bss_00290d8c[3];
            for (int i = 0; i < 31; ++i) {
                ResourceEvent *object = func_0017a818(day_table, 3, 0, 0.0f, 0.0f, z);
                /* ORIGINAL BUG: label setup is not skipped if allocation fails. */
                if (day_table->count > 0)
                    func_0017a968(&object->base, day_table, i, 0);
                objects[i] = object;
            }
        }
        {
            const struct NameTable *icon_table = bss_00290d8c[4];
            z += 0.05f;
            for (int i = 0; i < 31; ++i) {
                ResourceEvent *object = func_0017a818(icon_table, 3, 0, 0.0f, 0.0f, z);
                /* ORIGINAL BUG: label setup is not skipped if allocation fails. */
                if (icon_table->count > 0)
                    func_0017a968(&object->base, icon_table, i % 3, 0);
                objects[31 + i] = object;
            }
        }
    }
}
