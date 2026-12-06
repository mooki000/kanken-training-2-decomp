void func_00158f28(const unsigned short *hist, unsigned char *bounds)
{
    unsigned char lo, hi;
    short span, pad;
    short tmp;
    unsigned int total = 0;
    unsigned int q1, q2, q3;
    unsigned short i;
    unsigned short k;

    bounds[4] = 0;
    bounds[3] = 0;
    bounds[2] = 0;
    bounds[1] = 0;
    bounds[0] = 0;

    for (lo = 0; lo < 128; ++lo) {
        if (hist[lo] != 0)
            break;
    }

    hi = 127;
    if (lo < 127) {
        while (hi > lo) {
            if (hist[hi] != 0) {
                hi++;
                break;
            }
            hi--;
        }
    }

    if (lo >= hi)
        return;

    span = (short)(hi - lo + 1);
    pad = 0;
    if (span < 11)
        pad = (short)((11 - span) / 2);

    tmp = (short)(lo - pad - 1);
    if (tmp < 0)
        tmp = 0;
    lo = (unsigned char)tmp;

    tmp = (short)(hi + pad + 1);
    if (tmp >= 128)
        tmp = 127;
    hi = (unsigned char)tmp;

    bounds[0] = lo;
    bounds[4] = hi;

    for (i = lo; i < hi; ++i)
        total += hist[i] + 3;

    q1 = total / 4;
    q2 = total / 2;
    q3 = (total * 3) / 4;

    total = 0;
    bounds[1] = lo;
    for (i = lo; i < hi; ++i) {
        if (total > q1) {
            bounds[1] = (unsigned char)i;
            break;
        }
        total += hist[i] + 3;
    }

    bounds[2] = bounds[1];
    for (i = bounds[1]; i < hi; ++i) {
        if (total > q2) {
            bounds[2] = (unsigned char)i;
            break;
        }
        total += hist[i] + 3;
    }

    bounds[3] = bounds[2];
    for (i = bounds[2]; i < hi; ++i) {
        if (total > q3) {
            bounds[3] = (unsigned char)i;
            break;
        }
        total += hist[i] + 3;
    }

    for (k = 4; k > 0; --k) {
        if (bounds[k] == bounds[k - 1] && bounds[k - 1] != 0)
            bounds[k - 1]--;
    }
}
