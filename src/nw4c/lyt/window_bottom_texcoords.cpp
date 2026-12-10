/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_Window.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: isolate the two bottom-corner helpers; bind external flip table;
 * preserve unsigned conversions in floating-point corner coordinates.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include "game/texture_coordinates.h"

namespace nw { namespace lyt { namespace local {

static inline const TextureFlipInfo& GetTextureFlipInfo(u8 flip)
{
    return data_002436dc[flip];
}

/* GetLBTexCoord. Both helpers expect a valid flip-table index and
 * nonzero texture dimensions. */
void func_001651b8(math::VEC2 texCds[], const Size& polSize, const TexSize& texSize, u8 textureFlip)
{
    const TextureFlipInfo& flipInfo = GetTextureFlipInfo(textureFlip);
    const int ix = flipInfo.idx[0];
    const int iy = flipInfo.idx[1];
    const math::VEC2 tSz(texSize.width, texSize.height);

    texCds[VERTEX_LB][ix] = texCds[VERTEX_LT][ix] = static_cast<u32>(flipInfo.coords[VERTEX_LB][ix]);
    texCds[VERTEX_LB][iy] = texCds[VERTEX_RB][iy] = static_cast<u32>(flipInfo.coords[VERTEX_LB][iy]);
    texCds[VERTEX_RT][ix] = texCds[VERTEX_RB][ix] =
        polSize.width / ((flipInfo.coords[VERTEX_RB][ix] - flipInfo.coords[VERTEX_LB][ix]) * tSz[ix])
        + static_cast<u32>(flipInfo.coords[VERTEX_LB][ix]);
    texCds[VERTEX_RT][iy] = texCds[VERTEX_LT][iy] =
        polSize.height / ((flipInfo.coords[VERTEX_LT][iy] - flipInfo.coords[VERTEX_LB][iy]) * tSz[iy])
        + static_cast<u32>(flipInfo.coords[VERTEX_LB][iy]);
}

/* GetRBTexCoord. */
void func_001652ec(math::VEC2 texCds[], const Size& polSize, const TexSize& texSize, u8 textureFlip)
{
    const TextureFlipInfo& flipInfo = GetTextureFlipInfo(textureFlip);
    const int ix = flipInfo.idx[0];
    const int iy = flipInfo.idx[1];
    const math::VEC2 tSz(texSize.width, texSize.height);

    texCds[VERTEX_RB][ix] = texCds[VERTEX_RT][ix] = static_cast<u32>(flipInfo.coords[VERTEX_RB][ix]);
    texCds[VERTEX_RB][iy] = texCds[VERTEX_LB][iy] = static_cast<u32>(flipInfo.coords[VERTEX_RB][iy]);
    texCds[VERTEX_LT][ix] = texCds[VERTEX_LB][ix] =
        polSize.width / ((flipInfo.coords[VERTEX_LB][ix] - flipInfo.coords[VERTEX_RB][ix]) * tSz[ix])
        + static_cast<u32>(flipInfo.coords[VERTEX_RB][ix]);
    texCds[VERTEX_LT][iy] = texCds[VERTEX_RT][iy] =
        polSize.height / ((flipInfo.coords[VERTEX_RT][iy] - flipInfo.coords[VERTEX_RB][iy]) * tSz[iy])
        + static_cast<u32>(flipInfo.coords[VERTEX_RB][iy]);
}
} } }
