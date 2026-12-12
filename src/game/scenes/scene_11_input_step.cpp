/* [INFERENCE] QuestionHandwritingScene::onSubUpdate dispatches layer 2 here.
 * States 9..17 run the prompt, practice selection and answer entry.
 * L034_set_input_enabled, L034_get_selected, set_character_panel_minimum
 * and QHS_set_flag94 are candidate-only R1 helpers, inlined and removed
 * by armlink. The resulting accesses do not prove historical calls,
 * helper identities or file boundaries. */
#include "game/animation.h"
#include "game/character_panel.h"
#include "game/command_state.h"
#include "game/display_animation.h"
#include "game/input.h"
#include "game/item_pages.h"
#include "game/item_text.h"
#include "game/messages.h"
#include "game/motion_screen.h"
#include "game/runtime.h"
#include "game/screen.h"
#include "game/screen_operations.h"
#include "game/selection.h"
#include "game/text.h"
#include "game/training_screen.h"

static void set_state(QuestionHandwritingScene *screen, int state);
static void switch_layer(QuestionHandwritingScene *screen, int layer, int state);
static void enter_result_layer(QuestionHandwritingScene *screen, int layer, int state);
static int step_prompt_audio(QuestionHandwritingScene *screen);

/* The separate prompt-audio and finish helpers affect inlining of the
 * surrounding state machine. Keep input cleanup ahead of the layer change. */
static void finish_input(QuestionHandwritingScene *screen)
{
    func_00178e98(screen->controls, 2);
    func_00179068(screen->controls, 8, 0);
    func_001770cc(screen->controls, 0, 0);
    func_001770cc(screen->controls, 1, 0);
    func_001770cc(screen->controls, 2, 0);
    func_0016dbc4(screen->controller);
    func_0016d4f8(screen->controller);
    L034_set_input_enabled(screen->characters, 0);
    QHS_set_flag94(screen->characters, 0);
    func_001793e4(screen->characters, 0);
    func_00168dd0(screen, 1);
    enter_result_layer(screen, 3, 18);
}

/* The initial selection and later changes share the same text refresh.
 * The explicit initial/requested branches matter: passing the index by
 * value instead changes the zero store and the surrounding scheduling.
 * ORIGINAL BUG: With an invalid practice index, func_00178f5c returns
 * null, passed unchecked to the copy. At least 128 nonzero code units
 * fill text; func_00178f28 then writes the terminator past the end.
 * [INFERENCE] Reachability with valid resources is unknown. */
static void refresh_practice(QuestionHandwritingScene *screen, bool initial)
{
    ItemPageSet *pageset;
    ItemPage *page;
    MenuItem *item;
    const unsigned short *txt;
    if (initial)
        screen->practice_selected = 0;
    else
        screen->practice_selected = screen->practice_requested;
    pageset = data_0023ecf4;
    page = func_0017a4e8(pageset, screen->page);
    item = func_0017a49c(page, screen->item, 0);
    txt = func_00178f5c(item, screen->practice_selected);
    func_00178f28(screen->text, sizeof(screen->text), txt);
    func_0016e61c(screen->characters, screen->answer_index, screen->text[0]);
}

/* Keep the explicit enabled/disabled paths: passing a comparison directly
 * changes the three conditional argument setups. */
static void set_mode_controls(QuestionHandwritingScene *screen)
{
    int active = 1;
    if (screen->mode == 3)
        active = 0;
    func_001793e4(screen->characters, active);
}

/* ORIGINAL BUG: Prompt setup and practice refresh both pass the set and
 * page unchecked and use the returned item unchecked. The page and item
 * indices are not validated here. [INFERENCE] Reachability with missing
 * or inconsistent resources is unknown. */
