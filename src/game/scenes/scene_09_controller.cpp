#include "game/menu_controller.h"
#include "game/scene_classes.h"
#include "game/screen.h"
#include "game/selection.h"
#include "game/transition_controller.h"
#include "game/w11_control.h"

static inline int has_any_entries(void)
{
    for (int cat = 0; cat <= 11; ++cat) {
        for (int i = 0; i < func_00171d24(cat); ++i) {
            int kind = func_00171c58(cat, i);
            if (func_00171bf0(cat, kind) > 0) {
                return 1;
            }
        }
    }
    return 0;
}

static inline int can_retry_selection(void)
{
    if (func_00174444() == 1) {
        int cat = func_001795bc();
        int mode = func_00178144();
        if (func_00171bf0(cat, mode) <= 0) {
            return 0;
        }
    }
    return 1;
}

extern "C" void func_001a2fc4(TrainingScene *scene, int reset)
{
    if (reset != 0) {
        if (scene->secondary_selection != 0 && scene->secondary_selection != 3) {
            func_001795cc(scene->navigation, 2, -1);
            func_00170e50(scene->navigation, 3);
            func_00179600(scene->controls, 15, 1);
        } else {
            func_0017a6f4(scene->buttons, 1);
            func_001795cc(scene->navigation, 2, 1);
            func_00179600(scene->controls, 14, 1);
        }
        func_00173fb4(scene->numbers);
    }
    func_00178e98(scene->controls, 14);
    func_00178e98(scene->controls, 15);
    switch (scene->previous_phases[0]) {
    case 1:
        func_00179600(scene->controls, 0, 0);
        break;
    case 2:
        func_00179600(scene->controls, 1, 0);
        func_00179600(scene->controls, 16, 0);
        func_00179600(scene->controls, 17, 0);
        func_00173fb4(scene->numbers);
        func_00173f9c(scene->transition, 1);
        break;
    case 3:
        func_00179600(scene->controls, 2, 0);
        func_00179600(scene->controls, 3, 0);
        func_00179600(scene->controls, 4, 0);
        func_00179600(scene->controls, 5, 0);
        func_00179600(scene->controls, 6, 0);
        func_00179600(scene->controls, 7, 0);
        func_00179600(scene->controls, 8, 0);
        func_00179600(scene->controls, 9, 0);
        func_00179600(scene->controls, 10, 0);
        func_00179600(scene->controls, 11, 0);
        func_00179600(scene->controls, 12, 0);
        func_00179600(scene->controls, 13, 0);
        func_00179600(scene->controls, 16, 0);
        func_00179600(scene->controls, 17, 0);
        func_00173f9c(scene->transition, 1);
        func_00173fb4(scene->numbers);
        break;
    case 4:
        func_00173ef4(scene->optional_panel);
        func_00173fb4(scene->numbers);
        func_00179d48(scene->controls, 14, 1, 0);
        func_0017a0e0(&scene->display->base, 0, 0);
        func_00173e48(scene->subpanel, 0);
        break;
    case 9:
        func_00173ef4(scene->optional_panel);
        func_00173fb4(scene->numbers);
        func_00179600(scene->controls, 15, 0);
        func_0017a0e0(&scene->display->base, 0, 0);
        break;
    }
    switch (scene->phases[0]) {
    case 1: {
        int sel = func_00174444();
        scene->selection = sel;
        if (sel == -1) {
            func_00174210(scene->selector, 0x1a);
        } else if (sel == 0) {
            func_00174210(scene->selector, 0x1b);
        } else if (sel == 1) {
            func_00174210(scene->selector, 0x1c);
        }
        func_00173d8c(scene->handle_panel, 7);
        func_00179600(scene->controls, 0, 1);
        func_00178e98(scene->controls, 0);
        func_001780c4(scene->controls, 0, 1, has_any_entries());
        break;
    }
    case 2: {
        func_001a2e6c(scene, 0);
        func_00173d8c(scene->handle_panel, func_00174444() == 0 ? 1 : 9);
        func_00179600(scene->controls, 1, 1);
        func_00178e98(scene->controls, 1);
        func_0017365c(scene->controls, 1, 9, 1, 0, 0);
        func_00173630(scene->controls, 0, 9);
        for (int i = 0; i <= 11; ++i) {
            func_001780c4(scene->controls, 1, i, 1);
        }
        if (func_00174444() == 1) {
            for (int cat = 0; cat <= 11; ++cat) {
                int sum = 0;
                for (int i = 0; i < func_00171d24(cat); ++i) {
                    int kind = func_00171c58(cat, i);
                    sum += func_00171bf0(cat, kind);
                }
                if (sum <= 0) {
                    func_001780c4(scene->controls, 1, cat, 0);
                }
            }
        }
        func_00171a98(scene, 0);
        func_00173f9c(scene->transition, 0);
        break;
    }
    case 3: {
        func_001a2a78(scene, 0);
        func_00173d8c(scene->handle_panel, 8);
        func_001795cc(scene->navigation, 3, -1);
        func_00179600(scene->controls, func_00171c7c(scene), 1);
        func_00178e98(scene->controls, func_00171c7c(scene));
        func_0017365c(scene->controls, func_00171c7c(scene), 9, 1, 1, 0);
        if (reset == 0) {
            func_00173630(scene->controls, 1, 9);
        }
        int cat = func_001795bc();
        for (int i = 0; i < func_00171d24(cat); ++i) {
            func_001780c4(scene->controls, cat + 2, i, 1);
        }
        if (func_00174444() == 1) {
            for (int i = 0; i < func_00171d24(cat); ++i) {
                int kind = func_00171c58(cat, i);
                if (func_00171bf0(cat, kind) == 0) {
                    func_001780c4(scene->controls, cat + 2, i, 0);
                }
            }
        }
        func_00171a98(scene, 0);
        func_00173f9c(scene->transition, 0);
        func_00179600(scene->controls, 14, 1);
        func_00179d48(scene->controls, 14, 0, 1);
        func_00179d48(scene->controls, 14, 1, 0);
        func_0017a034(scene->numbers, 4, func_001795bc());
        break;
    }
    case 4:
        func_00174210(scene->selector, 0x42);
        func_00173d8c(scene->handle_panel, 4);
        func_00170e50(scene->navigation, 3);
        func_001b472c(scene->optional_panel, 2);
        func_0017a034(scene->numbers, 0, func_00174470());
        func_0017a034(scene->numbers, 1, func_001795bc());
        func_0017a034(scene->numbers, 2, func_00178144());
        func_0017a0e0(&scene->display->base, 0, 1);
        func_00179600(scene->controls, 14, 1);
        func_00179d48(scene->controls, 14, 0, 1);
        func_00179d48(scene->controls, 14, 1, 1);
        if (func_00173608()) {
            func_00173408(scene->subpanel, 1);
        }
        break;
    case 9: {
        func_00174210(scene->selector, 0x43);
        func_00173d8c(scene->handle_panel, 4);
        func_001b472c(scene->optional_panel, 3);
        func_0017a0e0(&scene->display->base, 0, 1);
        func_00179600(scene->controls, 15, 1);
        func_001780c4(scene->controls, 15, 2, can_retry_selection());
        if (func_00173608()) {
            func_00173408(scene->subpanel, 2);
            func_00173350(3);
        }
        func_0017a034(scene->numbers, 6, func_00174470());
        func_0017a034(scene->numbers, 7, func_001795bc());
        func_0017a034(scene->numbers, 8, func_00178144());
        func_0017a034(scene->numbers, 9, func_001dc160());
        func_0017a034(scene->numbers, 10, func_001dc150());
        break;
    }
    }
}
