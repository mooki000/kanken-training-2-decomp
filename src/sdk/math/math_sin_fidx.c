#include <math.h>
#include <string.h>
#include "game/matrix.h"

/* [INFERENCE] Sine of an angle in fixed-index units (65536 per turn) using the
 * shared 256-entry table: the magnitude is reduced modulo 65536 when it reaches
 * 65536.0 (bit-pattern compare, as the original does), the table entry is
 * interpolated by the fractional index, and the sign follows the input. */
extern float func_00182cc4(float value, float divisor);

static int float_bits(float value)
{
    int bits;
    memcpy(&bits, &value, sizeof bits);
    return bits;
}

/* Output-shaping: the float<->u16 conversions sit in plain static helpers
 * (direct casts in the body mismatch). */
static unsigned short float_to_u16(float value)
{
    return (unsigned short)value;
}

static float u16_to_float(unsigned short value)
{
    return (float)value;
}

float func_001c5c00(float angle)
{
    float magnitude = fabsf(angle);
    unsigned short index;
    float fraction;
    float value;
    if (float_bits(magnitude) >= 0x47800000)
        magnitude = func_00182cc4(magnitude, 65536.0f);
    index = float_to_u16(magnitude);
    fraction = magnitude - u16_to_float(index);
    index &= 0xff;
    value = data_0021b100[index].sine + fraction * data_0021b100[index].sine_step;
    return (angle < 0.0f) ? -value : value;
}
