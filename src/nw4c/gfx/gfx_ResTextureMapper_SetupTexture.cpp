/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/gfx/res/gfx_ResTextureMapper.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: select the file-static SetupTexture helper as the address-named
 * func_001c7760 declared in game/texture_mapper.h; the ResTexture::Setup call is the
 * address-named func_001c74e8 declared in game/texture_resource.h. Algorithm unchanged.
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include "game/texture_mapper.h"
#include "game/texture_resource.h"
#include <utility>

using namespace nw::gfx;

extern "C" Result func_001c7760(nw::os::IAllocator *allocator,
                                ResTexture resTexture, ResGraphicsFile graphicsFile)
{
    Result result = RESOURCE_RESULT_OK;
    ResTexture setupTexture;

    bool existTexture = false;
    if (resTexture.IsValid())
    {
        ResReferenceTexture refer = ResDynamicCast<ResReferenceTexture>(resTexture);
        if (refer.IsValid())
        {
            if (refer.GetTargetTexture().IsValid())
            {
                setupTexture = refer.GetTargetTexture();
                existTexture = true;
            }
            else
            {
                ::std::pair<ResTexture, bool> referenceResult;
                referenceResult = res::GetReferenceTextureTarget(refer, graphicsFile);
                if (referenceResult.second)
                {
                    setupTexture = referenceResult.first;
                    existTexture = true;
                }
                else
                {
                    result |= Result::MASK_FAIL_BIT;
                    result |= RESOURCE_RESULT_NOT_FOUND_TEXTURE;
                }
            }
        }
        else
        {
            setupTexture = resTexture;
            existTexture = true;
        }
    }

    if (existTexture)
    {
        result |= func_001c74e8(&setupTexture, allocator, graphicsFile);
    }

    return result;
}
