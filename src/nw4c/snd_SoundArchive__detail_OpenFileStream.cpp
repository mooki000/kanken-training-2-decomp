/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchive.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected detail_OpenFileStream with the inline detail_ReadFileInfo, in the
 * retail form: the cache buffer, its size and the open flags pass through to OpenExtStreamImpl, a
 * given overrideFilePath replaces the stored path of an external file, and an internal file whose
 * size or offset is 0xffffffff fails. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchive.h>
#include <nw/snd/snd_SoundArchiveFileReader.h>

namespace nw {
namespace snd {

inline bool SoundArchive::detail_ReadFileInfo(FileId fileId, FileInfo* info) const
{
    bool result = m_pFileReader->ReadFileInfo(fileId, info);
    if (result && m_pParametersHook != NULL)
    {
        m_pParametersHook->ReadFileInfo(fileId, info, 0);
        return true;
    }
    return result;
}

io::FileStream* SoundArchive::detail_OpenFileStream(FileId fileId, void* buffer, int size, void* cacheBuffer,
                                                    int cacheSize, const char* overrideFilePath, u32 openFlags)
{
    FileInfo fileInfo;
    if (!detail_ReadFileInfo(fileId, &fileInfo))
    {
        return NULL;
    }

    if (fileInfo.externalFilePath != NULL)
    {
        if (overrideFilePath != NULL)
        {
            return OpenExtStreamImpl(buffer, size, overrideFilePath, cacheBuffer, cacheSize, openFlags);
        }
        return OpenExtStreamImpl(buffer, size, fileInfo.externalFilePath, cacheBuffer, cacheSize, openFlags);
    }

    if (fileInfo.fileSize == 0xffffffff || fileInfo.offsetFromFileBlockHead == 0xffffffff)
    {
        return NULL;
    }
    io::FileStream* stream = OpenStream(buffer, size, fileInfo.offsetFromFileBlockHead + m_FileBlockOffset,
        fileInfo.fileSize);
    return stream;
}

} // namespace snd
} // namespace nw
