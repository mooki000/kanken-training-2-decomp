/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member this project adds to include/nw/snd/snd_SoundArchiveFile.h (struct SoundArchiveFile::InfoBlockBody),
 * a modified copy of the NintendoWare4Ctr upstream header at
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd (which does not declare this member)
 * Written for this project 2026-12-07 from the original's behaviour at 0x00139174, in the form of
 * the upstream InfoBlockBody::GetItemFileId: a sound item whose detail record has type 0x2201
 * (stream) yields StreamSoundInfo::prefetchFileId, anything else INVALID_ID. Replaces the accepted
 * C provider. [INFERENCE] member name.
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveFile.cpp (same pinned
 * commit): the file-local GetItemTypeEnum and the inline InfoBlockBody::GetSoundInfoReferenceTable and
 * InfoBlockBody::GetSoundInfo this member uses are copied from that file unchanged (2026-12-08 notice).
 * GNU GPL v3; see LICENSE.txt.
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
SoundArchiveFile::InfoBlockBody::GetSoundInfoReferenceTable() const
{
    return *reinterpret_cast<const Util::ReferenceTable*>(
        ut::AddOffsetToPtr(this, toSoundInfoReferenceTable.offset));
}

inline const SoundArchiveFile::SoundInfo*
SoundArchiveFile::InfoBlockBody::GetSoundInfo(SoundArchive::ItemId itemId) const
{
    if(GetItemTypeEnum(itemId) != ItemType_Sound)
    {
        return NULL;
    }

    u32 index = Util::GetItemIndex(itemId);
    const Util::ReferenceTable& table = GetSoundInfoReferenceTable();
    if(index >= table.count)
    {
        return NULL;
    }
    return reinterpret_cast<const SoundInfo*>(table.GetReferedItem(index));
}

SoundArchive::FileId
SoundArchiveFile::InfoBlockBody::GetItemPrefetchFileId(SoundArchive::ItemId id) const
{
    SoundArchive::FileId fileId = SoundArchive::INVALID_ID;

    switch(Util::GetItemType(id))
    {
    case ItemType_Sound:
        {
            const SoundInfo* info = GetSoundInfo(id);
            if(info != NULL)
            {
                switch(info->toDetailSoundInfo.typeId)
                {
                case 8705: // stream sound detail, as in SoundInfo::GetStreamSoundInfo
                    {
                        const StreamSoundInfo* streamInfo = static_cast<const StreamSoundInfo*>(
                            ut::AddOffsetToPtr(info, info->toDetailSoundInfo.offset));
                        fileId = streamInfo->prefetchFileId;
                    }
                    break;
                default:
                    break;
                }
            }
        }
        break;
    default:
        break;
    }

    return fileId;
}

} // namespace internal
} // namespace snd
} // namespace nw
