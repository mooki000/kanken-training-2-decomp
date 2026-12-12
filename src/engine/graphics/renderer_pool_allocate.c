#include "game/render_resource.h"
#include "game/exp_heap.h"
#include "game/runtime.h"
#include "game/screen.h"

void func_00135c10(int count)
{
    struct LayoutDisplayBinding *records = func_0019d798(1, 4, count * sizeof(*records));
    int i;
    bss_0049d93c.allocation.buffer = records;
    bss_0049d93c.allocation.count = count;
    bss_0049d93c.allocation.capacity = 0;
    /* ORIGINAL BUG: no allocation check before clearing a nonempty pool. */
    for (i = 0; i < count; ++i)
        records[i].base.active = 0;
}
