#include "game/selection.h"
#include "game/item_pages.h"
#include "game/scene_classes.h"

static __inline struct ItemPage *current_page(struct ItemPageSet *set, int index)
{
    return func_0017a4e8(set, index);
}

/* [INFERENCE] callee identity: inlined by armlink; the eligible body reads ItemPage.count. */
extern int func_001c6af4(const struct ItemPage *page);

void func_00160298(struct QuestionChoiceScene *screen)
{
    /* ORIGINAL BUG: page lookup result is passed unchecked to func_001c6af4. */
    struct ItemPage *page = current_page(data_0023ecf4, screen->page);
    func_00178e98(screen->base.controls, 1);
    if (screen->selection == 0 || (screen->selection == 2 && func_00178144() == 31)) {
        if (screen->page != 0) {
            func_001780c4(screen->base.controls, 1, 0, 1);
            func_001780c4(screen->base.controls, 1, 1, 1);
        } else {
            func_001780c4(screen->base.controls, 1, 0, 0);
            func_001780c4(screen->base.controls, 1, 1, screen->item > 0);
        }
        if (screen->page == screen->page_count - 1) {
            func_001780c4(screen->base.controls, 1, 3, 0);
            func_001780c4(screen->base.controls, 1, 2, func_001c6af4(page) - 1 > screen->item);
        } else {
            func_001780c4(screen->base.controls, 1, 3, 1);
            func_001780c4(screen->base.controls, 1, 2, 1);
        }
    } else {
        func_001780c4(screen->base.controls, 1, 0, 0);
        func_001780c4(screen->base.controls, 1, 1, screen->item > 0);
        func_001780c4(screen->base.controls, 1, 2, func_001c6af4(page) - 1 > screen->item);
        func_001780c4(screen->base.controls, 1, 3, 0);
    }
}
