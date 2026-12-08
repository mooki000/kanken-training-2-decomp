#include "game/display_groups.h"

namespace {
void clear_slot(SelectionCell *slot)
{
    if (slot)
        slot->object = 0;
}

void clear_slot(PairHandle *slot)
{
    if (slot) {
        slot->object = 0;
        slot->active = 0;
    }
}

template<class Entry> void release_object(Entry *slot)
{
    if (slot->object)
        func_00183208(slot->object);
}

template<class Entry> void release_at(Entry **slots, int index)
{
    release_object(slots[index]);
    clear_slot(slots[index]);  // Release can change which entry occupies the slot.
}

template<class Entry> void destroy_at(Entry **slots, int index)
{
    Entry *owned = slots[index];
    if (owned) {
        release_at(slots, index);
        func_001852f4(owned);
        slots[index] = 0;
    }
}

template<class Entry, int Count> void destroy_all(Entry *(&slots)[Count])
{
    for (int i = 0; i < Count; ++i)
        destroy_at(slots, i);
}
}

/* [INFERENCE] Class names; the two function-local singleton getters load
 * their own object, destructor and __dso_handle for ARM EABI registration. */
ExamResultIconSlots::~ExamResultIconSlots() { destroy_all(slots); }
W17SmallCollection::~W17SmallCollection() { destroy_all(handles); }