void func_001dfe88(QuestionHandwritingScene *screen)
{
    ItemPageSet *pageset;
    switch (screen->states[screen->current]) {
    case 9:
        if (screen->phase == 0) {
            ItemPage *page;
            MenuItem *item;
            int first;
            int second;
            screen->phase = 1;
            pageset = data_0023ecf4;
            page = func_0017a4e8(pageset, screen->page);
            item = func_0017a49c(page, screen->item, 0);
            func_00177740(item, &first, &second);
            if (second != -1) {
                screen->audio_id = second;
                screen->audio_phase = 1;
            } else {
                screen->audio_phase = 0;
            }
        }
        if (!step_prompt_audio(screen))
            return;
        func_001dd884(screen);
        func_001690a8(screen, 1);
        func_001686dc(screen, 0);
        screen->elapsed = 0.0f;
        screen->suppress_results = 0;
        screen->flag1bd = 0;
        screen->answer_index = 0;
        screen->char_limit = 0;
        func_001770cc(screen->controls, 0, 0);
        func_001770cc(screen->controls, 1, 0);
        func_001770cc(screen->controls, 2, 0);
        set_character_panel_minimum(screen->characters, screen->char_limit);
        func_001793e4(screen->characters, 0);
        switch (screen->display_mode) {
        case 0:
            set_state(screen, 10);
            return;
        case 1:
            if (screen->audio_mode == 2)
                func_00179724(screen->characters, 2, 0);
            if (screen->item == 0 && screen->first_flag == 1) {
                set_state(screen, 12);
                return;
            }
            set_state(screen, 15);
            return;
        case 2:
            set_state(screen, 16);
            return;
        }
        break;
    case 10:
        if (screen->phase == 0) {
            screen->phase = 1;
            func_001770cc(screen->controls, 0, 1);
            func_001770cc(screen->controls, 1, 1);
            func_001770cc(screen->controls, 2, 1);
            func_00178e98(screen->controls, 0);
            func_00178e98(screen->controls, 1);
            func_00178e98(screen->controls, 2);
            set_mode_controls(screen);
            screen->drawing_state = 0;
            L034_set_input_enabled(screen->characters, 1);
        }
        if (L034_get_selected(screen->characters) != screen->answer_index)
            screen->answer_index = L034_get_selected(screen->characters);
        func_00177598(screen->message, func_001775a4(screen->animation), 0.0f);
        switch (func_001689c8(screen)) {
        case 0:
        case 1:
            return;
        /* The two interruptions share the drawing reset below, but
         * commit the layer and state in different orders. Folding them
         * into switch_layer changes the store schedule. */
        case 2:
            screen->previous = screen->current;
            screen->states[7] = 42;
            screen->phase = 0;
            screen->current = 7;
            break;
        case 3: {
            int prev = screen->current;
            screen->current = 6;
            screen->states[6] = 39;
            screen->previous = prev;
            screen->phase = 0;
            break;
        }
        default:
            func_001e30a0(screen);
            return;
        }
        screen->score = 100;
        screen->progress = 0.0f;
        func_0016dbc4(screen->controller);
        func_0016d4f8(screen->controller);
        func_00178e98(screen->controls, 2);
        func_001770cc(screen->controls, 2, 0);
        return;
    case 11:
        if (screen->phase == 0) {
            screen->phase = 1;
            func_001770cc(screen->controls, 0, 1);
            func_001770cc(screen->controls, 1, 1);
            func_001770cc(screen->controls, 2, 1);
            func_00178e98(screen->controls, 0);
            func_00178e98(screen->controls, 1);
            set_mode_controls(screen);
            refresh_practice(screen, true);
        }
        func_00177598(screen->message, func_001775a4(screen->animation), 0.0f);
        switch (func_001689c8(screen)) {
        case 0:
        case 1:
            return;
        case 2:
            switch_layer(screen, 7, 42);
            return;
        case 3:
            switch_layer(screen, 6, 39);
            return;
        }
        if (screen->practice_requested != screen->practice_selected) {
            refresh_practice(screen, false);
        }
        switch (func_0017710c(screen->controls, 2)) {
        case 0:
            set_state(screen, 17);
            break;
        case 2:
            screen->suppress_results = 1;
            set_state(screen, 17);
            break;
        case 4:
            screen->answer_index = 0;
            func_00179ed4(screen->characters, 1);
            func_0016dc50(screen->characters, screen->answer_index);
            func_00177c58(screen, -5);
            func_00179724(screen->characters, 2, 0);
            set_state(screen, 14);
            break;
        case 5:
            screen->answer_index = 1;
            func_0016dc50(screen->characters, screen->answer_index);
            func_00177c58(screen, -6);
            func_00179724(screen->characters, 2, 1);
            func_001770cc(screen->controls, 0, 0);
            func_001770cc(screen->controls, 1, 0);
            func_001770cc(screen->controls, 2, 0);
            set_state(screen, 14);
            break;
        }
        break;
    case 12:
        if (screen->elapsed <= 0.0f) {
            screen->elapsed = 1.0f;
            func_001696b8(screen);
        }
        if (!func_00178fd4(screen->controls, 8)) {
            screen->elapsed = 0.0f;
            set_state(screen, 13);
        }
        break;
    case 13:
        if (screen->phase == 0) {
            screen->phase = 1;
            screen->alpha = 0;
        }
        screen->alpha += 25;
        if (screen->alpha >= 250) {
            screen->alpha = 255;
            set_state(screen, 11);
        }
        func_00168cec(screen->characters, screen->alpha);
        break;
    case 15: {
        int i;
        unsigned char a;
        if (screen->phase == 0) {
            screen->phase = 1;
            screen->alpha = 0;
            func_001696b8(screen);
        }
        screen->alpha += 25;
        if (screen->alpha >= 250) {
            screen->alpha = 255;
            set_state(screen, 11);
        }
        a = screen->alpha;
        for (i = 0; i < 20; ++i)
            func_00175ab8(screen->display, i + 8, 79, 79, 79, a);
        func_00168cec(screen->characters, a);
        break;
    }
    case 14: {
        int i;
        unsigned char a;
        if (screen->phase == 0) {
            screen->phase = 1;
            screen->alpha = 255;
        }
        screen->alpha -= 25;
        if (screen->alpha <= 5) {
            MotionKeyPair keys;
            screen->alpha = 0;
            keys = data_00218728;
            func_0016cf80(screen->controls, 8, keys.keys);
            set_state(screen, 15);
        }
        a = screen->alpha;
        for (i = 0; i < 20; ++i)
            func_00175ab8(screen->display, i + 8, 79, 79, 79, a);
        func_00168cec(screen->characters, a);
        break;
    }
    case 16:
        if (screen->phase == 0) {
            screen->phase = 1;
            func_001770cc(screen->controls, 0, 1);
            func_001770cc(screen->controls, 1, 1);
            func_001770cc(screen->controls, 2, 1);
            func_00178e98(screen->controls, 0);
            func_00178e98(screen->controls, 1);
            func_00178e98(screen->controls, 2);
            set_mode_controls(screen);
            QHS_set_flag94(screen->characters, 1);
        }
        if (screen->phase == 1) {
            if (func_0016e03c(screen->characters, 0) == 0) {
                func_00177c58(screen, -8);
                screen->phase = 2;
            }
        } else {
            if (func_0016e03c(screen->characters, 0) != 0) {
                func_00177c58(screen, -9);
                screen->phase = 1;
            }
        }
        switch (func_001689c8(screen)) {
        case 0:
        case 1:
            return;
        case 2:
            switch_layer(screen, 7, 42);
            /* A shared exit inside this switch keeps the following
             * control dispatch exclusive to unhandled actions. Moving
             * it outside or duplicating the reset changes the tail. */
            goto reset_input;
        case 3:
            switch_layer(screen, 6, 39);
        reset_input:
            screen->score = 100;
            screen->progress = 0.0f;
            func_00178e98(screen->controls, 2);
            func_001770cc(screen->controls, 2, 0);
            return;
        }
        switch (func_0017710c(screen->controls, 2)) {
        case 0:
            screen->practice_selected = -1;
            screen->audio_mode = 0;
            screen->display_mode = 0;
            func_0016dc94(screen->controller, 0);
            /* ORIGINAL BUG: answer_index advances twice without a bound.
             * The panel clamps its own selection, not the scene index:
             * the result of func_0016dc50 is ignored. [INFERENCE] Normal
             * entry from state 9 starts at zero; overflow is unproved. */
            screen->answer_index++;
            func_0016e61c(screen->characters, screen->answer_index, 0x2193);
            screen->answer_index++;
            func_0016dc50(screen->characters, screen->answer_index);
            screen->char_limit = 2;
            set_character_panel_minimum(screen->characters, screen->char_limit);
            func_00168f40(screen->characters, 0);
            set_state(screen, 10);
            break;
        case 6:
            screen->suppress_results = 1;
            set_state(screen, 17);
            break;
        }
        break;
    case 17:
        finish_input(screen);
        break;
    }
}

