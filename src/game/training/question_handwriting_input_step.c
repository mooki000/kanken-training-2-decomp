#include "game/training_screen.h"
#include "game/animation.h"
#include "game/selection.h"
#include "game/screen_operations.h"

/* [INFERENCE] Handwriting answer-input step of the question-handwriting scene:
 * list button 2 selects finish (0), clear (1) or cancel (2); the drawing
 * input is then advanced through idle (0), drawing (1) and recognized (2), and
 * each recognized character is written into the answer panel. The
 * drawing-state getter is the armlink-inlined helper already modelled by
 * src/models/func_001b9f18/drawing_state.c; its historical identity is
 * unrecovered. */

static void set_state(struct QuestionHandwritingScene *screen, int state)
{
    screen->states[screen->current] = state;
    screen->phase = 0;
}

/* ORIGINAL BUG: the current layer index is not bounds-checked against
 * states[8], and answer_index is advanced without an upper bound before
 * func_0016dc50 normalizes it. */
void func_001e30a0(struct QuestionHandwritingScene *screen)
{
    switch (func_0017710c(screen->base.controls, 2)) {
    case 0:
finish:
        set_state(screen, 17);
        return;
    case 1:
        if (screen->drawing_state != 2) {
            if (screen->answer_index > screen->char_limit) {
                screen->answer_index = func_00179ed4(screen->base.characters, 1);
            } else if (screen->answer_index == screen->char_limit) {
                if (func_0016e03c(screen->base.characters, screen->char_limit)) {
                    func_00179ed4(screen->base.characters, 1);
                }
            }
            func_0016dc50(screen->base.characters, screen->answer_index);
        }
        screen->drawing_state = 0;
        break;
    case 2:
        screen->suppress_results = 1;
        goto finish;
    }

    switch (screen->drawing_state) {
    case 0:
        func_00178e98(screen->base.controls, 2);
        if (func_0016e03c(screen->base.characters, screen->char_limit)) {
            func_00177c58(screen, 1);
start_drawing:
            func_0016dbc4(screen->base.controller);
            screen->drawing_state = 1;
        } else {
            func_00177c58(screen, 0);
            goto start_drawing;
        }
        break;
    case 1:
        if (scene_drawing_state(screen->base.controller) == 2) {
            func_00177c58(screen, -3);
            screen->drawing_state = 2;
        }
        break;
    case 2:
        if (func_0016d2fc(screen->base.controller)) {
            screen->text[0] = func_0016d2dc(screen->base.controller);
            if (screen->text[0] != 0) {
                func_0016e61c(screen->base.characters, screen->answer_index, screen->text[0]);
                ++screen->answer_index;
                screen->answer_index = func_0016dc50(screen->base.characters, screen->answer_index);
            }
            screen->drawing_state = 0;
        }
        break;
    }
    func_0016d038(screen->base.controller);
}
