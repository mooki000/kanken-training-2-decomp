#include "game/hwr_runtime.h"

/*
 * [INFERENCE] Walk the full linked segment chain from node 0 to rebuild
 * direction markers, segment weights, per-stroke start/length/weight-sum/max
 * tables, total workspace weight (field08), and node_count.
 */
void func_0017ade4(void)
{
    unsigned short cur = 0;
    unsigned short s = 0;

    /* ORIGINAL BUG: data_0024385c and stroke index s (0..31) are not bounds-checked. */
    data_0024385c->field08 = 0;
    data_0024385c->node_count = 0;
    data_0024385c->field14ca[0] = 0;
    data_0024385c->stroke_lengths[0] = 0;
    data_0024385c->field150a[0] = 0;
    data_0024385c->stroke_first[0] = 0;

    while (cur != 0xffff) {
        data_0024385c->nodes[cur].marker = func_0017affc(
            data_0024385c->points[data_0024385c->nodes[cur].start_pt].x,
            data_0024385c->points[data_0024385c->nodes[cur].start_pt].y,
            data_0024385c->points[data_0024385c->nodes[cur].end_pt].x,
            data_0024385c->points[data_0024385c->nodes[cur].end_pt].y,
            &data_0024385c->nodes[cur].weight);
        if (data_0024385c->nodes[cur].active != 0) {
            data_0024385c->stroke_lengths[s]++;
            data_0024385c->field14ca[s] += data_0024385c->nodes[cur].weight;
            if (data_0024385c->field150a[s] < data_0024385c->nodes[cur].weight) {
                data_0024385c->field150a[s] = data_0024385c->nodes[cur].weight;
            }
        } else {
            s++;
            data_0024385c->field14ca[s] = 0;
            data_0024385c->stroke_lengths[s] = 0;
            data_0024385c->field150a[s] = 0;
            data_0024385c->stroke_first[s] = data_0024385c->node_count + 1;
        }
        data_0024385c->field08 += data_0024385c->nodes[cur].weight;
        data_0024385c->node_count++;
        cur = data_0024385c->nodes[cur].next;
    }
}
