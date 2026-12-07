/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from ctrdecomp/NintendoWare4Ctr sources/libraries/gfx/res/gfx_ResTextureMapper.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: isolated upstream static ResPixelBasedTextureMapper_Setup helper
 * (func_001c8a40; [INFERENCE] target method identity) with target texture
 * subtype dispatch via game/texture_mapper.h.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include "game/texture_mapper.h"

using namespace nw::gfx;

extern "C" Result func_001c8a40(ResTextureMapper mapper, nw::os::IAllocator *allocator, ResGraphicsFile file)
{
    ResPixelBasedTextureMapper sampled = nw::ut::ResStaticCast<ResPixelBasedTextureMapper>(mapper);
    ResTexture texture = mapper.GetTexture();
    Result result = func_001c7760(allocator, texture, file);
    if (result.IsFailure())
        return result;
    /* ORIGINAL BUG: successful setup of a null texture is followed by dereference. */
    ResTexture image = texture.Dereference();
    switch (image.ref().typeInfo) {
    case ResImageTexture::TYPE_INFO:
        func_001c8424(sampled, nw::ut::ResStaticCast<ResImageTexture>(image));
        break;
    case ResCubeTexture::TYPE_INFO:
        func_001c8244(sampled, nw::ut::ResStaticCast<ResCubeTexture>(image));
        break;
    case ResShadowTexture::TYPE_INFO:
        func_001c857c(sampled, nw::ut::ResStaticCast<ResShadowTexture>(image));
        break;
    }
    return result;
}
