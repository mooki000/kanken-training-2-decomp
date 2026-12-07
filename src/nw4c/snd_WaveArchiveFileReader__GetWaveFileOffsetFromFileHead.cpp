/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream sources/libraries/snd/snd_WaveArchiveFileReader.cpp
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Pinned commit: 15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified 2026-12-07: selected GetWaveFileOffsetFromFileHead; retail returns 0 for an unavailable reader (native adoption of the accepted C++ view provider).
 * GNU GPL v3; see LICENSE.txt.
 */
#include <preinclude.h>
#include <nw/snd/snd_WaveArchiveFileReader.h>

namespace nw {
namespace snd {
namespace internal {

u32 WaveArchiveFileReader::GetWaveFileOffsetFromFileHead(u32 waveIndex) const
{
    if (!IsAvailable())
    {
        return 0;
    }
    // ORIGINAL BUG: waveIndex is not checked against GetWaveFileCount(); an out-of-range
    // index reads past the serialized wave table.
    u32 result = + m_pHeader->GetFileBlockOffset()
        + offsetof(WaveArchiveFile::FileBlock, body)
        + m_pInfoBlockBody->GetOffsetFromFileBlockBody(waveIndex);
    return result;
}

} // namespace internal
} // namespace snd
} // namespace nw
