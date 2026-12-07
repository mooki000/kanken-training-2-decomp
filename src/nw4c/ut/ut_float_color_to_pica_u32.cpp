#include <preinclude.h>
#include <nw/ut/ut_Color.h>

/* [INFERENCE] Free-standing FloatColor to PICA RGBA8 packing (the same
 * computation as nw::ut::FloatColor::ToPicaU32(), with each channel's result
 * narrowed to u8 before packing). */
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

/* [INFERENCE] Inline CTR-SDK clamp; include/nn/math.h only declares it. The
 * body is supplied after its use, so the instantiation is emitted at the end
 * of this translation unit. */
template <typename T>
inline T Clamp(T x, T low, T high)
{
    return (x > high) ? high : ((x < low) ? low : x);
}

} // namespace math
} // namespace nn
