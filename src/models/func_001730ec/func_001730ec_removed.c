#include "game/item_entries.h"


unsigned func_001730ec(struct ItemPageSet *set, int category)
{
    unsigned total = 0;
    int i;
    if (set->pages) {
        for (i = 0; i < set->count; ++i) {
            struct ItemPage *entry = set->pages[i];
            /* [INFERENCE] callee identities: armlink-inlined item accessors
             * removed by --remove; identities inferred from the field reads. */
            if (entry && w19_item_category(entry) == category)
                total += w19_item_value(entry);
        }
    }
    return total;
}
