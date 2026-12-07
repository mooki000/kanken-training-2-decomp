#include "game/motion_screen.h"
#include "game/date_time.h"
#include "game/controller_transitions.h"
#include "game/category_progress.h"
#include "game/scene_lifecycle.h"
#include "game/screen_operations.h"

void MainMenuScene::onInit()
{
    if (func_0019efd0() != 0)
        return;
    func_00176d98();
    state = 0;
    if (func_00174454(4, 0)->count == 99)
        mode = 4;
    else
        mode = 2;
    previous = -1;
    active = 1;
    elapsed = 0.0f;
    menu_index = -1;
    selected = -1;
    if (func_00175838() == 10)
        mode = 7;
    enabled = 1;
    visible = 1;
    entry = -1;
    ranges[0] = -1;
    ranges[1] = -1;
    ranges[2] = -1;
    ranges[3] = -1;
    progress = 0.0f;
    func_001c1b14(small);
    func_001c2a34(display_view);
    func_001c2dd0(wide);
    {
        int y = 2014, m = 9, d = 26;
        func_0015dc70(&y, &m, &d, 0, 0, 0, 0, 0);
        year = y;
        month = m;
        func_001dc580(-1, &current_year, &current_month, &d);
        func_001c2280(display_view, current_year, current_month, d);
    }
    func_00170f20(7);
    func_00170f20(8);
    func_00170f20(9);
    func_00170f20(13);
    if (buttons) func_00176b24(buttons);
    /* [INFERENCE] callee identity: inlined by armlink. */
    if (handle_panel) initialize_handle_panel(handle_panel);
    if (navigation) func_0017697c(navigation);
    if (scalar) func_00172b38(scalar);
    /* [INFERENCE] callee identity: inlined by armlink. */
    if (optional_panel) initialize_category_panel(optional_panel);
    if (numbers) {
        func_00175d90(numbers);
        func_0016f9a8(numbers, 0, 0.75f, 0.75f);
        func_001eaa7c(numbers, 0, 170, 105, 65, 255);
        func_00173fb4(numbers);
    }
    if (display) {
        func_00175b8c(display);
        func_00179160(display, 0, 0.8f, 1.0f);
        func_00175ab8(display, 0, 79, 79, 79, 255);
    }
    if (controls) {
        func_001e9944(controls);
        func_00175a5c(controls, 3, 0.0f, 0.0f, 320.0f, 194.0f);
        func_00179e40(controls, 3, 0.0f, 0.0f, 576.0f, 0.0f);
        func_00179068(controls, 3, 1);
        func_0017365c(controls, 3, 4, 1, -1, 0);
        func_00179600(controls, 15, 0);
        func_0016f930(controls, 5);
        func_0016f930(controls, 6);
        func_0016f930(controls, 7);
        func_0016f930(controls, 10);
        func_0016f930(controls, 11);
        func_0016f930(controls, 12);
        func_0016f930(controls, 13);
    }
    if (items) func_001758e4(items);
    if (transition) {
        func_001729e4(transition);
        func_00172c04(transition, 0);
        func_00172c28(transition);
        func_00173f9c(transition, 1);
    }
    if (subpanel) func_001729bc(subpanel);
    if (func_00174454(4, 0)->count != 99) {
        MotionKey keys[3];
        func_00192720(keys, data_00218508, sizeof(keys));
        func_001e96d4(controls, 3, keys);
    }
    func_00177b10(this, data_002184d8);
    func_00175848();
}
