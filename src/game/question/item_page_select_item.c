/* Project-written. Returns item `index` of a page and keeps the page's cached
 * kind in step with it (0x0017a49c): when the item's kind differs from the
 * cached one the cache is updated and *changed receives the new kind,
 * otherwise *changed receives -1. [INFERENCE] role names.
 * The two kind reads are calls to the out-of-line accessor menu_item_kind
 * (src/models/func_0017a49c/item_kind.c), which armlink inlined and removed. */
#include "game/item_pages.h"
#include "game/item_text.h"
#include "game/text.h"

struct MenuItem *func_0017a49c(struct ItemPage *page, int index, int *changed)
{
    /* ORIGINAL BUG: index is not checked against page->count, and the item is
     * not null-tested before its kind is read: an index outside
     * [0, count) reads past the object array and dereferences that word.
     * [INFERENCE] The callers pass the current item of a populated page. */
    struct MenuItem *item = page->objects[index];
    signed char kind = -1;

    if (menu_item_kind(item) != page->cached_kind) {
        kind = menu_item_kind(item);
        page->cached_kind = kind;
    }
    if (changed)
        *changed = kind;
    return item;
}
