#include "game/hwr_runtime.h"

/* [INFERENCE] Dispatches encoded stroke points (or rebuilds compressed stroke
 * points from HwrWorkspace when encoded_size exceeds 0x100) to func_001582ac. */
void func_0015c9a4(void)
{
    if (data_00243850 > 0x100) {
        unsigned short out = 0;
        unsigned short s;
        /* ORIGINAL BUG: data_0024385c is not null-checked, out is not
         * bounds-checked against bss_004dff4c capacity, and a zero
         * stroke_lengths[s] entry causes an unbounded node-chain traversal. */
        for (s = 0; s < data_0024385c->stroke_count; ++s) {
            unsigned short node = data_0024385c->stroke_first[s];
            unsigned short count = 0;
            for (;;) {
                bss_004dff4c[out].x = data_0024385c->points[data_0024385c->nodes[node].start_pt].x | 0x80;
                bss_004dff4c[out].y = data_0024385c->points[data_0024385c->nodes[node].start_pt].y;
                out++;
                if (count + 1 == data_0024385c->stroke_lengths[s])
                    break;
                node = data_0024385c->nodes[node].next;
                count++;
            }
            bss_004dff4c[out].x = data_0024385c->points[data_0024385c->nodes[node].end_pt].x;
            bss_004dff4c[out].y = data_0024385c->points[data_0024385c->nodes[node].end_pt].y;
            out++;
        }
        func_001582ac(out, bss_004dff4c);
    } else {
        func_001582ac(data_00243850 >> 1, (const struct HwrPoint *)bss_004bfd0c);
    }
}
