#include "game/drawing.h"
#include "game/selection.h"
#include "game/animation.h"
#include "game/scene_classes.h"

void func_001a78a4(struct MyKankenScene *screen, int use_active)
{
    float x = 0.0f;
    float y = 0.0f;
    float maximum;
    int list;
    const int mode = use_active ? screen->phases[screen->mode] : screen->phases[0];
    if (mode == 3) {
        maximum = 1056.0f;
        list = 0;
    } else if (mode == 4) {
        list = func_001718ec(screen);
        maximum = (func_00171c44(screen->base.controls, list) - 1) * 96.0f;
    } else {
        return;
    }
    func_00178fb0(screen->base.controls, list, &x, &y);
    if (func_00174324(screen->base.controls, 15)) {
        if (x <= 0.0f)
            func_00179600(screen->base.controls, 15, 0);
    } else {
        if (x > 0.0f)
            func_00179600(screen->base.controls, 15, 1);
    }
    if (func_00174324(screen->base.controls, 16)) {
        if (x >= maximum)
            func_00179600(screen->base.controls, 16, 0);
    } else {
        if (x < maximum)
            func_00179600(screen->base.controls, 16, 1);
    }
}
