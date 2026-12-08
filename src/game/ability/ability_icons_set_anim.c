#include "game/display_groups.h"
#include "game/screen.h"
#include "game/property_descriptor.h"

void func_00170fc4(struct W18DisplayCollection *objects, int index, int value)
{
    /* ORIGINAL BUG: index < 0, objects == NULL, and bss_00290e98[index] == NULL
     * are not checked before indexing handles[index] / table->count ([INFERENCE]
     * gameplay reachability unproved). */
    if (index < 10 && objects->handles[index] != 0) {
        const struct NameTable *table = bss_00290e98[index];
        if (table->count > 0)
            func_0017a968(objects->handles[index]->object ? &objects->handles[index]->object->bound.base : 0,
                         table, value, 1);
    }
}
