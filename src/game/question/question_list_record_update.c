#include "game/w11_control.h"

int func_00177b3c(const struct W11jItemController *controller, int index)
{
    const struct W11jListRecord *record = &controller->records[index];
    if (record->object != 0 && record->state == 2)
        return 1;
    return 0;
}
