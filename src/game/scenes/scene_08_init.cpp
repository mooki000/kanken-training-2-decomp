/* ORIGINAL BUG: data_0023ecf4 is allocated with a non-throwing tagged allocator at
 * startup and dereferenced here without a null check ([INFERENCE] failure reachability unproved). */
#include "game/controller_transitions.h"
#include "game/drawing.h"
#include "game/item_pages.h"
#include "game/menu_controller.h"
#include "game/playback_screen.h"
#include "game/render_parameter.h"
#include "game/category_progress.h"
#include "game/scene_lifecycle.h"
#include "game/screen_operations.h"

static inline void set_content(ItemPageSet *s, RecordSet *r) { s->content = r; }
void MyKankenScene::onInit()
{
    if (func_0019efd0() != 0)
        return;
    func_00176d98();
    { int m = 0; int p = 1; mode = m; phases[0] = p; }
    for (int i = 0; i < 3; ++i)
        previous_phases[i] = -1;
    elapsed = 0.0f;
    selection = -1;
    active_flag = 0;
    set_content(data_0023ecf4, records);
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
        func_00172a14(scalar, 2);
    }
    /* [INFERENCE] callee identity: inlined by armlink. */
    if (optional_panel)
        initialize_category_panel(optional_panel);
    if (transition) {
        func_001729e4(transition);
        func_00172c04(transition, 0);
        func_00172c28(transition);
        func_00173f9c(transition, 1);
    }
    if (numbers) {
        func_00175d90(numbers);
        func_00175d18(numbers, bss_00291204);
    }
    if (display) {
        func_00175b8c(display);
        func_00179160(display, 0, 0.8f, 1.0f);
        func_00175ab8(display, 0, 79, 79, 79, 255);
    }
    if (controls) {
        func_001e9944(controls);
        for (int i = 0; i < 17; ++i)
            func_00179600(controls, i, 0);
        func_00179068(controls, 0, 1);
        func_00179e40(controls, 0, 0.0f, 0.0f, 1056.0f, 0.0f);
        func_00175a5c(controls, 0, 0.0f, 0.0f, 320.0f, 194.0f);
        for (int i = 1; i <= 12; ++i) {
            func_00179068(controls, i, 1);
            func_00179e40(controls, i, 0.0f, 0.0f,
                          (float)(func_00171c44(controls, i) - 1) * 96.0f, 0.0f);
            func_00175a5c(controls, i, 0.0f, 0.0f, 320.0f, 194.0f);
        }
    }
    if (subpanel)
        func_001729bc(subpanel);
    func_00171268(this, 1);
    func_0017abf8(0, 0x01000002);
    func_00177b10(this, data_00218640);
    func_00175848();
}
