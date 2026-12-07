#include "game/hwr_runtime.h"

/*
 * [INFERENCE] Recompute quantized segment direction markers, per-stroke weight
 * sum (field14ca), and per-stroke maximum segment weight (field150a) along the
 * linked segment list starting at `start` for the active stroke.
 */
void func_0017af20(unsigned short start)
{
    unsigned short cur;

    /* ORIGINAL BUG: data_0024385c and stroke_count (0..31) are not bounds-checked. */
    data_0024385c->field14ca[data_0024385c->stroke_count] = 0;
    data_0024385c->field150a[data_0024385c->stroke_count] = 0;

    for (cur = start; cur != 0xffff; cur = data_0024385c->nodes[cur].next) {
        data_0024385c->nodes[cur].marker = func_0017affc(
            data_0024385c->points[data_0024385c->nodes[cur].start_pt].x,
            data_0024385c->points[data_0024385c->nodes[cur].start_pt].y,
            data_0024385c->points[data_0024385c->nodes[cur].end_pt].x,
            data_0024385c->points[data_0024385c->nodes[cur].end_pt].y,
            &data_0024385c->nodes[cur].weight);
        data_0024385c->field14ca[data_0024385c->stroke_count] +=
            data_0024385c->nodes[cur].weight;
        if (data_0024385c->field150a[data_0024385c->stroke_count] <
            data_0024385c->nodes[cur].weight) {
            data_0024385c->field150a[data_0024385c->stroke_count] =
                data_0024385c->nodes[cur].weight;
        }
    }
}
