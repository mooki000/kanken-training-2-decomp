#include "game/animation.h"
#include "game/selection.h"
#include "game/transition_controller.h"
#include "game/menu_controller.h"

/* [INFERENCE] Internal assignment helper returns the stored stage. */
static int set_current_stage(struct MyKankenScene *screen, int stage)
{
    return screen->phases[screen->mode] = stage;
}

void func_001a8048(struct MyKankenScene *screen)
{
    switch (screen->phases[screen->mode]) {
    case 13:
        func_00172c04(screen->base.transition, 0);
        func_001770cc(screen->base.controls, 13, 0);
        func_001770cc(screen->base.controls, 0, 0);
        func_001770cc(screen->base.controls, 1, 0);
        func_001770cc(screen->base.controls, 2, 0);
        func_001770cc(screen->base.controls, 3, 0);
        func_001770cc(screen->base.controls, 4, 0);
        func_001770cc(screen->base.controls, 5, 0);
        func_001770cc(screen->base.controls, 6, 0);
        func_001770cc(screen->base.controls, 7, 0);
        func_001770cc(screen->base.controls, 8, 0);
        func_001770cc(screen->base.controls, 9, 0);
        func_001770cc(screen->base.controls, 10, 0);
        func_001770cc(screen->base.controls, 11, 0);
        func_001770cc(screen->base.controls, 12, 0);
        set_current_stage(screen, 14);
        break;
    case 14:
        /* [INFERENCE] callee identity: active-field getter inlined by armlink
         * and removed after every reference was inlined. */
        if (transition_active(screen->base.transition) == 0) {
            func_00172c28(screen->base.transition);
            func_001770cc(screen->base.controls, 13, 1);
            switch (screen->phases[0]) {
            case 3:
                func_001770cc(screen->base.controls, 0, 1);
                break;
            case 4:
                func_001770cc(screen->base.controls, func_001718ec(screen), 1);
                break;
            }
            screen->mode = 0;
        }
        break;
    }
}
