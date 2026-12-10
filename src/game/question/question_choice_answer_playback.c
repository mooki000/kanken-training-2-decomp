#include "game/character_panel.h"
#include "game/controller.h"
#include "game/display_animation.h"
#include "game/item_pages.h"
#include "game/item_text.h"
#include "game/messages.h"
#include "game/packed_records.h"
#include "game/playback_screen.h"
#include "game/scene_classes.h"
#include "game/selection.h"
#include "game/text.h"
#include "game/training_screen.h"
#include "game/w11_control.h"

static void set_state(struct QuestionChoiceScene *scene, int value)
{
    scene->states[scene->current] = value;
    scene->phase = 0;
}

static void set_text_enabled(struct QuestionChoiceScene *scene, int enabled)
{
    func_001793e4(scene->base.characters, enabled);
    func_0017939c(scene->base.characters, enabled);
}

static void set_optional_control_enabled(struct QuestionChoiceScene *scene, int enabled)
{
    if (scene->display_mode == 1)
        func_00179068(scene->base.controls, 2, enabled);
}

static void restore_state(struct QuestionChoiceScene *scene)
{
    int current = scene->current;
    int previous = scene->previous;
    scene->current = previous;
    scene->previous = current;
    scene->phase = 0;
}

/* The item lookup retains its page-state side effect when the result is unused. */
static struct MenuItem *current_item(struct QuestionChoiceScene *scene)
{
    struct ItemPageSet *set = data_0023ecf4;
    int index = scene->page;
    struct ItemPage *page = func_0017a4e8(set, index);
    return func_0017a49c(page, scene->item, 0);
}

static void stop_context(struct QuestionChoiceScene *scene)
{
    if (scene->overlay_active) {
        func_00179a48(scene, 0);
        scene->overlay_active = 0;
    }
}

static int complete_context(struct QuestionChoiceScene *scene)
{
    if (func_0019efd0())
        return 0;
    func_001775e0(scene->base.message);
    func_00179a48(scene, 1);
    scene->overlay_active++;
    return 1;
}

/* [INFERENCE] QuestionChoiceScene answer playback (called from onSubUpdate):
 * shows the answer, plays its prompt audio, then draws each answer character
 * (or the linked entry) in the message layout. */
