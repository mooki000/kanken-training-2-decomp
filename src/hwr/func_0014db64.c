#include "game/hwr_runtime.h"

/* [INFERENCE] Publishes dictionary sub-table metadata from data_00243854->table
 * into PUX HWR globals and builds the per-entry pointer index in bss_004c110c. */
int func_0014db64(void)
{
    unsigned int offset;
    int i;

    /* ORIGINAL BUG: data_00243854 and data_00243854->table (data_00243858) are
     * not null-checked, and data_00243822 is not bounds-checked against
     * bss_004c110c capacity or table bounds. */
    data_00243858 = data_00243854->table;
    data_00243822 = data_00243858->count;
    data_0024382c = data_00243858->ptr04;
    data_00243824 = data_00243858->ptr08;
    if (data_00243858->max_strokes == 0)
        data_002438a0 = 0x20;
    else
        data_002438a0 = data_00243858->max_strokes;
    data_00243828 = data_00243858->table;

    offset = 0;
    for (i = 0; i < data_00243822; ++i) {
        bss_004c110c[i] = &data_00243858->table[offset];
        offset += data_00243858->table[offset] + 1;
    }
    return 0;
}
