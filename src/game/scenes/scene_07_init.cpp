#include "game/category_progress.h"
#include "game/color_descriptor.h"
#include "game/controller_transitions.h"
#include "game/menu_controller.h"
#include "game/resource_runtime.h"
#include "game/scene_classes.h"
#include "game/screen_operations.h"
#include "game/selection.h"
#include "game/transition_controller.h"
#include "game/w11_control.h"

static void set_initial_stage(ExamScene *scene)
{
    scene->set_stage(1, 17);
    switch (scene->secondary_selection) {
    case 0:
    case 3: scene->stages[0] = 1; break;
    case 1: scene->stages[0] = 9; break;
    case 2: scene->stages[0] = 14; break;
    }
    scene->previous_stages[0] = -1;
    scene->previous_stages[1] = -1;
    scene->previous_stages[2] = -1;
}

void ExamScene::onInit()
{
    if (func_0019efd0())
        return;
    func_00176d98();
    set_initial_stage(this);
    elapsed = 0.0f;
    selected = -1;
    field_b8 = 0;
    func_001c0fb8(selection_slots);
    func_001c1d4c(footer_slots);
    if (buttons)
        func_00176b24(buttons);
    /* [INFERENCE] callee identity: inlined by armlink. */
    if (selector)
        initialize_selector(selector);
    /* [INFERENCE] callee identity: inlined by armlink. */
    if (handle_panel)
        initialize_handle_panel(handle_panel);
    if (navigation)
        func_0017697c(navigation);
    if (scalar) {
        func_00172b38(scalar);
        func_00172a14(scalar, 0);
    }
    /* [INFERENCE] callee identity: inlined by armlink. */
    if (optional_panel)
        initialize_category_panel(optional_panel);
    if (statistics)
        func_001ae2e4(statistics);
    if (transition) {
        func_001729e4(transition);
        func_00172c04(transition, 0);
        func_00172c28(transition);
        func_00173f9c(transition, 1);
    }
    if (numbers) {
        func_00175d90(numbers);
        func_00175d18(numbers, bss_0029112c);
    }
    if (display) {
        func_00175b8c(display);
        func_00179160(display, 0, 0.8f, 1.0f);
        func_00175ab8(display, 0, 79, 79, 79, 255);
    }
    if (controls) {
        func_001e9944(controls);
        for (int i = 0; i < 11; ++i)
            func_00179600(controls, i, 0);
        func_00179068(controls, 2, 1);
        func_00179e40(controls, 2, 0.0f, 0.0f, 1056.0f, 0.0f);
        func_00175a5c(controls, 2, 0.0f, 0.0f, 320.0f, 194.0f);
        func_00175a5c(controls, 3, 0.0f, 0.0f, 0.0f, 0.0f);
        func_00175a5c(controls, 4, 0.0f, 0.0f, 0.0f, 0.0f);
        func_00175a5c(controls, 5, 0.0f, 0.0f, 0.0f, 0.0f);
        func_00179d48(controls, 0, 1, 0);
    }
    if (subpanel)
        func_001729bc(subpanel);
    func_00178154(this, 1);
    if (func_00172994(0) != 0x1000002)
        func_0017abf8(0, 0x1000002);
    func_00177b10(this, data_00218610);
    func_00175848();
}
