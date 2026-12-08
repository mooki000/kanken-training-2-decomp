#include "game/item_pages.h"

/* [INFERENCE] Signed flag byte of text row `index` of an item page. */
int func_0015f834(const struct ItemPage *page, int index)
{
    return page->flags[index];
}
