/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/ut/ut_Color.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: the body of the inline nw::ut::FloatColor::ToPicaU32() const,
 * copied as the address-named free function func_0019576c with an explicit
 * const FloatColor * receiver (r, g, b, a respelled color->r, ...); algorithm unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/ut/ut_Color.h>

/* [INFERENCE] The out-of-line instance of nw::ut::FloatColor::ToPicaU32():
 * clamps each channel to [0, 1], scales it to u8 and packs RGBA8 for PICA.
 * The body is the upstream one; calling the inline member instead schedules
 * the clamps differently, so the copy itself is what reproduces the bytes. */
extern "C" u32 func_0019576c(const nw::ut::FloatColor *color)
{
    u8 red   = u8(0.5f + nn::math::Clamp(color->r, 0.f, 1.f) * 255.f);
    u8 green = u8(0.5f + nn::math::Clamp(color->g, 0.f, 1.f) * 255.f);
    u8 blue  = u8(0.5f + nn::math::Clamp(color->b, 0.f, 1.f) * 255.f);
    u8 alpha = u8(0.5f + nn::math::Clamp(color->a, 0.f, 1.f) * 255.f);
    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

namespace nn {
namespace math {

/* [INFERENCE] Inline CTR-SDK clamp; include/nn/math.h only declares it (non-inline:
 * declared inline there, units that reach nw/ut/ut_Color.h without this body fail
 * with armcc #821, inline function referenced but not defined). Output-shaping
 * placement: the body is supplied after its four uses (the instantiation is then
 * emitted at the end of this translation unit); defined before func_0019576c, the
 * function mismatches at +0x0. */
template <typename T>
inline T Clamp(T x, T low, T high)
{
    return (x > high) ? high : ((x < low) ? low : x);
}

} // namespace math
} // namespace nn
