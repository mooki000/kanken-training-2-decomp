#include "game/item_pages.h"
#include "game/text.h"

/* [INFERENCE] Tiny MenuItem accessors inlined at every call and removed by armlink
 * (rule R1); neither helper identity nor original spelling is recovered. */
const unsigned short *tier4_item_hint_detail_text(const struct MenuItem *item)
{
    return item->hint_detail_text;
}

int tier4_item_name_count(const struct MenuItem *item)
{
    return item->tables[1].count;
}
