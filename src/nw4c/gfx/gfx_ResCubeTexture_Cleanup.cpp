/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr, sources/libraries/gfx/res/gfx_ResTexture.cpp.
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified: use the existing target cube face-offset accessor and graphics deallocator.
 * See src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include "game/graphics_resource_abi.h"

namespace nw { namespace gfx { namespace res {

static inline void DeleteImage2D(u32 textureId, ResPixelBasedImage& image)
{
    const u32 area = image.ref().m_MemoryArea;
    if (area != ResPixelBasedImageData::AREA_NO_MALLOC) {
        data_002429f8(area, 0x101u, textureId, reinterpret_cast<void*>(image.GetLocationAddress()));
        image.SetLocationAddress(static_cast<u32>(0));
    }
}

/* Passing the face by value and its resolved image by reference preserves
 * the compiler's per-face offset and texture ID lifetimes. */
static inline void DeleteFace(TargetCubeTextureB2KJ cube, ResCubeTexture::CubeFace face, u32 textureId)
{
    ResPixelBasedImage image = cube.GetImage(face);
    DeleteImage2D(textureId, image);
}

/* [INFERENCE] Second callback in the native cleanup table: ResCubeTexture_Cleanup. */
extern "C" void func_001c7d7c(ResTexture texture)
{
    TargetCubeTextureB2KJ cube = ResDynamicCast<TargetCubeTextureB2KJ>(texture);
    /* The cleanup dispatcher selects the cube type. A nonzero texture ID
     * requires all six face resources; this body does not validate offsets. */
    NW_ASSERT(cube.IsValid());
    const u32 textureId = cube.GetTextureObject();
    if (textureId == 0)
        return;
    for (int face = 0; face < ResCubeTexture::MAX_CUBE_FACE; ++face)
        DeleteFace(cube, static_cast<ResCubeTexture::CubeFace>(face), textureId);
    cube.SetTextureObject(0);
}

} } }
