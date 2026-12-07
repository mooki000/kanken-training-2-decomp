/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveArchiveFileReader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected InitializeFileTable; retail GetWaveFileCount reports 0
 * for an unavailable reader. GNU GPL v3; see LICENSE.txt.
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

void WaveArchiveFileReader::InitializeFileTable()
{
    for (u32 i = 0; i < GetWaveFileCount(); i++)
    {
        m_pLoadTable->waveFile[i] = NULL;
    }
}

} // namespace internal
} // namespace snd
} // namespace nw
