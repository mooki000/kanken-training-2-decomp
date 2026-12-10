/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_Window.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: isolate the right-top corner helper; bind the external flip table;
 * convert the two anchor coordinates explicitly to f32 before the chained stores.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include "game/texture_coordinates.h"

namespace nw { namespace lyt { namespace local {

static inline const TextureFlipInfo& GetTextureFlipInfo(u8 flip)
{
    return data_002436dc[flip];
}

/* [INFERENCE] GetRTTexCoord, the right-top twin of the two bottom-corner helpers;
 * Window::MakeUniformDataSelf supplies its four arguments. It expects a valid
 * flip-table index and nonzero texture dimensions.
 * Output-shaping: the two anchor coordinates are converted to f32 once, before
 * the chained assignments (upstream assigns the u8 implicitly; that order does
 * not reproduce the retail conversions). The two computed expressions keep the
 * upstream implicit conversions. */
void func_00165420(math::VEC2 texCds[], const Size& polSize, const TexSize& texSize, u8 textureFlip)
{
    const TextureFlipInfo& flipInfo = GetTextureFlipInfo(textureFlip);
    const int ix = flipInfo.idx[0];
    const int iy = flipInfo.idx[1];
    const math::VEC2 tSz(texSize.width, texSize.height);

    texCds[VERTEX_RT][ix] = texCds[VERTEX_RB][ix] = static_cast<f32>(flipInfo.coords[VERTEX_RT][ix]);
    texCds[VERTEX_RT][iy] = texCds[VERTEX_LT][iy] = static_cast<f32>(flipInfo.coords[VERTEX_RT][iy]);

    texCds[VERTEX_LB][ix] = texCds[VERTEX_LT][ix] = polSize.width /
        ((flipInfo.coords[VERTEX_LT][ix] - flipInfo.coords[VERTEX_RT][ix]) * tSz[ix]) + flipInfo.coords[VERTEX_RT][ix];
    texCds[VERTEX_LB][iy] = texCds[VERTEX_RB][iy] = polSize.height /
        ((flipInfo.coords[VERTEX_RB][iy] - flipInfo.coords[VERTEX_RT][iy]) * tSz[iy]) + flipInfo.coords[VERTEX_RT][iy];
}
} } }
