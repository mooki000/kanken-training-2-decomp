#include "game/property_descriptor.h"
#include "game/resource_runtime.h"
#include "game/scene_enter_decls.h"

/* [INFERENCE] Each page's handles point to four-byte AssetSlots, not to
 * grade targets. The final default NameTable has no corresponding slot.
 * These fixed nonempty loops are bottom-tested; a top test changes ARMCC's
 * register allocation for the slot and descriptor tables. */
static struct ResourceEvent *create_top_asset(const struct NameTable *table, float depth)
{
    /* ORIGINAL BUG: descriptor allocation can fail. Neither the descriptor
     * nor the creation result used for a named asset is null-checked. */
    struct ResourceEvent *object = func_0017a818(&table->base, 3, 0, 0.0f, 0.0f, depth);
    if (table->count > 0)
        func_0017a968(&object->bound.base, table, 0, 0);
    return object;
}

static struct ResourceEvent *create_bottom_asset(const struct NameTable *table, float depth)
{
    /* ORIGINAL BUG: descriptor allocation can fail. Neither the descriptor
     * nor the creation result used for a named asset is null-checked. */
    struct ResourceEvent *object = func_0017a818(&table->base, 4, 0, 0.0f, 0.0f, depth);
    if (table->count > 0)
        func_0017a968(&object->bound.base, table, 0, 0);
    return object;
}

void func_001c3218(struct AssetSlot **slots)
{
    int i = 0;
    do {
        struct AssetSlot *slot = slots[i];
        if (slot && !slot->asset) {
            float depth = 1.0f + (float)i * 0.05f;
            slot->asset = create_top_asset(bss_00290fc4[i], depth);
        }
    } while (++i < 3);
}

void func_001c38ac(struct AssetSlot **slots)
{
    int i = 0;
    do {
        struct AssetSlot *slot = slots[i];
        if (slot && !slot->asset) {
            float depth = 1.0f + (float)i * 0.05f;
            slot->asset = create_top_asset(bss_002910b4[i], depth);
        }
    } while (++i < 19);
}

void func_001c4340(struct AssetSlot **slots)
{
    int i = 0;
    do {
        struct AssetSlot *slot = slots[i];
        if (slot && !slot->asset) {
            float depth = 1.0f + (float)i * 0.05f;
            slot->asset = create_bottom_asset(bss_0029101c[i], depth);
        }
    } while (++i < 18);
}
