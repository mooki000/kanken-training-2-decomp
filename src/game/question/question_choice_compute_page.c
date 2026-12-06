#include "game/functions.h"
#include "game/item_pages.h"
#include "game/scene_classes.h"

int func_00178e9c(struct QuestionChoiceScene *state, int step, int select_item)
{
    struct ItemPage *page;
    if (state->page == 0 && step < 0)
        return 0;
    if (state->page == state->page_count - 1 && step > 0)
        return 0;
    state->page += step;
    if (select_item) {
        page = func_0017a4e8(data_0023ecf4, state->page);
        /* ORIGINAL BUG: page returned by func_0017a4e8 is not null-checked
         * before dereferencing page->count on the step < 0 branch. */
        if (step < 0)
            state->item = page->count - 1;
        else
            state->item = 0;
    } else {
        state->item = 0;
    }
    return 1;
}
