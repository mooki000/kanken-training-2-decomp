#include "game/controller_transitions.h"
#include "game/playback_screen.h"
#include "game/render_parameter.h"
#include "game/category_progress.h"
#include "game/scene_lifecycle.h"
#include "game/screen_operations.h"

void AbilityIntroScene::onInit()
{
    if (func_0019efd0() != 0)
        return;
    func_00176d98();
    func_001acb38(this);
    elapsed = 0.0f;
    selected = -1;
    if (flow_mode == 0 || flow_mode == 1) {
        func_00170f20(10);
        func_00173068(-1);
        func_00173058(-1);
        func_00172fdc(-1);
    } else {
        func_001dc204(flow_mode);
    }
    func_001c2020(objects);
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
    if (scalar)
        func_00172b38(scalar);
    /* [INFERENCE] callee identity: inlined by armlink. */
    if (optional_panel)
        initialize_category_panel(optional_panel);
    if (numbers) {
        func_00175d90(numbers);
        func_00175d18(numbers, bss_00291220);
    }
    if (display) {
        func_00175b8c(display);
        func_00179160(display, 0, 0.75f, 0.9f);
        func_00175ab8(display, 0, 79, 79, 79, 255);
    }
    if (controls) {
        func_001e9944(controls);
        func_00179600(controls, 0, 1);
    }
    if (subpanel)
        func_001729bc(subpanel);
    func_001737c0(this, 1);
    if (func_00172994(0) != 0x01000002)
        func_0017abf8(0, 0x01000002);
    func_00177b10(this, data_00218658);
    func_00175848();
}
