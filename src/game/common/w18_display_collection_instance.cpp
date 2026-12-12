/* Project-written. Singleton getter of the ability scene display collection (0x001c1f84): the
 * function-local static is built on first use; its constructor gives every
 * empty entry of the 10-entry array a new slot and keeps an entry that is
 * already set. [INFERENCE] role names. Guard release and the destructor
 * registration were erased by armlink (two inline NOPs), as in the other
 * component getters. */
#include "game/display_groups.h"
#include "game/runtime.h"
#include "game/scene_lifecycle.h"
#include "game/screen.h"

static inline void ensure_slot(AssetSlot **slots, int index)
{
    if (!slots[index])
        slots[index] = new (data_002232d5) AssetSlot;
}

/* Output-shaping: the array is walked through a local pointer and the slot
 * test and store are the helper above (the image copies the array address
 * inside the loop and stores through the copy); indexing the member directly
 * keeps one base register and a smaller frame. The same local array pointer
 * is in the accepted member functions of these owners, e.g. func_001b7e9c
 * (TitleBottomLogoGroup) and func_001c0f5c (ExamResultIconSlots). */
inline W18DisplayCollection::W18DisplayCollection()
{
    AssetSlot **entries = handles;
    for (int i = 0; i < 10; ++i)
        ensure_slot(entries, i);
}

extern "C" W18DisplayCollection *func_001c1f84()
{
    static W18DisplayCollection bss_00290e70;
    return &bss_00290e70;
}
