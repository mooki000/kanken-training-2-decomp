#include "game/controller_transitions.h"
#include "game/deferred_callback.h"
#include "game/drawing.h"
#include "game/menu_controller.h"
#include "game/pane_descriptors.h"
#include "game/playback_screen.h"
#include "game/category_progress.h"
#include "game/scene_lifecycle.h"
#include "game/screen_operations.h"

/* [INFERENCE] Phase reset shared shape with the other scene onInit units; the
 * selection switch must stay inside an inlined helper for ARMCC to keep the
 * selected phase in its own register. */
static inline void init_phases(TrainingScene *scene)
{
    {
        int layer = 1;
        scene->mode = layer;
        scene->phases[layer] = 11;
    }
    switch (scene->secondary_selection) {
    case 0:
        scene->phases[0] = 1;
        break;
    case 3:
        scene->phases[0] = 3;
        break;
    default:
        scene->phases[0] = 9;
        break;
    }
    for (int i = 0; i < 3; ++i)
        scene->previous_phases[i] = -1;
}

void TrainingScene::onInit()
{
    if (func_0019efd0() != 0)
        return;
    func_00176d98();
    init_phases(this);
    elapsed = 0.0f;
    selection = -1;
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
        func_00172a14(scalar, 1);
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
        func_00175d18(numbers, bss_002911bc);
    }
    if (display) {
        func_00175b8c(display);
        func_00179160(display, 0, 0.8f, 1.0f);
        func_00175ab8(display, 0, 79, 79, 79, 255);
    }
    if (controls) {
        func_001e9944(controls);
        for (int i = 0; i < 18; ++i)
            func_00179600(controls, i, 0);
        func_00179068(controls, 1, 1);
        func_00179e40(controls, 1, 0.0f, 0.0f, 1056.0f, 0.0f);
        func_00175a5c(controls, 1, 0.0f, 0.0f, 320.0f, 194.0f);
        for (int i = 2; i <= 13; ++i) {
            func_00179068(controls, i, 1);
            func_00179e40(controls, i, 0.0f, 0.0f,
                          (float)(func_00171c44(controls, i) - 1) * 96.0f, 0.0f);
            func_00175a5c(controls, i, 0.0f, 0.0f, 320.0f, 194.0f);
        }
        func_00179d48(controls, 14, 1, 0);
        func_00179600(controls, 1, 0);
    }
    if (subpanel)
        func_001729bc(subpanel);
    func_001a2fc4(this, 1);
    if (func_00172994(0) != 0x01000002)
        func_0017abf8(0, 0x01000002);
    func_00177b10(this, data_00218628);
    func_00175848();
}
