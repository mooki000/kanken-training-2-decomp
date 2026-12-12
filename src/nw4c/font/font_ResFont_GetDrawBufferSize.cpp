/* SPDX-License-Identifier: GPL-3.0-only
 * Project implementation adapted 2026-12-12 from the former w12b C unit
 * func_001db354 using NintendoWare4Ctr contributors' native declarations
 * (ctrdecomp/NintendoWare4Ctr 15ddb5632db5a6f0d2f46e3827fc78df468684bd).
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/font/font_ResFont.h>

namespace nw {
namespace font {

u32 ResFont::GetDrawBufferSize(const void* bfnt)
{
    const ut::BinaryFileHeader* header = static_cast<const ut::BinaryFileHeader*>(bfnt);
    if (header->signature != BINFILE_SIG_FONT_RESOLEVED &&
        !ut::IsValidBinaryFile(header, BINFILE_SIG_FONT, FONT_FILE_VERSION, 2))
        return 0;

    // As in the original, the block walk assumes valid sizes in the supplied font.
    const ut::BinaryBlockHeader* block = static_cast<const ut::BinaryBlockHeader*>(
        ut::AddOffsetToPtr(header, header->headerSize));
    const FontTextureGlyph* glyph = NULL;
    for (int i = 0; i < header->dataBlocks; ++i)
    {
        if (block->kind == BINBLOCK_SIG_TGLP)
        {
            glyph = reinterpret_cast<const FontTextureGlyph*>(block + 1);
            break;
        }
        block = static_cast<const ut::BinaryBlockHeader*>(ut::AddOffsetToPtr(block, block->size));
    }
    return glyph ? glyph->sheetNum * sizeof(internal::TextureObject) : 0;
}

} // namespace font
} // namespace nw
