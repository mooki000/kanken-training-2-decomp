/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/font/font_RectDrawer.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: isolate SetVertexColor and its normalizer; export the internal
 * routine at its recovered address, omit register/restrict hints, and reduce
 * includes. See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/font/font_CharWriter.h>
#include <nw/font/font_DrawerTypes.h>

namespace nw {
namespace font {
namespace {
void NormalizeF32Colors(math::VEC4* dst, const ut::Color8* src)
{
    const f32 d = 1.f / 255.f;
    f32 colors[4];
    for (int i = 0; i < internal::TEXTCOLOR_MAX; ++i) {
        colors[0] = src[i].r * d;
        colors[1] = src[i].g * d;
        colors[2] = src[i].b * d;
        colors[3] = src[i].a * d;
        dst[i].x = colors[0];
        dst[i].y = colors[1];
        dst[i].z = colors[2];
        dst[i].w = colors[3];
    }
}
}

/* [INFERENCE] RectDrawer's SetVertexColor helper. The two callers pass the
 * CharWriter text-color pair and gradation mode, and a four-vector output. */
extern "C" void func_00169e8c(math::VEC4* dst, const ut::Color8* src, int mode)
{
    math::VEC4 wkCols[internal::TEXTCOLOR_MAX];
    NormalizeF32Colors(wkCols, src);
    dst[VERTEX_LT] = wkCols[internal::TEXTCOLOR_START];
    dst[VERTEX_RT] = wkCols[mode != CharWriter::GRADMODE_H ? internal::TEXTCOLOR_START : internal::TEXTCOLOR_END];
    dst[VERTEX_LB] = wkCols[mode != CharWriter::GRADMODE_V ? internal::TEXTCOLOR_START : internal::TEXTCOLOR_END];
    dst[VERTEX_RB] = wkCols[mode == CharWriter::GRADMODE_NONE ? internal::TEXTCOLOR_START : internal::TEXTCOLOR_END];
}
}
}
