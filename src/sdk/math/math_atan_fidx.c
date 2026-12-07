#include "game/matrix.h"

/* [INFERENCE] Arctangent lookup for a ratio in [0, 1], returned in the same
 * fixed-index angle units as the caller func_001c5c7c (atan2). The table holds
 * one (value, step) pair per 1/32 of the input range; the result interpolates
 * linearly inside the selected interval. */
struct AtanTableEntry {
    float value;
    float step;
};

extern const struct AtanTableEntry data_00242c5c[];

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

float func_001c5bc0(float ratio)
{
    unsigned short index;
    float fraction;
    ratio *= 32.0f;
    index = float_to_u16(ratio);
    fraction = ratio - u16_to_float(index);
    return data_00242c5c[index].value + fraction * data_00242c5c[index].step;
}
