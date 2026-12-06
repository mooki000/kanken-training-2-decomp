#include "game/functions.h"
#include "game/hwr_runtime.h"

extern unsigned data_0024388c;

unsigned func_0014c33c(void)
{
    if (data_0024388c != 0)
        return ~0u;
    return func_0014dae0(0);
}
