#include "game/item_pages.h"
#include "game/runtime.h"

void func_0015f5e4(ItemPage *page)
{
    int i;
    /* ORIGINAL BUG: a nonpositive count discards any remaining allocations without releasing them. */
    if (page->count > 0) {
        if (page->objects) {
            for (i = 0; i < page->count; ++i)
                if (page->objects[i]) {
                    delete page->objects[i];
                    page->objects[i] = 0;
                }
            func_0019e08c(page->objects);
        }
        if (page->values) {
            for (i = 0; i < page->count; ++i)
                if (page->values[i]) {
                    func_0019e08c(page->values[i]);
                    page->values[i] = 0;
                }
            func_0019e08c(page->values);
        }
        if (page->flags)
            func_0019e08c(page->flags);
    }
    page->group = -1;
    page->kind = -1;
    page->configured = -1;
    page->cached_kind = -1;
    page->count = 0;
    page->objects = 0;
    page->limit = 0;
    page->values = 0;
    page->flags = 0;
}
