#include "game/transition.h"

/* [INFERENCE] Starts the scene's fade-out: records the next-scene index,
 * clears the current mode's phase, schedules the curtain for one second of
 * frames and defers the scene's onExit until the curtain completes (sibling
 * of func_00172e00). */
extern "C" void func_00171208(MyKankenScene *screen, int completion)
{
    screen = static_cast<MyKankenScene *>(set_scene_index(screen, completion));
    screen->phases[screen->mode] = 0;
    func_0017433c(0, (int)func_0017adb4() * 60);
    func_00181b68(7, 1, 1);
    func_00177b10(screen, &CallbackTarget::onExit);
}
