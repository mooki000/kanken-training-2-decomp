#include "game/screen.h"
#include "game/display_animation.h"
#include "game/property_descriptor.h"
#include "game/resource_runtime.h"

/* [INFERENCE] UserSelectScene top-slot show/position helper. Both calls in
 * UserSelectScene_Update pass UserSelectScene::slots3 (+0x234, struct
 * AssetSlot **), so the slot element is the canonical AssetSlot also used by
 * that scene's slot load/release paths. Index -1 hides all three slots. */

static void set_slot_active(struct AssetSlot *slot, int active)
{
    struct ResourceEvent *object = slot->asset;
    if (object) {
        switch (func_0017a9a0(&object->bound.base, 0)) {
        case 3:
            func_00195a08(&object->bound.base, 0, active);
            break;
        case 6:
            func_001826fc(&object->bound.base, active);
            break;
        case 5:
            func_0015e948(&object->bound.base, active);
            break;
        }
    }
}

static void apply_entry(struct AssetSlot *const *slots, int index, int active)
{
    /* ORIGINAL BUG: slots is not null-checked, and bss_00290fc4[index] is not
     * null-checked before reading table->count. */
    struct AssetSlot *slot = slots[index];
    if (slot) {
        set_slot_active(slot, active);
        if (slot->asset) {
            const struct NameTable *table = bss_00290fc4[index];
            if (table->count > 0) {
                func_0017a968(&slot->asset->bound.base, table, 0, 0);
                func_0016bf80(&slot->asset->bound, 0, 100.0f);
            }
        }
    }
}

static __forceinline void set_slot_position(struct AssetSlot *const *slots, int index,
                                              float x, float y)
{
    struct AssetSlot *slot = slots[index];
    struct ResourceEvent *object;
    if (!slot)
        return;
    /* ORIGINAL BUG: an existing slot's null asset is not checked before the stores. */
    object = slot->asset;
    object->bound.base.position[0] = x;
    object->bound.base.position[1] = y;
    switch (func_0017a9a0(&object->bound.base, 0)) {
    case 5:
        func_0015e684(&object->bound, 0, object->bound.base.position[0],
                      object->bound.base.position[1], object->bound.base.position[2]);
        break;
    case 6:
        func_00181700(&object->bound, object->bound.base.position[0],
                      object->bound.base.position[1], object->bound.base.position[2]);
        break;
    }
}

static __forceinline void show_all(struct AssetSlot *const *slots, int active)
{
    int i;
    for (i = 0; i < 3; ++i)
        apply_entry(slots, i, active);
}

void func_001c32f4(struct AssetSlot *const *slots, int index, float x, float y)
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
