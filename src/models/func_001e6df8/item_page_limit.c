#include "game/item_entries.h"

/* [INFERENCE] armlink-inlined ItemPage::limit setter removed by --remove;
 * the inferred field operation does not establish historical helper identity. */
void set_item_page_limit(struct ItemPage *page, int limit)
{
    page->limit = (signed char)limit;
}
