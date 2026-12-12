#include "game/item_text.h"
#include "game/playback_screen.h"
#include "game/training_screen.h"
#include "game/wave2_pure_c_decls.h"

/* [INFERENCE] The judge queries a signed byte like the verdict flag. The
 * shared suppression field remains unsigned: its input writers set 0 or 1.
 * Output-sensitive: a direct unsigned test changes the address calculation. */
static signed char suppression_flag(const struct QuestionHandwritingScene *screen)
{
    return screen->suppress_results;
}

static const struct MenuItem *current_item(const struct QuestionHandwritingScene *screen);
static void advance_layer(struct QuestionHandwritingScene *screen, int layer, int next);
static void enter_overlay(struct QuestionHandwritingScene *screen, int layer, int next);
static void judge_answer(struct QuestionHandwritingScene *screen);

/* [INFERENCE] Grade the current item, then wait for feedback before changing
 * layers. A suppressed answer is treated as incorrect even on a text match.
 * Output-sensitive: switch on the current step and keep grading separate;
 * merging the two changes allocation on the paths out of feedback.
 * ORIGINAL BUG: current indexes states[8] unchecked. The dispatcher calls
 * this step on layer 3; an out-of-range layer on this path is unproved. */
void func_001df9d0(struct QuestionHandwritingScene *screen)
{
    const int state = screen->states[screen->current];
    switch (state) {
    case 18:
        judge_answer(screen);
        break;
    case 19:
        if (func_001b5c88(screen->base.characters))
            return;
        if (screen->display_mode == 2) {
            func_00168f40(screen->base.characters, 0);
            func_00168f10(screen->base.characters, 0);
        }
        if (func_0016f9f0() && !screen->flag1bd)
            advance_layer(screen, 4, 21);
        else
            advance_layer(screen, 5, 27);
        break;
    case 20:
        if (!screen->phase) {
            screen->phase = 1;
            func_001770cc(screen->base.controls, 0, 1);
            func_001770cc(screen->base.controls, 1, 1);
            func_001770cc(screen->base.controls, 2, 1);
            func_00177c58(screen, -2);
        }
        switch (func_001689c8(screen)) {
        case 0:
        case 1:
            return;
        case 2:
            enter_overlay(screen, 7, 42);
            return;
        case 3:
            advance_layer(screen, 6, 39);
            return;
        }
        if (func_0017710c(screen->base.controls, 2) == 3) {
            func_00168dd0(screen, 1);
            advance_layer(screen, 4, 21);
        }
        func_00177598(screen->base.message, func_001775a4(screen->base.animation), 0.0f);
        break;
    }
}

static const struct MenuItem *current_item(const struct QuestionHandwritingScene *screen)
{
    /* ORIGINAL BUG: unchecked data_0023ecf4, page and item. The page lookup
     * reads set->count even for a missing set. An empty set or absent table
     * yields a null page; neither index is validated here. [INFERENCE]
     * State 9 already assumes a live selection. Reachability is unproved. */
    struct ItemPage *page = func_0017a4e8(data_0023ecf4, screen->page);
    return func_0017a49c(page, screen->item, 0);
}

/* [INFERENCE] Ordinary transitions retain the outgoing layer while changing
 * current; the layer-7 detour saves the return layer first. The store order
 * and helper split are output-sensitive, not recovered method boundaries. */
static void advance_layer(struct QuestionHandwritingScene *screen, int layer, int next)
{
    int previous = screen->current;
    screen->current = layer;
    screen->previous = previous;
    screen->states[layer] = next;
    screen->phase = 0;
}

static void enter_overlay(struct QuestionHandwritingScene *screen, int layer, int next)
{
    screen->previous = screen->current;
    screen->current = layer;
    screen->states[layer] = next;
    screen->phase = 0;
}

/* flag1bd records failure; the result consumer instead takes success.
 * Output-sensitive: pass the inverse of the stored verdict in each branch. */
static void judge_answer(struct QuestionHandwritingScene *screen)
{
    if (func_001b5214(screen->base.characters, current_item(screen)) &&
        !suppression_flag(screen)) {
        func_0015e31c(1, 0x100001a);
        func_00179e5c(screen->base.characters, 0, 1);
        screen->flag1bd = 0;
        func_001ddde4(screen, !screen->flag1bd);
    } else {
        func_0015e31c(1, 0x100001b);
        func_00179e5c(screen->base.characters, 1, 1);
        screen->flag1bd = 1;
        func_001ddde4(screen, !screen->flag1bd);
    }
    if (screen->mode != 3 && screen->flag1bd == 1 && func_0016f9d8())
        func_001794e8(screen->base.characters, 2);
    screen->states[screen->current] = 19;
    screen->phase = 0;
}
