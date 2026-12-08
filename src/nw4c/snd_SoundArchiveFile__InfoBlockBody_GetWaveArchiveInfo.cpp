/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected InfoBlockBody::GetWaveArchiveInfo with the inline helpers it uses
 * (GetItemTypeEnum, GetWaveArchiveInfoReferenceTable); body unchanged. Replaces the accepted C
 * provider. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{
ItemType GetItemTypeEnum(u32 id)
{
    return static_cast<ItemType>(Util::GetItemType(id));
}
} // namespace


inline const Util::ReferenceTable&
SoundArchiveFile::InfoBlockBody::GetWaveArchiveInfoReferenceTable() const
{
    return *reinterpret_cast<const Util::ReferenceTable*>(
        ut::AddOffsetToPtr(this, toWaveArchiveInfoReferenceTable.offset));
}

const SoundArchiveFile::WaveArchiveInfo*
SoundArchiveFile::InfoBlockBody::GetWaveArchiveInfo(SoundArchive::ItemId itemId) const
{
    if(GetItemTypeEnum(itemId) != ItemType_WaveArchive)
    {
        return NULL;
    }

    u32 index = Util::GetItemIndex(itemId);
    const Util::ReferenceTable& table = GetWaveArchiveInfoReferenceTable();
    if(index >= table.count)
    {
        return NULL;
    }
    return reinterpret_cast<const WaveArchiveInfo*>(table.GetReferedItem(index));
}

} // namespace internal
} // namespace snd
} // namespace nw
