/* [INFERENCE] R1 removed-helper identities: TU924_page_count and TU924_reset_prompts.
 * Their separate objects witness the rewrites, not historical source names. */
/* ORIGINAL BUG: data_0023ecf4 (allocated with the non-throwing startup
 * allocator) is passed unchecked to TU924_page_count, which reads its count
 * ([INFERENCE] failure reachability unproved). */
#include "game/category_progress.h"
#include "game/controller.h"
#include "game/controller_transitions.h"
#include "game/messages.h"
#include "game/render_parameter.h"
#include "game/resource_runtime.h"
#include "game/scene_classes.h"
#include "game/screen_operations.h"
#include "game/selection.h"
#include "game/training_screen.h"
#include "game/w11_control.h"

static inline void init_layer(QuestionChoiceScene *scene, int layer, int state)
{
    scene->current = layer;
    scene->states[layer] = state;
    scene->phase = 0;
}

static inline void set_state(QuestionChoiceScene *scene, int layer, int state)
{
    scene->states[layer] = state;
}

void QuestionChoiceScene::onInit()
{
    QuestionChoiceScene *screen = this;
    if (func_0019efd0())
        return;
    func_00176d98();
    screen->elapsed = 0.0f;
    screen->selected = -1;
    screen->page = 0;
    screen->item = 0;
    screen->field_c4 = 0;
    screen->overlay_active = 0;
    screen->flag181 = 0;
    screen->page_count = TU924_page_count(data_0023ecf4);
    init_layer(screen, 0, 0);
    set_state(screen, 1, 3);
    set_state(screen, 2, 15);
    /* [INFERENCE] callee identity: inlined by armlink. */
    TU924_reset_prompts(screen->prompts);
    if (screen->message) {
        func_00176c6c(screen->message);
        func_0017a43c(screen->message, L"\x3000", L"\x3000", 0);
        func_00170db4(screen->message, 1);
    }
    if (screen->buttons) {
        func_00176b24(screen->buttons);
        func_00176ae8(screen->buttons, 4, 8);
    }
    if (screen->navigation) {
        func_0017697c(screen->navigation);
        func_001795cc(screen->navigation, 7, 8);
    }
    /* The original tests the navigation panel (+0x60) but initialises the
     * animation state (+0x6c); the base constructor stores both from component
     * getters, and the animation getter (func_00167284) returns a static
     * object, so the unchecked use cannot see a null pointer. */
    if (screen->navigation) {
        func_0017673c(screen->animation);
        func_0017a258(screen->animation, 100.0f, 100.0f);
    }
    if (screen->indicators) {
        switch (screen->selection) {
        case 0:
        case 1:
        case 2:
            func_001762ac(screen->indicators, 0);
            break;
        case 3:
            func_001762ac(screen->indicators, 3);
            break;
        }
        func_0016e1c8(screen->indicators, 5, 1);
        if (screen->animation)
            func_0017a164(screen->indicators, func_0017a210(screen->animation));
    }
    if (screen->characters)
        func_00175dcc(screen->characters);
    if (screen->handwriting)
        func_001b4aa0(screen->handwriting);
    if (screen->numbers) {
        func_00175d90(screen->numbers);
        func_00175d18(screen->numbers, bss_0029111c);
    }
    if (screen->display) {
        func_00175b8c(screen->display);
        func_00175ab8(screen->display, 0, 79, 79, 79, 255);
        func_00175ab8(screen->display, 1, 79, 79, 79, 255);
        func_00175ab8(screen->display, 2, 79, 79, 79, 255);
        func_00175ab8(screen->display, 3, 79, 79, 79, 255);
    }
    if (screen->controls) {
        func_001e9944(screen->controls);
        func_00179600(screen->controls, 0, 1);
        func_00179600(screen->controls, 1, 1);
        func_00179600(screen->controls, 2, 0);
        func_00179d48(screen->controls, 0, 1, 0);
        func_001770cc(screen->controls, 0, 0);
        func_001770cc(screen->controls, 1, 0);
        func_001770cc(screen->controls, 2, 0);
        func_00175a90(screen->controls, 2, 1);
        func_00175a5c(screen->controls, 2, 70.0f, -28.0f, 184.0f, 184.0f);
        func_001780c4(screen->controls, 1, 0, 0);
        func_001780c4(screen->controls, 1, 1, 0);
        if (screen->selection == 1 || screen->selection == 2)
            func_001780c4(screen->controls, 1, 3, 0);
    }
    if (screen->items)
        func_001758e4(screen->items);
    switch (func_001758d4()) {
    case 0: func_0017abf8(0, 0x1000003); break;
    case 1: func_0017abf8(0, 0x1000004); break;
    case 2: func_0017abf8(0, 0x1000005); break;
    }
    func_00177b10(screen, data_002185d0);
    func_00175848();
}
