#include "game/selection.h"

void func_00177b28(struct W6ListController *control, int enabled)
{
    if (enabled)
        control->refreshing = 0;
    else
        control->refreshing = 1;
}
