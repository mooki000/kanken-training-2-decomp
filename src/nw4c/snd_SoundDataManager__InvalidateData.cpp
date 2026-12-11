/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_SoundDataManager.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-10: select SoundDataManager::InvalidateData(const void*, const void*) in its
 * retail form (0x001d01dc). The file-table pass is upstream's. The retail build replaces
 * upstream's single IndividualWaveInfo test with a pass over every individually loaded wave
 * archive of the archive: each wave file inside [start, end] is cleared from that archive's
 * table. That pass is written for this project from the original's behaviour; its nested-if form is
 * output-shaping (an early-continue form differs in 5 register rows under middleware).
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_SoundDataManager.h>
#include <nw/snd/snd_WaveArchiveFileReader.h>

namespace nw {
namespace snd {

void SoundDataManager::InvalidateData(const void* start, const void* end)
{
    if (m_pFileTable != NULL)
    {
        for(u32 i = 0; i < m_pFileTable->count; i++)
        {
            const void* addr = m_pFileTable->item[i].address;
            if (start <= addr && addr <= end)
            {
                m_pFileTable->item[i].address = NULL;
            }
        }
    }

    const SoundArchive* arc = GetSoundArchive();
    if (arc != NULL)
    {
        u32 warcCount = arc->GetWaveArchiveCount();
        for (u32 i = 0; i < warcCount; i++)
        {
            SoundArchive::WaveArchiveInfo warcInfo;
            if (arc->ReadWaveArchiveInfo(SoundArchive::GetWaveArchiveIdFromIndex(i), &warcInfo) && warcInfo.isLoadIndividual)
            {
                const void* pWarcTable = GetFileAddressFromTable(warcInfo.fileId);
                if (pWarcTable != NULL)
                {
                    internal::WaveArchiveFileReader reader(pWarcTable, true);
                    for (u32 j = 0; j < warcInfo.waveCount; j++)
                    {
                        const void* waveFile = reader.GetWaveFile(j);
                        if (waveFile != NULL && start <= waveFile && waveFile <= end)
                        {
                            reader.SetWaveFile(j, NULL);
                        }
                    }
                }
            }
        }
    }
}

} // namespace nw::snd
} // namespace nw
