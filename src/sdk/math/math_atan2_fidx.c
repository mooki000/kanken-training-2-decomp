extern float func_001c5bc0(float value);

float func_001c5c7c(float y, float x)
{
    float offset = 0.0f;
    float num;
    float den;

    if (x == offset && y == offset) {
        return offset;
    }

    if (x >= offset) {
        if (y >= offset) {
            if (x >= y) {
                den = x;
                num = y;
                goto do_add;
            } else {
                den = y;
                num = x;
                offset = 64.0f;
                goto do_sub;
            }
        } else {
            if (x >= -y) {
                den = x;
                num = -y;
                goto do_sub;
            } else {
                den = -y;
                num = x;
                offset = -64.0f;
                goto do_add;
            }
        }
    } else {
        x = -x;
        if (y >= offset) {
            if (x >= y) {
                den = x;
                num = y;
                offset = 128.0f;
                goto do_sub;
            } else {
                den = y;
                num = x;
                offset = 64.0f;
                goto do_add;
            }
        } else {
            if (x >= -y) {
                den = x;
                num = -y;
                offset = -128.0f;
                goto do_add;
            } else {
                den = -y;
                num = x;
                offset = -64.0f;
                goto do_sub;
            }
        }
    }

do_sub:
    return offset - func_001c5bc0(num / den);
do_add:
    return func_001c5bc0(num / den) + offset;
}
