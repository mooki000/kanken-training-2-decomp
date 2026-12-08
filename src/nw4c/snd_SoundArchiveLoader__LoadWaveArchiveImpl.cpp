/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundArchiveLoader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-10-17: selected C++ definitions and used inline helpers;
 * omitted other definitions/assembly; relative includes/encoding normalized.
 * Modified 2026-12-07: also selected LoadBank and detail_LoadWaveArchiveByBankFile, which in the
 *   original inline LoadWaveArchiveImpl; retail difference in both: BankFileReader::GetWaveIdTable
 *   returns a pointer that is NULL for an unread bank file, and the load fails on it.
 * Class-static storage remains declaration-only at its original address;
 * retained algorithms/tables unchanged. GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
// Filename: snd_SoundArchiveLoader.cpp
//
// Project: NintendoWare4Ctr

#include <nw/snd/snd_SoundArchiveLoader.h>
#include <nw/snd/snd_SoundMemoryAllocatable.h>
#include <nw/snd/snd_BankFileReader.h>
#include <nw/snd/snd_GroupFileReader.h>
#include <nw/snd/snd_WaveSoundFileReader.h>
#include <nw/snd/snd_WaveArchiveFileReader.h>

#include <nw/io/io_FileStream.h>

namespace nw {
namespace snd {
namespace internal {

namespace
{

const u32 REQUIRED_SIZE_FOR_LOAD_WARC_FILE_HEADER =
    NW_ROUND_UP_32B(sizeof(internal::WaveArchiveFile::FileHeader) + 32);

class FileStreamHandle
{
public:

private:
    io::FileStream* m_pStream;
};

}

bool SoundArchiveLoader::LoadBank(SoundArchive::ItemId bankId, SoundMemoryAllocatable* pAllocator,
    u32 loadFlag, size_t loadBlockSize)
{
    u32 bankFileId = m_pSoundArchive->GetItemFileId(bankId);
    if(loadFlag & LOAD_BANK)
    {
        const void* pFile = LoadImpl(bankFileId, pAllocator, loadBlockSize);
        if(pFile == NULL)
        {
            return false;
        }
    }

    if(loadFlag & LOAD_WARC)
    {
        const void* pFile = GetFileAddressImpl(bankFileId);

        if(pFile != NULL)
        {
            internal::BankFileReader reader(pFile);
            // Retail reader returns NULL for an unread bank file; the shipped code checks it.
            const internal::Util::WaveIdTable* pTable = reader.GetWaveIdTable();
            if(pTable == NULL)
            {
                return false;
            }

            for(u32 i = 0; i < pTable->GetCount(); i++)
            {
                const internal::Util::WaveId* pWaveId = pTable->GetWaveId(i);

                if(pWaveId == NULL)
                {
                    return false;
                }
                if(!LoadWaveArchiveImpl(pWaveId->waveArchiveId, pWaveId->waveIndex, pAllocator,
                    loadFlag, loadBlockSize))
                {
                    return false;
                }
            }
        }
        else
        {
            const internal::Util::Table<ut::ResU32>* pWarcIdTable =
                m_pSoundArchive->detail_GetWaveArchiveIdTable(bankId);

            NW_NULL_ASSERT(pWarcIdTable);

            for(u32 i = 0; i < pWarcIdTable->count; i++)
            {
                if(!LoadWaveArchive(pWarcIdTable->item[i], pAllocator, loadFlag, loadBlockSize))
                {
                    return false;
                }
            }
        }
    }
    return true;
}

bool SoundArchiveLoader::LoadWaveArchiveImpl(SoundArchive::ItemId warcId, u32 waveIndex,
    SoundMemoryAllocatable* pAllocator, u32 loadFlag, size_t loadBlockSize)
{
    SoundArchive::WaveArchiveInfo info;
    if(!m_pSoundArchive->ReadWaveArchiveInfo(warcId, &info))
    {
        return false;
    }
    if(info.isLoadIndividual)
    {
        if(!LoadIndividualWave(warcId, waveIndex, pAllocator, loadBlockSize))
        {
            return false;
        }
    }
    else
    {
        if(!LoadWaveArchive(warcId, pAllocator, loadFlag, loadBlockSize))
        {
            return false;
        }
    }
    return true;
}

inline bool SoundArchiveLoader::LoadWaveArchive(SoundArchive::ItemId warcId, SoundMemoryAllocatable* pAllocator,
    u32 loadFlag, size_t loadBlockSize)
{
    if(loadFlag & LOAD_WARC)
    {
        u32 fileId = m_pSoundArchive->GetItemFileId(warcId);
        const void* pFile = LoadImpl(fileId, pAllocator, loadBlockSize, true);
        if(pFile == NULL)
        {
            return false;
        }
    }
    return true;
}

bool SoundArchiveLoader::detail_LoadWaveArchiveByBankFile(const void* bankFile,
    SoundMemoryAllocatable* pAllocator)
{
    if(bankFile == NULL)
    {
        return false;
    }

    internal::BankFileReader reader(bankFile);
    // Retail reader returns NULL for an unread bank file; the shipped code checks it.
    const internal::Util::WaveIdTable* pTable = reader.GetWaveIdTable();
    if(pTable == NULL)
    {
        return false;
    }

    for(u32 i = 0; i < pTable->GetCount(); i++)
    {
        const internal::Util::WaveId* pWaveId = pTable->GetWaveId(i);
        if(pWaveId == NULL)
        {
            return false;
        }
        if(!LoadWaveArchiveImpl(pWaveId->waveArchiveId, pWaveId->waveIndex, pAllocator, LOAD_WARC))
        {
            return false;
        }
    }
    return true;
}

} // namespace internal
} // namespace snd
} // namespace nw
