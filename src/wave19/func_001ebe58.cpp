#include "game/animation.h"
#include "game/deferred_callback.h"
#include "game/controller_transitions.h"

void DevStub05Scene::onInit()
{
    if (func_0019efd0() == 0) {
        func_00176d98();
        phase = 0;
        progress = 0.0f;
        previous_phase = -1;
        if (buttons != 0) {
            func_00176b24(buttons);
            func_0017a6f4(buttons, 0);
        }
        if (navigation != 0) {
            func_0017697c(navigation);
            func_001795cc(navigation, 0, -1);
        }
        if (func_00170234(0) > 0)
            func_0017433c(0, (int)func_0017adb4() * 15);
        func_00177b10(this, &CallbackTarget::onUpdate);
        func_00175848();
    }
}
