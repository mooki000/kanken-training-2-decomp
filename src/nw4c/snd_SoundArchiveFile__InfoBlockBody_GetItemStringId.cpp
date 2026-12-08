/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveFile.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected InfoBlockBody::GetItemStringId with the inline helpers it uses (the
 * six Get*Info lookups, their reference-table getters and GetStringId accessors, GetItemTypeEnum,
 * the string-id bit and default); bodies unchanged. Replaces the accepted C provider. GNU GPL v3;
 * see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFile.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{
const u32 DEFAULT_STRING_ID = SoundArchive::INVALID_ID;

enum SoundInfoBitFlag { SOUND_INFO_STRING_ID = 0x00 };
enum BankInfoBitFlag { BANK_INFO_STRING_ID = 0x00 };
enum PlayerInfoBitFlag { PLAYER_INFO_STRING_ID = 0x00 };
enum SoundGroupInfoBitFlag { SOUND_GROUP_INFO_STRING_ID = 0x00 };
enum GroupInfoBitFlag { GROUP_INFO_STRING_ID = 0x00 };
enum WaveArchiveInfoBitFlag { WAVE_ARCHIVE_INFO_STRING_ID = 0x00 };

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

inline u32 SoundArchiveFile::SoundInfo::GetStringId() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, SOUND_INFO_STRING_ID);
    if(result == false)
    {
        return DEFAULT_STRING_ID;
    }
    return value;
}

inline const Util::ReferenceTable&
SoundArchiveFile::InfoBlockBody::GetBankInfoReferenceTable() const
{
    return *reinterpret_cast<const Util::ReferenceTable*>(
        ut::AddOffsetToPtr(this, toBankInfoReferenceTable.offset));
}

inline const SoundArchiveFile::BankInfo*
SoundArchiveFile::InfoBlockBody::GetBankInfo(SoundArchive::ItemId itemId) const
{
    if(GetItemTypeEnum(itemId) != ItemType_Bank)
    {
        return NULL;
    }

    u32 index = Util::GetItemIndex(itemId);
    const Util::ReferenceTable& table = GetBankInfoReferenceTable();
    if(index >= table.count)
    {
        return NULL;
    }
    return reinterpret_cast<const BankInfo*>(table.GetReferedItem(index));
}

inline u32 SoundArchiveFile::BankInfo::GetStringId() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, BANK_INFO_STRING_ID);
    if(result == false)
    {
        return DEFAULT_STRING_ID;
    }
    return value;
}

inline const Util::ReferenceTable&
SoundArchiveFile::InfoBlockBody::GetWaveArchiveInfoReferenceTable() const
{
    return *reinterpret_cast<const Util::ReferenceTable*>(
        ut::AddOffsetToPtr(this, toWaveArchiveInfoReferenceTable.offset));
}

inline const SoundArchiveFile::WaveArchiveInfo*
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

inline u32 SoundArchiveFile::WaveArchiveInfo::GetStringId() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, WAVE_ARCHIVE_INFO_STRING_ID);
    if(result == false)
    {
        return DEFAULT_STRING_ID;
    }
    return value;
}

inline const Util::ReferenceTable&
SoundArchiveFile::InfoBlockBody::GetSoundGroupInfoReferenceTable() const
{
    return *reinterpret_cast<const Util::ReferenceTable*>(
        ut::AddOffsetToPtr(this, toSoundGroupInfoReferenceTable.offset));
}

inline const SoundArchiveFile::SoundGroupInfo*
SoundArchiveFile::InfoBlockBody::GetSoundGroupInfo(SoundArchive::ItemId itemId) const
{
    if(GetItemTypeEnum(itemId) != ItemType_SoundGroup)
    {
        return NULL;
    }

    u32 index = Util::GetItemIndex(itemId);
    const Util::ReferenceTable& table = GetSoundGroupInfoReferenceTable();
    if(index >= table.count)
    {
        return NULL;
    }
    return reinterpret_cast<const SoundGroupInfo*>(table.GetReferedItem(index));
}

