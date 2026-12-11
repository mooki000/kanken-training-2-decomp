/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: select SoundArchiveFile::FileHeader::GetInfoBlockOffset() const with the
 * inline helper GetReferenceBy (inlined into it, as in the original); bodies unchanged. Replaces
 * the accepted provider src/wave9/func_001476ac.cpp. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

inline const Util::ReferenceWithSize*
SoundArchiveFile::FileHeader::GetReferenceBy(u16 typeId) const
{
    for(int i = 0; i < BLOCK_SIZE; i++)
    {
        if(toBlocks[i].typeId == typeId)
        {
            return &toBlocks[i];
        }
    }
    return NULL;
}

s32 SoundArchiveFile::FileHeader::GetInfoBlockOffset() const
{
    /* ORIGINAL BUG: as upstream, a header without an INFO block reference (type 0x2001) makes
     * GetReferenceBy return NULL, which is read unchecked (address 0x4). */
    return GetReferenceBy(0x2001)->offset;
}

} // namespace internal
} // namespace snd
} // namespace nw