static void set_state(QuestionHandwritingScene *screen, int state)
{
    screen->states[screen->current] = state;
    screen->phase = 0;
}

static void switch_layer(QuestionHandwritingScene *screen, int layer, int state)
{
    screen->previous = screen->current;
    screen->states[layer] = state;
    screen->current = layer;
    screen->phase = 0;
}

static int step_prompt_audio(QuestionHandwritingScene *screen)
{
    if (screen->audio_phase == 0 || screen->audio_phase == 3)
        return 1;
    if (screen->audio_phase == 1) {
        func_0017771c(screen->message, screen->audio_id);
        func_00186598();
        screen->audio_phase++;
        return 0;
    }
    if (screen->audio_phase == 2) {
        if (func_0019efd0() != 0)
            return 0;
        func_001775e0(screen->message);
        func_00169018(screen, 1);
        screen->audio_phase++;
    }
    return 1;
}

/* [INFERENCE] Layer 3 follows answer entry. Unlike a modal interruption,
 * this transition starts the new layer and clears its phase before writing
 * the state. Keeping it separate from switch_layer preserves that order. */
static void enter_result_layer(QuestionHandwritingScene *screen, int layer, int state)
{
    int prev = screen->current;
    screen->current = layer;
    screen->phase = 0;
    screen->previous = prev;
    screen->states[layer] = state;
}