inline u32 SoundArchiveFile::SoundGroupInfo::GetStringId() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, SOUND_GROUP_INFO_STRING_ID);
    if(result == false)
    {
        return DEFAULT_STRING_ID;
    }
    return value;
}

inline const Util::ReferenceTable&
SoundArchiveFile::InfoBlockBody::GetGroupInfoReferenceTable() const
{
    return *reinterpret_cast<const Util::ReferenceTable*>(
        ut::AddOffsetToPtr(this, toGroupInfoReferenceTable.offset));
}

inline const SoundArchiveFile::GroupInfo*
SoundArchiveFile::InfoBlockBody::GetGroupInfo(SoundArchive::ItemId itemId) const
{
    if(GetItemTypeEnum(itemId) != ItemType_Group)
    {
        return NULL;
    }

    u32 index = Util::GetItemIndex(itemId);
    const Util::ReferenceTable& table = GetGroupInfoReferenceTable();
    if(index >= table.count)
    {
        return NULL;
    }
    return reinterpret_cast<const GroupInfo*>(table.GetReferedItem(index));
}

inline u32 SoundArchiveFile::GroupInfo::GetStringId() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, GROUP_INFO_STRING_ID);
    if(result == false)
    {
        return DEFAULT_STRING_ID;
    }
    return value;
}

inline const Util::ReferenceTable&
SoundArchiveFile::InfoBlockBody::GetPlayerInfoReferenceTable() const
{
    return *reinterpret_cast<const Util::ReferenceTable*>(
        ut::AddOffsetToPtr(this, toPlayerInfoReferenceTable.offset));
}

inline const SoundArchiveFile::PlayerInfo*
SoundArchiveFile::InfoBlockBody::GetPlayerInfo(SoundArchive::ItemId itemId) const
{
    if(GetItemTypeEnum(itemId) != ItemType_Player)
    {
        return NULL;
    }

    u32 index = Util::GetItemIndex(itemId);
    const Util::ReferenceTable& table = GetPlayerInfoReferenceTable();
    if(index >= table.count)
    {
        return NULL;
    }
    return reinterpret_cast<const PlayerInfo*>(table.GetReferedItem(index));
}

inline u32 SoundArchiveFile::PlayerInfo::GetStringId() const
{
    u32 value;
    bool result = optionParameter.GetValue(&value, PLAYER_INFO_STRING_ID);
    if(result == false)
    {
        return DEFAULT_STRING_ID;
    }
    return value;
}

SoundArchive::StringId
SoundArchiveFile::InfoBlockBody::GetItemStringId(SoundArchive::ItemId id) const
{
    SoundArchive::FileId stringId = SoundArchive::INVALID_ID;

    switch(Util::GetItemType(id))
    {
    case ItemType_Sound:
        {
            const SoundInfo* info = GetSoundInfo(id);
            if(info != NULL)
            {
                stringId = info->GetStringId();
            }
        }
        break;
    case ItemType_Bank:
        {
            const BankInfo* info = GetBankInfo(id);
            if(info != NULL)
            {
                stringId = info->GetStringId();
            }
        }
        break;
    case ItemType_WaveArchive:
        {
            const WaveArchiveInfo* info = GetWaveArchiveInfo(id);
            if(info != NULL)
            {
                stringId = info->GetStringId();
            }
        }
        break;
    case ItemType_SoundGroup:
        {
            const SoundGroupInfo* info = GetSoundGroupInfo(id);
            if(info != NULL)
            {
                stringId = info->GetStringId();
            }
        }
        break;
    case ItemType_Group:
        {
            const GroupInfo* info = GetGroupInfo(id);
            if(info != NULL)
            {
                stringId = info->GetStringId();
            }
        }
        break;
    case ItemType_Player:
        {
            const PlayerInfo* info = GetPlayerInfo(id);
            if(info != NULL)
            {
                stringId = info->GetStringId();
            }
        }
        break;
    }

    return stringId;
}

} // namespace internal
} // namespace snd
} // namespace nw
