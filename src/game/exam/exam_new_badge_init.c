#include "game/screen.h"
#include "game/property_descriptor.h"
#include "game/resource_runtime.h"
#include "game/display_animation.h"

void func_001c1d4c(struct DisplayRegistration **slots)
{
    struct DisplayRegistration *slot = slots[0];
    if (slot != 0 && slot->object == 0) {
        const struct NameTable *table = data_0023efdc[0];
        /* ORIGINAL BUG: failed badge descriptor allocation is not checked
         * before the factory reads the descriptor. */
        struct ResourceEvent *object =
            func_0017a818((const struct ResourceDescriptor *)table, 4, 0, 0.0f, 0.0f, 2.2f);
        /* No null display reaches 0x0017a968: a failed creation faults inside
         * the factory's own name binding for a named entry, and without one the
         * label call returns before using the display.
         * C99 6.7.2.1p13 null-preserving first-member conversions avoid null-base member UB. */
        if (table->count > 0)
            func_0017a968((struct DisplayObject *)(struct BoundDisplayObject *)object, table, 0, 0);
        slot->object = (struct DisplayObject *)(struct BoundDisplayObject *)object;
    }
}
