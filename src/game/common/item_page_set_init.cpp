#include "game/item_entries.h"

extern "C" void func_00167860(ItemPageSet *set, int count)
{
    set->count = count;
    set->pages = static_cast<ItemPage **>(func_00193110(count * sizeof(*set->pages), data_002232d5));
    /* ORIGINAL BUG: the entry array allocation is not checked before it is filled. */
    for (int i = 0; i < set->count; ++i) {
        ItemPage *entry = static_cast<ItemPage *>(func_0019d788(sizeof(ItemPage)));
        if (entry != 0)
            entry = func_0015f84c(entry);
        set->pages[i] = entry;
    }
}
