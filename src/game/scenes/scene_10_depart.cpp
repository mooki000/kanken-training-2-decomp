#include "game/selection_components.h"
#include "game/animation.h"
#include "game/scene_lifecycle.h"
#include "game/screen_operations.h"

void func_001ab590(AbilityIntroScene *scene, int target)
{
    if (target == 4) {
        func_00172d48(-1);
        unsigned result = 0;
        func_001db964(3, 1, &result, 0, 0);
        if (result != 0)
            target = 3;
    }
    if (target != 3) {
        func_0017433c(0, (int)func_0017adb4() * 60);
    }
    scene->index = target;
    { int prev = scene->modes[scene->stack_index]; int z = 0; scene->previous_modes[scene->stack_index] = prev; scene->modes[scene->stack_index] = z; }
    func_00181b68(7, 1, 1);
    func_00177b10(scene, data_00218660);
}
