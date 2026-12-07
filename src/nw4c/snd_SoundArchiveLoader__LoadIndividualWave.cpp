/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveLoader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected LoadIndividualWave; retail looks the archive up through
 * GetFileAddressImpl (vtable offset 0x10) instead of GetFileAddressFromTable and rejects a
 * NULL allocation before the device-memory test. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundArchiveLoader.h>
#include <nw/snd/snd_SoundMemoryAllocatable.h>
#include <nw/snd/snd_WaveArchiveFileReader.h>
#include <nw/snd/snd_Util.h>
#include <cstring>

namespace nw {
namespace snd {
namespace internal {

bool SoundArchiveLoader::LoadIndividualWave(SoundArchive::ItemId warcId, u32 waveIndex,
    SoundMemoryAllocatable* pAllocator, size_t loadBlockSize)
{
    NW_UNUSED_VARIABLE(loadBlockSize);

    u32 fileId = m_pSoundArchive->GetItemFileId(warcId);
    const void* pWaveArchiveFile = GetFileAddressImpl(fileId);
    if(pWaveArchiveFile == NULL)
    {
        pWaveArchiveFile = LoadWaveArchiveTable(warcId, pAllocator, loadBlockSize);
        if(pWaveArchiveFile == NULL)
        {
            return false;
        }
    }

    internal::WaveArchiveFileReader reader(pWaveArchiveFile, true);

    if(reader.IsLoaded(waveIndex))
    {
        return true;
    }

    const size_t WAVE_FILE_SIZE = reader.GetWaveFileSize(waveIndex);
    const size_t REQUIRED_SIZE = WAVE_FILE_SIZE + sizeof(IndividualWaveInfo);
    void* buffer = pAllocator->Alloc(REQUIRED_SIZE);
    if(buffer == NULL)
    {
        return false;
    }
    if(!internal::Util::IsDeviceMemory(reinterpret_cast<uptr>(buffer), REQUIRED_SIZE))
    {
        NW_ASSERTMSG(false, "buffer, buffer + REQUIRED_SIZE is not Device Memory.");
        return false;
    }

    {
        IndividualWaveInfo iWavInfo(fileId, waveIndex);
        // ORIGINAL BUG: the constructor leaves iWavInfo.padding (20 bytes) uninitialized and
        // the whole 0x20-byte record, indeterminate stack bytes included, is copied out.
        std::memcpy(buffer, &iWavInfo, sizeof(IndividualWaveInfo));
    }

    {
        void* loadingAddress = ut::AddOffsetToPtr(buffer, sizeof(IndividualWaveInfo));
        s32 readSize = ReadFile(fileId, loadingAddress, WAVE_FILE_SIZE,
            reader.GetWaveFileOffsetFromFileHead(waveIndex), loadBlockSize);
        if(readSize != WAVE_FILE_SIZE)
        {
            return false;
        }
        reader.SetWaveFile(waveIndex, loadingAddress);

        nn::snd::CTR::FlushDataCache(reinterpret_cast<uptr>(loadingAddress), WAVE_FILE_SIZE);
    }
    return true;
}

} // namespace internal
} // namespace snd
} // namespace nw
