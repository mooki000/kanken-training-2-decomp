#include "game/w11_control.h"

void func_00177adc(struct W11jItemController *bank, int index, int enabled)
{
    struct W11jListRecord *track = &bank->records[index];
    if (track->object != 0) {
        if (enabled == 0)
            track->flags |= 1;
        else
            track->flags &= ~1u;
    }
}
