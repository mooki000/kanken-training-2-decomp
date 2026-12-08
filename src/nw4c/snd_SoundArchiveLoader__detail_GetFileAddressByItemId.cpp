/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveLoader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected SoundArchiveLoader::detail_GetFileAddressByItemId only;
 * relative includes normalized. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveLoader.h>

namespace nw {
namespace snd {
namespace internal {

const void* SoundArchiveLoader::detail_GetFileAddressByItemId(SoundArchive::ItemId itemId) const
{
    if(m_pSoundArchive == NULL)
    {
        return NULL;
    }

    SoundArchive::FileId fileId = SoundArchive::INVALID_ID;
    const void* result = NULL;

    switch(Util::GetItemType(itemId))
    {
    case ItemType_Sound:
        {
            SoundArchive::SoundInfo info;
            m_pSoundArchive->ReadSoundInfo(itemId, &info);
            fileId = info.fileId;
        }
        break;
    case ItemType_Bank:
        {
            SoundArchive::BankInfo info;
            m_pSoundArchive->ReadBankInfo(itemId, &info);
            fileId = info.fileId;
        }
        break;
    case ItemType_WaveArchive:
        {
            SoundArchive::WaveArchiveInfo info;
            m_pSoundArchive->ReadWaveArchiveInfo(itemId, &info);
            fileId = info.fileId;
        }
        break;
    case ItemType_Group:
        {
            SoundArchive::GroupInfo info;
            m_pSoundArchive->detail_ReadGroupInfo(itemId, &info);
            fileId = info.fileId;
        }
        break;
    default:
        return NULL;
    }

    if(fileId != SoundArchive::INVALID_ID)
    {
        result = GetFileAddressImpl(fileId);
    }
    return result;
}

} // namespace internal
} // namespace snd
} // namespace nw
