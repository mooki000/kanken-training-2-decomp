#include "game/animation.h"
#include "game/character_panel.h"
#include "game/controller.h"
#include "game/display_animation.h"
#include "game/functions.h"
#include "game/item_pages.h"
#include "game/item_text.h"
#include "game/messages.h"
#include "game/playback_screen.h"
#include "game/scene_classes.h"
#include "game/selection.h"
#include "game/training_screen.h"

/* [INFERENCE] Not yet matched: the question-choice text/answer controller
 * (mode 1 = show) and the answer-button handler (0 = confirm, 1 = alternate). */
extern void func_00179ad8(struct QuestionChoiceScene *scene, int mode);
extern void func_001799b4(struct QuestionChoiceScene *scene, int mode);

static __forceinline void set_state(struct QuestionChoiceScene *scene, int state)
{
    scene->states[scene->current] = state;
    scene->phase = 0;
}

static __forceinline void switch_layer(struct QuestionChoiceScene *scene, int layer, int state)
{
    int prev = scene->current;
    scene->current = layer;
    scene->previous = prev;
    scene->states[layer] = state;
    scene->phase = 0;
}

static __forceinline void close_overlay(struct QuestionChoiceScene *scene)
{
    if (scene->overlay_active != 0) {
        func_00179a48(scene, 0);
        scene->overlay_active = 0;
    }
}

/* Prompt-audio overlay: 1 = start playback, 2 = wait for the queue to drain,
 * 3 (or 0) = done. Returns nonzero once the overlay no longer blocks. */
static int step_overlay(struct QuestionChoiceScene *scene)
{
    if (scene->overlay_active == 0 || scene->overlay_active == 3)
        return 1;
    switch (scene->overlay_active) {
    case 1:
        func_0017771c(scene->base.message, (unsigned)scene->audio_id);
        func_00186598();
        scene->overlay_active++;
        return 0;
    case 2:
        if (func_0019efd0() == 0) {
            func_001775e0(scene->base.message);
            func_00179a48(scene, 1);
            scene->overlay_active++;
            return 1;
        }
        return 0;
    }
    return 1;
}

/* ORIGINAL BUG: the page and item lookups in state 1 are dereferenced without
 * null checks, and the current layer index is not bounds-checked against
 * states[3]. */
void func_00161240(struct QuestionChoiceScene *scene)
{
    switch (scene->states[scene->current]) {
    case 0:
        func_00181b68(7, 0, 1);
        set_state(scene, 1);
        break;
    case 1:
        if (scene->phase == 0) {
            int second;
            int first;
            struct ItemPage *page;
            struct MenuItem *item;
            scene->phase = 1;
            page = func_0017a4e8(data_0023ecf4, scene->page);
            item = func_0017a49c(page, scene->item, 0);
            func_00177740(item, &first, &second);
            if (second != -1) {
                scene->audio_id = second;
                scene->overlay_active = 1;
            } else {
                scene->overlay_active = 0;
            }
        }
        if (step_overlay(scene)) {
            func_0015fae4(scene);
            func_00179ad8(scene, 1);
            func_0015f8f0(scene);
            func_001770cc(scene->base.controls, 0, 0);
            func_001770cc(scene->base.controls, 1, 0);
            func_00160298(scene);
            set_state(scene, 2);
        }
        break;
    case 2:
        if (func_00177124(7) == 0) {
            int btn;
            if (scene->phase == 0) {
                int enabled;
                scene->phase = 1;
                func_00178e98(scene->base.controls, 0);
                func_001770cc(scene->base.controls, 0, 1);
                func_001770cc(scene->base.controls, 1, 1);
                enabled = 1;
                if (scene->selection == 3)
                    enabled = 0;
                func_001793e4(scene->base.characters, enabled);
                func_0017939c(scene->base.characters, enabled);
            }
            func_00177598(scene->base.message, func_001775a4(scene->base.animation), 0.0f);
            btn = func_0017710c(scene->base.controls, 0);
            switch (btn) {
            case 0:
                func_001799b4(scene, 0);
                func_00178e98(scene->base.controls, 0);
                return;
            case 1:
                func_001799b4(scene, 1);
                func_00178e98(scene->base.controls, 0);
                break;
            }
            switch (btn) {
            case 1:
                break;
            case 2:
                switch_layer(scene, 2, 15);
                break;
            case 3:
                switch_layer(scene, 1, 3);
                break;
            default:
                if (func_001770b4(scene->base.controls, 1) != -1)
                    func_00179068(scene->base.controls, 2, 0);
                {
                    int nav = func_0017710c(scene->base.controls, 1);
                    if (nav == 0) {
                        if (func_00178e9c(scene, -1, 0)) {
                            close_overlay(scene);
                            set_state(scene, 1);
                        }
                    } else if (nav == 1) {
                        if (func_001601bc(scene, -1)) {
                            close_overlay(scene);
                            set_state(scene, 1);
                        }
                    } else if (nav == 2) {
                        if (func_001601bc(scene, 1)) {
                            close_overlay(scene);
                            set_state(scene, 1);
                        }
                    } else if (nav == 3) {
                        if (func_00178e9c(scene, 1, 0)) {
                            close_overlay(scene);
                            set_state(scene, 1);
                        }
                    }
                }
                break;
            }
        }
        break;
    }
}
