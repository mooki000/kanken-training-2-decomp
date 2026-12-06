#include "game/hwr_runtime.h"
#include "game/runtime.h"
#include "game/screen.h"

void func_00158b64(unsigned short count, const struct HwrPoint *pts)
{
    unsigned short hx[128];
    unsigned short hy[128];
    unsigned short smooth[128];
    unsigned short i;
    unsigned short j;
    short x0, y0, dx, dy, sx, sy, err;
    unsigned short x1, y1;
    unsigned short adx, ady;

    func_0019cecc(hx, sizeof(hx));
    func_00192720(hy, hx, sizeof(hy));

    for (i = 0; i < count - 1; ++i) {
        x0 = pts[i].x & 0x7f;
        y0 = pts[i].y;
        x1 = pts[i + 1].x & 0x7f;
        y1 = pts[i + 1].y;
        dx = x1 - x0;
        dy = y1 - y0;
        sx = (dx >= 0) ? 1 : -1;
        sy = (dy >= 0) ? 1 : -1;

        if (dx == 0) {
            while (y0 != y1) {
                hx[x0]++;
                hy[y0]++;
                y0 += sy;
            }
        } else if (dy == 0) {
            while (x0 != x1) {
                hx[x0]++;
                hy[y0]++;
                x0 += sx;
            }
        } else {
            adx = (unsigned short)((dx > 0 ? dx : -dx) * 2);
            ady = (unsigned short)((dy > 0 ? dy : -dy) * 2);
            if (adx > ady) {
                err = (short)(ady - (adx >> 1));
                while (x0 != x1) {
                    if (err > 0 || (err == 0 && sx == 1)) {
                        y0 += sy;
                        err -= adx;
                    }
                    x0 += sx;
                    err += ady;
                    hx[x0]++;
                    hy[y0]++;
                }
            } else {
                err = (short)(adx - (ady >> 1));
                while (y0 != y1) {
                    if (err > 0 || (err == 0 && sy == 1)) {
                        x0 += sx;
                        err -= ady;
                    }
                    y0 += sy;
                    err += adx;
                    hx[x0]++;
                    hy[y0]++;
                }
            }
        }
    }

    smooth[0] = (unsigned short)(hx[0] + hx[1]);
    for (j = 1; j < 127; ++j)
        smooth[j] = (unsigned short)(hx[j] + hx[j - 1] + hx[j + 1]);
    smooth[127] = (unsigned short)(hx[127] + hx[126]);
    func_00158f28(smooth, data_00243894);

    smooth[0] = (unsigned short)(hy[0] + hy[1]);
    for (j = 1; j < 127; ++j)
        smooth[j] = (unsigned short)(hy[j] + hy[j - 1] + hy[j + 1]);
    /* ORIGINAL BUG: uses hy[127] + hy[127] instead of hy[127] + hy[126]. */
    smooth[127] = (unsigned short)(hy[127] + hy[127]);
    func_00158f28(smooth, data_00243899);

    for (j = 0; j < 32; ++j) {
        bss_004e1e04.scratch.grid_lut.x_lo[j] = 0;
        bss_004e1e04.scratch.grid_lut.y_lo[j] = 0;
        bss_004e1e04.scratch.grid_lut.x_hi[j] = 12;
        bss_004e1e04.scratch.grid_lut.y_hi[j] = 48;
    }

    for (i = 0; i < 128; ++i) {
        if (i < data_00243894[1])
            bss_004e1e04.scratch.grid_lut.x_mid[i] = 0;
        else if (i < data_00243894[2])
            bss_004e1e04.scratch.grid_lut.x_mid[i] = 4;
        else if (i < data_00243894[3])
            bss_004e1e04.scratch.grid_lut.x_mid[i] = 8;
        else
            bss_004e1e04.scratch.grid_lut.x_mid[i] = 12;

        if (i < data_00243899[1])
            bss_004e1e04.scratch.grid_lut.y_mid[i] = 0;
        else if (i < data_00243899[2])
            bss_004e1e04.scratch.grid_lut.y_mid[i] = 16;
        else if (i < data_00243899[3])
            bss_004e1e04.scratch.grid_lut.y_mid[i] = 32;
        else
            bss_004e1e04.scratch.grid_lut.y_mid[i] = 48;
    }
}
