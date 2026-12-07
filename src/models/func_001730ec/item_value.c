#include "game/item_entries.h"

/* [INFERENCE] armlink-inlined item value accessor removed by --remove;
 * identity inferred from the word read of the item value. */
unsigned w19_item_value(const struct ItemPage *entry)
{
    return entry->count;
}
