#include "game/category_progress.h"
#include "game/display_groups.h"

namespace {

void release_resource(AssetSlot *slot)
{
    if (slot && slot->asset)
        func_00183208(slot->asset);
}

void reset_resource(AssetSlot *slot)
{
    if (slot)
        slot->asset = 0;
}

void release_at(AssetSlot **slots, int index)
{
    release_resource(slots[index]);
    /* The release callback can change which allocation occupies the slot. */
    reset_resource(slots[index]);
}

void destroy_at(AssetSlot **slots, int index)
{
    AssetSlot *allocation = slots[index];
    if (allocation) {
        release_at(slots, index);
        func_001852f4(allocation);
        slots[index] = 0;
    }
}

template<int Count>
void clear_slots(AssetSlot **slots)
{
    for (int index = 0; index < Count; ++index)
        destroy_at(slots, index);
}

} // namespace

/* [INFERENCE] The corresponding static singleton getters register each
 * collection's destructor. Array bounds come directly from the shared owners. */
MenuOptionGroup::~MenuOptionGroup()
{
    clear_slots<sizeof(handles) / sizeof(handles[0])>(handles);
}

W18DisplayCollection::~W18DisplayCollection()
{
    clear_slots<sizeof(handles) / sizeof(handles[0])>(handles);
}

L044TrainingFrame::~L044TrainingFrame()
{
    clear_slots<sizeof(slots) / sizeof(slots[0])>(slots);
}

TitleBottomLogoGroup::~TitleBottomLogoGroup()
{
    clear_slots<sizeof(handles) / sizeof(handles[0])>(handles);
}

/* [INFERENCE] Registered by the user select and setup scene owner getters;
 * each owner is three, five, nineteen or eighteen four-byte AssetSlots. */
UserSelectBottomSlots::~UserSelectBottomSlots()
{
    clear_slots<sizeof(handles) / sizeof(handles[0])>(handles);
}

UserSetupBottomSlots::~UserSetupBottomSlots()
{
    clear_slots<sizeof(handles) / sizeof(handles[0])>(handles);
}

UserSelectTopSlots::~UserSelectTopSlots()
{
    clear_slots<sizeof(handles) / sizeof(handles[0])>(handles);
}

UserSetupTopSlots::~UserSetupTopSlots()
{
    clear_slots<sizeof(handles) / sizeof(handles[0])>(handles);
}
