#include "game/category_progress.h"
#include "game/controller_transitions.h"
#include "game/messages.h"
#include "game/render_parameter.h"
#include "game/scene_classes.h"
#include "game/screen_operations.h"
#include "game/selection.h"
#include "game/training_screen.h"
#include "game/w11_control.h"

static void set_layer(KanjiDictionaryScene *screen, int layer, int state)
{
    screen->layer = layer;
    screen->states[layer] = state;
    screen->initialized = 0;
}

static void set_state_val(KanjiDictionaryScene *screen, int layer, int state)
{
    screen->states[layer] = state;
}

static void hide_info_item(KanjiDictionaryScene *screen, int index)
{
    func_00170e50(screen->navigation, index);
}

/* Keeping this wrapper changes ARMCC scheduling versus three direct reset calls. */
static void enable_control_reset(KanjiDictionaryScene *screen, int index)
{
    func_0016f930(screen->controls, index);
}

void KanjiDictionaryScene::onInit()
{
    if (func_0019efd0())
        return;
    func_00176d98();
    func_001b02a4(rows);
    elapsed = 0.0f;
    fieldac = -1;
    set_layer(this, 0, 2);
    set_state_val(this, 1, 6);
    set_state_val(this, 2, 12);
    if (message) {
        func_00176c6c(message);
        func_0017a43c(message, L"\x3000", L"\x3000", 0);
        func_00170db4(message, 1);
    }
    if (buttons) {
        func_00176b24(buttons);
        func_0017a6f4(buttons, 18);
    }
    if (selector) {
        /* [INFERENCE] callee identity: inlined by armlink. */
        initialize_selector(selector);
        func_00174210(selector, 0x89);
    }
    /* [INFERENCE] callee identity: inlined by armlink. */
    if (handle_panel)
        initialize_handle_panel(handle_panel);
    if (navigation) {
        func_0017697c(navigation);
        func_001795cc(navigation, 7, -1);
        hide_info_item(this, 8);
        hide_info_item(this, 9);
        hide_info_item(this, 13);
        hide_info_item(this, 14);
    }
    if (scalar)
        func_00172b38(scalar);
    /* [INFERENCE] callee identity: inlined by armlink. */
    if (optional_panel)
        initialize_category_panel(optional_panel);
    /* The original tests the navigation panel (+0x60) but initialises the
     * animation state (+0x6c); the base constructor stores both from component
     * getters, and the animation getter (func_00167284) returns a static
     * object, so the unchecked use cannot see a null pointer. */
    if (navigation) {
        func_0017673c(animation);
        func_0017a258(animation, 100.0f, 100.0f);
        func_0016de28(animation, 0);
    }
    if (characters) {
        func_00175dcc(characters);
        func_001793e4(characters, 0);
    }
    if (display) {
        func_00175b8c(display);
        for (int i = 0; i < 15; ++i)
            func_00175ab8(display, i, 79, 79, 79, 255);
    }
    if (numbers) {
        func_00175d90(numbers);
        func_00175d18(numbers, bss_00291110);
    }
    if (controls) {
        func_001e9944(controls);
        func_00179600(controls, 0, 1);
        func_00179600(controls, 1, 1);
        func_00179600(controls, 2, 1);
        func_00179600(controls, 3, 0);
        func_00179600(controls, 4, 0);
        func_00179600(controls, 5, 0);
        func_00179600(controls, 6, 0);
        enable_control_reset(this, 0);
        enable_control_reset(this, 4);
        enable_control_reset(this, 5);
        func_001e9818(controls, 0, 0, 1);
        func_00178f84(controls, 0);
        func_001770cc(controls, 0, 0);
        func_001770cc(controls, 1, 0);
        func_001770cc(controls, 2, 0);
    }
    func_0016d600(this, 0, 1);
    switch (func_001758d4()) {
    case 0: func_0017abf8(0, 0x1000003); break;
    case 1: func_0017abf8(0, 0x1000004); break;
    case 2: func_0017abf8(0, 0x1000005); break;
    }
    func_00177b10(this, data_002184a8);
    func_00175848();
}
