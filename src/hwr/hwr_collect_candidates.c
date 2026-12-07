#include "game/functions.h"
#include "game/hwr_runtime.h"

/* [INFERENCE] Non-overlapping zero-initialized .data globals owned by the
 * PUX HWR 2.0.1 session API translation unit (0x00243834..0x0024385f).
 * __attribute__((used)) keeps companion slots referenced by not-yet-matched
 * TU siblings (func_0014c360/func_0014dc44) in the shared .data section under
 * ARMCC --split_sections so func_00156f04 and func_00157098 emit exact
 * section-base offsets without any overlapping struct HwrContext alias. */
#define HWR_SESSION_DATA __attribute__((used))

HWR_SESSION_DATA unsigned char data_00243834 = 0;
HWR_SESSION_DATA unsigned char data_00243835 = 0;
HWR_SESSION_DATA unsigned short data_00243836 = 0;
HWR_SESSION_DATA unsigned short data_00243838 = 0;
HWR_SESSION_DATA unsigned short data_0024383a = 0;
HWR_SESSION_DATA unsigned short data_0024383c = 0;
HWR_SESSION_DATA unsigned short data_0024383e = 0;
HWR_SESSION_DATA unsigned short data_00243840 = 0;
HWR_SESSION_DATA unsigned short data_00243842 = 0;
HWR_SESSION_DATA unsigned short data_00243844 = 0;
HWR_SESSION_DATA unsigned short data_00243846 = 0;
HWR_SESSION_DATA unsigned short data_00243848 = 0;
HWR_SESSION_DATA unsigned short data_0024384a = 0;
HWR_SESSION_DATA unsigned short data_0024384c = 0;
HWR_SESSION_DATA unsigned short data_0024384e = 0;
HWR_SESSION_DATA unsigned short data_00243850 = 0;
HWR_SESSION_DATA short data_00243852 = 0;
HWR_SESSION_DATA struct HwrImage *data_00243854 = 0;
HWR_SESSION_DATA struct HwrDictTable *data_00243858 = 0;
HWR_SESSION_DATA struct HwrWorkspace *data_0024385c = 0;

int func_00156f04(void)
{
    if (bss_004bfce0.state != 1)
        return -1;
    func_0015cab4();
    /* [INFERENCE] callee identity: inlined by armlink. */
    func_001c7a1c();
    bss_004bfce0.state = 2;
    data_00243836 = 0;
    data_00243838 = 0;
    data_00243850 = 0;
    return 0;
}

int func_00156f74(struct HwrStroke *stroke, int update_selection)
{
    int i;
    int pos;
    unsigned char *raw;
    struct HwrPoint *dst;

    if (bss_004bfce0.state != 2 && bss_004bfce0.state != 3)
        return -1;

    /* ORIGINAL BUG: data_0024385c is not null-checked before reading stroke_count. */
    if (data_0024385c->stroke_count >= 31)
        return 0;

    if (stroke == 0 || stroke->count == 0)
        return -1;

    if (stroke->count > 0x100)
        stroke->count = 0x100;

    if (func_0015bb18(stroke) == -1)
        return -1;

    /* ORIGINAL BUG: data_00243850 += stroke->count * 2 can wrap unsigned short
     * across many strokes after overflowing 0x100. */
    if (data_00243850 + stroke->count * 2 > 0x100) {
        data_00243850 += stroke->count * 2;
    } else {
        /* bss_004bfd0c is declared struct HwrPoint[128]; data_00243850 is an even
         * byte offset (zeroed by func_00156f04 and incremented by 2 * count), so
         * raw + data_00243850 addresses element bss_004bfd0c[data_00243850 / 2]
         * and raw[data_00243850 - 2] clears bit 7 of the preceding point's .x byte
         * via standard character access. */
        raw = (unsigned char *)bss_004bfd0c;
        if (stroke->count != 0) {
            for (i = 0; i < stroke->count; i++) {
                dst = (struct HwrPoint *)(raw + data_00243850);
                dst[i].x = stroke->points[i].x | 0x80;
                dst[i].y = stroke->points[i].y;
                pos = i * 2 + data_00243850;
            }
            data_00243850 = pos + 2;
        }
        raw[data_00243850 - 2] &= 0x7f;
    }

    if (update_selection != 0)
        func_0017d8a8((unsigned short)(data_0024385c->stroke_count - 1));

    bss_004bfce0.state = 3;
    return 0;
}

int func_00157098(struct HwrCandidate *output, int capacity, unsigned short mode)
{
    int result;
    if (bss_004bfce0.state != 3 || output == 0)
        return -1;
    if (bss_004bfce0.mode_b == 1) {
        if (mode == 0)
            goto normal;
        bss_004bfce0.previous = bss_004bfce0.current;
        bss_004bfce0.current = mode;
    }
    if (mode == 0xff)
        goto special;
normal:
    result = func_00159e94(output, capacity);
    goto finished;
special:
    /* ORIGINAL BUG: data_0024385c is not null-checked on the mode == 0xff path. */
    func_0015b950(data_0024385c->stroke_count, 0);
    result = func_00159e94(output, capacity);
finished:
    bss_004bfce0.state = 4;
    return result;
}
