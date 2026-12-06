#include "game/functions.h"
#include "game/transition_state.h"

static int transition_display_is_active(const struct TransitionDisplay *display)
{
    if (display->state != 0)
        return 1;
    return 0;
}

int func_00177124(int mode)
{
    if ((mode & 3) && transition_display_is_active(&bss_0028d95c[0]))
        return 1;
    if ((mode & 4) && transition_display_is_active(&bss_0028d95c[1]))
        return 1;
    return 0;
}
