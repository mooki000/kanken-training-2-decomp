#include "game/hwr_runtime.h"

void func_0017d8a8(unsigned short index)
{
    unsigned short i;
    unsigned short stroke = 0;
    unsigned short total = 0;

    for (i = 0; i <= index; ++i)
        total = (unsigned short)(total + data_0024385c->stroke_lengths[i]);
    total = (unsigned short)(total + index);

    bss_004e071c.starts[stroke++] = 0;
    for (i = 0; i < total; ++i) {
        bss_004e071c.point_data[i].weight = data_0024385c->nodes[i].scaled_weight;
        bss_004e071c.point_data[i].marker = data_0024385c->nodes[i].marker;
        bss_004e071c.point_data[i].active = data_0024385c->nodes[i].active;
        if (bss_004e071c.point_data[i].active == 0) {
            bss_004e071c.ends[stroke - 1] = i - 1;
            bss_004e071c.starts[stroke] = i + 1;
            stroke++;
        }
    }
    bss_004e071c.ends[stroke - 1] = i - 1;
    bss_004e071c.point_count = (unsigned short)total;
    bss_004e071c.points = bss_004e071c.point_data;
    bss_004e071c.first_stroke = 0;
    bss_004e071c.stroke_count = index + 1;
    bss_004e071c.first_point = 0;
    bss_004e071c.last_point = (unsigned short)(total - 1);
}
