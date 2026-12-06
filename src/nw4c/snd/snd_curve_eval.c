struct AttenuationCurve {
    unsigned char type;
};

extern const float *data_0024374c[];

static __inline float clamp_f(float x, float high, float low)
{
    return (x > high) ? high : ((x < low) ? low : x);
}

float func_0017dff4(const struct AttenuationCurve *curve, float input)
{
    float clamped = clamp_f(input, 2.0f, 0.0f);
    float pos = clamped * 0.5f * 256.0f + 0.5f;
    /* ORIGINAL BUG: curve->type is not bounds-checked before indexing data_0024374c. */
    const float *table = data_0024374c[curve->type];
    return clamp_f(table[(int)pos], 2.0f, 0.0f);
}
