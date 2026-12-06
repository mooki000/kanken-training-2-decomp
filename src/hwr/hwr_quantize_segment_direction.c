/*
 * [INFERENCE] Quantize a stroke segment vector (x1, y1) -> (x2, y2) into one of
 * 16 directional bins (0..15) and optionally output an octagonal length
 * approximation max(|dx|, |dy|) + (min(|dx|, |dy|) >> 1).
 */
signed char func_0017affc(short x1, short y1, short x2, short y2,
                         unsigned short *out_weight)
{
    short dx = (short)(x2 - x1);
    short dy = (short)(y2 - y1);
    unsigned short dummy;

    if (out_weight == 0)
        out_weight = &dummy;

    if (dx == 0 && dy == 0) {
        *out_weight = 0;
        return 12;
    }

    if (dx >= 0) {
        if (dy > 0) {
            if (dy <= dx) {
                *out_weight = (unsigned short)(dx + (dy >> 1));
                if (dx > dy * 2)
                    return 15;
                else
                    return 14;
            } else {
                *out_weight = (unsigned short)(dy + (dx >> 1));
                if (dy > dx * 2)
                    return 12;
                else
                    return 13;
            }
        } else {
            if ((-dy) < dx) {
                *out_weight = (unsigned short)(dx + ((-dy) >> 1));
                if (dx > (-dy) * 2)
                    return 0;
                else
                    return 1;
            } else {
                *out_weight = (unsigned short)((-dy) + (dx >> 1));
                if ((-dy) <= dx * 2)
                    return 2;
                if (dx > 0)
                    return 3;
                return 4;
            }
        }
    } else {
        if (dy >= 0) {
            if (dy < (-dx)) {
                *out_weight = (unsigned short)((-dx) + (dy >> 1));
                if ((-dx) > dy * 2)
                    return 8;
                else
                    return 9;
            } else {
                *out_weight = (unsigned short)(dy + ((-dx) >> 1));
                if (dy <= (-dx) * 2)
                    return 10;
                else
                    return 11;
            }
        } else {
            if ((-dy) <= (-dx)) {
                *out_weight = (unsigned short)((-dx) + ((-dy) >> 1));
                if ((-dx) > (-dy) * 2)
                    return 7;
                else
                    return 6;
            } else {
                *out_weight = (unsigned short)((-dy) + ((-dx) >> 1));
                if ((-dy) <= (-dx) * 2)
                    return 5;
                return 4;
            }
        }
    }
}
