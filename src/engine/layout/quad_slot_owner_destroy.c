/* [INFERENCE] QuadSlotItem / QuadSlotOwner layout and cleanup roles inferred
 * from 4-slot release, field reset, and heap free loop in func_001af304. */
#include "game/selection_collections.h"
#include "game/runtime.h"

struct QuadSlotItem {
    struct ResourceEvent *object;
    unsigned int field04;
    unsigned short field08;
    unsigned short reserved0a;
    unsigned int field0c;
};

struct QuadSlotOwner {
    unsigned char reserved00[0x0c];
    struct QuadSlotItem *slots[4];
};

static void release_slot(struct QuadSlotItem *slot)
{
    if (slot != 0 && slot->object != 0)
        func_00183208(slot->object);
}

static void reset_slot(struct QuadSlotItem *slot)
{
    if (slot != 0) {
        slot->object = 0;
        slot->field04 = 0;
        slot->field08 = 0xff;
        slot->field0c = 0;
    }
}

static void clear_slots(struct QuadSlotOwner *owner)
{
    int i;
    /* ORIGINAL BUG: owner is not null-checked before indexing owner->slots[i]. */
    for (i = 0; i < 4; ++i) {
        struct QuadSlotItem *slot = owner->slots[i];
        if (slot == 0)
            continue;
        release_slot(slot);
        reset_slot(owner->slots[i]);
        func_001852f4(slot);
        owner->slots[i] = 0;
    }
}

struct QuadSlotOwner *func_001af304(struct QuadSlotOwner *owner)
{
    clear_slots(owner);
    return owner;
}
