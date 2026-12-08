#include "game/item_pages.h"

void func_0015f7e4(struct ItemPage *page)
{
    int i;
    page->cached_kind = -1;
    for (i = 0; i < page->count; ++i) {
        unsigned short *row = page->values[i];
        int j;
        /* The row local and eight code-unit stores compile to four word clears. */
        for (j = 0; j < 8; ++j)
            row[j] = 0;
        page->flags[i] = 0;
    }
}
