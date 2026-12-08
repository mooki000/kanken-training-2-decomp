/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveLoader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected LoadWaveArchiveTable with its file-local header-size constant.
 *   Retail differences: the cached address comes from GetFileAddressImpl, and the
 *   WaveArchiveFileReader is constructed after the table signature is copied.
 *   GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveLoader.h>
#include <nw/snd/snd_SoundMemoryAllocatable.h>
#include <nw/snd/snd_WaveArchiveFileReader.h>
#include <cstring>

namespace nw {
namespace snd {
namespace internal {

namespace
{

const u32 REQUIRED_SIZE_FOR_LOAD_WARC_FILE_HEADER =
    NW_ROUND_UP_32B(sizeof(internal::WaveArchiveFile::FileHeader) + 32);

}

const void* SoundArchiveLoader::LoadWaveArchiveTable(SoundArchive::ItemId warcId,
    SoundMemoryAllocatable* pAllocator, size_t loadBlockSize)
{
    u32 fileId = m_pSoundArchive->GetItemFileId(warcId);
    const void* pWaveArchiveFile = GetFileAddressImpl(fileId);
    if(pWaveArchiveFile != NULL)
    {
        return pWaveArchiveFile;
    }

    u32 waveCount;
    {
        SoundArchive::WaveArchiveInfo info;
        if(!m_pSoundArchive->ReadWaveArchiveInfo(warcId, &info))
        {
            return NULL;
        }
        if(info.waveCount <= 0)
        {
            return NULL;
        }
        waveCount = info.waveCount;
    }

    u32 fileBlockOffset;
    {
        u8 pBuffer[REQUIRED_SIZE_FOR_LOAD_WARC_FILE_HEADER];
        u8* pAlignedBuffer = reinterpret_cast<u8*>(ut::RoundUp(pBuffer, 32));
        s32 readSize = ReadFile(fileId, pAlignedBuffer, sizeof(internal::WaveArchiveFile::FileHeader),
            0, loadBlockSize);
        if(readSize != sizeof(internal::WaveArchiveFile::FileHeader))
        {
            return NULL;
        }
        const internal::WaveArchiveFile::FileHeader* pHeader =
            reinterpret_cast<const internal::WaveArchiveFile::FileHeader*>(pAlignedBuffer);
        fileBlockOffset = pHeader->GetFileBlockOffset();
        u32 infoBlockOffset = pHeader->GetInfoBlockOffset();
        if(infoBlockOffset > fileBlockOffset)
        {
            return NULL;
        }
    }

    const u32 REQUIRED_SIZE = fileBlockOffset + waveCount * sizeof(u32) +
        sizeof(internal::WaveArchiveFileReader::SIGNATURE_WARC_TABLE);

    void* buffer = pAllocator->Alloc(REQUIRED_SIZE);
    if(!internal::Util::IsDeviceMemory(reinterpret_cast<uptr>(buffer), REQUIRED_SIZE))
    {
        NW_ASSERTMSG(false, "buffer, buffer + REQUIRED_SIZE is not Device Memory.");
        return NULL;
    }
    {
        s32 readSize = ReadFile(fileId, buffer, fileBlockOffset, 0, loadBlockSize);
        if(readSize != fileBlockOffset)
        {
            return NULL;
        }
    }

    std::memcpy(ut::AddOffsetToPtr(buffer, fileBlockOffset),
        &internal::WaveArchiveFileReader::SIGNATURE_WARC_TABLE,
        sizeof(internal::WaveArchiveFileReader::SIGNATURE_WARC_TABLE));
    internal::WaveArchiveFileReader reader(buffer, true);
    reader.InitializeFileTable();

    SetFileAddressToTable(fileId, buffer);

    return buffer;
}

} // namespace internal
} // namespace snd
} // namespace nw
