#include "game/transition_controller.h"

void func_00173f9c(struct PairCollection *controller, int paused)
{
    controller->paused = paused;
    if (paused != 0)
        controller->elapsed = 0.0f;
}
