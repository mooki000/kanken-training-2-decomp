#include "game/exp_heap.h"
#include "game/runtime.h"
#include "game/startup.h"

struct RuntimeRecord44 {
    unsigned active;
    unsigned char reserved04[0x28];
};

void func_00135f1c(int count)
{
    /* ORIGINAL BUG: func_0019d798 (heap-1 expandable-heap allocation) may return NULL on
     * allocation failure, and the loop below writes records[i].active without checking NULL. */
    struct RuntimeRecord44 *records = func_0019d798(1, 4, count * sizeof(*records));
    int i;
    bss_0049cbc0.allocation.buffer = records;
    bss_0049cbc0.allocation.count = count;
    bss_0049cbc0.allocation.capacity = 0;
    for (i = 0; i < count; ++i)
        records[i].active = 0;
}
