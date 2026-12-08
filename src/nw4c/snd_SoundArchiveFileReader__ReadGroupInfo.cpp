/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member declared in NintendoWare4Ctr upstream include/nw/snd/snd_SoundArchiveFileReader.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * The pinned commit has no out-of-class definition of any SoundArchiveFileReader member (it has no
 * sources/libraries/snd/snd_SoundArchiveFileReader.cpp). Written for this project 2026-12-07 from
 * the original's behaviour at 0x001f2b04: the group's file id, and through ReadFileInfo (inlined
 * here, as in the original; its out-of-line copy is 0x00140e14) the size of the group file,
 * 0xffffffff for an external file. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

inline bool SoundArchiveFileReader::ReadFileInfo(SoundArchive::FileId id, SoundArchive::FileInfo* info, int index) const
{
    NW_UNUSED_VARIABLE(index);

    const SoundArchiveFile::FileInfo* fileInfo = m_pInfoBlockBody->GetFileInfo(id);
    if (fileInfo == NULL)
    {
        return false;
    }

    switch (fileInfo->GetFileLocationType())
    {
    case SoundArchiveFile::FILE_LOCATION_TYPE_INTERNAL:
        {
            const SoundArchiveFile::InternalFileInfo* internalFileInfo = fileInfo->GetInternalFileInfo();
            info->fileSize = internalFileInfo->GetFileSize();
            u32 offset = internalFileInfo->toFileImageFromFileBlockBody.offset;
            info->offsetFromFileBlockHead = (offset == 0xffffffff) ? 0xffffffff : offset + sizeof(ut::BinaryBlockHeader);
        }
        break;
    case SoundArchiveFile::FILE_LOCATION_TYPE_EXTERNAL:
        info->externalFilePath = fileInfo->GetExternalFileInfo()->filePath;
        break;
    case SoundArchiveFile::FILE_LOCATION_TYPE_NONE:
        return false;
    }
    return true;
}

bool SoundArchiveFileReader::ReadGroupInfo(SoundArchive::ItemId groupId, SoundArchive::GroupInfo* info) const
{
    const SoundArchiveFile::GroupInfo* groupInfo = m_pInfoBlockBody->GetGroupInfo(groupId);
    if (groupInfo == NULL)
    {
        return false;
    }

    info->fileId = groupInfo->fileId;

    SoundArchive::FileInfo fileInfo;
    if (!ReadFileInfo(info->fileId, &fileInfo))
    {
        return false;
    }
    info->groupFileSize = fileInfo.fileSize;
    return true;
}

} // namespace internal
} // namespace snd
} // namespace nw
