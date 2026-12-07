#include "game/screen.h"
#include "game/display_animation.h"
#include "game/property_descriptor.h"

static void set_registration_active(struct DisplayRegistration *slot, int active)
{
    struct BoundDisplayObject *object = slot->object;
    if (object) {
        switch (func_0017a9a0(&object->base, 0)) {
        case 3:
            func_00195a08(&object->base, 0, active);
            break;
        case 6:
            func_001826fc(&object->base, active);
            break;
        case 5:
            func_0015e948(&object->base, active);
            break;
        }
    }
}

static void apply_entry(struct DisplayRegistration *const *slots, int index, int active)
{
    /* ORIGINAL BUG: slots is not null-checked, and bss_00290fc4[index] is not
     * null-checked before reading table->count. */
    struct DisplayRegistration *slot = slots[index];
    if (slot) {
        set_registration_active(slot, active);
        if (slot->object) {
            const struct NameTable *table = bss_00290fc4[index];
            if (table->count > 0) {
                func_0017a968(&slot->object->base, table, 0, 0);
                func_0016bf80(slot->object, 0, 100.0f);
            }
        }
    }
}

static __forceinline void set_slot_position(struct DisplayRegistration *const *slots, int index, float x, float y)
{
    struct DisplayRegistration *slot = slots[index];
    struct BoundDisplayObject *object;
    if (!slot)
        return;
    /* ORIGINAL BUG: an existing slot's null object is not checked before the stores. */
    object = slot->object;
    object->base.position[0] = x;
    object->base.position[1] = y;
    switch (func_0017a9a0(&object->base, 0)) {
    case 5:
        func_0015e684(object, 0, object->base.position[0], object->base.position[1], object->base.position[2]);
        break;
    case 6:
        func_00181700(object, object->base.position[0], object->base.position[1], object->base.position[2]);
        break;
    }
}

static __forceinline void show_all(struct DisplayRegistration *const *slots, int active)
{
    int i;
    for (i = 0; i < 3; ++i)
        apply_entry(slots, i, active);
}

void func_001c32f4(struct DisplayRegistration *const *slots, int index, float x, float y)
{
    if (index < 0) {
        show_all(slots, 0);
        return;
    }
    if (index < 3) {
        apply_entry(slots, index, 1);
        set_slot_position(slots, index, x, y);
    }
}
