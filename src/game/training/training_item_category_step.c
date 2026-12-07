/* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed
 * unchecked to func_0017a4e8, which dereferences set->count unconditionally, and returned
 * page/item pointers are dereferenced unchecked ([INFERENCE] reachability unproved). */
#include "game/animation.h"
#include "game/command_state.h"
#include "game/input.h"
#include "game/item_pages.h"
#include "game/item_text.h"
#include "game/text.h"
#include "game/training_screen.h"

extern void func_001ddfb4(struct QuestionHandwritingScene *screen, int mode);

static float get_seconds(const struct QuestionHandwritingScene *screen) { return screen->elapsed * 0.001f; }
static void set_state(struct QuestionHandwritingScene *screen, int state)
{
    screen->states[screen->current] = state;
    screen->phase = 0;
}

static void switch_layer(struct QuestionHandwritingScene *screen, int layer, int state)
{
    int prev = screen->current;
    screen->current = layer;
    screen->previous = prev;
    screen->states[layer] = state;
    screen->phase = 0;
}

void func_001dfcb0(struct QuestionHandwritingScene *screen)
{
    switch (screen->states[screen->current]) {
    case 1:
        if (screen->mode == 3) {
            func_001686dc(screen, 0);
            func_00181b68(7, 0, 1);
            goto to_layer1;
        } else {
            struct ItemPage *page;
            struct MenuItem *item;
            func_001ddfb4(screen, 1);
            /* ORIGINAL BUG: func_0017a4e8 may return NULL when the page table is empty or
             * unallocated; func_0017a49c and r41279_item_category are invoked without a NULL check. */
            page = func_0017a4e8(data_0023ecf4, screen->page);
            item = func_0017a49c(page, screen->item, 0);
            /* [INFERENCE] Reuse the existing typed signed-byte accessor.
             * The original property load does not establish a helper call,
             * historical identity, outlining or translation-unit membership. */
            screen->kind = r41279_item_category(item);
            screen->elapsed = 0.0f;
            func_00181b68(7, 0, 1);
            set_state(screen, 2);
        }
        break;
    case 2:
        if (func_00177124(7) == 0) {
            screen->elapsed += func_00191134();
            if (get_seconds(screen) >= 1.0f || (bss_004972d8.buttons & 0x200000)) {
                func_00181b68(7, 1, 1);
                set_state(screen, 3);
            }
        }
        break;
    case 3:
        if (func_00177124(7) == 0) {
            func_001ddfb4(screen, 0);
            func_001686dc(screen, 1);
            func_00181b68(7, 0, 1);
            set_state(screen, 4);
        }
        break;
    case 4:
        if (func_00177124(7) == 0) {
to_layer1:
            switch_layer(screen, 1, 5);
        }
        break;
    }
}
