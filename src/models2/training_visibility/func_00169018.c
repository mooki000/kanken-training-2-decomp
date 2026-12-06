#include "game/training_screen.h"
#include "game/item_pages.h"
#include "game/item_text.h"

void func_00169018(struct QuestionHandwritingScene *state, int enabled)
{
    if (state->audio_phase) {
        if (enabled) {
            /* ORIGINAL BUG: func_0017a4e8 may return NULL for an empty or
             * unallocated page set (and dereferences data_0023ecf4 without a
             * null check), yet page is passed directly to func_0017a49c which
             * dereferences page unconditionally before any check. */
            struct ItemPage *page = func_0017a4e8(data_0023ecf4, state->page);
            struct MenuItem *item = func_0017a49c(page, state->item, 0);
            /* [INFERENCE] Reuse the existing typed signed-byte accessor.
             * The original property load does not establish a helper call,
             * historical identity, outlining or translation-unit membership. */
            if (item != 0 && r41279_item_category(item) == 19) {
                struct WidgetPosition position;
                func_001ad6d0(state->base.message, 0, -1);
                position.x = -8.0f;
                position.y = 24.0f;
                func_001ad6ec(state->base.message, position);
            }
        }
        func_00177b84(state->base.message, enabled);
    }
}
