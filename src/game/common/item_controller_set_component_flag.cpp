#include "game/w11_control.h"

extern "C" void func_00177a84(struct W11jItemController *views, int index, int component,
                              int enabled)
{
    struct W11jListRecord *record = &views->records[index];
    if (record->object != 0) {
        unsigned mask = 0;
        switch (component) {
        case 0: mask = 0x100; break;
        case 1: mask = 0x200; break;
        case 2: mask = 0x400; break;
        }
        if (enabled)
            record->flags |= mask;
        else
            record->flags &= ~mask;
    }
}
