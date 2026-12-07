#include "game/matrix.h"

/* [INFERENCE] Orthographic projection into a row-major 4x4 matrix
 * (left, right, bottom, top, near, far). The depth row maps eye-space depth
 * -near..-far onto 0..-1. Output-shaping: m00 is computed right after the first
 * reciprocal (declaring it after the other two reciprocals mismatches). */
void func_00194680(struct Matrix44 *out, float left, float right, float bottom,
                   float top, float near, float far)
{
    float *m = out->elements;
    float inv_width = 1.0f / (right - left);
    float m00 = 2.0f * inv_width;
    float inv_height = 1.0f / (top - bottom);
    float inv_depth = 1.0f / (far - near);
    float m03 = -(right + left) * inv_width;
    float m13 = -(top + bottom) * inv_height;
    float m11 = 2.0f * inv_height;
    float m22 = inv_depth;
    float m23 = near * inv_depth;
    m[1] = 0.0f; m[2] = 0.0f; m[4] = 0.0f; m[6] = 0.0f;
    m[8] = 0.0f; m[9] = 0.0f; m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f;
    m[15] = 1.0f;
    m[0] = m00; m[3] = m03; m[5] = m11; m[7] = m13; m[10] = m22; m[11] = m23;
}
