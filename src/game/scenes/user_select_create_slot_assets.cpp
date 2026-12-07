#include "game/pane_descriptors.h"
#include "game/property_descriptor.h"
#include "game/resource_runtime.h"
#include "game/screen.h"

/* [INFERENCE] Creates the display object for one user-select asset slot on
 * screen 4 from its descriptor table and stores it in the slot. */
static void initializeDisplay(struct AssetSlot *slot, int index, float depth)
{
    struct NameTable *table = bss_00290f8c[index];
    struct ResourceEvent *object = func_0017a818(table, 4, 0, 0.0f, 0.0f, depth);
    /* ORIGINAL BUG: neither bss_00290f8c[index] nor the func_0017a818 result is
     * null-checked; label setup is not skipped if allocation fails. */
    if (table->count > 0)
        func_0017a968(&object->bound.base, table, 0, 1);
    slot->asset = object;
}

/* [INFERENCE] UserSelectScene::onInit helper: fills each present, still-empty
 * slot of the five-entry asset table; slots 3 and 4 sit one unit deeper. */
extern "C" void func_001c3670(struct AssetSlot **slots)
{
    /* Qualification: the local copy of the slot-table pointer is a
     * register-allocation choice (slots in r6, descriptor table in r7); it does
     * not change behaviour. */
    struct AssetSlot **entries = slots;
    for (int i = 0; i < 5; ++i) {
        struct AssetSlot *slot = entries[i];
        if (slot != 0 && slot->asset == 0) {
            float z = 1.5f + i * 0.05f;
            if (i >= 3)
                z += 1.0f;
            initializeDisplay(slot, i, z);
        }
    }
}
