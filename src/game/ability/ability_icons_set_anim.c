#include "game/display_groups.h"
#include "game/screen.h"
#include "game/property_descriptor.h"

void func_00170fc4(struct W18DisplayCollection *objects, int index, int value)
{
    /* The caller supplies the collection and a nonnegative index. The
     * original checks only the upper bound and the selected slot. */
    if (index < 10 && objects->handles[index] != 0) {
        const struct NameTable *table = bss_00290e98[index];
        if (table->count > 0)
            func_0017a968(objects->handles[index]->asset ? &objects->handles[index]->asset->bound.base : 0,
                         table, value, 1);
    }
}
