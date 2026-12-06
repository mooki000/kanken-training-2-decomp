#include "game/hwr_runtime.h"

int func_0015b07c(void)
{
    int ret = 0;
    unsigned short start = data_0024385c->stroke_first[data_0024385c->stroke_count];
    unsigned int threshold = data_0024385c->total_len >> 3;
    unsigned short removed;

    do {
        unsigned short cur = start;
        removed = 0;
        while (cur != 0xffff) {
            unsigned short prev = data_0024385c->nodes[cur].prev;
            if (cur != start && prev != 0xffff &&
                data_0024385c->nodes[prev].weight < threshold &&
                (data_0024385c->nodes[cur].weight > (unsigned int)(data_0024385c->nodes[prev].weight << 4) ||
                 (data_0024385c->nodes[cur].weight > (unsigned int)(data_0024385c->nodes[prev].weight << 2) &&
                  data_0024387c[data_0024385c->nodes[cur].marker - data_0024385c->nodes[prev].marker + 16] < 2))) {
                if (prev != start) {
                    data_0024385c->nodes[cur].prev = data_0024385c->nodes[prev].prev;
                    data_0024385c->nodes[cur].start_pt = data_0024385c->nodes[prev].start_pt;
                    data_0024385c->nodes[cur].weight += data_0024385c->nodes[prev].weight;
                    if (data_0024385c->nodes[prev].prev != 0xffff)
                        data_0024385c->nodes[data_0024385c->nodes[prev].prev].next = cur;
                } else {
                    data_0024385c->nodes[prev].next = data_0024385c->nodes[cur].next;
                    data_0024385c->nodes[prev].end_pt = data_0024385c->nodes[cur].end_pt;
                    data_0024385c->nodes[prev].weight += data_0024385c->nodes[cur].weight;
                    if (data_0024385c->nodes[cur].next != 0xffff)
                        data_0024385c->nodes[data_0024385c->nodes[cur].next].prev = prev;
                    cur = prev;
                }
                removed++;
                ret = 4;
            } else {
                unsigned short next = data_0024385c->nodes[cur].next;
                if (next != 0xffff &&
                    data_0024385c->nodes[next].weight < threshold &&
                    (data_0024385c->nodes[cur].weight > (unsigned int)(data_0024385c->nodes[next].weight << 4) ||
                     (data_0024385c->nodes[cur].weight > (unsigned int)(data_0024385c->nodes[next].weight << 2) &&
                      data_0024387c[data_0024385c->nodes[cur].marker - data_0024385c->nodes[next].marker + 16] < 2))) {
                    data_0024385c->nodes[cur].next = data_0024385c->nodes[next].next;
                    if (data_0024385c->nodes[cur].next != 0xffff)
                        data_0024385c->nodes[data_0024385c->nodes[cur].next].prev = cur;
                    data_0024385c->nodes[cur].end_pt = data_0024385c->nodes[next].end_pt;
                    data_0024385c->nodes[cur].weight += data_0024385c->nodes[next].weight;
                    removed++;
                    ret = 2;
                }
                cur = data_0024385c->nodes[cur].next;
            }
        }
        if (removed != 0) {
            data_0024385c->stroke_lengths[data_0024385c->stroke_count] -= removed;
            func_0017af20(start);
        }
    } while (removed != 0);

    return ret;
}
