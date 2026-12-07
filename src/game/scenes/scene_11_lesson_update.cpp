/* ORIGINAL BUG: data_0023ecf4 (allocated via non-throwing startup allocator) is passed
 * unchecked to func_0017a4e8 (which dereferences set->count unconditionally) at five call
 * sites, and returned page/item pointers are dereferenced unchecked ([INFERENCE] reachability unproved). */
#include "game/item_pages.h"
#include "game/text.h"
#include "game/item_text.h"
#include "game/command_state.h"
#include "game/display_animation.h"
#include "game/sound_controller.h"
#include "game/training_screen.h"
#include "game/playback_screen.h"

static void set_lesson_state(QuestionHandwritingScene *state, int next);
static int finish_lesson_audio(QuestionHandwritingScene *state);
static void hide_lesson_audio(QuestionHandwritingScene *state);
static void change_layer(QuestionHandwritingScene *s, int layer, int next);

void func_001df028(QuestionHandwritingScene *state)
{
    /* ORIGINAL BUG: missing page/item lookups reach unchecked metadata/text getters. */
    switch (state->states[state->current]) {
    case 0x1b:
        func_0015e31c(2, 0x100001c);
        func_00168dd0(state, 1);
        func_001b3ac4(state->items, state->lesson_view);
        func_00177adc(state->items, state->lesson_view, 0);
        if (state->alternate) {
            func_00177a84(state->items, state->lesson_view, 1, 1);
            func_001779ec(state->items, state->lesson_view, 1, 1);
        } else {
            func_001779ec(state->items, state->lesson_view, 1, 0);
        }
        state->selected_part = state->lesson_view;
        func_0016f174(state->animation, 1);
        func_00177b28(state->controls, 0);
        {
            int enabled = 1;
            if (state->mode == 3)
                enabled = 0;
            func_001793e4(state->characters, enabled);
        }
        {
            int enabled = 0;
            if (state->display_mode == 1)
                func_00179068(state->controls, 8, enabled);
        }
        state->showing_link = 0;
        set_lesson_state(state, 0x1c);
        break;
    case 0x1c:
        if (func_00177b3c(state->items, state->lesson_view)) {
            func_00168a4c(state, 1, 1);
            set_lesson_state(state, 0x1d);
        }
        break;
    case 0x1d:
        if (!state->showing_link) {
            if (state->phase == 0) {
                int kind, audio_id;
                struct ItemPage *page;
                struct MenuItem *item;
                state->phase = 1;
                page = func_0017a4e8(data_0023ecf4, state->page);
                item = func_0017a49c(page, state->item, 0);
                func_00177740(item, &kind, &audio_id);
                if (audio_id == -1) {
                    state->audio_phase = 0;
                } else {
                    state->audio_id = audio_id;
                    state->audio_phase = 1;
                }
                func_001690a8(state, 0);
            }
            if (state->audio_phase != 0 && state->audio_phase != 3) {
                if (state->audio_phase == 1) {
begin_audio:
                    func_0017771c(state->message, state->audio_id);
                    func_00186598();
                    ++state->audio_phase;
                    return;
                }
                if (state->audio_phase == 2) {
                    if (finish_lesson_audio(state))
                        return;
                }
            }
        }
        if (state->phase == 1) {
            state->phase = 2;
            func_00177adc(state->items, state->lesson_view, 1);
        }
        func_00177598(state->message, func_001775a4(state->animation), 0.0f);
        if (func_00177b70(state->items, state->lesson_view) == 1) {
            state->showing_link = 1;
            func_00177adc(state->items, state->lesson_view, 0);
            set_lesson_state(state, 0x25);
        } else if (func_00177564(state->items, state->lesson_view)) {
            state->showing_link = 0;
            func_00168a4c(state, 0, 1);
            set_lesson_state(state, 0x1e);
        }
        break;
    case 0x1e:
        if (state->audio_phase != 0 && state->audio_phase != 3) {
            if (state->audio_phase == 1) {
                goto begin_audio;
            }
            if (state->audio_phase == 2) {
                if (finish_lesson_audio(state))
                    return;
            }
        }
        {
            int result = func_00177b70(state->items, state->lesson_view);
            if (result == 0) {
                func_001b3ac4(state->items, 0xd);
                func_00177adc(state->items, 0xd, 0);
                state->selected_part = 0xd;
                func_00177b84(state->message, 0);
                func_00177520(state->message);
                set_lesson_state(state, 0x1f);
            } else if (result == 2) {
                state->selected_part = -1;
                func_00177b28(state->controls, 1);
                func_0016f174(state->animation, 0);
                {
                    int enabled = 1;
                    if (state->mode == 3)
                        enabled = 0;
                    func_001793e4(state->characters, enabled);
                }
                {
                    int enabled = 1;
                    if (state->display_mode == 1)
                        func_00179068(state->controls, 8, enabled);
                }
                change_layer(state, 4, 0x15);
            }
        }
        break;
    case 0x1f:
        if (func_00177b3c(state->items, 0xd)) {
            func_00168a4c(state, 1, 0);
            hide_lesson_audio(state);
            func_001774e0(state->secondary, 1);
            set_lesson_state(state, 0x20);
        }
        break;
    case 0x20:
        if (!func_001dcebc(state->secondary)) {
            struct ItemPage *page;
            const unsigned short *text;
            int audio_id;
            state->character_index = 0;
            page = func_0017a4e8(data_0023ecf4, state->page);
            func_0017a49c(page, state->item, 0);
            text = func_00168e80(state);
            state->character = text[state->character_index];
            audio_id = func_0017749c(state->secondary, state->character);
            if (audio_id == -1) {
                state->character = 0;
            } else {
                func_0017771c(state->message, audio_id);
                func_00186598();
            }
            set_lesson_state(state, 0x21);
        }
        break;
    case 0x21:
        if (!func_0019efd0()) {
            if (state->phase == 0) {
                state->phase = 1;
                func_00177354(state->message, state->character);
            } else {
                func_001773cc(state->message, state->secondary, state->character);
                func_0017a258(state->animation, func_0017a424(state->message), 260.0f);
                func_0017a164(state->indicators, func_0017a210(state->animation));
                set_lesson_state(state, 0x22);
            }
        }
        break;
    case 0x22:
        if (state->phase == 0) {
            state->phase = 1;
            func_00177adc(state->items, 0xd, 1);
        }
        if (func_00177564(state->items, 0xd)) {
            func_0017731c(state->secondary);
            func_00168a4c(state, 0, 1);
            func_00177b84(state->message, 0);
            func_00177520(state->message);
            set_lesson_state(state, 0x24);
        } else {
            struct ItemPage *page;
            const unsigned short *text;
            int length, idx;
            page = func_0017a4e8(data_0023ecf4, state->page);
            func_0017a49c(page, state->item, 0);
            text = func_00168e80(state);
            length = func_0017adc4(text);
            idx = func_001b4920(state->handwriting);
            if (idx >= 0 && idx < length && state->character_index != idx) {
                int audio_id;
                struct ItemPageSet *set;
                state->character_index = idx;
                func_0015e31c(1, 0x1000015);
                set = data_0023ecf4;
                page = func_0017a4e8(set, state->page);
                func_0017a49c(page, state->item, 0);
                text = func_00168e80(state);
                state->character = text[state->character_index];
                audio_id = func_0017749c(state->secondary, state->character);
                if (audio_id == -1) {
                    state->character = 0;
                } else {
                    func_0017771c(state->message, audio_id);
                    func_00186598();
                }
                func_00177adc(state->items, 0xd, 0);
                set_lesson_state(state, 0x21);
            } else {
                func_00177598(state->message, func_001775a4(state->animation), 0.0f);
            }
        }
        break;
    case 0x24:
        if (func_00177b70(state->items, 0xd) != -1) {
            func_001b3ac4(state->items, state->lesson_view);
            func_00177adc(state->items, state->lesson_view, 0);
            state->selected_part = state->lesson_view;
            func_00177b84(state->message, 0);
            func_00177520(state->message);
            set_lesson_state(state, 0x1c);
        }
        break;
    case 0x25:
        func_001772dc(state->primary, 1);
        set_lesson_state(state, 0x26);
        break;
    case 0x26:
        if (!func_001dcae0(state->primary)) {
            struct ItemPage *page = func_0017a4e8(data_0023ecf4, state->page);
            struct MenuItem *item = func_0017a49c(page, state->item, 0);
            const unsigned short *text = func_00179090(item);
            if (text) {
                short indices[8];
                int found = func_001771fc(state->primary, text, indices, 8, 0);
                func_00177198(state->message, state->primary, found ? indices[0] : -1);
                func_0017a258(state->animation, func_0017a424(state->message), 260.0f);
                func_0017a164(state->indicators, func_0017a210(state->animation));
            }
            func_00177160(state->primary);
            func_00177adc(state->items, state->lesson_view, 1);
            set_lesson_state(state, 0x1d);
        }
        break;
    }
}

static void set_lesson_state(QuestionHandwritingScene *state, int next)
{
    state->states[state->current] = next;
    state->phase = 0;
}

static int finish_lesson_audio(QuestionHandwritingScene *state)
{
    if (func_0019efd0())
        return 1;
    func_001775e0(state->message);
    func_00169018(state, 1);
    state->audio_phase++;
    return 0;
}

static void hide_lesson_audio(QuestionHandwritingScene *state)
{
    if (state->audio_phase != 0) {
        func_00169018(state, 0);
        state->audio_phase = 0;
    }
}


static void change_layer(QuestionHandwritingScene *s, int layer, int next) {
    int previous = s->current;
    s->current = layer;
    s->states[layer] = next;
    s->previous = previous;
    s->phase = 0;
}
