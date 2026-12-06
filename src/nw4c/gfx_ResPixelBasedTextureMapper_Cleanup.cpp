/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/gfx/res/gfx_ResTextureMapper.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-06: standalone pixel-based texture mapper cleanup dispatch provider.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include "game/resource_dispatch.h"

void func_001c8af0(nw::gfx::res::ResTextureMapper resource)
{
    nw::gfx::res::ResPixelBasedTextureMapper pixelMapper =
        nw::ut::ResStaticCast<nw::gfx::res::ResPixelBasedTextureMapper>(resource);
    pixelMapper.ResetCommand();
    nw::gfx::res::ResTexture texture = resource.GetTexture();
    if (texture.IsValid())
        texture.Cleanup();
}
