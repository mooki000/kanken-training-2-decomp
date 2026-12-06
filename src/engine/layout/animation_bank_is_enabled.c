#include "game/w11_control.h"

int func_00177564(const struct W11jItemController *bank, int index)
{
    const struct W11jListRecord *track = &bank->records[index];
    if (track->object != 0)
        return track->state == 4;
    return 0;
}
