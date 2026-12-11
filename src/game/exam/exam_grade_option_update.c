#include "game/functions.h"
#include "game/scene_classes.h"
#include "game/selection.h"

extern unsigned func_0017418c(void);

void func_00163488(struct ExamScene *screen, int from_list)
{
    unsigned flags = func_0017418c();
    int selected;
    if (!from_list) {
        selected = func_001795bc();
    } else {
        for (selected = 0; selected < 12; ++selected) {
            if (func_00174160(screen->base.controls, 2, selected) == 1)
                break;
        }
        if (selected == 12)
            return;
    }
    func_00166f1c(screen->base.numbers, 3, 0);
    if (func_00174444() == 1) {
        if (selected == -1) {
            func_00174210(screen->base.selector, 1);
            return;
        }
        switch (selected) {
        case 1: case 3:
            func_00174210(screen->base.selector, 11);
            func_001741f8(screen->base.numbers, 3, -79.0f, 96.0f);
            break;
        case 11:
            func_00174210(screen->base.selector, 12);
            func_001741f8(screen->base.numbers, 3, -90.0f, 96.0f);
            break;
        default:
            func_00174210(screen->base.selector, 10);
            func_001741f8(screen->base.numbers, 3, -86.0f, 96.0f);
            break;
        }
        func_0017a034(screen->base.numbers, 3, selected);
        return;
    } else {
        if (!func_00174430()) {
            if (!from_list) {
                func_00174210(screen->base.selector, 7);
                return;
            }
            flags = 0;
        } else if (selected == -1) {
            if (func_00174470() == -1)
                func_00174210(screen->base.selector, 0);
            else
                func_00174210(screen->base.selector, 1);
            return;
        }
        /* ORIGINAL BUG: selected is not range-checked against [0, 31] before
         * computing 1U << selected (func_001795bc returns a signed global). */
        if (flags & (1U << selected)) {
            switch (selected) {
            case 1: case 3:
                func_00174210(screen->base.selector, 14);
                func_001741f8(screen->base.numbers, 3, -18.0f, 96.0f);
                break;
            case 11:
                func_00174210(screen->base.selector, 15);
                func_001741f8(screen->base.numbers, 3, -22.0f, 96.0f);
                break;
            default:
                func_00174210(screen->base.selector, 13);
                func_001741f8(screen->base.numbers, 3, -26.0f, 96.0f);
                break;
            }
        } else {
            switch (selected) {
            case 1: case 3:
                func_00174210(screen->base.selector, 11);
                func_001741f8(screen->base.numbers, 3, -83.0f, 96.0f);
                break;
            case 11:
                func_00174210(screen->base.selector, 12);
                func_001741f8(screen->base.numbers, 3, -84.0f, 96.0f);
                break;
            default:
                func_00174210(screen->base.selector, 10);
                func_001741f8(screen->base.numbers, 3, -86.0f, 96.0f);
                break;
            }
        }
    }
    func_0017a034(screen->base.numbers, 3, selected);
}
