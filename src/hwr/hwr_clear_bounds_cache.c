#include "game/hwr_runtime.h"

int func_00157f90(void)
{
    unsigned short i;
    for (i = 0; i < *data_00243888 + 32; ++i)
        bss_004e1e04.scratch.bounds_cache[i].max_y = 0;
    return 1;
}
