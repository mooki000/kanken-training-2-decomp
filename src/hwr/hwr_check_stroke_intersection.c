#include "game/hwr_runtime.h"

int func_0015c5b4(unsigned short stroke_a, unsigned short stroke_b)
{
    struct HwrWorkspace *ws = data_0024385c;
    unsigned short i, j;

    for (i = ws->stroke_first[stroke_a];
         i < ws->stroke_first[stroke_a] + ws->stroke_lengths[stroke_a]; ++i) {
        unsigned char x1, y1, x2, y2;

        if (ws->nodes[i].weight < 8)
            continue;

        x1 = ws->points[ws->nodes[i].start_pt].x;
        y1 = ws->points[ws->nodes[i].start_pt].y;
        x2 = ws->points[ws->nodes[i].end_pt].x;
        y2 = ws->points[ws->nodes[i].end_pt].y;

        for (j = ws->stroke_first[stroke_b];
             j < ws->stroke_first[stroke_b] + ws->stroke_lengths[stroke_b]; ++j) {
            unsigned char x3, x4, y3, y4;
            int det;

            if (ws->nodes[j].weight < 8)
                continue;

            x3 = ws->points[ws->nodes[j].start_pt].x;
            x4 = ws->points[ws->nodes[j].end_pt].x;
            y3 = ws->points[ws->nodes[j].start_pt].y;
            y4 = ws->points[ws->nodes[j].end_pt].y;
            det = (x3 - x4) * (y1 - y2) + (x2 - x1) * (y3 - y4);
            if (det != 0) {
                int num1 = ((x3 - x4) * (y1 - y3) + (x3 - x1) * (y3 - y4)) * 10;
                int num2 = ((x1 - x2) * (y1 - y3) + (x3 - x1) * (y1 - y2)) * 10;
                if (det < 0) {
                    det = -det;
                    num1 = -num1;
                    num2 = -num2;
                }
                if (num1 >= det * 4 && num2 >= det * 4 &&
                    num1 <= det * 6 && num2 <= det * 6) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
