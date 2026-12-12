/* Project-written. Singleton getter of the user select bottom slots (0x001c357c): the
 * function-local static is built on first use; its constructor gives every
 * empty entry of the 5-entry array a new slot and keeps an entry that is
 * already set. [INFERENCE] role names. Guard release and the destructor
 * registration were erased by armlink (two inline NOPs), as in the other
 * component getters. */
#include "game/runtime.h"
#include "game/scene_enter_decls.h"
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
inline UserSelectBottomSlots::UserSelectBottomSlots()
{
    AssetSlot **entries = handles;
    for (int i = 0; i < 5; ++i)
        ensure_slot(entries, i);
}

extern "C" UserSelectBottomSlots *func_001c357c()
{
    static UserSelectBottomSlots bss_00290f78;
    return &bss_00290f78;
}
