unsigned int func_0015ad74(short x0, short y0, short x1, short y1)
{
    short dx = (short)(x1 - x0);
    short dy = (short)(y1 - y0);

    if (dx == 0 && dy == 0)
        return 16;

    if (dx >= 0) {
        if (dy > 0) {
            if (dy <= dx) {
                if (dx > dy * 2)
                    return 15;
                else
                    return 14;
            } else {
                if (dy <= dx * 2)
                    return 13;
                else
                    return 12;
            }
        } else {
            if (-(short)(y1 - y0) < dx) {
                if (dx > -(short)(y1 - y0) * 2)
                    return 0;
                else
                    return 1;
            } else {
                if (-(short)(y1 - y0) <= dx * 2)
                    return 2;
                else if (dx > 0)
                    return 3;
                else
                    return 4;
            }
        }
    } else {
        if (dy >= 0) {
            if (dy < -(short)(x1 - x0)) {
                if (-(short)(x1 - x0) > dy * 2)
                    return 8;
                else
                    return 9;
            } else {
                if (dy <= -(short)(x1 - x0) * 2)
                    return 10;
                else
                    return 11;
            }
        } else {
            if (-(short)(y1 - y0) <= -(short)(x1 - x0)) {
                if (-(short)(x1 - x0) > -(short)(y1 - y0) * 2)
                    return 7;
                else
                    return 6;
            } else {
                if (-(short)(y1 - y0) <= -(short)(x1 - x0) * 2)
                    return 5;
                else
                    return 4;
            }
        }
    }
}
