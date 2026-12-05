#include "game/deferred_callback.h"

extern "C" void func_001b7dac(void)
{
    if (data_0023efb4 != 0)
        (data_0023efb0.object->*data_0023efb4)();
}
