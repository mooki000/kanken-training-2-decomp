#include "game/hwr_runtime.h"

struct HwrRoughCand {
    unsigned short idx;
    unsigned short dist;
};

extern unsigned char bss_004e041c[];
extern struct HwrRoughCand bss_004c0d0c[];

/*
 * [INFERENCE] Deduplicate parallel rough-candidate tables (bss_004e001c,
 * bss_004e041c, bss_004c0d0c) in place by bucket pointer and return the new
 * candidate count.
 */
short func_00159a68(short count)
{
    short i, j;
    int k;

    for (i = 0; i < count - 1; ++i) {
        for (j = i + 1; j < count; ++j) {
            if (bss_004e001c[i] == bss_004e001c[j]) {
                /* ORIGINAL BUG: at k == count - j - 1, reads index count (one element
                 * past the active slice, OOB when count equals the 256-entry capacity). */
                for (k = 0; k < count - j; ++k) {
                    bss_004e001c[j + k] = bss_004e001c[j + k + 1];
                    bss_004e041c[j + k] = bss_004e041c[j + k + 1];
                    bss_004c0d0c[j + k] = bss_004c0d0c[j + k + 1];
                }
                j--;
                count--;
            }
        }
    }

    return count;
}
