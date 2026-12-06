#include "game/hwr_runtime.h"

void func_00157fe8(void)
{
    unsigned short i = 0;

    while (data_0024385c->nodes[i].next != 0xffff) {
        if (data_0024385c->nodes[i].next != i + 1) {
            data_0024385c->nodes[i + 1] =
                data_0024385c->nodes[data_0024385c->nodes[i].next];
            data_0024385c->nodes[i].next = i + 1;
            data_0024385c->nodes[i + 1].prev = i;
        }
        i++;
    }
    data_0024385c->node_count = i + 1;

    for (i = 0; i < data_0024385c->node_count; ++i) {
        if (data_0024385c->nodes[i].end_pt != i + 1) {
            data_0024385c->points[i + 1] =
                data_0024385c->points[data_0024385c->nodes[i].end_pt];
            data_0024385c->nodes[i + 1].start_pt = i + 1;
            data_0024385c->nodes[i].end_pt = i + 1;
        }
    }
    data_0024385c->field04 = data_0024385c->node_count;
    data_0024385c->field06 = data_0024385c->node_count + 1;
}
