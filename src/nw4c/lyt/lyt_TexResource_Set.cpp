/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/lyt/lyt_TexResource.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-12: select TexResource::Set(void*, u32) for retail match
 * (neon32-layout-texture); use the shared offset helper and native validator,
 * retaining switch dispatch for the image block (output shaping, below).
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_TexResource.h>

namespace nw {
namespace lyt {

bool TexResource::Set(void* pTexRes, u32 size)
{
    const u32 textureAlignment = 128;
    const u32 blockAlignment = 4;
    do
    {
        if (pTexRes == NULL || (ut::GetIntPtr(pTexRes) & (textureAlignment - 1)) != 0)
            break;
        if ((size & (blockAlignment - 1)) != 0 ||
            size <= sizeof(ut::BinaryFileHeader) + sizeof(res::Image) + sizeof(res::ImageSize))
            break;

        res::ImageSize* imageSize = static_cast<res::ImageSize*>(
            ut::AddOffsetToPtr(pTexRes, size - sizeof(res::ImageSize)));
        if (imageSize->imageSize >= size)
            break;

        // ORIGINAL BUG: the rounded offset can equal size for a malformed trailer;
        // neither the complete header nor its declared extent is checked against size.
        ut::BinaryFileHeader* header = static_cast<ut::BinaryFileHeader*>(
            ut::AddOffsetToPtr(pTexRes, ut::RoundUp(imageSize->imageSize, blockAlignment)));
        if (!ut::IsValidBinaryFile(header, res::FILESIGNATURE_CLIM, res::BinaryFileFormatVersion))
            break;

        res::Image* image = NULL;
        ut::BinaryBlockHeader* block = NULL;
        for (int i = 0; i < header->dataBlocks; ++i)
        {
            block = ut::GetNextBinaryBlockHeader(header, block);
            // ORIGINAL BUG: a malformed block chain can yield NULL, used unchecked here.
            // Output shaping: replacing this switch with an if changes code at +0x92.
            switch (block->kind)
            {
            case res::DATABLOCKKIND_IMAGE:
                image = reinterpret_cast<res::Image*>(block);
                break;
            }
        }
        if (image == NULL)
            break;

        // These three pointers borrow the caller's buffer, including its trailer.
        m_pTop = pTexRes;
        m_pImage = image;
        m_pImageSize = imageSize;
        return true;
    } while (false);

    m_pTop = NULL;
    m_pImage = NULL;
    m_pImageSize = NULL;
    return false;
}

} // namespace lyt
} // namespace nw
