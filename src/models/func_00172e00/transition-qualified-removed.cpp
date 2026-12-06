#include "game/transition.h"

/* [INFERENCE] A tiny next-scene index setter may have been inlined and removed by
 * armlink. Its original identity is not established by the surviving caller. */
void func_00172e00(ExamScene *screen, int completion)
{
    screen = set_completion(screen, completion);
    screen->stages[screen->depth] = 0;
    func_0017433c(0, (int)func_0017adb4() * 60);
    func_00181b68(7, 1, 1);
    func_00177b10(screen, &CallbackTarget::onExit);
}