void func_001608b4(struct QuestionChoiceScene *scene)
{
    int value;
    unsigned short character;
    /* ORIGINAL BUG: failed page/item lookups are used without null checks. */
    switch (scene->states[scene->current]) {
    case 3:
        func_0015e31c(2, 0x100001c);
        func_001799b4(scene, 1);
        func_001b3ac4(scene->base.items, scene->side);
        func_00177adc(scene->base.items, scene->side, 0);
        if (scene->has_link) {
            func_00177a84(scene->base.items, scene->side, 1, 1);
            func_001779ec(scene->base.items, scene->side, 1, 1);
        } else {
            func_001779ec(scene->base.items, scene->side, 1, 0);
        }
        func_0016f174(scene->base.animation, 1);
        func_00177b28(scene->base.controls, 0);
        set_text_enabled(scene, 0);
        set_optional_control_enabled(scene, 0);
        scene->restart = 0;
        set_state(scene, 4);
        break;
    case 4:
        if (func_00177b3c(scene->base.items, scene->side)) {
            func_0017775c(scene, 1, 1);
            set_state(scene, 5);
        }
        break;
    case 5:
        if (!scene->restart) {
            if (!scene->phase) {
                int unused;
                int resource;
                struct MenuItem *item;
                scene->phase = 1;
                item = current_item(scene);
                func_00177740(item, &unused, &resource);
                if (resource == -1) {
                    scene->overlay_active = 0;
                } else {
                    scene->audio_id = resource;
                    scene->overlay_active = 1;
                }
                func_00179ad8(scene, 0);
            }
            value = scene->overlay_active;
            if (value != 0 && value != 3) {
                if (value == 1) {
                    /* Both playback phases share the asynchronous resource-start path. */
start_context:
                    func_0017771c(scene->base.message, scene->audio_id);
                    func_00186598();
                    scene->overlay_active++;
                    return;
                }
                if (value == 2) {
                    if (!complete_context(scene))
                        return;
                }
            }
        }
        if (scene->phase == 1) {
            scene->phase = 2;
            func_00177adc(scene->base.items, scene->side, 1);
        }
        func_00177598(scene->base.message, func_001775a4(scene->base.animation), 0.0f);
        if (func_00177b70(scene->base.items, scene->side) == 1) {
            scene->restart = 1;
            func_00177adc(scene->base.items, scene->side, 0);
            set_state(scene, 13);
            return;
        }
        if (func_00177564(scene->base.items, scene->side)) {
            scene->restart = 0;
            func_0017775c(scene, 0, 1);
            set_state(scene, 6);
        }
        break;
    case 6:
        value = scene->overlay_active;
        if (value != 0 && value != 3) {
            if (value == 1) {
                /* Sharing this tail via goto retains the matching branch layout. */
                goto start_context;
            }
            if (value == 2) {
                if (!complete_context(scene))
                    return;
            }
        }
        value = func_00177b70(scene->base.items, scene->side);
        if (value == 0) {
            func_001b3ac4(scene->base.items, 13);
            func_00177adc(scene->base.items, 13, 0);
            func_00177b84(scene->base.message, 0);
            func_00177520(scene->base.message);
            set_state(scene, 7);
        } else if (value == 2) {
            func_00177b28(scene->base.controls, 1);
            func_0016f174(scene->base.animation, 0);
            value = 1;
            if (scene->selection == 3)
                value = 0;
            set_text_enabled(scene, value);
            set_optional_control_enabled(scene, 1);
            restore_state(scene);
        }
        break;
    case 7:
        if (func_00177b3c(scene->base.items, 13)) {
            func_0017775c(scene, 1, 0);
            stop_context(scene);
            func_001774e0(scene->base.secondary, 1);
            set_state(scene, 8);
        }
        break;
    case 8:
        if (!func_001dcebc(scene->base.secondary)) {
            const unsigned short *text;
            scene->text_index = 0;
            current_item(scene);
            text = func_001790a8(scene);
            character = text[scene->text_index];
            scene->character = character;
            value = func_0017749c(scene->base.secondary, character);
            if (value == -1) {
                scene->character = 0;
            } else {
                func_0017771c(scene->base.message, value);
                func_00186598();
            }
            set_state(scene, 9);
        }
        break;
    case 9:
        if (!func_0019efd0()) {
            if (!scene->phase) {
                scene->phase = 1;
                func_00177354(scene->base.message, scene->character);
            } else {
                func_001773cc(scene->base.message, scene->base.secondary, scene->character);
                func_0017a258(scene->base.animation, func_0017a424(scene->base.message), 260.0f);
                func_0017a164(scene->base.indicators, func_0017a210(scene->base.animation));
                set_state(scene, 10);
            }
        }
        break;
    case 10:
        if (!scene->phase) {
            scene->phase = 1;
            func_00177adc(scene->base.items, 13, 1);
        }
        if (func_00177564(scene->base.items, 13)) {
            func_0017731c(scene->base.secondary);
            func_0017775c(scene, 0, 1);
            func_00177b84(scene->base.message, 0);
            func_00177520(scene->base.message);
            set_state(scene, 12);
        } else {
            int length;
            int cursor;
            current_item(scene);
            length = func_0017adc4(func_001790a8(scene));
            cursor = func_001b4920(scene->base.handwriting);
            if (cursor >= 0 && cursor < length && cursor != scene->text_index) {
                const unsigned short *text;
                scene->text_index = cursor;
                func_0015e31c(1, 0x1000015);
                current_item(scene);
                text = func_001790a8(scene);
                character = text[scene->text_index];
                scene->character = character;
                value = func_0017749c(scene->base.secondary, character);
                if (value == -1) {
                    scene->character = 0;
                } else {
                    func_0017771c(scene->base.message, value);
                    func_00186598();
                }
                func_00177adc(scene->base.items, 13, 0);
                set_state(scene, 9);
            } else {
                func_00177598(scene->base.message, func_001775a4(scene->base.animation), 0.0f);
            }
        }
        break;
    case 12:
        if (func_00177b70(scene->base.items, 13) != -1) {
            func_001b3ac4(scene->base.items, scene->side);
            func_00177adc(scene->base.items, scene->side, 0);
            func_00177b84(scene->base.message, 0);
            func_00177520(scene->base.message);
            set_state(scene, 4);
        }
        break;
    case 13:
        func_001772dc(scene->base.primary, 1);
        set_state(scene, 14);
        break;
    case 14:
        if (!func_001dcae0(scene->base.primary)) {
            struct MenuItem *item = current_item(scene);
            const unsigned short *text = func_00179090(item);
            if (text) {
                short indices[8];
                int count = func_001771fc(scene->base.primary, text, indices, 8, 0);
                func_00177198(scene->base.message, scene->base.primary, count ? indices[0] : -1);
                func_0017a258(scene->base.animation, func_0017a424(scene->base.message), 260.0f);
                func_0017a164(scene->base.indicators, func_0017a210(scene->base.animation));
            }
            func_00177160(scene->base.primary);
            func_00177adc(scene->base.items, scene->side, 1);
            set_state(scene, 5);
        }
        break;
    }
}
