#include "game/bss_0049ecf0.h"

int func_00106fe8(int display)
{
    const volatile struct CommandSystem *sys = &bss_0049ecf0;
    int result = 0;

    switch (display) {
    case 0x400:
        result = sys->begin_counter;
        break;
    case 0x401:
        result = sys->counter;
        break;
    case 0x402:
        if (sys->begin_counter == sys->counter) {
            result = sys->begin_counter;
        } else if (sys->begin_counter == 0x7ffffffe && sys->counter == 0) {
            result = 0x7ffffffe;
        } else if (sys->counter == 0x7ffffffe && sys->begin_counter == 0) {
            result = 0x7ffffffe;
        } else if (sys->begin_counter < sys->counter) {
            result = sys->begin_counter;
        } else {
            result = sys->counter;
        }
        break;
    }
    return result;
}
