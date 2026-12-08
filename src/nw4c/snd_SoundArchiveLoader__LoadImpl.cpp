/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveLoader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected LoadImpl with the LoadFile body it inlines; retail
 * LoadFile also rejects an invalid (0xffffffff) file size. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveLoader.h>
#include <nw/snd/snd_SoundMemoryAllocatable.h>
#include <nw/snd/snd_Util.h>

namespace nw {
namespace snd {
namespace internal {

const void* SoundArchiveLoader::LoadImpl(SoundArchive::FileId fileId, SoundMemoryAllocatable* pAllocator,
    size_t loadBlockSize, bool needDeviceMemory)
{
    NW_NULL_ASSERT(m_pSoundArchive);
    NW_UNUSED_VARIABLE(loadBlockSize);

    const void* fileAddress = GetFileAddressImpl(fileId);
    if(fileAddress == NULL)
    {
        fileAddress = LoadFile(fileId, pAllocator, loadBlockSize, needDeviceMemory);
        if(fileAddress == NULL)
        {
            return NULL;
        }
        else
        {
            SetFileAddressToTable(fileId, fileAddress);
            return fileAddress;
        }
    }
    else
    {
        return fileAddress;
    }
}

inline void* SoundArchiveLoader::LoadFile(SoundArchive::FileId fileId, SoundMemoryAllocatable* allocator,
    size_t loadBlockSize, bool needDeviceMemory)
{
    NW_NULL_ASSERT(allocator);
    NW_NULL_ASSERT(m_pSoundArchive);

    SoundArchive::FileInfo fileInfo;
    if(!m_pSoundArchive->detail_ReadFileInfo(fileId, &fileInfo))
    {
        return NULL;
    }
    u32 fileSize = fileInfo.fileSize;
    if(fileSize == 0 || fileSize == 0xffffffff) // 0xffffffff: FileInfo's unread sentinel
    {
        return NULL;
    }

    void* buffer = allocator->Alloc(fileSize);
    if(buffer == NULL)
    {
        return NULL;
    }
    if(needDeviceMemory)
    {
        if(!Util::IsDeviceMemory(reinterpret_cast<uptr>(buffer), fileSize))
        {
            NW_ASSERTMSG(false, "buffer, buffer + fileSize is not Device Memory.");
            return false;
        }
    }

    if(ReadFile(fileId, buffer, (s32)fileSize, 0, loadBlockSize) != fileSize)
    {
        return NULL;
    }
    nn::snd::CTR::FlushDataCache(reinterpret_cast<uptr>(buffer), fileSize);

    return buffer;
}

} // namespace internal
} // namespace snd
} // namespace nw
