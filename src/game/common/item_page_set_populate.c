#include "game/glyph_records.h"
#include "game/item_entries.h"
#include "game/item_pages.h"
#include "game/selection.h"
#include "game/text_renderer.h"


static void add_page(struct ItemPageSet *set, int index, int member, int count, int limit)
{
    struct ItemPage *page;
    if (set->pages == 0)
        return;
    page = set->pages[index];
    if (page == 0)
        return;
    func_001677a4(page, index, member, count);
    /* [INFERENCE] armlink-inlined ItemPage::limit setter removed by --remove. */
    set_item_page_limit(page, limit);
}

void func_001e6df8(struct ItemPageSet *set)
{
    int total_index = 0;
    int i;
    func_00167860(set, func_00171d24(set->group));
    set->metrica = (short)func_001dd61c(set->group);
    for (i = 0; i < set->count; ++i) {
        struct ItemPage *page = set->pages[i];
        if (page != 0) {
            int kind = func_00171c58(set->group, i);
            int member = func_00167590(set->group, kind);
            int item_count = func_001674e4(set->group, kind, set->variant);
            int limit = func_001dd44c(set->group, kind, set->variant);
            int j;
            set->metric8 = (short)(set->metric8 + item_count * limit);
            add_page(set, i, member, item_count, limit);
            for (j = 0; j < item_count; ++j) {
                int value, extra;
                func_00173748(0, set->group, total_index, &value, &extra);
                ++total_index;
                func_001676bc(set, page, j, extra, kind, 0);
            }
        }
    }
}
