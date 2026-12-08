/* SPDX-License-Identifier: GPL-3.0-only
 * Defines a member declared in NintendoWare4Ctr upstream include/nw/snd/snd_SoundArchiveFileReader.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * The pinned commit has no out-of-class definition of any SoundArchiveFileReader member (it has no
 * sources/libraries/snd/snd_SoundArchiveFileReader.cpp). Written for this project 2026-12-07 from
 * the original's behaviour at 0x00140e14 (the stored offset 0xffffffff passes through unchanged, as
 * the original checks before adding the block header size); replaces the accepted C provider. GNU
 * GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

bool SoundArchiveFileReader::ReadFileInfo(SoundArchive::FileId id, SoundArchive::FileInfo* info, int index) const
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

} // namespace internal
} // namespace snd
} // namespace nw
