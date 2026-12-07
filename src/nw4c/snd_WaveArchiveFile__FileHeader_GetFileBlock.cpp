/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveArchiveFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected FileHeader::GetFileBlock; GetReferenceBy and GetFileBlockOffset,
 *   which it inlines, are defined inline in this file with their upstream bodies (GetFileBlockOffset
 *   is also defined out of line in its own unit) (native adoption of the accepted C provider).
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_WaveArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

inline const Util::ReferenceWithSize* WaveArchiveFile::FileHeader::GetReferenceBy(u16 typeId) const
{
    for (int i = 0; i < BLOCK_SIZE; i++)
    {
        if (toBlocks[i].typeId == typeId)
        {
            return &toBlocks[i];
        }
    }
    return NULL;
}

inline u32 WaveArchiveFile::FileHeader::GetFileBlockOffset() const
{
    // ORIGINAL BUG: a header without a file block reference dereferences NULL.
    return GetReferenceBy(26625)->offset;
}

const WaveArchiveFile::FileBlock*
WaveArchiveFile::FileHeader::GetFileBlock() const
{
    return reinterpret_cast<const FileBlock*>(ut::AddOffsetToPtr(this, GetFileBlockOffset()));
}

} // namespace internal
} // namespace snd
} // namespace nw
