#include "game/animation.h"
#include "game/deferred_callback.h"
#include "game/selection.h"
#include "game/controller_transitions.h"

void DevStub19Scene::onInit()
{
    if (func_0019efd0() == 0) {
        Screen *nav;
        AnimationState *other;
        func_00176d98();
        selection = -1;
        field9c = 0;
        if (buttons != 0) {
            func_00176b24(buttons);
            func_0017a6f4(buttons, 4);
        }
        nav = func_001671d4();
        if (nav != 0) {
            func_0017697c(nav);
            func_001795cc(nav, 7, -1);
        }
        other = func_00167284();
        if (other != 0) {
            func_0017673c(other);
            func_0017a258(other, 100.0f, 60.0f);
        }
        if (numbers != 0) {
            func_00175d90(numbers);
            func_0016f9a8(numbers, 0, 0.7f, 0.7f);
            func_0016f9a8(numbers, 1, 0.6f, 0.6f);
            func_0016f9a8(numbers, 2, 0.6f, 0.6f);
            func_0017a034(numbers, 0, 60);
            func_0017a034(numbers, 1, 5);
            func_0017a034(numbers, 2, 10);
        }
        if (controls != 0) {
            func_001e9944(controls);
            func_00179600(controls, 0, 1);
            func_00179600(controls, 1, 0);
        }
        if (func_00170234(0) > 0)
            func_0017433c(0, (int)func_0017adb4() * 15);
        func_00177b10(this, &CallbackTarget::onUpdate);
        func_00175848();
    }
}
