#include "game/hwr_runtime.h"

short func_0015d1b8(struct HwrTemplateMeta *meta, struct HwrFeatureWord *out)
{
    unsigned short cur;
    int span;
    int n;
    int i;

    meta->min_x = meta->max_x = data_0024385c->points[data_0024385c->nodes[0].start_pt].x;
    meta->min_y = meta->max_y = data_0024385c->points[data_0024385c->nodes[0].start_pt].y;
    meta->count = 0;

    cur = 0;
    do {
        if (meta->min_x > data_0024385c->points[data_0024385c->nodes[cur].end_pt].x)
            meta->min_x = data_0024385c->points[data_0024385c->nodes[cur].end_pt].x;
        if (meta->min_y > data_0024385c->points[data_0024385c->nodes[cur].end_pt].y)
            meta->min_y = data_0024385c->points[data_0024385c->nodes[cur].end_pt].y;
        if (meta->max_x < data_0024385c->points[data_0024385c->nodes[cur].end_pt].x)
            meta->max_x = data_0024385c->points[data_0024385c->nodes[cur].end_pt].x;
        if (meta->max_y < data_0024385c->points[data_0024385c->nodes[cur].end_pt].y)
            meta->max_y = data_0024385c->points[data_0024385c->nodes[cur].end_pt].y;
        cur = data_0024385c->nodes[cur].next;
        meta->count++;
    } while (cur != 0xffff);

    span = meta->max_x - meta->min_x + 1;
    if (meta->max_y - meta->min_y + 1 > span)
        span = meta->max_y - meta->min_y + 1;

    cur = 0;
    n = 0;
    do {
        out[cur].marker = data_0024385c->nodes[cur].marker;
        out[cur].weight = (data_0024385c->nodes[cur].weight * 8) / span;
        out[cur].sx = ((data_0024385c->points[data_0024385c->nodes[cur].start_pt].x - meta->min_x) * 8) / span;
        out[cur].sy = ((data_0024385c->points[data_0024385c->nodes[cur].start_pt].y - meta->min_y) * 8) / span;
        out[cur].ex = ((data_0024385c->points[data_0024385c->nodes[cur].end_pt].x - meta->min_x) * 8) / span;
        out[cur].ey = ((data_0024385c->points[data_0024385c->nodes[cur].end_pt].y - meta->min_y) * 8) / span;
        out[cur].active = data_0024385c->nodes[cur].active;
        out[cur].run = 0;
        out[cur].pad8 = 0;
        n++;
        cur = data_0024385c->nodes[cur].next;
    } while (cur != 0xffff);

    for (i = 0; i < n; ++i) {
        int sum = 0;
        int k = 1;
        int cnt;
        out[i].run = 0;
        for (cnt = 1; cnt < n - i; ++cnt, ++k) {
            if (k >= 4 || sum >= 6)
                break;
            if (out[i + k].weight == 0) {
                out[i].run = k;
            } else if (out[i + k].weight <= 2) {
                int diff = data_0024387c[out[i].marker - out[i + k].marker + 16];
                if (diff <= 4) {
                    sum += diff;
                    out[i].run = k;
                } else {
                    break;
                }
            } else {
                int diff = data_0024387c[out[i].marker - out[i + k].marker + 16];
                if (diff <= 2) {
                    sum += diff;
                    out[i].run = k;
                } else {
                    break;
                }
            }
        }
    }

    return (short)n;
}
