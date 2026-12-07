/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveArchiveFileReader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected SetWaveFile; retail tests availability before the load table;
 *   GetWaveFileCount is defined inline in this file with the retail body that reports 0 for an
 *   unavailable reader (native adoption of the accepted C provider).
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_WaveArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

inline u32 WaveArchiveFileReader::GetWaveFileCount() const
{
    if (!IsAvailable())
    {
        return 0;
    }
    return m_pInfoBlockBody->GetWaveFileCount();
}


const void* WaveArchiveFileReader::SetWaveFile(u32 waveIndex, const void* pWaveFile)
{
    if (!IsAvailable() || m_pLoadTable == NULL)
    {
        return NULL;
    }

    if (waveIndex >= GetWaveFileCount())
    {
        return NULL;
    }

    const void* preAddress = GetWaveFileForIndividual(waveIndex);
    m_pLoadTable->waveFile[waveIndex] = pWaveFile;

    return preAddress;
}

} // namespace internal
} // namespace snd
} // namespace nw
