/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr, sources/libraries/gfx/res/gfx_ResTexture.cpp.
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: isolate the cube cleanup callback; free each face image
 * through the game's graphics deallocator hook data_002429f8. The retail face
 * offsets are read through the native ResCubeTexture::GetImage(face) at +0x38
 * (see the dated note in include/nw/gfx/res/gfx_ResTexture.h).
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

/* ARMCC code shape: passing the cube and face by value and the resolved image
 * by reference preserves the compiler's per-face offset and texture ID lifetimes. */
static inline void DeleteFace(ResCubeTexture cube, ResCubeTexture::CubeFace face, u32 textureId)
{
    ResPixelBasedImage image = cube.GetImage(face);
    DeleteImage2D(textureId, image);
}

/* [INFERENCE] Second callback in the native cleanup table at 0x00243510:
 * ResCubeTexture_Cleanup. */
extern "C" void func_001c7d7c(ResTexture texture)
{
    ResCubeTexture cube = ResDynamicCast<ResCubeTexture>(texture);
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
