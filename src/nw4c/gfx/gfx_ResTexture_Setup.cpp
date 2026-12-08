/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr, sources/libraries/gfx/res/gfx_ResTexture.cpp.
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified: isolate the public Setup overload and factor its five-way hook dispatch.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/gfx/res/gfx_ResGraphicsFile.h>
#include <nw/gfx/res/gfx_ResTexture.h>
#include <nw/gfx/res/gfx_ResTypeInfo.h>

namespace nw { namespace gfx { namespace res {

typedef void (*TextureSetupHook)(ResTexture);
/* [INFERENCE] The five entries are the image, cube, reference, procedural and
 * shadow setup callbacks, in the order of the pinned public implementation. */
extern "C" TextureSetupHook data_002434fc[5];

/* ARMCC: the void tail calls keep the image hook separate; a switch in the
 * Result-returning caller merges more calls. */
static inline void DispatchTextureSetup(ResTexture texture)
{
    switch (texture.ref().typeInfo) {
    case ResImageTexture_TYPE_INFO:      return data_002434fc[0](texture);
    case ResCubeTexture_TYPE_INFO:       return data_002434fc[1](texture);
    case ResReferenceTexture_TYPE_INFO:  return data_002434fc[2](texture);
    case ResProceduralTexture_TYPE_INFO: return data_002434fc[3](texture);
    case ResShadowTexture_TYPE_INFO:     return data_002434fc[4](texture);
    default: NW_FATAL_ERROR("Unsupported texture type.\n");
    }
}

Result ResTexture::Setup(os::IAllocator*, ResGraphicsFile)
{
    Result result = RESOURCE_RESULT_OK;
    DispatchTextureSetup(*this);
    return result;
}

} } }
