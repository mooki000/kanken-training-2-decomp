#include "game/functions.h"
#include "game/animation.h"
#include "game/deferred_callback.h"
#include "game/controller_transitions.h"

void TitleSplashScene::onInit()
{
    if (func_0019efd0() != 0)
        return;
    func_00176d98();
    if (data_0023f028 != 0) {
        data_0023f028 = 0;
        func_00181e44();
        phase = 1;
    } else {
        phase = 0;
    }
    remaining = 0.0f;
    sound = -1;
    page = 0;
    question = 0;
    func_001b6c90(first_options);
    func_001b7e9c(second_options);
    if (buttons != 0)
        func_00176b24(buttons);
    if (navigation != 0)
        func_0017697c(navigation);
    if (func_00170234(0) > 0)
        func_0017433c(0, (int)func_0017adb4() * 15);
    func_00177b10(this, &CallbackTarget::onUpdate);
    func_00175848();
}
