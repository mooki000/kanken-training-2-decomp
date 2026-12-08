/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected InfoBlockBody::GetFileInfo with the inline helper
 * GetFileInfoReferenceTable; body unchanged. Replaces the accepted C provider. GNU GPL v3; see
 * LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

inline const Util::ReferenceTable&
SoundArchiveFile::InfoBlockBody::GetFileInfoReferenceTable() const
{
    return *reinterpret_cast<const Util::ReferenceTable*>(
        ut::AddOffsetToPtr(this, toFileInfoReferenceTable.offset));
}

const SoundArchiveFile::FileInfo*
SoundArchiveFile::InfoBlockBody::GetFileInfo(SoundArchive::FileId itemId) const
{
    u32 index = Util::GetItemIndex(itemId);
    const Util::ReferenceTable& table = GetFileInfoReferenceTable();
    if(index >= table.count)
    {
        return NULL;
    }
    return reinterpret_cast<const FileInfo*>(table.GetReferedItem(index));
}

} // namespace internal
} // namespace snd
} // namespace nw
