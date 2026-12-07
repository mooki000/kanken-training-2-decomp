#include "game/animation.h"
#include "game/deferred_callback.h"
#include "game/notification.h"
#include "game/playback_screen.h"
#include "game/training_screen.h"

void func_001dd638(ScreenResourceManager *screen)
{
    func_00172d48(-1);
    func_001793e4(screen->characters, 0);
    func_001770cc(screen->controls, 0, 0);
    func_001770cc(screen->controls, 1, 0);
    func_001770cc(screen->controls, 2, 0);
    func_0017433c(0, (int)func_0017adb4() * 60);
    func_00181b68(7, 1, 1);
    func_00177b10(screen, &CallbackTarget::onExit);
}
